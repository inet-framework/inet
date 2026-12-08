#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Convert timestamped, single-sentence AIS position reports to track input."""

import argparse
from collections import Counter
import csv
import os
from pathlib import Path
import re
import sys
import tempfile

from pyais import decode
from pyais.exceptions import AISBaseException

from prepare_ais_tracks import parse_timestamp


ENVELOPE = re.compile(r"!([A-Z]{2})(VDM|VDO),([1-9]),([1-9]),([0-9]?),([AB12]?),([0-9:;<=>?@A-W`a-w]+),([0-5])\*([0-9A-Fa-f]{2})")


def convert(source, destination):
    counts = Counter()
    previous = None
    with source.open(encoding="utf-8-sig", newline="") as stream:
        reader = csv.reader(stream, strict=True)
        try:
            header = next(reader, None)
        except csv.Error as error:
            raise ValueError(f"line {reader.line_num}: invalid CSV: {error}") from error
        if header != ["timestamp", "sentence"]:
            raise ValueError("line 1: expected timestamp,sentence header")
        with tempfile.NamedTemporaryFile("w", encoding="utf-8", newline="", dir=destination.parent,
                                         prefix=".nmea-", delete=False) as staged:
            temporary = Path(staged.name)
            try:
                writer = csv.writer(staged, lineterminator="\n")
                writer.writerow(("mmsi", "timestamp", "latitude", "longitude"))
                for row in reader:
                    if len(row) != 2:
                        raise ValueError(f"line {reader.line_num}: expected two columns")
                    try:
                        timestamp = parse_timestamp(row[0])
                    except ValueError:
                        counts["invalid_timestamp"] += 1
                        continue
                    if previous is not None and timestamp < previous:
                        raise ValueError(f"line {reader.line_num}: timestamp decreased")
                    previous = timestamp
                    sentence = row[1]
                    if sentence.endswith("\r\n"):
                        sentence = sentence[:-2]
                    elif sentence.endswith(("\r", "\n")):
                        sentence = sentence[:-1]
                    match = ENVELOPE.fullmatch(sentence)
                    if not match:
                        counts["invalid_envelope"] += 1
                        continue
                    talker, formatter, total, index, sequence, channel, payload, fill, checksum = match.groups()
                    check = 0
                    for character in sentence[1:sentence.index("*")]:
                        check ^= ord(character)
                    if check != int(checksum, 16) or int(index) > int(total):
                        counts["invalid_envelope"] += 1
                        continue
                    values = [ord(c) - (48 if ord(c) < 88 else 56) for c in payload]
                    padding = int(fill)
                    if (index != total and padding) or (padding and values[-1] & ((1 << padding) - 1)):
                        counts["invalid_envelope"] += 1
                        continue
                    if total != "1":
                        counts["multipart_skipped"] += 1
                        continue
                    if formatter == "VDO":
                        counts["own_report"] += 1
                        continue
                    if len(values) * 6 - padding < 6:
                        counts["invalid_length"] += 1
                        continue
                    if values[0] not in (1, 2, 3, 18):
                        counts["unsupported_type"] += 1
                        continue
                    if len(values) * 6 - padding != 168:
                        counts["invalid_length"] += 1
                        continue
                    try:
                        report = decode(sentence, error_if_checksum_invalid=True)
                        if not (1 <= report.mmsi <= 999999999 and -90 <= report.lat <= 90 and -180 <= report.lon <= 180):
                            counts["unusable_position"] += 1
                            continue
                    except (AISBaseException, ValueError, TypeError, AttributeError):
                        counts["decode_failure"] += 1
                        continue
                    writer.writerow((f"{report.mmsi:09d}", row[0], report.lat, report.lon))
                    counts["accepted"] += 1
            except csv.Error as error:
                temporary.unlink(missing_ok=True)
                raise ValueError(f"line {reader.line_num}: invalid CSV: {error}") from error
            except BaseException:
                temporary.unlink(missing_ok=True)
                raise
    try:
        os.link(temporary, destination)
    finally:
        temporary.unlink(missing_ok=True)
    return counts


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--input", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    try:
        counts = convert(args.input, args.output)
    except (OSError, ValueError, csv.Error) as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    for name, count in sorted(counts.items()):
        print(f"{name}: {count}")


if __name__ == "__main__":
    main()
