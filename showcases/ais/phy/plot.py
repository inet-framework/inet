#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Plot the decoded and transmitted report counts of the AIS PHY showcase."""

import argparse
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
from matplotlib.ticker import PercentFormatter
from omnetpp.scave import results


CASES = {
    "WeakLink": "Weak link",
    "TrainingOverlap": "Training overlap",
    "LateOverlap": "Late overlap",
    "SeparateChannels": "Separate channels",
}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("result_directory", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    files = sorted(args.result_directory.glob("*.sca"))
    if not files:
        parser.error(f"no scalar files found in {args.result_directory}")
    results.set_inputs([str(path) for path in files])
    scalars = results.get_scalars(
        '(name =~ "reportsReceived:count" AND module =~ "**.monitor.reporting") OR '
        '(name =~ "reportsTransmitted:count" AND (module =~ "**.source.mac" OR module =~ "**.interferer.mac"))',
        include_runattrs=True,
        include_itervars=True,
    )
    counts = {}
    for (case, mode), runs in scalars.groupby(["configname", "mode"]):
        decoded = runs[runs["name"] == "reportsReceived:count"]
        sent = runs[runs["name"] == "reportsTransmitted:count"]["value"].sum()
        if len(decoded) != 1 or sent == 0:
            parser.error(f"expected one complete {mode} run of {case}")
        counts[case, mode.strip('"')] = int(decoded["value"].iloc[0]), int(sent)

    fig, axis = plt.subplots(figsize=(8, 3.8), layout="constrained")
    for mode, offset, color in (("threshold", -0.17, "#687e8b"), ("gmsk", 0.17, "#00778e")):
        positions = [position + offset for position in range(len(CASES))]
        try:
            pairs = [counts[case, mode] for case in CASES]
        except KeyError as error:
            parser.error(f"missing result for {error.args[0]}")
        fraction = [decoded / sent for decoded, sent in pairs]
        axis.barh(positions, fraction, height=0.28, color=color, label=mode.upper() if mode == "gmsk" else "Threshold")
        for position, width, (decoded, sent) in zip(positions, fraction, pairs):
            axis.text(width + 0.016, position, f"{decoded}/{sent}", va="center", color="#163447")

    axis.set_yticks(range(len(CASES)), list(CASES.values()))
    axis.invert_yaxis()
    axis.set_xlim(0, 1.10)
    axis.set_xticks([0, 0.25, 0.5, 0.75, 1])
    axis.xaxis.set_major_formatter(PercentFormatter(1))
    axis.set_xlabel("Share of transmitted reports decoded at the monitor")
    axis.set_title("AIS PHY reception", loc="left")
    axis.grid(axis="x", color="#dce8ee")
    axis.set_axisbelow(True)
    axis.spines[["top", "right", "left"]].set_visible(False)
    axis.legend(loc="upper right", bbox_to_anchor=(1, 1.16), frameon=False, ncol=2)
    fig.savefig(args.output, dpi=160)


if __name__ == "__main__":
    main()
