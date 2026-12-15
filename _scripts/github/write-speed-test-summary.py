#!/usr/bin/env python3
"""Writes the summary page of a run of the speed tests, as markdown, to the standard output.

The summary has the change of the number of CPU instructions of the complete suite, and a table of
the tests with an unexpected result. A test without a measurement comes first, and then the test
with the largest change. A positive percentage means more instructions than the stored number.

The input is the result file of `opp_run_speed_tests --result-file`, whose fields
doc/speed_tests.md of opp_repl describes.

Usage:
  python3 _scripts/github/write-speed-test-summary.py RESULT_FILE >> $GITHUB_STEP_SUMMARY

Exit status 0 = done, also when there is no result file, because a failed build runs no test.
"""
import json
import os
import sys


def format_percentage(relative_error):
    # + 0.0 makes 0.0 of the -0.0 that a small negative value gives
    return "-" if relative_error is None else f"{round(100 * relative_error, 2) + 0.0:+.2f} %"


def format_number(number):
    return "-" if number is None else f"{number:,}"


def format_result(result):
    # the reason of a FAIL repeats the numbers of the other columns
    reason = result["reason"] or result["error_message"]
    if result["result"] == "FAIL" or not reason:
        return result["result"]
    # a line break or a | would end the cell of the table
    return f"{result['result']}: {' '.join(reason.split())}".replace("|", "\\|")


def get_summary(run):
    results = run["results"]
    unexpected_results = [result for result in results if not result["expected"]]
    measured_results = [result for result in results if result["relative_error"] is not None]
    lines = ["### Speed tests", "",
             f"{len(results)} tests, {len(unexpected_results)} with an unexpected result. "
             f"The numbers of the suite are of the {len(measured_results)} tests that have a measured and a stored number.", "",
             "| CPU instructions of the suite | Change |",
             "|---|---:|",
             f"| Geometric mean, each test has the same weight | {format_percentage(run['mean_relative_error'])} |",
             f"| Total of all tests | {format_percentage(run['total_relative_error'])} |"]
    if unexpected_results:
        lines += ["", "| Test | Result | Change | Limit | Measured | Stored |",
                  "|---|---|---:|---:|---:|---:|"]
        unexpected_results.sort(key=lambda result: (result["relative_error"] is not None, -abs(result["relative_error"] or 0)))
        for result in unexpected_results:
            limit = result["max_relative_error"]
            lines.append(f"| `{result['parameters']}` | {format_result(result)} | {format_percentage(result['relative_error'])} "
                         f"| {'-' if limit is None else f'{100 * limit:g} %'} "
                         f"| {format_number(result['num_cpu_instructions'])} | {format_number(result['expected_num_cpu_instructions'])} |")
    return "\n".join(lines)


if len(sys.argv) != 2:
    sys.exit(__doc__)
if os.path.exists(sys.argv[1]):
    with open(sys.argv[1]) as file:
        print(get_summary(json.load(file)))
else:
    print("### Speed tests\n\nThe speed tests did not run: there is no result file.")
