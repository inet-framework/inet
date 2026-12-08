#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Convert a canonical AIS CSV into tracks for the maritime example."""

import argparse
import csv
import hashlib
import json
import math
import re
import sys
import unicodedata
from collections import defaultdict
from dataclasses import dataclass
from datetime import datetime, timezone
from pathlib import Path
from tempfile import TemporaryDirectory


TIMESTAMP = re.compile(r"[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}(?:\.[0-9]{1,6})?Z")
MMSI = re.compile(r"[0-9]{9}")
REQUIRED_COLUMNS = {"mmsi", "timestamp", "latitude", "longitude"}
ICON_TYPES = {"cargo", "tanker", "passenger", "fishing", "recreational", "asv"}
MERCATOR_LATITUDE = 85.05112878
MICROSECONDS_PER_SECOND = 1_000_000
MAX_DURATION_SECONDS = 9_223_372
# Match inet::wgs84::greatCircleDistance.
MEAN_EARTH_RADIUS_METERS = (2 * 6378137.0 + 6378137.0 * (1 - 1 / 298.257223563)) / 3


@dataclass(frozen=True)
class Waypoint:
    timestamp: datetime
    latitude: float
    longitude: float


@dataclass(frozen=True)
class Record:
    waypoint: Waypoint
    name: str
    icon_type: str


@dataclass(frozen=True)
class Track:
    mmsi: str
    name: str
    icon_type: str
    waypoints: list[Waypoint]


def parse_timestamp(value):
    if not TIMESTAMP.fullmatch(value):
        raise ValueError(f"invalid UTC timestamp {value!r}")
    try:
        return datetime.fromisoformat(value[:-1]).replace(tzinfo=timezone.utc)
    except ValueError as error:
        raise ValueError(f"invalid UTC timestamp {value!r}: {error}") from error


def elapsed_microseconds(first, last):
    elapsed = last - first
    return (elapsed.days * 86400 + elapsed.seconds) * MICROSECONDS_PER_SECOND + elapsed.microseconds


def elapsed_seconds(first, last):
    seconds, fraction = divmod(elapsed_microseconds(first, last), MICROSECONDS_PER_SECOND)
    return f"{seconds}.{fraction:06d}".rstrip("0").rstrip(".")


def read_bounds(path):
    with path.open(encoding="utf-8") as file:
        metadata = json.load(file)
    if not isinstance(metadata, dict) or metadata.get("crs") != "EPSG:4326":
        raise ValueError("map metadata must specify crs EPSG:4326")
    bounds = metadata.get("bounds")
    if not isinstance(bounds, list) or len(bounds) != 4 or any(
        type(value) not in (int, float) for value in bounds
    ):
        raise ValueError("map metadata must provide four finite numeric bounds")
    west, south, east, north = bounds
    if not (-180 <= west < east <= 180 and -MERCATOR_LATITUDE <= south < north <= MERCATOR_LATITUDE):
        raise ValueError("map bounds must be ordered west, south, east, north within Web Mercator's extent")
    return bounds


def read_records(path, start, end):
    records = defaultdict(list)
    with path.open(encoding="utf-8-sig", newline="") as file:
        reader = csv.DictReader(file, strict=True)
        if not reader.fieldnames or not REQUIRED_COLUMNS.issubset(reader.fieldnames):
            raise ValueError("CSV header must include mmsi, timestamp, latitude and longitude")
        if len(set(reader.fieldnames)) != len(reader.fieldnames):
            raise ValueError("CSV header has duplicate column names")
        for row in reader:
            try:
                mmsi = row["mmsi"] or ""
                if not MMSI.fullmatch(mmsi):
                    raise ValueError("MMSI must be nine ASCII digits")
                timestamp = parse_timestamp(row["timestamp"] or "")
                latitude, longitude = float(row["latitude"] or ""), float(row["longitude"] or "")
                if not (-90 <= latitude <= 90 and -180 <= longitude <= 180):
                    raise ValueError("latitude or longitude is out of range")
            except ValueError as error:
                print(f"rejected record on line {reader.line_num}: {error}", file=sys.stderr)
                continue
            if (start is not None and timestamp < start) or (end is not None and timestamp > end):
                continue
            records[mmsi].append(Record(
                Waypoint(timestamp, latitude, longitude),
                (row.get("name") or "").strip(),
                (row.get("type") or "").strip(),
            ))
    return records


def great_circle_distance(first, last):
    first_latitude, last_latitude = math.radians(first.latitude), math.radians(last.latitude)
    delta_longitude = math.radians(last.longitude - first.longitude)
    haversine = (
        math.sin((last_latitude - first_latitude) / 2) ** 2
        + math.cos(first_latitude) * math.cos(last_latitude) * math.sin(delta_longitude / 2) ** 2
    )
    return 2 * MEAN_EARTH_RADIUS_METERS * math.atan2(math.sqrt(haversine), math.sqrt(max(0, 1 - haversine)))


def make_track(mmsi, records, bounds, max_speed, max_gap):
    records.sort(key=lambda record: record.waypoint.timestamp)
    west, south, east, north = bounds
    waypoints = []
    for record in records:
        waypoint = record.waypoint
        if not (west <= waypoint.longitude <= east and south <= waypoint.latitude <= north):
            raise ValueError(f"waypoint outside map bounds at {waypoint.timestamp.isoformat()}")
        if waypoints:
            previous = waypoints[-1]
            if previous.timestamp == waypoint.timestamp:
                if previous != waypoint:
                    raise ValueError(f"conflicting positions at {waypoint.timestamp.isoformat()}")
                continue
            gap = elapsed_microseconds(previous.timestamp, waypoint.timestamp) / MICROSECONDS_PER_SECOND
            if gap > max_gap:
                raise ValueError(f"sampling gap {gap:g} s exceeds {max_gap:g} s")
            speed = great_circle_distance(previous, waypoint) / gap
            if speed > max_speed:
                raise ValueError(f"speed {speed:g} m/s exceeds {max_speed:g} m/s")
        waypoints.append(waypoint)
    if len(waypoints) < 2:
        raise ValueError("fewer than two valid waypoints")
    name = next((record.name for record in records if record.name), "")
    name = "".join(" " if unicodedata.category(char) == "Cc" else char for char in name).strip()
    icon = next((record.icon_type for record in records if record.icon_type), "")
    return Track(mmsi, name or mmsi, icon if icon in ICON_TYPES else "cargo", waypoints)


def ini_string(value):
    # OMNeT++ expands ${...} before it decodes the quoted string.
    return '"' + value.replace("\\", "\\\\").replace('"', '\\"').replace("$", r"\x24") + '"'


def write_tracks(directory, tracks, start, end):
    tracks_directory = directory / "tracks"
    tracks_directory.mkdir(parents=True)
    start_text = start.isoformat().replace("+00:00", "Z")
    lines = [
        "include ../omnetpp.ini",
        "",
        "[Config AisTraffic]",
        f"sim-time-limit = {elapsed_seconds(start, end)}s",
        f"*.numVessels = {len(tracks)}",
        f"*.visualizer.geoMapVisualizer.epoch = {ini_string(start_text)}",
    ]
    for index, track in enumerate(tracks):
        first = track.waypoints[0].timestamp
        filename = f"{track.mmsi}.csv"
        with (tracks_directory / filename).open("w", encoding="utf-8", newline="") as file:
            writer = csv.writer(file, lineterminator="\n")
            writer.writerow(("latitude", "longitude", "altitude", "time"))
            for waypoint in track.waypoints:
                writer.writerow((waypoint.latitude, waypoint.longitude, 0, elapsed_seconds(first, waypoint.timestamp)))
        node = f"*.vessel[{index}]"
        lines.extend((
            "",
            f"{node}.display-name = {ini_string(track.name)}",
            f'{node}.display-string = "i=maritime/{track.icon_type}"',
            f'{node}.mobility.trackData = readFile("tracks/{filename}")',
            f"{node}.mobility.trackStartTime = {elapsed_seconds(start, first)}s",
        ))
    (directory / "ais.ini").write_text("\n".join(lines) + "\n", encoding="utf-8")


def convert_research(args):
    if args.map is not None or not args.start or not args.end:
        raise ValueError("research mode requires --from and --to and rejects --map")
    start, end = parse_timestamp(args.start), parse_timestamp(args.end)
    if start >= end or elapsed_microseconds(start, end) > MAX_DURATION_SECONDS * MICROSECONDS_PER_SECOND:
        raise ValueError("invalid research window")
    for value in (args.max_speed_mps, args.max_gap_seconds):
        if not math.isfinite(value) or value <= 0:
            raise ValueError("speed and gap limits must be finite and positive")
    bounds = args.bounds or [-180, -90, 180, 90]
    west, south, east, north = bounds
    if not all(math.isfinite(x) for x in bounds) or not (-180 <= west < east <= 180 and -90 <= south < north <= 90):
        raise ValueError("invalid WGS84 bounds")
    output = args.output_dir.resolve()
    if not output.parent.is_dir() or (output.exists() and (not output.is_dir() or any(output.iterdir()))):
        raise ValueError("--output-dir must be new or empty with an existing parent")
    groups = defaultdict(list)
    rejected_rows = 0
    with args.input.open(encoding="utf-8-sig", newline="") as stream:
        reader = csv.DictReader(stream, strict=True)
        if not reader.fieldnames or not REQUIRED_COLUMNS.issubset(reader.fieldnames) or len(set(reader.fieldnames)) != len(reader.fieldnames):
            raise ValueError("invalid CSV header")
        for row in reader:
            try:
                mmsi = row["mmsi"] or ""
                if not MMSI.fullmatch(mmsi) or mmsi == "000000000":
                    raise ValueError("invalid MMSI")
                stamp = parse_timestamp(row["timestamp"] or "")
                lat, lon = float(row["latitude"]), float(row["longitude"])
                if not (-90 <= lat <= 90 and -180 <= lon <= 180):
                    raise ValueError("invalid coordinates")
            except (ValueError, TypeError):
                rejected_rows += 1
                continue
            groups[mmsi].append(Waypoint(stamp, lat, lon))

    rejected = {key: 0 for key in ("conflicting_duplicate", "incomplete_coverage", "bounds", "gap", "speed")}
    accepted = []
    for mmsi, points in sorted(groups.items()):
        by_time = defaultdict(list)
        for point in points:
            by_time[point.timestamp].append(point)
        times = sorted(by_time)
        before = [t for t in times if t <= start]
        after = [t for t in times if t >= end]
        selected = ([before[-1]] if before else []) + [t for t in times if start < t < end] + ([after[0]] if after else [])
        selected = sorted(set(selected))
        if any(len({(p.latitude, p.longitude) for p in by_time[t]}) > 1 for t in selected):
            rejected["conflicting_duplicate"] += 1
            continue
        if not before or not after:
            rejected["incomplete_coverage"] += 1
            continue
        waypoints = [by_time[t][0] for t in selected]
        if any(not (west <= p.longitude <= east and south <= p.latitude <= north) for p in waypoints):
            rejected["bounds"] += 1
            continue
        gaps = [elapsed_microseconds(a.timestamp, b.timestamp) / MICROSECONDS_PER_SECOND for a, b in zip(waypoints, waypoints[1:])]
        if any(gap > args.max_gap_seconds for gap in gaps):
            rejected["gap"] += 1
            continue
        if any(great_circle_distance(a, b) / gap > args.max_speed_mps for a, b, gap in zip(waypoints, waypoints[1:], gaps)):
            rejected["speed"] += 1
            continue
        accepted.append((mmsi, waypoints))
    if not accepted:
        raise ValueError("no trajectory accepted")
    with TemporaryDirectory(prefix=".ais-tracks-", dir=output.parent) as temp:
        staging = Path(temp) / output.name
        tracks_dir = staging / "tracks"
        tracks_dir.mkdir(parents=True)
        entries = []
        for mmsi, points in accepted:
            path = tracks_dir / f"{mmsi}.csv"
            with path.open("w", encoding="utf-8", newline="") as stream:
                writer = csv.writer(stream, lineterminator="\n")
                writer.writerow(("latitude", "longitude", "altitude", "time"))
                for point in points:
                    writer.writerow((point.latitude, point.longitude, 0, elapsed_seconds(points[0].timestamp, point.timestamp)))
            entries.append(dict(mmsi=mmsi, path=f"tracks/{mmsi}.csv",
                                first_observation_utc=points[0].timestamp.isoformat().replace("+00:00", "Z"),
                                start_offset_us=elapsed_microseconds(start, points[0].timestamp),
                                waypoint_count=len(points), sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
        manifest = dict(schema_version=1, origin_utc=args.start, end_utc=args.end,
                        source=dict(basename=args.input.name, sha256=hashlib.sha256(args.input.read_bytes()).hexdigest()),
                        rejected_rows=rejected_rows, rejected_tracks=rejected, tracks=entries)
        (staging / "tracks-manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
        staging.replace(output)


def convert(args):
    start = parse_timestamp(args.start) if args.start is not None else None
    end = parse_timestamp(args.end) if args.end is not None else None
    if start is not None and end is not None and start > end:
        raise ValueError("--from must be at or before --to")
    for option, value in (("--max-speed-mps", args.max_speed_mps), ("--max-gap-seconds", args.max_gap_seconds)):
        if not math.isfinite(value) or value <= 0:
            raise ValueError(f"{option} must be finite and positive")
    bounds = read_bounds(args.map)
    output = args.output_dir.resolve()
    if output.parent != Path.cwd():
        raise ValueError("--output-dir must be directly below the example root")
    if output.exists() and (not output.is_dir() or any(output.iterdir())):
        raise ValueError("--output-dir must be new or empty")
    groups = read_records(args.input, start, end)
    tracks = []
    for mmsi, records in sorted(groups.items()):
        try:
            tracks.append(make_track(mmsi, records, bounds, args.max_speed_mps, args.max_gap_seconds))
        except ValueError as error:
            print(f"rejected trajectory {mmsi}: {error}", file=sys.stderr)
    if not tracks:
        raise ValueError("no trajectory accepted")
    start = start if start is not None else min(track.waypoints[0].timestamp for track in tracks)
    end = end if end is not None else max(track.waypoints[-1].timestamp for track in tracks)
    if elapsed_microseconds(start, end) > MAX_DURATION_SECONDS * MICROSECONDS_PER_SECOND:
        raise ValueError(f"playback window {elapsed_seconds(start, end)} s exceeds {MAX_DURATION_SECONDS} s")
    with TemporaryDirectory(prefix=".ais-tracks-", dir=output.parent) as temp_directory:
        staging = Path(temp_directory) / output.name
        write_tracks(staging, tracks, start, end)
        staging.replace(output)
    for track in tracks:
        print(f"accepted trajectory {track.mmsi}: {len(track.waypoints)} waypoints")


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, required=True, help="canonical AIS CSV")
    parser.add_argument("--mode", choices=("legacy", "research"), default="legacy")
    parser.add_argument("--map", type=Path, help="map metadata JSON")
    parser.add_argument("--bounds", type=float, nargs=4)
    parser.add_argument("--from", dest="start", help="inclusive earliest UTC timestamp")
    parser.add_argument("--to", dest="end", help="inclusive latest UTC timestamp")
    parser.add_argument("--max-speed-mps", type=float, default=25.0)
    parser.add_argument("--max-gap-seconds", type=float, default=600.0)
    parser.add_argument("--output-dir", type=Path, required=True)
    args = parser.parse_args(argv)
    try:
        if args.mode == "research":
            convert_research(args)
        else:
            if args.map is None or args.bounds is not None:
                raise ValueError("legacy mode requires --map and rejects --bounds")
            convert(args)
    except (OSError, ValueError, csv.Error) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
