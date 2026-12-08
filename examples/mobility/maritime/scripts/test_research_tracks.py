# SPDX-License-Identifier: LGPL-3.0-or-later

import csv
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

SCRIPT = Path(__file__).with_name("prepare_ais_tracks.py")


class ResearchTracksTest(unittest.TestCase):
    def run_case(self, rows, extra=()):
        root = Path(self.directory.name)
        source = root / "input.csv"
        source.write_text("mmsi,timestamp,latitude,longitude\n" + rows)
        return subprocess.run([sys.executable, str(SCRIPT), "--mode", "research", "--input", str(source),
                               "--from", "2026-01-01T12:00:02Z", "--to", "2026-01-01T12:00:17Z",
                               "--output-dir", str(root / "out"), *extra], capture_output=True, text=True)

    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()

    def tearDown(self):
        self.directory.cleanup()

    def test_conflicting_bracket_is_rejected(self):
        result = self.run_case("001234500,2026-01-01T12:00:00Z,0,0\n"
                               "001234500,2026-01-01T12:00:00Z,0,0.1\n"
                               "001234500,2026-01-01T12:00:20Z,0,0\n")
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((Path(self.directory.name) / "out").exists())

    def test_unrelated_duplicate_and_identical_bracket(self):
        result = self.run_case("000000000,2026-01-01T12:00:00Z,0,0\n"
                               "001234500,2026-01-01T11:59:50Z,0,0\n"
                               "001234500,2026-01-01T11:59:50Z,0,1\n"
                               "001234500,2026-01-01T12:00:00Z,0,0\n"
                               "001234500,2026-01-01T12:00:00Z,0,0\n"
                               "001234500,2026-01-01T12:00:20Z,0,0\n")
        self.assertEqual(result.returncode, 0, result.stderr)
        manifest = json.loads((Path(self.directory.name) / "out/tracks-manifest.json").read_text())
        self.assertEqual(manifest["rejected_rows"], 1)
        self.assertEqual(manifest["tracks"][0]["waypoint_count"], 2)

    def test_rejection_reason_precedence(self):
        rows = ("001234500,2026-01-01T12:00:00Z,0,0\n"
                "001234500,2026-01-01T12:00:20Z,0,0\n"
                "111111111,2026-01-01T12:00:00Z,0,0\n"
                "111111111,2026-01-01T12:00:00Z,0,1\n"
                "111111111,2026-01-01T12:00:20Z,0,0\n"
                "222222222,2026-01-01T12:00:00Z,0,0\n"
                "333333333,2026-01-01T12:00:00Z,0,2\n"
                "333333333,2026-01-01T12:00:20Z,0,2\n"
                "444444444,2026-01-01T11:59:00Z,0,0\n"
                "444444444,2026-01-01T12:00:20Z,0,0\n"
                "555555555,2026-01-01T12:00:00Z,0,0\n"
                "555555555,2026-01-01T12:00:20Z,0,0.1\n")
        result = self.run_case(rows, ("--bounds", "-1", "-1", "1", "1", "--max-gap-seconds", "30"))
        self.assertEqual(result.returncode, 0, result.stderr)
        manifest = json.loads((Path(self.directory.name) / "out/tracks-manifest.json").read_text())
        self.assertEqual(manifest["rejected_tracks"], dict(conflicting_duplicate=1, incomplete_coverage=1,
                                                            bounds=1, gap=1, speed=1))

    def test_research_rejects_bad_window_and_bounds(self):
        rows = ("001234500,2026-01-01T12:00:00Z,0,0\n"
                "001234500,2026-01-01T12:00:20Z,0,0\n")
        result = self.run_case(rows, ("--bounds", "10", "0", "-10", "1"))
        self.assertNotEqual(result.returncode, 0)
        self.assertFalse((Path(self.directory.name) / "out").exists())

    def test_bracketing_and_digests(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            source.write_text("mmsi,timestamp,latitude,longitude\n"
                              "001234500,2026-01-01T12:00:00Z,0,0\n"
                              "001234500,2026-01-01T12:00:10Z,0,0.0001\n"
                              "001234500,2026-01-01T12:00:20Z,0,0.0002\n")
            output = root / "out"
            subprocess.run([sys.executable, str(SCRIPT), "--mode", "research", "--input", str(source),
                            "--from", "2026-01-01T12:00:02.250Z", "--to", "2026-01-01T12:00:17Z",
                            "--output-dir", str(output)], check=True)
            manifest = json.loads((output / "tracks-manifest.json").read_text())
            entry = manifest["tracks"][0]
            self.assertEqual(entry["start_offset_us"], -2250000)
            self.assertEqual(manifest["source"]["sha256"], hashlib.sha256(source.read_bytes()).hexdigest())
            track = output / entry["path"]
            self.assertEqual(entry["sha256"], hashlib.sha256(track.read_bytes()).hexdigest())
            with track.open(newline="") as stream:
                self.assertEqual([row["time"] for row in csv.DictReader(stream)], ["0", "10", "20"])


if __name__ == "__main__":
    unittest.main()
