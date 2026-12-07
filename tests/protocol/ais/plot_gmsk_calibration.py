#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Plot isolated AIS GMSK predictions against the saved held-out waveform trials."""

import argparse
import json
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
from matplotlib.ticker import PercentFormatter
import numpy as np

from generate_gmsk_reference import BACKGROUND_DBM, VALIDATION_PAYLOADS, prediction, wilson


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    manifest_path = Path(__file__).with_name("gmsk-reference.json")
    manifest = json.loads(manifest_path.read_text())
    fig, axes = plt.subplots(1, 3, figsize=(9, 3.5), sharex=True, sharey=True, layout="constrained")

    titles = ("Message 1 · Position", "Message 5 · Static and voyage", "Message 18 · Class B position")
    for axis, title, (payload, ramp) in zip(axes, titles, VALIDATION_PAYLOADS, strict=True):
        trials = sorted(
            (row for row in manifest["isolated_holdout"] if row["payload"] == payload.hex()),
            key=lambda row: row["snr_db"],
        )
        snr = [row["snr_db"] for row in trials]
        failures = [row["trials"] - row["correct"] for row in trials]
        observed = np.array([count / row["trials"] for count, row in zip(failures, trials, strict=True)])
        lower, upper = np.array([wilson(count, row["trials"]) for count, row in zip(failures, trials, strict=True)]).T

        model_snr = np.linspace(snr[0], snr[-1], 241)
        modeled = [
            prediction(manifest["tables"], payload, ramp, BACKGROUND_DBM + value, BACKGROUND_DBM)
            for value in model_snr
        ]
        line, = axis.plot(model_snr, modeled, color="#00778e", label="Scalar model")
        points = axis.errorbar(
            snr, observed, yerr=[np.maximum(0, observed - lower), np.maximum(0, upper - observed)],
            fmt="o", markersize=3.6, capsize=2, color="#a45521", label="Waveform trials (95% Wilson interval)",
        )
        axis.set_title(title, fontsize=11, loc="left")
        axis.set_xticks([0, 2, 4, 6])
        axis.set_yticks([0, 0.25, 0.5, 0.75, 1])
        axis.set_ylim(-0.04, 1.04)
        axis.yaxis.set_major_formatter(PercentFormatter(1))
        axis.grid(axis="y", color="#dce8ee")
        axis.set_axisbelow(True)
        axis.spines[["top", "right"]].set_visible(False)

    axes[0].set_ylabel("Packet-error rate")
    fig.supxlabel("Input signal-to-noise ratio (dB)", fontsize=10)
    fig.legend(handles=[line, points], loc="outside upper center", ncol=2, frameon=False)
    fig.savefig(args.output, dpi=160)


if __name__ == "__main__":
    main()
