#!/usr/bin/env python3

import argparse
import csv
import math
import struct
import subprocess
import sys


BYTES_RECEIVED = "packetReceived:sum(packetBytes)"
LAST_RECEPTION = "lastPacketReceived:last"
DELIVERY_VECTOR = "deliveryBytes:vector"
LINK_RATE_BPS = 11_000_000


def read_wifi_capture(path):
    with open(path, "rb") as capture:
        header = capture.read(24)
        if len(header) != 24 or header[:4] not in (b"\xd4\xc3\xb2\xa1", b"\xa1\xb2\xc3\xd4"):
            raise ValueError(f"{path}: expected a microsecond PCAP header")
        endian = "<" if header[0] == 0xD4 else ">"
        if struct.unpack_from(endian + "I", header, 20)[0] != 127:
            raise ValueError(f"{path}: expected IEEE 802.11 Radiotap records")
        while record := capture.read(16):
            seconds, microseconds, captured, original = struct.unpack(endian + "4I", record)
            frame = capture.read(captured)
            if captured != original or len(frame) != captured:
                raise ValueError(f"{path}: incomplete packet capture")
            version, _, mac_offset, present = struct.unpack_from("<BBHI", frame)
            if version != 0 or mac_offset < 8 or mac_offset >= len(frame) or present & (1 << 31):
                raise ValueError(f"{path}: unexpected Radiotap header")
            rate_offset = 8 + (8 if present & 1 else 0) + (1 if present & 2 else 0)
            if present & 4 and rate_offset >= mac_offset:
                raise ValueError(f"{path}: incomplete Radiotap rate field")
            bitrate = frame[rate_offset] * 500_000 if present & 4 else None
            yield seconds * 1_000_000 + microseconds, frame[mac_offset:], bitrate


def check_ap_relay(access_point_input, access_point_output, server_input, received_bytes):
    ap = bytes.fromhex("100000000000")
    server = bytes.fromhex("200000000000")
    length = 1250

    def requests(path, from_ds):
        direction = 2 if from_ds else 1
        receiver, peer_offset, client_offset = (server, 10, 16) if from_ds else (ap, 16, 10)
        peer = ap if from_ds else server
        for time, frame, bitrate in read_wifi_capture(path):
            if len(frame) < 24 + length + 4:
                continue
            if frame[0] & 0xFC != 0x08 or frame[1] & 3 != direction or frame[4:10] != receiver:
                continue
            if frame[peer_offset:peer_offset + 6] != peer:
                continue
            payload = frame[-length - 4:-4]
            size, sequence, response_length = struct.unpack_from(">3I", payload)
            if size == length and response_length == 0:
                if bitrate != LINK_RATE_BPS:
                    raise ValueError(f"{path}: observed request bitrate {bitrate}, expected {LINK_RATE_BPS}")
                client = frame[client_offset:client_offset + 6]
                yield (client, sequence, payload), time

    incoming = {}
    for request, time in requests(access_point_input, False):
        incoming.setdefault(request, time)
    forwarded = {}
    for request, time in requests(access_point_output, True):
        if request not in incoming or time <= incoming[request]:
            raise ValueError("The AP relayed a request without previously receiving it")
        forwarded.setdefault(request, time)
    delivered = set()
    for request, time in requests(server_input, True):
        if request not in forwarded or time <= forwarded[request]:
            raise ValueError("The server received a request without a matching transmission by the AP")
        delivered.add(request)
    if not delivered or len(delivered) * length != received_bytes:
        raise ValueError("Server application bytes do not match the distinct requests received through the AP")
    print("AP RELAY OK")


def read_sink_scalars(scalar_file, sink_count):
    expected_sinks = [f"Throughput.srvHost[{index}].sink" for index in range(sink_count)]
    result_filter = (
        'module =~ "Throughput.srvHost[*].sink" AND '
        f'(name =~ "{BYTES_RECEIVED}" OR name =~ "{LAST_RECEPTION}")'
    )
    result = subprocess.run(
        ["opp_scavetool", "export", "-F", "CSV-R", "-T", "s", "-f", result_filter,
         "-o", "-", scalar_file],
        stdout=subprocess.PIPE, text=True, check=True,
    )
    scalars = {}
    for row in csv.DictReader(result.stdout.splitlines()):
        if row["type"] != "scalar":
            continue
        key = (row["module"], row["name"])
        if key in scalars:
            raise ValueError(f"{key[0]} has duplicate {key[1]} scalars")
        scalars[key] = float(row["value"])

    expected_scalars = {(sink, name) for sink in expected_sinks
                        for name in (BYTES_RECEIVED, LAST_RECEPTION)}
    if scalars.keys() != expected_scalars:
        missing = sorted(expected_scalars - scalars.keys())
        extra = sorted(scalars.keys() - expected_scalars)
        raise ValueError(f"Missing sink scalars {missing}, unexpected sink scalars {extra}")
    for (sink, name), value in scalars.items():
        if not math.isfinite(value) or value <= 0:
            raise ValueError(f"{sink} {name} must be finite and positive, got {value}")
    return scalars, expected_sinks


def check_sustained_delivery(vector_file, sinks, end, max_idle, min_window_share):
    # CSV-R stores each entire vector in two fields.
    csv.field_size_limit(sys.maxsize)
    result = subprocess.run(
        ["opp_scavetool", "export", "-F", "CSV-R", "-T", "v",
         "-f", f'module =~ "Throughput.srvHost[*].sink" AND name =~ "{DELIVERY_VECTOR}"',
         "-o", "-", vector_file],
        stdout=subprocess.PIPE, text=True, check=True,
    )
    received = {}
    interval_start = 5
    window = 5
    for row in csv.DictReader(result.stdout.splitlines()):
        if row["type"] != "vector":
            continue
        sink = row["module"]
        if sink in received:
            raise ValueError(f"{sink} has duplicate delivery vectors")
        # Ignore startup. Measure gaps continuously so a bin edge cannot
        # hide starvation or turn a short gap into a missed interval.
        bins = [0] * ((end - interval_start) // window)
        previous = interval_start
        for timestamp, length in zip(row["vectime"].split(), row["vecvalue"].split(), strict=True):
            time = float(timestamp)
            size = float(length)
            if not math.isfinite(time) or not math.isfinite(size) or size <= 0:
                raise ValueError(f"{sink} has an invalid delivery sample")
            if interval_start <= time < end:
                if time - previous > max_idle:
                    raise ValueError(f"{sink} delivered no data between {previous:g}s and {time:g}s")
                previous = time
                index = int(time - interval_start) // window
                if index < len(bins):
                    bins[index] += size
        if end - previous > max_idle:
            raise ValueError(f"{sink} delivered no data between {previous:g}s and {end:g}s")
        received[sink] = bins
    if set(received) != set(sinks):
        raise ValueError(f"Delivery vector sinks differ from the expected sinks: {sorted(received)}")
    if min_window_share is not None:
        for index, totals in enumerate(zip(*received.values(), strict=True)):
            mean = sum(totals) / len(sinks)
            for sink, total in zip(received, totals, strict=True):
                if total < min_window_share * mean:
                    start = interval_start + index * window
                    raise ValueError(f"{sink} delivered {total / mean:.1%} of the mean between {start}s and {start + window}s")
    print("SUSTAINED DELIVERY OK")


def main():
    parser = argparse.ArgumentParser(description="Check delivered IEEE 802.11 payload throughput")
    parser.add_argument("scalar_file")
    parser.add_argument("sink_count", type=int)
    parser.add_argument("expected_rate", type=float)
    parser.add_argument("max_deviation", type=float)
    parser.add_argument("--balance-deviation", type=float)
    parser.add_argument("--measurement-end", type=int, help="end of the measured workload, in seconds")
    parser.add_argument("--delivery-vector", help="recorded per-sink delivery vector file")
    parser.add_argument("--max-idle", default=1.0, type=float, help="maximum delivery gap in seconds after startup")
    parser.add_argument("--min-window-share", type=float, help="minimum fraction of the mean sink bytes in each five-second interval")
    parser.add_argument("--ap-relay", nargs=3, metavar=("AP_RX", "AP_TX", "SERVER_RX"),
                        help="captures for one 1250-byte client-to-server workload through the AP")
    args = parser.parse_args()
    if args.sink_count < 1:
        parser.error("at least one sink is required")
    if args.balance_deviation is not None and args.sink_count < 2:
        parser.error("balance requires multiple sinks")
    if args.delivery_vector and (args.measurement_end is None or args.measurement_end <= 5):
        parser.error("the sustained-delivery check needs a measurement end after 5 seconds")

    try:
        scalars, sinks = read_sink_scalars(args.scalar_file, args.sink_count)
        if args.delivery_vector:
            check_sustained_delivery(args.delivery_vector, sinks, args.measurement_end, args.max_idle, args.min_window_share)
        if args.ap_relay:
            check_ap_relay(*args.ap_relay, sum(scalars[sink, BYTES_RECEIVED] for sink in sinks))
    except ValueError as error:
        print(error)
        return

    received_bytes = [scalars[sink, BYTES_RECEIVED] for sink in sinks]
    last_receptions = {sink: scalars[sink, LAST_RECEPTION] for sink in sinks}
    if args.measurement_end is not None:
        for sink, last_reception in last_receptions.items():
            if not args.measurement_end - 1 <= last_reception <= args.measurement_end:
                print(f"{sink} last received at {last_reception:g}s, outside the final second of the workload")
                return
    duration = args.measurement_end if args.delivery_vector else max(last_receptions.values())
    rate = 100 * sum(received_bytes) * 8 / (LINK_RATE_BPS * duration)
    low = args.expected_rate - args.max_deviation
    high = args.expected_rate + args.max_deviation
    print(f"Measured throughput {rate:.6f}% of 11 Mbps, expected {low:g}% to {high:g}%")
    print("SPEED OK" if low <= rate <= high else "SPEED BAD")

    if args.balance_deviation is not None:
        mean_bytes = sum(received_bytes) / len(received_bytes)
        deviations = {
            sink: 100 * abs(value - mean_bytes) / mean_bytes
            for sink, value in zip(sinks, received_bytes)
        }
        worst_sink = max(deviations, key=deviations.get)
        if deviations[worst_sink] <= args.balance_deviation:
            print("BALANCE OK")
        else:
            print(f"BALANCE BAD: {worst_sink} deviates {deviations[worst_sink]:.6f}% "
                  f"from the mean, expected at most {args.balance_deviation:g}%")


if __name__ == "__main__":
    main()
