#!/usr/bin/env python3
"""Evaluate AIS tracking samples against an explicitly supplied trajectory."""

import argparse
from bisect import bisect_right
import csv
import math
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'analysis'))
from measurements import read_run
from tracking import sampled_freshness, summarize_samples


def interpolate(waypoints, seconds):
    times = [waypoint[0] for waypoint in waypoints]
    index = bisect_right(times, seconds)
    if index == 0:
        return waypoints[0][1:]
    if index == len(times):
        return waypoints[-1][1:]
    left, right = waypoints[index - 1:index + 1]
    fraction = (seconds - left[0]) / (right[0] - left[0])

    def vector(latitude, longitude):
        lat, lon = map(math.radians, (latitude, longitude))
        return math.cos(lat) * math.cos(lon), math.cos(lat) * math.sin(lon), math.sin(lat)

    first, last = vector(*left[1:]), vector(*right[1:])
    angle = math.acos(max(-1, min(1, sum(x * y for x, y in zip(first, last)))))
    if angle == 0:
        return left[1:]
    x, y, z = (math.sin((1 - fraction) * angle) * a + math.sin(fraction * angle) * b
               for a, b in zip(first, last))
    return math.degrees(math.atan2(z, math.hypot(x, y))), math.degrees(math.atan2(y, x))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('observations', type=Path)
    parser.add_argument('trajectory', type=Path, help='Timestamped navigation CSV')
    parser.add_argument('--vessel', default='ship[0]', help='Name of the vessel using this trajectory')
    parser.add_argument('--warmup', type=int, default=60, help='Warm-up in seconds')
    parser.add_argument('--freshness-threshold', type=int, default=30, help='Reception age threshold in seconds')
    args = parser.parse_args()
    if args.freshness_threshold < 0:
        parser.error('freshness threshold must be nonnegative')
    run = read_run(args.observations)
    with args.trajectory.open(newline='') as stream:
        waypoints = [(float(row['time']), float(row['latitude']), float(row['longitude']))
                     for row in csv.DictReader(stream)]
    if not waypoints or any(a[0] >= b[0] for a, b in zip(waypoints, waypoints[1:])):
        parser.error('trajectory must contain waypoints with strictly increasing times')
    source = next(station for station in run.records['STATION'] if station.path.rsplit('.', 1)[-1] == args.vessel)
    to_seconds = 10.0 ** run.scale
    for receiver in (station for station in run.records['STATION'] if station.receiver):
        samples = [sample for sample in run.records['TRACK'] if sample.source == source.station
                   and sample.receiver == receiver.station and sample.time * to_seconds >= args.warmup]
        if not samples:
            continue
        summary = summarize_samples(samples, lambda _, tick: interpolate(waypoints, tick * to_seconds))
        summary['observer_freshness'], _ = sampled_freshness(samples, args.freshness_threshold * 10 ** -run.scale)
        print(f'{run.id}, {receiver.path} observing {source.path}')
        for key, value in summary.items():
            print(f'  {key}: {value if value is None or isinstance(value, int) else float(value)}')
        for status in sorted({sample.status for sample in samples}):
            status_samples = [sample for sample in samples if sample.status == status]
            print(f'  {("unavailable", "fresh", "stale", "expired")[status]}: {len(status_samples)} samples')


if __name__ == '__main__':
    main()
