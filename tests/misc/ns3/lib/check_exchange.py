#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Check the legacy ad hoc scenarios from per-radio INET captures."""

import difflib
import math
import os
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict, deque
from dataclasses import dataclass
from decimal import Decimal
from pathlib import Path


TRACE_END = 10**12
SIFS = 16_000_000
ACK_AIRTIME_6_MBPS = 44_000_000
ACK_AIRTIME_24_MBPS = 28_000_000
OFDM_SLOT = 9_000_000
OFDM_RX_START_DELAY = 20_000_000
REFERENCE_ACK_TIMEOUT = 69_000_000
SHORT_RETRY_LIMIT = 7
AIFS_SLOTS = {None: 2, 6: 2, 5: 2, 0: 3, 1: 7}
PORTS = (5000, 4000, 80, 21)
TIDS = (6, 5, 0, 1)
CATEGORIES = ("AC_VO", "AC_VI", "AC_BE", "AC_BK")
EDCA_LOG_PORTS = dict(zip(("Voice", "Video", "Best effort", "Background"), PORTS))
EDCA_LOSS_LINE = re.compile(
    r"(?P<time>\d+(?:\.\d+)?) Ns3Test\.cliHost\[0\]\.wlan\[0\]\.mac\.hcf: "
    r"(?P<queue>Voice|Video|Best effort|Background) \(UdpBasicAppData-(?P<datagram>\d+)\)"
)
ADDRESS_PREFIX = bytes.fromhex("0200000000")
TRACE_LINE = re.compile(
    r"TX: node = [0-9]+, ac = (?:NA|AC_VO|AC_VI|AC_BE|AC_BK), "
    r"seq = -?[0-9]+, start = [0-9]+, duration = [0-9]+"
)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_capture(path):
    """Read the fixed-linktype, picosecond PCAPng from the fixture's PcapRecorder."""
    data = path.read_bytes()
    require(data[:4] == b"\x0a\x0d\x0d\x0a", f"{path}: missing PCAPng section")
    byte_order = data[8:12]
    require(byte_order in (b"\x4d\x3c\x2b\x1a", b"\x1a\x2b\x3c\x4d"), f"{path}: invalid byte order")
    endian = "<" if byte_order == b"\x4d\x3c\x2b\x1a" else ">"
    addresses = []
    offset = 0
    while offset < len(data):
        block_type, length = struct.unpack_from(endian + "II", data, offset)
        end = offset + length
        require(12 <= length and length % 4 == 0 and end <= len(data), f"{path}: invalid block length")
        require(struct.unpack_from(endian + "I", data, end - 4)[0] == length, f"{path}: mismatched block lengths")
        if block_type == 1:  # Interface Description Block
            require(struct.unpack_from(endian + "H", data, offset + 8)[0] == 105,
                    f"{path}: expected an IEEE 802.11 interface")
            option = offset + 16
            address = None
            resolution = None
            while option < end - 4:
                code, size = struct.unpack_from(endian + "HH", data, option)
                if code == 6 and size == 6:  # if_MACaddr
                    address = data[option + 4:option + 10]
                if code == 9:  # if_tsresol
                    require(size == 1, f"{path}: invalid timestamp resolution")
                    resolution = data[option + 4]
                option += 4 + ((size + 3) & ~3)
            require(resolution == 12 and address is not None, f"{path}: missing interface or picosecond resolution")
            addresses.append(address)
        if block_type == 6:  # Enhanced Packet Block
            interface_id, high, low, captured, original = struct.unpack_from(endian + "IIIII", data, offset + 8)
            require(interface_id < len(addresses), f"{path}: unknown interface")
            require(captured == original and 28 + captured <= length - 4, f"{path}: truncated frame")
            yield addresses[interface_id], (high << 32) | low, data[offset + 28:offset + 28 + captured]
        offset = end


@dataclass(frozen=True)
class DataFrame:
    transmitter: bytes
    receiver: bytes
    tid: int | None
    port: int
    datagram: int
    sequence_control: int
    retry: bool


@dataclass
class FailedExchange:
    datagram: tuple[bytes, int, int]
    end: int
    attempts: int = 1


def decode_frame(frame):
    control, = struct.unpack_from("<H", frame)
    subtype = control & 0x00FC
    if subtype == 0xD4:  # ACK has only a receiver address.
        require(len(frame) >= 10, "truncated ACK")
        return frame[4:10]
    require(subtype in (0x08, 0x88), f"unexpected frame control {control:#06x}")
    require(not control & 0x0300, "data frame is outside the ad hoc address format")
    qos = subtype == 0x88
    require(not qos or frame[24] & 0x60 == 0, "expected Normal Ack policy in QoS DATA")
    llc_offset = 26 if qos else 24
    require(frame[llc_offset:llc_offset + 8] == bytes.fromhex("aaaa030000000800"), "expected LLC/SNAP IPv4")
    ip_offset = llc_offset + 8
    require(frame[ip_offset] >> 4 == 4 and frame[ip_offset + 9] == 17, "expected IPv4/UDP")
    udp_offset = ip_offset + 4 * (frame[ip_offset] & 15)
    port, udp_size = struct.unpack_from(">HH", frame, udp_offset + 2)
    size, datagram = struct.unpack_from(">II", frame, udp_offset + 8)
    require(size == 1000 and udp_size == size + 8, "wrong UDP payload length")
    sequence_control, = struct.unpack_from("<H", frame, 22)
    return DataFrame(frame[10:16], frame[4:10], frame[24] & 15 if qos else None, port,
                     datagram, sequence_control, bool(control & 0x0800))


def data_identity(raw_frame):
    # Duration and FCS can change on a retransmission. Preserve the payload,
    # addresses, sequence control and other fields while clearing Retry.
    return raw_frame[:1] + bytes([raw_frame[1] & ~0x08]) + raw_frame[4:-4]


def propagation_delay(expect_ack):
    # Each client is 5 m from the server on the x axis in Ns3Test.ned.
    height_difference = 1 if expect_ack else 2990
    return round(math.hypot(5, height_difference) / 299_792_458 * 10**12)


def read_edca_losses(path):
    """Read the selected HCF's per-frame internal collision diagnostics."""
    losses = defaultdict(list)
    with path.open() as stream:
        for line in stream:
            match = EDCA_LOSS_LINE.fullmatch(line.strip())
            if match:
                time = int(Decimal(match["time"]) * TRACE_END)
                if time < TRACE_END:
                    port = EDCA_LOG_PORTS[match["queue"]]
                    losses[port, int(match["datagram"])].append(time)
    require(losses, "no identified EDCA internal collisions in the four-flow workload")
    return losses


def check_exchange(clients, applications, qos, expect_ack, reference_mode, edca_log=None):
    server = ADDRESS_PREFIX + b"\x00"
    client_addresses = {ADDRESS_PREFIX + bytes([node]) for node in range(1, clients + 1)}
    ports = PORTS[:applications]
    flow_tids = dict(zip(ports, TIDS))
    flow_categories = dict(zip(ports, CATEGORIES))
    ack_airtime = ACK_AIRTIME_6_MBPS if reference_mode and not qos else ACK_AIRTIME_24_MBPS
    data_seen = set()
    retries = set()
    propagation = propagation_delay(expect_ack)
    originals = {}
    sent = Counter()
    later_data = Counter()
    acks = Counter()
    received_acks = Counter()
    trace = []
    edca_losses = read_edca_losses(edca_log) if edca_log is not None and not reference_mode else None
    aired_attempts = Counter()
    latest_datagram = {}
    ends = defaultdict(deque)
    failed_exchanges = {}
    exhausted_queues = set()
    single_contention_queue = not qos or applications == 1
    timeout = REFERENCE_ACK_TIMEOUT if reference_mode else SIFS + OFDM_SLOT + OFDM_RX_START_DELAY
    for address, end, frame in read_capture(Path("tx-end.pcapng")):
        ends[address].append((end, frame))
    for address, start, raw_frame in read_capture(Path("tx-start.pcapng")):
        require(address == server or address in client_addresses, f"unexpected transmitter {address.hex()}")
        node = address[-1]
        if start >= TRACE_END and not ends[address]:
            continue  # The last out-of-window transmission can still be on air at shutdown.
        require(ends[address], f"node {node}: transmission has no end record")
        end, end_frame = ends[address].popleft()
        require(end_frame == raw_frame and end > start, f"node {node}: unpaired transmission start/end")
        frame = decode_frame(raw_frame)
        category, datagram = "NA", -1
        if isinstance(frame, DataFrame):
            if start >= TRACE_END:
                later_data[end + propagation, raw_frame] += 1
                continue
            require(address in client_addresses and frame.transmitter == address and frame.receiver == server,
                    f"node {node}: data from the wrong transmitter or to the wrong receiver")
            require(frame.port in flow_tids, f"node {node}: unexpected UDP destination {frame.port}")
            require(frame.tid == (flow_tids[frame.port] if qos else None),
                    f"node {node}, UDP {frame.port}: wrong data subtype or TID ({frame.tid})")
            if qos:
                category = flow_categories[frame.port]
            datagram = frame.datagram
            flow = (frame.transmitter, frame.port)
            data_seen.add(flow)
            datagram_key = (frame.transmitter, frame.port, frame.datagram)
            original = originals.get(datagram_key)
            require(frame.retry == (original is not None),
                    f"node {node}, UDP {frame.port}, datagram {datagram}: wrong Retry bit")
            identity = data_identity(raw_frame)
            if original is None:
                originals[datagram_key] = identity
            else:
                require(identity == original, f"node {node}, datagram {datagram}: retry changed MPDU identity")
                retries.add(flow)
            if not expect_ack:
                # This workload has a single DCF queue or one EDCAF per TID.
                # An internal collision can consume retry opportunities without a PPDU.
                queue = (address, frame.tid)
                if edca_losses is not None:
                    aired_attempts[frame.port, frame.datagram] += 1
                    latest_datagram[frame.port] = frame.datagram
                previous = failed_exchanges.get(queue)
                if previous:
                    contention_start = previous.end + timeout + SIFS + AIFS_SLOTS[frame.tid] * OFDM_SLOT
                    require(start >= contention_start,
                            f"node {node}, TID {frame.tid}: transmission before the failed exchange and AIFS elapsed")
                if previous and previous.datagram == datagram_key:
                    previous.attempts += 1
                    require(previous.attempts <= SHORT_RETRY_LIMIT,
                            f"node {node}, UDP {frame.port}, datagram {datagram}: exceeded the short retry limit")
                    previous.end = end
                else:
                    require(not frame.retry, f"node {node}, TID {frame.tid}: returned to a discarded datagram")
                    if previous and single_contention_queue:
                        require(previous.attempts == SHORT_RETRY_LIMIT,
                                f"node {node}, TID {frame.tid}: abandoned DATA before exhausting retries")
                        exhausted_queues.add(queue)
                    if previous and edca_losses is not None:
                        _, port, number = previous.datagram
                        losses = edca_losses.get((port, number), ())
                        require(all(time < start for time in losses) and
                                previous.attempts + len(losses) == SHORT_RETRY_LIMIT,
                                f"UDP {port}, datagram {number}: over-the-air and EDCA losses do not exhaust the retry limit")
                    failed_exchanges[queue] = FailedExchange(datagram_key, end)
            sent[(end + propagation, raw_frame)] += 1
        else:
            require(address == server and frame in client_addresses, f"node {node}: ACK in the wrong direction")
            require(end - start == ack_airtime,
                    f"ACK for {frame.hex()}: wrong airtime ({end - start} ps, expected {ack_airtime} ps)")
            acks[frame, start] += 1
            received_acks[frame, end + propagation, raw_frame] += 1
        if start < TRACE_END:
            trace.append(f"TX: node = {node}, ac = {category}, seq = {datagram}, start = {start}, duration = {end - start}")
    require(all(end >= TRACE_END for entries in ends.values() for end, _ in entries),
            "a transmission ended in the comparison window without a matching start")

    required_flows = {(address, port) for address in client_addresses for port in ports}
    require({address for address, _ in data_seen} == client_addresses, "a configured client did not transmit")
    if edca_losses is not None:
        for key in aired_attempts.keys() | edca_losses.keys():
            port, number = key
            require(port in latest_datagram, f"UDP {port}: missing physical DATA attempts")
            attempts = aired_attempts[key] + len(edca_losses.get(key, ()))
            require(attempts <= SHORT_RETRY_LIMIT,
                    f"UDP {port}, datagram {number}: physical and internal attempts exceed the retry limit")
            if number < latest_datagram[port]:
                require(attempts == SHORT_RETRY_LIMIT,
                        f"UDP {port}, datagram {number}: completed retry count is incomplete")
    if not reference_mode:
        require(data_seen == required_flows, f"missing client data flows: {sorted(required_flows - data_seen)}")
    received_flows = set()
    expected_acks = Counter()
    for address, end, raw_frame in read_capture(Path("server-rx.pcapng")):
        if later_data[end, raw_frame]:
            later_data[end, raw_frame] -= 1
            continue
        frame = decode_frame(raw_frame)
        require(address == server and isinstance(frame, DataFrame) and sent[end, raw_frame] > 0,
                "server decoded a frame without a matching transmission")
        sent[end, raw_frame] -= 1
        received_flows.add((frame.transmitter, frame.port))
        expected_acks[frame.transmitter, end + SIFS] += 1

    # Include the ACKs owed by pre-boundary DATA even when SIFS ends after
    # the trace window. Ignore later ACKs for DATA outside that window.
    completion_limit = max((start for _, start in expected_acks), default=TRACE_END - 1)
    completion_limit = max(completion_limit, TRACE_END - 1)
    acks = Counter({key: count for key, count in acks.items() if key[1] <= completion_limit})
    received_acks = Counter({key: count for key, count in received_acks.items()
                             if key[1] <= completion_limit + ack_airtime + propagation})
    client_acks = Counter((address, end, raw_frame)
                          for address, end, raw_frame in read_capture(Path("client-rx.pcapng"))
                          if raw_frame[0] & 0xFC == 0xD4 and raw_frame[4:10] == address
                          and end <= completion_limit + ack_airtime + propagation)

    if expect_ack:
        require({address for address, _ in received_flows} == client_addresses,
                "server did not successfully receive a datagram from every configured client")
        if not reference_mode:
            require(received_flows == required_flows, f"missing successful receive flows: {sorted(required_flows - received_flows)}")
        require(expected_acks, "no DATA reception had an observed ACK response window")
        require(acks == expected_acks, f"server ACKs differ from received data plus SIFS: "
                f"missing={dict(expected_acks - acks)}, unexpected={dict(acks - expected_acks)}")
        require(client_acks == received_acks, f"client ACK reception does not match server transmission: "
                f"missing={sum((received_acks - client_acks).values())}, "
                f"unexpected={sum((client_acks - received_acks).values())}")
    else:
        require(not received_flows and not acks and not client_acks,
                "out-of-range exchange decoded data or sent or received an ACK")
        require({address for address, _ in retries} == client_addresses, "a configured client did not retry")
        if not reference_mode:
            require(retries == required_flows, f"missing correlated retries: {sorted(required_flows - retries)}")
        if single_contention_queue:
            require({address for address, _ in exhausted_queues} == client_addresses,
                    "a configured client did not exhaust a complete retry sequence")
    return trace


def compare_reference(trace, executable, clients, applications, qos, expect_ack):
    arguments = [
        f"--withQos={str(qos).lower()}",
        f"--numClients={clients}",
        f"--numApps={applications}",
        f"--serverYPos={11 if expect_ack else 3000}",
        "--appStartTime=0.5",
        "--appStartDelta=0.0",
        "--sendInterval=0.0001",
        "--simulationTime=1",
    ]
    result = subprocess.run([executable, *arguments], stdout=subprocess.PIPE, text=True, check=True)
    Path("ns3-reference.out").write_text(result.stdout)
    reference = [line for line in result.stdout.splitlines() if line.startswith("TX:")]
    require(reference and all(TRACE_LINE.fullmatch(line) for line in reference), "invalid or empty ns-3 TX trace")
    if clients == 2 and expect_ack:
        # Preserve the legacy comparison for transmissions at the same time.
        reference.sort()
        trace = sorted(trace)
    difference = list(difflib.unified_diff(reference, trace, fromfile="ns-3", tofile="INET", lineterm=""))
    Path("tx-comparison.diff").write_text("".join(line + "\n" for line in difference))
    if difference:
        message = f"ns-3 TX traces differ ({len(trace)} INET records, {len(reference)} ns-3 records). See tx-comparison.diff."
        require(os.environ.get("INET_NS3_REQUIRE_EXACT") != "1", message)
        print(message)
    else:
        print("ns-3 exact TX comparison passed")


def main():
    require(len(sys.argv) in (5, 6), "Expected clients, applications, QoS flag, ACK flag, and optional EDCA log")
    clients, applications, qos, expect_ack = map(int, sys.argv[1:5])
    scenario = (clients, applications, bool(qos), bool(expect_ack))
    executable = os.environ.get("INET_NS3_REFERENCE")
    require(executable or os.environ.get("INET_NS3_REQUIRE_EXACT") != "1",
            "INET_NS3_REQUIRE_EXACT requires INET_NS3_REFERENCE")
    edca_log = Path(sys.argv[5]) if len(sys.argv) > 5 else None
    trace = check_exchange(*scenario, bool(executable), edca_log)
    Path("inet-tx.out").write_text("".join(line + "\n" for line in trace))
    if executable:
        print("INET reference-workload exchange checks passed (per-client coverage)")
    else:
        print("INET exchange checks passed (per-flow coverage)")
    if executable:
        compare_reference(trace, executable, *scenario)
    else:
        print("ns-3 exact TX comparison skipped. INET_NS3_REFERENCE is unset.")
    print("Scenario checks passed")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, struct.error, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
