#!/usr/bin/env python3

import re
import sys
from pathlib import Path


def main():
    expected_names = sys.argv[1:]
    output = Path("test.out").read_text()
    sections = re.split(r"^Preparing for running configuration General, run #(\d+)\.\.\.$", output, flags=re.MULTILINE)
    if len(sections) != 2 * len(expected_names) + 1:
        sys.exit(f"Expected {len(expected_names)} runs, found {(len(sections) - 1) // 2}")
    for run_number, expected_name in enumerate(expected_names):
        run, body = sections[2 * run_number + 1:2 * run_number + 3]
        verdicts = re.findall(r"^PROTOCOLTEST (\S+): (PASS|FAIL)$", body, flags=re.MULTILINE)
        if int(run) != run_number or verdicts != [(expected_name, "PASS")]:
            sys.exit(f"Expected run {run_number} to pass {expected_name}, got run {run} with verdicts {verdicts}")


if __name__ == "__main__":
    main()
