#!/usr/bin/env python3

import re
import sys
from pathlib import Path


def main():
    name, expected_reason, *details = sys.argv[1:]
    if len(details) > 1:
        sys.exit("usage: check_feature_probe.py NAME REASON [DETAIL]")
    output = Path("test.out").read_text()
    errors = Path("test.err").read_text()
    if not output.rstrip().endswith("\nEnd.") or re.search(r"^(?:<!> )?Error\b", output + "\n" + errors, re.MULTILINE):
        sys.exit(f"{name}: simulation did not finish normally")
    for stats in re.findall(r"^Run statistics: (.*)$", output, flags=re.MULTILINE):
        run_counts = re.fullmatch(r"total (\d+), successful (\d+)", stats)
        if run_counts is None or run_counts[1] != run_counts[2]:
            sys.exit(f"{name}: simulation batch did not finish normally ({stats})")
    verdicts = re.findall(rf"^PROTOCOLTEST {re.escape(name)}: (PASS|FAIL)$", output, flags=re.MULTILINE)
    if verdicts == ["PASS"]:
        sys.exit(f"{name}: feature probe now passes, review the documented limitation")
    failure = re.search(
        rf"^PROTOCOLTEST {re.escape(name)}: FAIL\n  reason: ({re.escape(expected_reason)} \[[^\n]*)$",
        output, flags=re.MULTILINE,
    )
    if verdicts != ["FAIL"] or failure is None or (details and details[0] not in failure[1]):
        sys.exit(f"{name}: expected the feature probe to report {expected_reason}")
    print(f"{name}: confirmed the documented feature limitation ({expected_reason})")


if __name__ == "__main__":
    main()
