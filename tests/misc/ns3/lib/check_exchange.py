#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Check the legacy ad hoc scenarios from per-radio INET captures."""

import difflib
import os
import re
import struct
import subprocess
import sys
from collections import Counter, defaultdict, deque
from dataclasses import dataclass, replace
from pathlib import Path


TRACE_END = 10**12
SIFS = 16_000_000
ACK_AIRTIME_6_MBPS = 44_000_000
ACK_AIRTIME_24_MBPS = 28_000_000
PORTS = (5000, 4000, 80, 21)
TIDS = (6, 5, 0, 1)
CATEGORIES = ("AC_VO", "AC_VI", "AC_BE", "AC_BK")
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


def decode_frame(frame):
    control, = struct.unpack_from("<H", frame)
    subtype = control & 0x00FC
    if subtype == 0xD4:  # ACK has only a receiver address.
        require(len(frame) >= 10, "truncated ACK")
        return frame[4:10]
    require(subtype in (0x08, 0x88), f"unexpected frame control {control:#06x}")
    require(not control & 0x0300, "data frame is outside the ad hoc address format")
    qos = subtype == 0x88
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


def check_exchange(clients, applications, qos, expect_ack, reference_mode):
    server = ADDRESS_PREFIX + b"\x00"
    client_addresses = {ADDRESS_PREFIX + bytes([node]) for node in range(1, clients + 1)}
    ports = PORTS[:applications]
    flow_tids = dict(zip(ports, TIDS))
    flow_categories = dict(zip(ports, CATEGORIES))
    ack_airtime = ACK_AIRTIME_6_MBPS if reference_mode and not qos else ACK_AIRTIME_24_MBPS
    data_seen = set()
    retries = set()
    sent = set()
    acks = Counter()
    trace = []
    ends = defaultdict(deque)
    for address, end, frame in read_capture(Path("tx-end.pcapng")):
        ends[address].append((end, frame))
    for address, start, raw_frame in read_capture(Path("tx-start.pcapng")):
        if start >= TRACE_END:
            break
        require(address == server or address in client_addresses, f"unexpected transmitter {address.hex()}")
        node = address[-1]
        require(ends[address], f"node {node}: transmission has no end record")
        end, end_frame = ends[address].popleft()
        require(end_frame == raw_frame and end > start, f"node {node}: unpaired transmission start/end")
        frame = decode_frame(raw_frame)
        category, datagram = "NA", -1
        if isinstance(frame, DataFrame):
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
            if frame.retry:
                require(replace(frame, retry=False) in sent, f"node {node}: retry has no matching original")
                retries.add(flow)
            sent.add(frame)
        else:
            require(address == server and frame in client_addresses, f"node {node}: ACK in the wrong direction")
            require(end - start == ack_airtime,
                    f"ACK for {frame.hex()}: wrong airtime ({end - start} ps, expected {ack_airtime} ps)")
            acks[frame, start] += 1
        trace.append(f"TX: node = {node}, ac = {category}, seq = {datagram}, start = {start}, duration = {end - start}")
    require(all(end >= TRACE_END for entries in ends.values() for end, _ in entries),
            "a transmission ended in the comparison window without a matching start")

    required_flows = {(address, port) for address in client_addresses for port in ports}
    require({address for address, _ in data_seen} == client_addresses, "a configured client did not transmit")
    if not reference_mode:
        require(data_seen == required_flows, f"missing client data flows: {sorted(required_flows - data_seen)}")
    received_flows = set()
    expected_acks = Counter()
    for address, end, raw_frame in read_capture(Path("server-rx.pcapng")):
        if end >= TRACE_END:
            break
        frame = decode_frame(raw_frame)
        require(address == server and isinstance(frame, DataFrame) and frame in sent,
                "server decoded a frame without a matching transmission")
        received_flows.add((frame.transmitter, frame.port))
        if end + SIFS < TRACE_END:
            expected_acks[frame.transmitter, end + SIFS] += 1

    if expect_ack:
        require({address for address, _ in received_flows} == client_addresses,
                "server did not successfully receive a datagram from every configured client")
        if not reference_mode:
            require(received_flows == required_flows, f"missing successful receive flows: {sorted(required_flows - received_flows)}")
        require(acks == expected_acks, f"server ACKs differ from received data plus SIFS: "
                f"missing={dict(expected_acks - acks)}, unexpected={dict(acks - expected_acks)}")
    else:
        require(not received_flows and not acks, "out-of-range server decoded data or sent an ACK")
        require({address for address, _ in retries} == client_addresses, "a configured client did not retry")
        if not reference_mode:
            require(retries == required_flows, f"missing correlated retries: {sorted(required_flows - retries)}")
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
    require(not difference, "ns-3 exact TX comparison failed. See tx-comparison.diff.")
    print("ns-3 exact TX comparison passed")


def main():
    clients, applications, qos, expect_ack = map(int, sys.argv[1:])
    scenario = (clients, applications, bool(qos), bool(expect_ack))
    executable = os.environ.get("INET_NS3_REFERENCE")
    trace = check_exchange(*scenario, bool(executable))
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
