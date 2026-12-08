"""Wire validation and transcript handling for the reference controller."""

import io
import json
import math
import re
from dataclasses import dataclass

MAX_LINE = 4096
MAX_BATCH = 1 << 20
MAX_INTEGER = (1 << 63) - 1
PEER_VERSION = "1"
OPERATIONAL = "ClosedLoopOperational"
FIXTURE_FILES = {"AisClosedLoop.ned", "omnetpp.ini"}


def integer(field, minimum=0, maximum=MAX_INTEGER):
    if not re.fullmatch(r"0|-?[1-9][0-9]*", field):
        raise ValueError(f"invalid integer: {field!r}")
    result = int(field)
    if not minimum <= result <= maximum:
        raise ValueError(f"integer outside allowed range: {field!r}")
    return result


def floating(field):
    match = re.fullmatch(r"([+-]?[0-9]+(?:\.[0-9]+)?)(?:[eE][+-]?[0-9]+)?", field)
    if match is None:
        raise ValueError(f"invalid floating field: {field!r}")
    result = float(field)
    if not math.isfinite(result) or (result == 0 and re.search(r"[1-9]", match[1])):
        raise ValueError(f"floating field outside binary64 range: {field!r}")
    return result


def read_line(stream):
    line = stream.readline(MAX_LINE + 1)
    if not line.endswith(b"\n") or len(line) > MAX_LINE:
        raise ValueError("missing or oversized protocol line")
    return line


def fields(line, kind=None, count=None):
    row = line[:-1].decode("ascii").split("\t")
    if (kind is not None and row[0] != kind) or (count is not None and len(row) != count):
        raise ValueError(f"expected {kind} with {count} fields")
    return row


def receive_request(stream):
    first = read_line(stream)
    row = fields(first)
    if row[0] == "HELLO":
        nstate = integer(fields(first, "HELLO", 8)[7], 1, 128)
        nreport = 0
    elif row[0] in ("STEP", "FINISH"):
        head = fields(first, row[0], 5)
        nstate, nreport = integer(head[3], 1, 128), integer(head[4], 0, 4096)
    else:
        raise ValueError("unknown request")
    batch = bytearray(first)
    for _ in range(nstate + nreport):
        batch.extend(read_line(stream))
        if len(batch) > MAX_BATCH:
            raise ValueError("request exceeds batch limit")
    return bytes(batch)


@dataclass(frozen=True)
class State:
    mmsi: int
    x: float
    y: float
    vx: float
    vy: float
    heading: float


@dataclass(frozen=True)
class Report:
    receiver: str
    delivery: int
    start: int
    end: int
    band: float
    bits: str

    @property
    def message_type(self):
        return int(self.bits[:6], 2) if len(self.bits) >= 6 else None

    @property
    def mmsi(self):
        return int(self.bits[8:38], 2) if len(self.bits) >= 38 else None


class WireSession:
    def __init__(self, exponent):
        self.exponent = exponent
        self.step = self.steps = self.index = self.tick = 0
        self.kind = None
        self.identities = {}
        self.states = {}
        self.reports = []

    def begin_request(self, request):
        stream = io.BytesIO(request)
        if receive_request(stream) != request:
            raise ValueError("trailing bytes in request")
        stream.seek(0)
        header = fields(read_line(stream))
        self.kind = header[0]
        if not self.steps:
            if self.kind != "HELLO" or header[1] != "1" or integer(header[2], -18, 0) != self.exponent:
                raise ValueError("unexpected HELLO or tick exponent")
            self.step = integer(header[3], 1)
            self.steps = integer(header[4], 1, MAX_INTEGER // self.step)
            lat, lon = floating(header[5]), floating(header[6])
            if not (-90 < lat < 90 and -180 <= lon <= 180):
                raise ValueError("invalid anchor")
            nstate, nreport = integer(header[7], 1, 128), 0
        else:
            self.index += 1
            self.tick = self.index * self.step
            expected = "FINISH" if self.index == self.steps else "STEP"
            if (self.index > self.steps or self.kind != expected or
                    integer(header[1]) != self.index or integer(header[2]) != self.tick):
                raise ValueError("unexpected barrier number or tick")
            nstate, nreport = integer(header[3], len(self.identities), len(self.identities)), integer(header[4], 0, 4096)
        self.states = {}
        for _ in range(nstate):
            _, identity, mmsi, *geometry = fields(read_line(stream), "STATE", 8)
            if not re.fullmatch(r"[A-Za-z0-9_-]{1,32}", identity) or identity in self.states:
                raise ValueError("invalid or duplicate STATE identity")
            state = State(integer(mmsi, 0, 999999999), *(floating(value) for value in geometry))
            if math.hypot(state.x, state.y) > 5000 or not 0 <= state.heading < 360:
                raise ValueError("STATE outside allowed geometry")
            self.states[identity] = state
        if list(self.states) != sorted(self.states):
            raise ValueError("unordered STATE identities")
        identities = {key: value.mmsi for key, value in self.states.items()}
        if self.kind == "HELLO":
            nonzero = {value for value in identities.values() if value}
            if nonzero and len(nonzero) != len(identities):
                raise ValueError("inconsistent controlled MMSIs")
            self.identities = identities
        elif identities != self.identities:
            raise ValueError("STATE identities changed")
        self.reports = []
        for _ in range(nreport):
            _, receiver, delivery, start, end, band, bits = fields(read_line(stream), "REPORT", 7)
            report = Report(receiver, integer(delivery), integer(start), integer(end), floating(band), bits)
            if (not self.identities.get(receiver) or
                    not self.tick - self.step <= report.delivery < self.tick or
                    not 0 <= report.start < report.end <= report.delivery or report.band <= 0 or
                    not re.fullmatch(r"[01]{1,2048}", bits) or
                    (self.reports and report.delivery < self.reports[-1].delivery)):
                raise ValueError("invalid or unordered REPORT")
            self.reports.append(report)

    def validate_response(self, response):
        if len(response) > MAX_BATCH:
            raise ValueError("response exceeds batch limit")
        if self.kind == "HELLO":
            if response != b"READY\t1\n":
                raise ValueError("invalid READY")
        elif self.kind == "FINISH":
            if response != f"FINISHED\t{self.index}\t{self.tick}\n".encode("ascii"):
                raise ValueError("invalid FINISHED")
        else:
            stream = io.BytesIO(response)
            _, index, tick, count = fields(read_line(stream), "MOTION", 4)
            if (integer(index) != self.index or integer(tick) != self.tick or
                    integer(count) != len(self.states)):
                raise ValueError("invalid MOTION")
            for identity in self.states:
                _, found, vx, vy, heading = fields(read_line(stream), "MOVE", 5)
                floating(vx)
                floating(vy)
                if found != identity or not 0 <= floating(heading) < 360:
                    raise ValueError("invalid MOVE")
            if stream.read(1):
                raise ValueError("trailing bytes in response")


def write_record(stream, record):
    stream.write(json.dumps(record, sort_keys=True, separators=(",", ":"), allow_nan=False) + "\n")


def unique_fields(pairs):
    result = dict(pairs)
    if len(result) != len(pairs):
        raise ValueError("duplicate JSON field")
    return result


def read_json(line):
    def reject_constant(token):
        raise ValueError(f"invalid JSON number: {token}")

    return json.loads(line, object_pairs_hook=unique_fields, parse_constant=reject_constant)


def read_transcript(path, *, exponent, completed):
    def read_record(line):
        if not line.endswith("\n"):
            raise ValueError("truncated transcript record")
        record = read_json(line)
        if not isinstance(record, dict):
            raise ValueError("transcript record must be a JSON object")
        return record

    session = WireSession(exponent)
    exchanges = []
    with path.open(encoding="utf-8", newline="") as stream:
        header = read_record(stream.readline())
        required = {"type", "transcript_version", "wire_version", "configuration", "seed",
                    "peer_version", "peer_configuration", "build_sha256", "fixture_sha256"}
        if (set(header) - {"source_revision"} != required or header["type"] != "session" or
                any(type(header[key]) is not int or header[key] != 1
                    for key in ("transcript_version", "wire_version")) or
                header["configuration"] != OPERATIONAL or
                type(header["seed"]) is not int or header["seed"] < 0 or
                not isinstance(header["peer_version"], str) or not header["peer_version"] or
                not isinstance(header["peer_configuration"], dict) or
                ("source_revision" in header and not isinstance(header["source_revision"], str))):
            raise ValueError("invalid or unsupported transcript header")
        for key, alternatives in (("build_sha256", ({"simulator", "inet_library"}, {"inet_executable"})),
                                  ("fixture_sha256", (FIXTURE_FILES,))):
            hashes = header[key]
            if (not isinstance(hashes, dict) or set(hashes) not in alternatives or
                    any(not isinstance(value, str) or not re.fullmatch(r"[0-9a-f]{64}", value)
                        for value in hashes.values())):
                raise ValueError(f"invalid transcript {key}")
        for line in stream:
            record = read_record(line)
            if session.kind == "FINISH":
                if (not completed or record != {"type": "session_complete", "final_k": session.index,
                                                "final_tick": session.tick} or
                        type(record.get("final_k")) is not int or type(record.get("final_tick")) is not int or
                        stream.read(1)):
                    raise ValueError("invalid terminal transcript record")
                return header, exchanges, (session.index, session.tick)
            if (set(record) != {"type", "request", "response"} or record["type"] != "exchange" or
                    not all(isinstance(record[key], str) for key in ("request", "response"))):
                raise ValueError("invalid exchange record")
            request, response = (record[key].encode("ascii") for key in ("request", "response"))
            session.begin_request(request)
            session.validate_response(response)
            exchanges.append((request, response))
    if completed or session.kind != "FINISH":
        raise ValueError("incomplete transcript")
    return header, exchanges, (session.index, session.tick)
