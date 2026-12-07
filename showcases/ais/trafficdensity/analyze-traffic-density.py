#!/usr/bin/env python3
"""Summarize one complete AIS traffic-density or stationary coverage run."""

import argparse
from collections import defaultdict
import math
from pathlib import Path
from statistics import median
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'analysis'))
from measurements import POSITION_MESSAGES, arrival_occupancy, associate, position_delivery_ratio, read_run
from tracking import delivered_aoi


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('observations', type=Path)
    parser.add_argument('--warmup', type=int, default=60, help='Warm-up in seconds')
    parser.add_argument('--drain', type=int, default=1, help='Outcome drain in seconds')
    args = parser.parse_args()
    run = read_run(args.observations)
    ticks_per_second = 10 ** -run.scale
    drain = args.drain * ticks_per_second
    start = run.start + args.warmup * ticks_per_second
    end = run.end - drain
    transmitters = [tx for tx in run.records['TX'] if start <= tx.start < end]
    print(f'{run.id}: {len(transmitters)} transmissions from {start / ticks_per_second:g} to {end / ticks_per_second:g} s')
    print(f'  MAC admissions: {sum(start <= admission.time < end for admission in run.records["ADMISSION"])}')
    enriched, _ = associate(run)
    starts = defaultdict(list)
    profiles = {station.station: station.profile for station in run.records['STATION']}
    for tx, admission in enriched.values():
        if admission.message in POSITION_MESSAGES and start <= tx.start < end:
            starts[tx.station].append(tx.start)
    intervals = defaultdict(list)
    for station, ticks in starts.items():
        ticks.sort()
        intervals[profiles[station]].extend((b - a) / ticks_per_second for a, b in zip(ticks, ticks[1:]))
    for profile, gaps in sorted(intervals.items()):
        if gaps:
            print(f'  {profile}: median position-report interval {median(gaps):.3f} s ({len(gaps)} intervals)')
    for receiver in (station for station in run.records['STATION'] if station.receiver):
        source_ids = {station.station for station in run.records['STATION']
                      if station.source and station.station != receiver.station and station.profile != 'shore'}
        delivered, count = position_delivery_ratio(run, receiver.station, start, end, drain, source_ids)
        age, coverage = delivered_aoi(run, receiver.station, source_ids, start, end)
        print(f'{receiver.path}: {delivered}/{count} position reports')
        powers = [rx.power for rx in run.records['RX'] if rx.station == receiver.station and start <= rx.start < end]
        median_power = median(powers) if powers else None
        if median_power is not None and median_power > 0:
            print(f'  Median desired signal power: {30 + 10 * math.log10(median_power):.2f} dBm ({len(powers)} completed receptions)')
        print('  Mean AoI (s):', float(age / ticks_per_second) if age is not None else 'undefined')
        print('  AoI coverage:', float(coverage) if coverage is not None else 'undefined')
        for frequency in sorted({tx.frequency for tx in transmitters}):
            arrival = arrival_occupancy(run, receiver.station, frequency, start, end)
            airtime = sum(max(0, min(tx.end, end) - max(tx.start, start)) for tx in run.records['TX']
                          if tx.frequency == frequency)
            print(f'  {frequency} Hz: arrival occupancy {float(arrival):.3%}, offered airtime {airtime / (end - start):.3%}')


if __name__ == '__main__':
    main()
