#!/usr/bin/env python3
"""Summarize one complete AIS traffic-density or stationary coverage run."""

import argparse
from collections import defaultdict
import math
from pathlib import Path
import re
from statistics import median
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'analysis'))
from measurements import (
    POSITION_MESSAGES, arrival_occupancy, associate, position_delivery_ratio, position_report_overlap, read_run,
)
from tracking import delivered_age_metrics, sampled_freshness


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('observations', type=Path)
    parser.add_argument('--warmup', type=int, default=60, help='Warm-up in seconds')
    parser.add_argument('--drain', type=int, default=1, help='Outcome drain in seconds')
    parser.add_argument('--freshness-threshold', type=int, default=30, help='Age threshold in seconds')
    parser.add_argument('--first-class-a-vessels', type=int, metavar='COUNT',
                        help='Analyze Class A sources with ship indices below COUNT')
    parser.add_argument('--overlap', action='store_true', help='Count position deliveries with same-channel arrival overlap')
    args = parser.parse_args()
    if args.freshness_threshold < 0:
        parser.error('freshness threshold must be nonnegative')
    if args.first_class_a_vessels is not None and args.first_class_a_vessels <= 0:
        parser.error('the Class A ship-index limit must be positive')
    run = read_run(args.observations)
    ticks_per_second = 10 ** -run.scale
    drain = args.drain * ticks_per_second
    start = run.start + args.warmup * ticks_per_second
    end = run.end - drain
    threshold = args.freshness_threshold * ticks_per_second
    transmitters = [tx for tx in run.records['TX'] if start <= tx.start < end]
    print(f'{run.id}: {len(transmitters)} transmissions from {start / ticks_per_second:g} to {end / ticks_per_second:g} s')
    print(f'  MAC admissions: {sum(start <= admission.time < end for admission in run.records["ADMISSION"])}')
    enriched, _ = associate(run)
    starts = defaultdict(list)
    profiles = {station.station: station.profile for station in run.records['STATION']}
    source_ids = {station.station for station in run.records['STATION'] if station.source and station.profile != 'shore'}
    if args.first_class_a_vessels is not None:
        source_ids = {station.station for station in run.records['STATION']
                      if station.station in source_ids and station.profile == 'classA'
                      and (match := re.search(r'\.ship\[(\d+)\]$', station.path))
                      and int(match[1]) < args.first_class_a_vessels}
        if not source_ids:
            parser.error('no recorded sources match the Class A ship-index limit')
        print(f'  Selected Class A position-report sources: {len(source_ids)}')
    selected_transmissions = set()
    for tx, admission in enriched.values():
        if admission.message in POSITION_MESSAGES and (args.first_class_a_vessels is None or tx.station in source_ids):
            selected_transmissions.add(tx.id)
            if start <= tx.start < end:
                starts[tx.station].append(tx.start)
    intervals = defaultdict(list)
    for station, ticks in starts.items():
        ticks.sort()
        intervals[profiles[station]].extend((b - a) / ticks_per_second for a, b in zip(ticks, ticks[1:]))
    for profile, gaps in sorted(intervals.items()):
        if gaps:
            print(f'  {profile}: median position-report interval {median(gaps):.3f} s ({len(gaps)} intervals)')
    for receiver in (station for station in run.records['STATION'] if station.receiver):
        receiver_sources = source_ids - {receiver.station}
        delivered, count = position_delivery_ratio(run, receiver.station, start, end, drain, receiver_sources)
        age = delivered_age_metrics(run, receiver.station, receiver_sources, start, end, threshold)
        print(f'{receiver.path}: {delivered}/{count} position reports')
        if args.overlap:
            overlaps, overlap_deliveries = position_report_overlap(run, receiver.station, start, end, drain, receiver_sources)
            print(f'  Same-channel overlap: {overlaps}/{count} position reports ({overlap_deliveries} delivered)')
        powers = [rx.power for rx in run.records['RX'] if rx.station == receiver.station and start <= rx.start < end
                  and (args.first_class_a_vessels is None or rx.transmission in selected_transmissions)]
        median_power = median(powers) if powers else None
        if median_power is not None and median_power > 0:
            print(f'  Median desired signal power: {30 + 10 * math.log10(median_power):.2f} dBm ({len(powers)} completed receptions)')
        print('  Mean AoI (s):', float(age.mean / ticks_per_second) if age.mean is not None else 'undefined')
        print('  Peak AoI (s):', age.peak / ticks_per_second if age.peak is not None else 'undefined')
        print('  AoI coverage:', float(age.coverage) if age.coverage is not None else 'undefined')
        print('  True-information freshness:', float(age.freshness) if age.freshness is not None else 'undefined')
        samples = [sample for sample in run.records['TRACK']
                   if sample.receiver == receiver.station and sample.source in receiver_sources and start <= sample.time < end]
        if samples:
            reception_freshness, awareness = sampled_freshness(samples, threshold)
            print(f'  Selected tracker sources: {len({sample.source for sample in samples})} of {len(receiver_sources)}')
            print(f'  Observer freshness: {float(reception_freshness):.3%}')
            print(f'  Tracker awareness among selected sources: {float(awareness):.3%}')
        for frequency in sorted({tx.frequency for tx in transmitters}):
            arrival = arrival_occupancy(run, receiver.station, frequency, start, end)
            airtime = sum(max(0, min(tx.end, end) - max(tx.start, start)) for tx in run.records['TX']
                          if tx.frequency == frequency)
            print(f'  {frequency} Hz: arrival occupancy {float(arrival):.3%}, offered airtime {airtime / (end - start):.3%}')


if __name__ == '__main__':
    main()
