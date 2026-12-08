# SPDX-License-Identifier: LGPL-3.0-or-later

import argparse
import hashlib
import json
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

SCRIPT = Path(__file__).with_name("generate-imported-scenario.py")


class ImportedScenarioTest(unittest.TestCase):
    def test_invalid_inputs_leave_no_outputs(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tracks").mkdir()
            track = root / "tracks/001234500.csv"
            track.write_text("latitude,longitude,altitude,time\n0,0,0,0\n0,0.001,0,200\n")
            data = dict(schema_version=1, origin_utc="2026-12-08T12:00:17.25Z",
                        end_utc="2026-12-08T12:03:17.25Z",
                        tracks=[dict(mmsi="001234500", path="tracks/001234500.csv",
                                     first_observation_utc="2026-12-08T12:00:15Z",
                                     start_offset_us=-2250000, waypoint_count=2,
                                     sha256=hashlib.sha256(track.read_bytes()).hexdigest())])
            manifest = root / "tracks-manifest.json"
            base = [sys.executable, str(SCRIPT), "--track-manifest", str(manifest),
                    "--default-profile", "classA", "--shore-mmsi", "1234501",
                    "--shore", "0", "0", "0", "--anchor", "0", "0", "0",
                    "--warmup-seconds", "90", "--drain-seconds", "1",
                    "--drain-justification", "fixture"]
            for key, value in (("schema_version", 2), ("origin_utc", "1969-12-31T23:59:59Z")):
                invalid = dict(data, **{key: value})
                manifest.write_text(json.dumps(invalid))
                self.assertNotEqual(subprocess.run(base, capture_output=True).returncode, 0)
                self.assertFalse((root / "imported.ini").exists())
                self.assertFalse((root / "scenario-manifest.json").exists())
            manifest.write_text(json.dumps(data))
            for option, value in (("--drain-seconds", "0"), ("--warmup-seconds", "180"),
                                  ("--drain-justification", " "), ("--shore", "91"), ("--anchor", "nan")):
                command = list(base)
                command[command.index(option) + 1] = value
                self.assertNotEqual(subprocess.run(command, capture_output=True).returncode, 0)
                self.assertFalse((root / "imported.ini").exists())
                self.assertFalse((root / "scenario-manifest.json").exists())
            profiles = root / "profiles.csv"
            for records in ("001234500,classA\n001234500,classBSo\n",
                            "001234501,classA\n", "001234500,unknown\n"):
                profiles.write_text("mmsi,profile\n" + records)
                result = subprocess.run([*base, "--profiles", str(profiles)], capture_output=True, text=True)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn("invalid profile record", result.stderr)
                self.assertFalse((root / "imported.ini").exists())
                self.assertFalse((root / "scenario-manifest.json").exists())

    def test_digest_and_signed_offset(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            (root / "tracks").mkdir()
            track = root / "tracks/001234500.csv"
            track.write_text("latitude,longitude,altitude,time\n0,0,0,0\n0,0.001,0,200\n")
            data = dict(schema_version=1, origin_utc="2026-12-08T12:00:17.25Z",
                        end_utc="2026-12-08T12:03:17.25Z",
                        tracks=[dict(mmsi="001234500", path="tracks/001234500.csv",
                                     first_observation_utc="2026-12-08T12:00:15Z",
                                     start_offset_us=-2250000, waypoint_count=2,
                                     sha256=hashlib.sha256(track.read_bytes()).hexdigest())])
            manifest = root / "tracks-manifest.json"
            manifest.write_text(json.dumps(data))
            command = [sys.executable, str(SCRIPT), "--track-manifest", str(manifest),
                       "--default-profile", "classA", "--shore-mmsi", "1234501",
                       "--shore", "0", "0", "0", "--anchor", "0", "0", "0",
                       "--warmup-seconds", "90", "--drain-seconds", "1",
                       "--drain-justification", "fixture"]
            track.write_text(track.read_text() + "\n")
            self.assertNotEqual(subprocess.run(command, capture_output=True).returncode, 0)
            self.assertFalse((root / "imported.ini").exists())
            data["tracks"][0]["sha256"] = hashlib.sha256(track.read_bytes()).hexdigest()
            manifest.write_text(json.dumps(data))
            generate = runpy.run_path(str(SCRIPT))["generate"]
            options = argparse.Namespace(track_manifest=manifest, profiles=None, default_profile="classA",
                                         shore_mmsi=1234501, shore=(0, 0, 0), anchor=(0, 0, 0),
                                         warmup_seconds="90", drain_seconds="1", drain_justification="fixture")
            publish = os.link

            def fail_ini(source, target):
                if target.name == "imported.ini":
                    raise OSError("injected INI publication failure")
                return publish(source, target)

            with patch.object(os, "link", side_effect=fail_ini):
                with self.assertRaisesRegex(OSError, "injected INI publication failure"):
                    generate(options)
            self.assertFalse((root / "imported.ini").exists())
            self.assertFalse((root / "scenario-manifest.json").exists())
            self.assertEqual(hashlib.sha256(track.read_bytes()).hexdigest(), data["tracks"][0]["sha256"])
            subprocess.run(command, check=True)
            self.assertIn("trackStartTime = -2.25s", (root / "imported.ini").read_text())
            self.assertEqual(json.loads((root / "scenario-manifest.json").read_text())["eligible_end_us"], 179000000)


if __name__ == "__main__":
    unittest.main()
