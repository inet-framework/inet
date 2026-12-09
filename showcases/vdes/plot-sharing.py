#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Draw selected RF events from the seed-1 shared-channel showcase traces."""

import argparse
from pathlib import Path
import re

from matplotlib import use

use("Agg")

import matplotlib.pyplot as plt


SATELLITE_RF = re.compile(
    r"^\[([\d.]+)\|.+?\] VDE-SAT RF message (\d+) on pair ([AC])"
)
TERRESTRIAL_GRANT = re.compile(
    r"^\[([\d.]+)\|.*\.shore\.terRadio\.transmitter\] Transmission started: .*"
    r"WirelessSignal\)VDE-TER Message 4 \("
)
SERIES = ("Satellite grant", "Pair-C data", "Pair-C ACK", "Terrestrial grant")
COLORS = ("#165b96", "#11776e", "#8d3a8b", "#9d3e1a")
MARKERS = ("o", "s", "D", "^")


def read_events(path):
    events = {name: [] for name in SERIES}
    with path.open() as trace:
        for line in trace:
            if match := SATELLITE_RF.match(line):
                time, kind, pair = match.groups()
                if kind == "12":
                    events["Satellite grant"].append(float(time))
                elif pair == "C" and kind in ("30", "31", "32"):
                    events["Pair-C data"].append(float(time))
                elif pair == "C" and kind == "29":
                    events["Pair-C ACK"].append(float(time))
            elif match := TERRESTRIAL_GRANT.match(line):
                events["Terrestrial grant"].append(float(match[1]))
    return events


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log_directory", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    control = read_events(args.log_directory / "SharedChannels-1.log")
    protected = read_events(args.log_directory / "SharedChannelsWithAllocation-1.log")
    if not all(control[name] for name in SERIES[:3]) or not all(protected.values()):
        raise ValueError("Both logs must contain the expected pair-C exchange and the protection run's TER grant")
    first_ack = min(control["Pair-C ACK"])
    if min(protected["Pair-C ACK"]) <= first_ack:
        raise ValueError("Expected the protected trace to skip the first ACK opportunity")

    fig, axes = plt.subplots(2, 1, sharex=True, figsize=(8.6, 4.7), layout="constrained")
    for ax, events, title in zip(axes, (control, protected), ("Shared band clear", "Overlapping terrestrial grant")):
        ax.set_title(title, loc="left", fontweight="bold")
        ax.axvline(first_ack, color="#5b6673", linestyle="--", linewidth=1)
        for lane, (name, color, marker) in enumerate(zip(SERIES, COLORS, MARKERS)):
            times = events[name]
            ax.scatter(times, [lane] * len(times), color=color, marker=marker, s=52, zorder=3)
        ax.set_yticks(range(len(SERIES)), SERIES)
        ax.set_ylim(len(SERIES) - 0.45, -0.55)
        ax.grid(axis="x", color="#e2e8ef")
        ax.spines[["top", "right"]].set_visible(False)
    axes[0].annotate("First ACK opportunity", (first_ack, 2), xytext=(6, 9), textcoords="offset points")
    axes[1].annotate(f'ACK at {min(protected["Pair-C ACK"]):.3f} s', (min(protected["Pair-C ACK"]), 2),
                     xytext=(-10, -5), textcoords="offset points", ha="right")
    axes[1].set_xlim(120, 160)
    axes[1].set_xlabel("RF start time (simulation seconds)")
    fig.savefig(args.output, dpi=160)


if __name__ == "__main__":
    main()
