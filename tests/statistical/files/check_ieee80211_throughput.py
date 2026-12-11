#!/usr/bin/env python3

import argparse
import csv
import math
import subprocess


BYTES_RECEIVED = "packetReceived:sum(packetBytes)"
LAST_RECEPTION = "lastPacketReceived:last"
LINK_RATE_BPS = 11_000_000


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


def main():
    parser = argparse.ArgumentParser(description="Check delivered IEEE 802.11 payload throughput")
    parser.add_argument("scalar_file")
    parser.add_argument("sink_count", type=int)
    parser.add_argument("expected_rate", type=float)
    parser.add_argument("max_deviation", type=float)
    parser.add_argument("--balance-deviation", type=float)
    parser.add_argument("--measurement-end", type=float, help="expected end of sustained traffic, in seconds")
    args = parser.parse_args()
    if args.sink_count < 1:
        parser.error("at least one sink is required")
    if args.balance_deviation is not None and args.sink_count < 2:
        parser.error("balance requires multiple sinks")

    try:
        scalars, sinks = read_sink_scalars(args.scalar_file, args.sink_count)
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
    duration = max(last_receptions.values())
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
