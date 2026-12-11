#!/usr/bin/env python3

import re
import sys
from pathlib import Path


def main():
    name, expected_reason = sys.argv[1:]
    output = Path("test.out").read_text()
    verdicts = re.findall(rf"^PROTOCOLTEST {re.escape(name)}: (PASS|FAIL)$", output, flags=re.MULTILINE)
    if verdicts == ["PASS"]:
        return
    expected_failure = f"PROTOCOLTEST {name}: FAIL\n  reason: {expected_reason} ["
    if verdicts != ["FAIL"] or expected_failure not in output:
        sys.exit(f"{name}: expected the feature probe to pass or report {expected_reason}")


if __name__ == "__main__":
    main()
