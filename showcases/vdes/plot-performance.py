#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Plot application delivery and sender outcomes from the VDES showcase traces."""

import argparse
from pathlib import Path
import re

from matplotlib import use

use("Agg")

import matplotlib.pyplot as plt
from matplotlib.lines import Line2D


APPLICATION_EVENT = re.compile(
    r"^\[([\d.]+)\|Vdes(?:Coastal|Satellite)Showcase\.(.+?App)\] "
    r"(Received |Submitted VDE request |VDE request )(.*)"
)
RESULT_NAMES = {0: "Confirmed", 4: "Interrupted", 7: "No access", 8: "Timed out"}
BLUE = "#165b96"
GREEN = "#11776e"
RUST = "#9d3e1a"


def read_application_events(path):
    with path.open() as trace:
        return [
            (float(match[1]), match[2], match[3] + match[4])
            for line in trace
            if (match := APPLICATION_EVENT.match(line))
        ]


def plot_offloading(logs, output):
    fig, ax = plt.subplots(figsize=(7.8, 3.5), layout="constrained")
    for run, app, message, label, color in (
        (0, "aisApp", "Message 8", "AIS Message 8", BLUE),
        (1, "asmApp", "ASM Message 2", "ASM Message 2", GREEN),
    ):
        pattern = re.compile(fr"Received {message} from (\d+)\b.*, data 484152424f52$")
        first_delivery = {}
        for time, module, event in read_application_events(logs / f"AsmOffloading-{run}.log"):
            if module == f"shore.{app}" and (match := pattern.fullmatch(event)):
                first_delivery.setdefault(match[1], time)
        if not first_delivery or any(not 132 <= time <= 134 for time in first_delivery.values()):
            raise ValueError(f"Unexpected shore delivery times in AsmOffloading run {run}")
        times = sorted(first_delivery.values())
        ax.step([132, *times, 134], [*range(len(times) + 1), len(times)],
                where="post", linewidth=2.2, label=label, color=color, linestyle="--" if run == 0 else "-")
    ax.set(xlabel="Simulation time (s)", ylabel="Distinct payloads received at shore",
           xlim=(132, 134), yticks=range(0, 13, 2), ylim=(0, 12.6))
    ax.legend(loc="lower right")
    save_figure(fig, ax, output)


def request_times(events, sender, receiver, mmsi, size):
    start, = (
        time for time, module, event in events
        if module == sender and re.fullmatch(fr"Submitted VDE request 1 to \d+, {size} bytes", event)
    )
    (end, result), = (
        (time, int(match[1])) for time, module, event in events
        if module == sender and (match := re.fullmatch(r"VDE request 1 completed with result (\d+)", event))
    )
    deliveries = [
        time - start for time, module, event in events
        if module == receiver and event == f"Received VDE segment from {mmsi}, {size} bytes"
    ]
    if len(deliveries) != (result == 0) or any(not 0 <= time <= end - start for time in deliveries):
        raise ValueError(f"Unexpected deliveries for {sender}: {deliveries}, result {result}")
    return end - start, next(iter(deliveries), None), RESULT_NAMES[result]


def plot_requests(rows, output):
    fig, ax = plt.subplots(figsize=(8.6, 1.65 + 0.53 * len(rows)), layout="constrained")
    for row, (label, (elapsed, delivery, outcome)) in enumerate(rows):
        confirmed = outcome == "Confirmed"
        color = BLUE if confirmed else RUST
        ax.barh(row, elapsed, height=0.36, color=color, alpha=0.24)
        ax.scatter(elapsed, row, marker="o" if confirmed else "X", color=color, s=48, zorder=3, clip_on=False)
        if delivery is not None:
            ax.scatter(delivery, row, marker="D", color=GREEN, s=32, zorder=3)
        ax.annotate(f"{outcome}  {elapsed:.3f} s", (elapsed, row), xytext=(8, 0),
                    textcoords="offset points", va="center", color=color)
    ax.set(xlabel="Elapsed time since application submission (s)",
           yticks=range(len(rows)), yticklabels=[label for label, _ in rows])
    ax.invert_yaxis()
    ax.set_xlim(0, max(elapsed for _, (elapsed, _, _) in rows) * 1.35)
    ax.legend(handles=[Line2D([], [], marker="D", linestyle="none", color=GREEN,
                              label="Complete segment at receiver")],
              loc="lower right", bbox_to_anchor=(1, 1), frameon=False, borderpad=0)
    save_figure(fig, ax, output)


def save_figure(fig, ax, output):
    ax.grid(axis="x", color="#e2e8ef")
    ax.set_axisbelow(True)
    ax.spines[["top", "right"]].set_visible(False)
    fig.savefig(output, dpi=160)
    plt.close(fig)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log_directory", type=Path)
    parser.add_argument("--output-root", type=Path, default=Path(__file__).resolve().parent)
    args = parser.parse_args()
    logs = args.log_directory
    root = args.output_root
    for showcase in ("asmoffloading", "terrestrial", "satellite", "sharing"):
        (root / showcase / "doc").mkdir(parents=True, exist_ok=True)

    plot_offloading(logs, root / "asmoffloading/doc/delivery-over-time.png")

    terrestrial = read_application_events(logs / "TerrestrialCoverage-0.log")
    plot_requests([
        ("Shore upload · 60,000 B",
         request_times(terrestrial, "ship[0].terApp", "shore.terApp", 244001001, 60000)),
        ("Autonomous peer · 1,400 B",
         request_times(terrestrial, "ship[1].terApp", "ship[0].terApp", 244001002, 1400)),
    ], root / "terrestrial/doc/request-latency.png")

    satellite_rows = []
    for run, track in enumerate(("Visible", "Blocked")):
        events = read_application_events(logs / f"SatelliteTransfer-{run}.log")
        satellite_rows.extend([
            (f"{track} uplink · 1,500 B",
             request_times(events, "ship[0].satApp", "satellite.satApp", 244001001, 1500)),
            (f"{track} downlink · 2,200 B",
             request_times(events, "satellite.satApp", "ship[1].satApp", 1, 2200)),
        ])
    plot_requests(satellite_rows, root / "satellite/doc/request-latency.png")

    sharing_rows = []
    for config, run, label in (
        ("SharedChannels", 0, "Pair A"),
        ("SharedChannels", 1, "Pair C"),
        ("SharedChannelsWithAllocation", 1, "Pair C with terrestrial grant"),
    ):
        events = read_application_events(logs / f"{config}-{run}.log")
        sharing_rows.append((label, request_times(events, "satellite.satApp", "ship[1].satApp", 1, 1800)))
    plot_requests(sharing_rows, root / "sharing/doc/downlink-latency.png")


if __name__ == "__main__":
    main()
