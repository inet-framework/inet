# SPDX-License-Identifier: LGPL-3.0-or-later

import csv
from pathlib import Path
import tempfile
import unittest
from pyais import encode_dict
from unittest.mock import patch
from pyais.exceptions import AISBaseException

from nmea_to_ais_csv import convert
from prepare_ais_tracks import main as prepare_tracks


class NmeaImportTest(unittest.TestCase):
    def test_decoder_exception_and_multiple_line_terminators(self):
        sentence = encode_dict(dict(type=1, mmsi=1234500, lat=0, lon=0), sentence_type="VDM")[0]
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            with source.open("w", newline="") as stream:
                writer = csv.writer(stream)
                writer.writerow(("timestamp", "sentence"))
                writer.writerow(("2026-01-01T00:00:00Z", sentence))
                writer.writerow(("2026-01-01T00:00:01Z", sentence + "\r\n\r\n"))
            with patch("nmea_to_ais_csv.decode", side_effect=AISBaseException()):
                counts = convert(source, root / "out.csv")
            self.assertEqual(counts["decode_failure"], 1)
            self.assertEqual(counts["invalid_envelope"], 1)

    def test_invalid_csv_reports_line(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            source.write_text('timestamp,sentence\n2026-01-01T00:00:00Z,"unclosed\n')
            with self.assertRaisesRegex(ValueError, "line 2: invalid CSV"):
                convert(source, root / "out.csv")
            self.assertFalse((root / "out.csv").exists())

    def test_truncated_and_unavailable_positions(self):
        good = encode_dict(dict(type=1, mmsi=1234500, lat=91, lon=181), sentence_type="VDM")[0]
        payload = good.split(",")[5][:15]
        body = f"AIVDM,1,1,,A,{payload},0"
        checksum = 0
        for character in body:
            checksum ^= ord(character)
        truncated = f"!{body}*{checksum:02X}"
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            with source.open("w", newline="") as stream:
                writer = csv.writer(stream)
                writer.writerow(("timestamp", "sentence"))
                writer.writerow(("2026-01-01T00:00:00Z", truncated))
                writer.writerow(("2026-01-01T00:00:01Z", good))
            counts = convert(source, root / "out.csv")
            self.assertEqual(counts["invalid_length"], 1)
            self.assertEqual(counts["unusable_position"], 1)

    def test_imported_rows_feed_track_preparation(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            with source.open("w", newline="") as stream:
                writer = csv.writer(stream)
                writer.writerow(("timestamp", "sentence"))
                for second, lon in ((0, 0), (10, 0.0001), (20, 0.0002)):
                    sentence = encode_dict(dict(type=1, mmsi=1234500, lat=0, lon=lon), sentence_type="VDM")[0]
                    writer.writerow((f"2026-01-01T00:00:{second:02d}Z", sentence))
            positions = root / "positions.csv"
            self.assertEqual(convert(source, positions)["accepted"], 3)
            self.assertEqual(prepare_tracks(["--mode", "research", "--input", str(positions),
                                             "--from", "2026-01-01T00:00:02Z",
                                             "--to", "2026-01-01T00:00:17Z",
                                             "--output-dir", str(root / "tracks")]), 0)
            self.assertTrue((root / "tracks/tracks/001234500.csv").is_file())

    def test_positions_and_rejected_rows(self):
        first = encode_dict(dict(type=1, mmsi=1234500, lat=1.5, lon=-2.5), sentence_type="VDM")[0]
        second = encode_dict(dict(type=18, mmsi=244001002, lat=2, lon=3), sentence_type="VDM")[0]
        own = first.replace("VDM", "VDO")
        def checksum(sentence):
            body = sentence[1:].split("*")[0]
            value = 0
            for character in body:
                value ^= ord(character)
            return "!" + body + "*" + f"{value:02X}"
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            with source.open("w", newline="") as stream:
                writer = csv.writer(stream)
                writer.writerow(("timestamp", "sentence"))
                for index, sentence in enumerate((first, first[:-2] + "00", checksum(own), second,
                                                  checksum(first[:1] + "aa" + first[3:]),
                                                  checksum(first[:1] + first[1:].replace(",0*", ",X*")))):
                    writer.writerow((f"2026-01-01T00:00:0{index}Z", sentence))
            counts = convert(source, root / "out.csv")
            self.assertEqual(counts["accepted"], 2)
            self.assertEqual(counts["own_report"], 1)
            self.assertEqual(counts["invalid_envelope"], 3)
            with (root / "out.csv").open() as stream:
                rows = list(csv.DictReader(stream))
            self.assertEqual([row["mmsi"] for row in rows], ["001234500", "244001002"])

    def test_decreasing_timestamp_does_not_publish(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            source.write_text("timestamp,sentence\n2026-01-01T00:00:01Z,bad\n2026-01-01T00:00:00Z,bad\n")
            with self.assertRaisesRegex(ValueError, "decreased"):
                convert(source, root / "out.csv")
            self.assertFalse((root / "out.csv").exists())

    def test_unrelated_fragments_do_not_create_a_position(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            with source.open("w", newline="") as stream:
                writer = csv.writer(stream)
                writer.writerow(("timestamp", "sentence"))
                writer.writerow(("2026-01-01T00:00:00Z", "!AIVDM,2,1,,A,11mg=5OP00,0*38"))
                writer.writerow(("2026-01-01T00:00:01Z", "!AIVDM,2,2,,A,2P=r0LW3P00001P000,0*12"))
            destination = root / "output.csv"
            self.assertEqual(convert(source, destination)["multipart_skipped"], 2)
            self.assertEqual(destination.read_text(), "mmsi,timestamp,latitude,longitude\n")

    def test_invalid_width_does_not_publish(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            source = root / "input.csv"
            source.write_text("timestamp,sentence\n2026-01-01T00:00:00Z\n")
            destination = root / "output.csv"
            with self.assertRaisesRegex(ValueError, "line 2"):
                convert(source, destination)
            self.assertFalse(destination.exists())


if __name__ == "__main__":
    unittest.main()
