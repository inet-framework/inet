# SPDX-License-Identifier: LGPL-3.0-or-later

import csv
import json
import subprocess
import sys
import tempfile
import unittest
from datetime import datetime, timedelta, timezone
from pathlib import Path


SCRIPT = Path(__file__).with_name("prepare_ais_tracks.py").resolve()
FIXTURE = SCRIPT.parent.parent / "tracks" / "fixtures" / "staggered.csv"
HEADER = ("mmsi", "timestamp", "latitude", "longitude", "name", "type")
FIRST_MMSI = "000000001"


class PrepareAisTracksTest(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.map_path = self.root / "map.json"
        self.map_path.write_text(json.dumps({
            "crs": "EPSG:4326",
            "bounds": [-8.55, 43.28, -8.25, 43.55],
        }), encoding="utf-8")
        self.output = self.root / "generated"

    def write_input(self, *rows, header=HEADER):
        path = self.root / "input.csv"
        with path.open("w", encoding="utf-8", newline="") as file:
            writer = csv.writer(file)
            writer.writerow(header)
            writer.writerows(rows)
        return path

    def convert(self, path, *options, succeeds=True):
        result = subprocess.run([
            sys.executable, str(SCRIPT), "--input", str(path),
            "--map", str(self.map_path), "--output-dir", str(self.output), *options,
        ], cwd=self.root, capture_output=True, text=True, check=False)
        self.assertEqual(result.returncode == 0, succeeds, result.stderr)
        return result

    def ini(self):
        return (self.output / "ais.ini").read_text(encoding="utf-8")

    def track(self, mmsi=FIRST_MMSI):
        with (self.output / "tracks" / f"{mmsi}.csv").open(encoding="utf-8", newline="") as file:
            return list(csv.DictReader(file))

    def test_staggered_fixture(self):
        result = self.convert(FIXTURE)
        ini = self.ini()
        self.assertTrue(ini.startswith("include ../omnetpp.ini\n\n[Config AisTraffic]"))
        self.assertIn("sim-time-limit = 900s", ini)
        self.assertIn("*.numVessels = 2", ini)
        self.assertIn('*.visualizer.geoMapVisualizer.epoch = "2026-06-14T08:00:00Z"', ini)
        self.assertIn("*.vessel[0].mobility.trackStartTime = 0s", ini)
        self.assertIn("*.vessel[1].mobility.trackStartTime = 300s", ini)
        self.assertIn('readFile("tracks/224000001.csv")', ini)
        self.assertIn('*.vessel[1].display-string = "i=maritime/tanker"', ini)
        self.assertIn("accepted trajectory 224000001: 2 waypoints", result.stdout)
        self.assertEqual([row["time"] for row in self.track("224000002")], ["0", "600"])

    def test_fractional_inclusive_bounds_and_duplicate_metadata(self):
        path = self.write_input(
            (FIRST_MMSI, "2026-06-14T08:00:02.697534Z", 43.30, -8.40, "Later", ""),
            (FIRST_MMSI, "2026-06-14T08:00:01.123456Z", 43.30, -8.40, "", "fishing"),
            (FIRST_MMSI, "2026-06-14T08:00:01.123456Z", 43.30, -8.40, "First", "tanker"),
            (FIRST_MMSI, "2026-06-14T08:00:01.100000Z", 43.30, -8.24, "Discarded", ""),
            (FIRST_MMSI, "2026-06-14T08:00:02.697535Z", 43.30, -8.24, "Discarded", ""),
        )
        self.convert(path, "--from", "2026-06-14T08:00:01.123456Z", "--to", "2026-06-14T08:00:02.697534Z")
        ini = self.ini()
        self.assertIn("sim-time-limit = 1.574078s", ini)
        self.assertIn('*.vessel[0].display-name = "First"', ini)
        self.assertIn('*.vessel[0].display-string = "i=maritime/fishing"', ini)
        self.assertEqual([row["time"] for row in self.track()], ["0", "1.574078"])

    def test_reject_invalid_records_and_keep_other_waypoints(self):
        path = self.write_input(
            ("１２３４５６７８９", "2026-06-14T08:00:01Z", 43.30, -8.40),
            (FIRST_MMSI, "2026-02-29T08:00:01Z", 43.30, -8.40),
            (FIRST_MMSI, "2026-06-14T08:00:01Z", "nan", -8.40),
            (FIRST_MMSI, "2026-06-14T08:00:01Z", 43.30, -8.40),
            (FIRST_MMSI, "2026-06-14T08:01:01Z", 43.30, -8.40),
            header=HEADER[:4],
        )
        self.output.mkdir()
        result = self.convert(path)
        for line in (2, 3, 4):
            self.assertIn(f"rejected record on line {line}", result.stderr)
        self.assertIn('*.vessel[0].display-name = "000000001"', self.ini())
        self.assertEqual(len(self.track()), 2)

    def test_reject_conflicting_outside_speed_and_gap(self):
        first = "2026-06-14T08:00:00Z"
        next_second = "2026-06-14T08:00:01Z"
        path = self.write_input(
            ("000000001", first, 43.30, -8.40),
            ("000000001", first, 43.30, -8.45),
            ("000000002", first, 43.30, -8.40),
            ("000000002", next_second, 43.30, -8.249),
            ("000000003", first, 43.30, -8.40),
            ("000000003", next_second, 43.300225, -8.40),  # about 25.019 m/s
            ("000000004", first, 43.30, -8.40),
            ("000000004", "2026-06-14T08:10:00.001Z", 43.30, -8.40),
            ("000000005", first, 43.30, -8.40),
            header=HEADER[:4],
        )
        result = self.convert(path, succeeds=False)
        for mmsi, reason in enumerate((
            "conflicting positions", "waypoint outside map bounds", "speed", "sampling gap",
            "fewer than two valid waypoints",
        ), start=1):
            self.assertIn(f"rejected trajectory {mmsi:09}: {reason}", result.stderr)
        self.assertIn("no trajectory accepted", result.stderr)
        self.assertFalse(self.output.exists())

    def test_literal_label_and_first_nonempty_type_mapping(self):
        name = '  A Coruña "Pilot" \\ ${configname}\tNorth  '
        path = self.write_input(
            (FIRST_MMSI, "2026-06-14T08:00:00Z", 43.30, -8.40, name, "unknown"),
            (FIRST_MMSI, "2026-06-14T08:00:01Z", 43.30, -8.40, "", "tanker"),
        )
        self.convert(path)
        self.assertIn(r'*.vessel[0].display-name = "A Coruña \"Pilot\" \\ \x24{configname} North"', self.ini())
        self.assertIn('*.vessel[0].display-string = "i=maritime/cargo"', self.ini())
        self.assertNotIn("${configname}", self.ini())

    def test_playback_duration_limit(self):
        for span in (9_223_373, 9_223_372):
            with self.subTest(span=span):
                epoch = datetime(2026, 6, 14, tzinfo=timezone.utc)
                end = epoch + timedelta(seconds=span)
                path = self.write_input(*[
                    (mmsi, stamp.isoformat().replace("+00:00", "Z"), 43.30, -8.40)
                    for mmsi, stamp in [
                        (FIRST_MMSI, epoch), (FIRST_MMSI, epoch + timedelta(seconds=10)),
                        ("000000002", end - timedelta(seconds=10)), ("000000002", end),
                    ]
                ], header=HEADER[:4])
                result = self.convert(path, succeeds=span == 9_223_372)
                if span == 9_223_372:
                    self.assertIn("sim-time-limit = 9223372s", self.ini())
                else:
                    self.assertIn("playback window 9223373 s exceeds 9223372 s", result.stderr)
                    self.assertFalse(self.output.exists())

    def test_nonempty_output_is_preserved(self):
        self.output.mkdir()
        marker = self.output / "existing.txt"
        marker.write_text("existing output", encoding="utf-8")
        result = self.convert(FIXTURE, succeeds=False)
        self.assertIn("--output-dir must be new or empty", result.stderr)
        self.assertEqual(list(self.output.iterdir()), [marker])
        self.assertEqual(marker.read_text(encoding="utf-8"), "existing output")


if __name__ == "__main__":
    unittest.main()
