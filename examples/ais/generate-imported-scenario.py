#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Create a headless AIS scenario from a validated research track bundle."""

import argparse
import csv
from datetime import datetime, timezone
from decimal import Decimal, InvalidOperation
import hashlib
import json
import math
import os
from pathlib import Path
import re
import sys
import tempfile

PROFILES = {"classA", "classBSo", "classBCs"}


def timestamp(value):
    if not isinstance(value, str) or not re.fullmatch(r"\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d(?:\.\d{1,6})?Z", value):
        raise ValueError("invalid UTC timestamp")
    return datetime.fromisoformat(value[:-1]).replace(tzinfo=timezone.utc)


def microseconds(value):
    result = Decimal(value) * 1000000
    if not result.is_finite() or result != result.to_integral_value():
        raise ValueError("time must have at most six fractional digits")
    return int(result)


def seconds(value):
    sign = "-" if value < 0 else ""
    whole, fraction = divmod(abs(value), 1000000)
    return sign + (f"{whole}.{fraction:06d}".rstrip("0").rstrip(".") if fraction else str(whole))


def generate(args):
    manifest_path = args.track_manifest.resolve()
    bundle = manifest_path.parent
    data = json.loads(manifest_path.read_text(encoding="utf-8"))
    if data["schema_version"] != 1:
        raise ValueError("unsupported track manifest")
    origin, end = timestamp(data["origin_utc"]), timestamp(data["end_utc"])
    elapsed = end - origin
    duration = (elapsed.days * 86400 + elapsed.seconds) * 1000000 + elapsed.microseconds
    if origin.timestamp() < 0 or duration <= 0 or duration > 9223372 * 1000000:
        raise ValueError("invalid scenario origin or duration")
    warmup, drain = microseconds(args.warmup_seconds), microseconds(args.drain_seconds)
    cutoff = duration - drain
    if drain <= 0 or not 0 <= warmup < cutoff < duration or not args.drain_justification.strip():
        raise ValueError("invalid measurement window or drain justification")
    for coordinates in (args.shore, args.anchor):
        lat, lon, alt = coordinates
        if not all(math.isfinite(x) for x in coordinates) or not -90 <= lat <= 90 or not -180 <= lon <= 180:
            raise ValueError("invalid WGS84 coordinates")
    tracks = data["tracks"]
    if not isinstance(tracks, list) or not tracks:
        raise ValueError("no tracks")
    identities = set()
    for track in tracks:
        mmsi = track["mmsi"]
        if not isinstance(mmsi, str) or not re.fullmatch(r"[0-9]{9}", mmsi) or int(mmsi) == 0 or mmsi in identities:
            raise ValueError("invalid or duplicate MMSI")
        identities.add(mmsi)
        expected = f"tracks/{mmsi}.csv"
        path = bundle / expected
        if track["path"] != expected or not path.is_file() or not path.resolve().is_relative_to(bundle):
            raise ValueError("invalid track path")
        if not re.fullmatch(r"[0-9a-f]{64}", track["sha256"]) or hashlib.sha256(path.read_bytes()).hexdigest() != track["sha256"]:
            raise ValueError("track digest mismatch")
        first = timestamp(track["first_observation_utc"])
        delta = first - origin
        offset = (delta.days * 86400 + delta.seconds) * 1000000 + delta.microseconds
        if type(track["start_offset_us"]) is not int or offset != track["start_offset_us"]:
            raise ValueError("track offset mismatch")
        if type(track["waypoint_count"]) is not int or track["waypoint_count"] < 2:
            raise ValueError("invalid waypoint count")
    if [x["mmsi"] for x in tracks] != sorted(identities):
        raise ValueError("tracks must be sorted")
    if not 1 <= args.shore_mmsi <= 999999999 or f"{args.shore_mmsi:09d}" in identities:
        raise ValueError("invalid shore MMSI")
    profiles = {}
    if args.profiles:
        with args.profiles.open(newline="", encoding="utf-8-sig") as stream:
            reader = csv.DictReader(stream)
            if reader.fieldnames != ["mmsi", "profile"]:
                raise ValueError("invalid profile header")
            for row in reader:
                mmsi, profile = row["mmsi"], row["profile"]
                if mmsi not in identities or mmsi in profiles or profile not in PROFILES:
                    raise ValueError("invalid profile record")
                profiles[mmsi] = profile
    lines = [Path(__file__).with_name("imported-fleet-base.ini").read_text(),
             f"sim-time-limit = {seconds(duration)}s", f"warmup-period = {seconds(warmup)}s",
             f"*.fleetSize = {len(tracks)}", f"*.shore.mmsi = {args.shore_mmsi}",
             f"*.shore.utcEpoch = {origin.timestamp():.6f}s",
             f"*.ship[*].utcEpoch = {origin.timestamp():.6f}s"]
    for prefix, values in (("*.shore.mobility.initial", args.shore),
                           ("*.geographicCoordinateSystem.scene", args.anchor)):
        for field, value, unit in zip(("Latitude", "Longitude", "Altitude"), values, ("deg", "deg", "m")):
            lines.append(f"{prefix}{field} = {value:.17g}{unit}")
    for index, track in enumerate(tracks):
        prefix = f"*.ship[{index}]"
        profile = profiles.get(track["mmsi"], args.default_profile)
        lines += [f"{prefix}.mmsi = {int(track['mmsi'])}", f'{prefix}.profile = "{profile}"',
                  f"{prefix}.mac.directUtc = {'false' if profile == 'classBCs' else 'true'}",
                  f'{prefix}.mobility.trackData = readFile("{track["path"]}")',
                  f"{prefix}.mobility.trackStartTime = {seconds(track['start_offset_us'])}s"]
    scenario = dict(schema_version=1, origin_utc=data["origin_utc"], duration_us=duration,
                    warmup_us=warmup, eligible_end_us=cutoff, drain_us=drain,
                    drain_justification=args.drain_justification)
    outputs = [("scenario-manifest.json", json.dumps(scenario, indent=2) + "\n"),
               ("imported.ini", "\n".join(lines) + "\n")]
    created = []
    try:
        with tempfile.TemporaryDirectory(prefix=".scenario-", dir=bundle) as temp:
            staged = Path(temp)
            for name, content in outputs:
                (staged / name).write_text(content, encoding="utf-8")
            for name, _ in outputs:
                os.link(staged / name, bundle / name)
                created.append(bundle / name)
    except BaseException:
        for path in created:
            path.unlink(missing_ok=True)
        raise


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--track-manifest", type=Path, required=True)
    parser.add_argument("--profiles", type=Path)
    parser.add_argument("--default-profile", choices=sorted(PROFILES), required=True)
    parser.add_argument("--shore-mmsi", type=int, required=True)
    parser.add_argument("--shore", type=float, nargs=3, required=True)
    parser.add_argument("--anchor", type=float, nargs=3, required=True)
    parser.add_argument("--warmup-seconds", default="120")
    parser.add_argument("--drain-seconds", required=True)
    parser.add_argument("--drain-justification", required=True)
    args = parser.parse_args()
    try:
        generate(args)
    except (OSError, ValueError, KeyError, TypeError, InvalidOperation, json.JSONDecodeError) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")


if __name__ == "__main__":
    main()
