#!/usr/bin/env python3
"""Reproduce the JANUS showcase figures from run-0 results and Cmdenv logs."""

import argparse
import re
from math import dist
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
import numpy as np
from omnetpp.scave import results


CONFIGS = ("PointToPoint", "LowerSoundSpeed", "Contention", "SimultaneousStart", "MobileNodes")
RUN_SECONDS = 30
OBSERVATION_SECONDS = 0.1
BLUE = "#176387"
ORANGE = "#a84917"

RADIO_EVENT = re.compile(
    r"(?P<event>Transmission started|Reception started: attempting).*?"
    r"(?:\bid|transmissionId) = (?P<packet>\d+), "
    r"(?:transmitterRadioId|receiverdRadioId) = (?P<radio>\d+), "
    r"startTime = (?P<time>[\d.]+), .*?startPosition = \((?P<position>[^)]+)\) m"
)


def read_radio_events(path):
    departures, arrivals = {}, {}
    with path.open() as stream:
        for line in stream:
            match = RADIO_EVENT.search(line)
            if match:
                packet, radio = int(match["packet"]), int(match["radio"])
                position = tuple(map(float, match["position"].split(", ")))
                sample = float(match["time"]), position
                if match["event"] == "Transmission started":
                    departures[packet] = (radio, *sample)
                else:
                    arrivals[packet, radio] = sample
    if not departures or not arrivals:
        raise ValueError(f"No matching transmit or attempted receive events in {path}")
    return departures, arrivals


def link_samples(events, listener):
    departures, arrivals = events
    samples = []
    for packet, (_, departure, source) in sorted(departures.items()):
        arrival, destination = arrivals[packet, listener]
        samples.append((departure, dist(source, destination), 1000 * (arrival - departure)))
    return np.array(samples)


def select_run(frame, config, module):
    rows = frame[(frame.configname == config) & (frame.module == module)
                 & (frame.runnumber.astype(str) == "0") & (frame.seedset.astype(str) == "0")]
    if len(rows) != 1:
        raise ValueError(f"Expected one seed-0 result for {config} at {module}, got {len(rows)}")
    return rows.iloc[0]


def save_svg(fig, path):
    fig.savefig(path, metadata={"Date": None})
    plt.close(fig)
    lines = path.read_text(encoding="utf-8").splitlines()
    path.write_text("\n".join(line.rstrip() for line in lines) + "\n", encoding="utf-8")


def propagation_plot(events, output):
    configs = ("PointToPoint", "LowerSoundSpeed")
    delays = [link_samples(events[config], listener=1)[0, 2] for config in configs]
    fig, axis = plt.subplots(figsize=(7.1, 2.4), layout="constrained")
    axis.scatter(delays, [0, 1], color=[BLUE, ORANGE], s=85, zorder=3)
    for row, delay in enumerate(delays):
        axis.annotate(f"{delay:.3f} ms", (delay, row), xytext=(9, 0),
                      textcoords="offset points", va="center")
    axis.set_yticks([0, 1], ["1500 m/s", "1450 m/s"])
    axis.set(xlabel="First-packet propagation delay (ms)", ylim=(1.5, -0.5),
             xlim=(min(delays) - 0.8, max(delays) + 1.6))
    axis.grid(axis="x", alpha=0.25)
    save_svg(fig, output / "propagation.svg")


def contention_plot(events, counts, busy, output):
    configs = ("Contention", "SimultaneousStart")
    fig, (timeline, deliveries) = plt.subplots(
        1, 2, figsize=(8.6, 3.4), width_ratios=[1.6, 1], layout="constrained")
    for level, config, color in zip([1, 0], configs, [BLUE, ORANGE]):
        vector = select_run(busy, config, "JanusNetwork.node[1].mac")
        # The sample describes the window immediately before its timestamp.
        end_times, values = vector.vectime, vector.vecvalue
        initial = np.flatnonzero(end_times <= 5.0)
        if not len(initial) or not np.allclose(np.diff(end_times[initial]), OBSERVATION_SECONDS):
            raise ValueError(f"{config} has no uninterrupted initial observation sequence")
        edges = np.r_[end_times[0] - OBSERVATION_SECONDS, end_times[initial]]
        timeline.stairs(level + 0.42 * values[initial], edges, baseline=None, color=color)
        first_departure = min(time for radio, time, _ in events[config][0].values() if radio == 1)
        timeline.scatter(first_departure, level, marker="D", s=42, color=color, zorder=3)
    timeline.set_yticks([1, 0], ["Staggered", "Simultaneous"])
    timeline.set(xlabel="Simulation time (s)", title="Sender 1 sensing and first departure",
                 xlim=(2.0, 5.0), ylim=(-0.25, 1.6))
    timeline.grid(axis="x", alpha=0.25)
    labels = ["Staggered", "Simultaneous"]
    values = [select_run(counts, config, "JanusNetwork.node[2].app").value for config in configs]
    bars = deliveries.barh(labels, values, height=0.5, color=[BLUE, ORANGE])
    deliveries.bar_label(bars, fmt="%d", padding=5)
    deliveries.invert_yaxis()
    deliveries.set(xlim=(0, max(values) + 2), xlabel="Baseline packets", title="Listener deliveries in 30 s")
    deliveries.xaxis.get_major_locator().set_params(integer=True)
    deliveries.grid(axis="x", alpha=0.25)
    save_svg(fig, output / "contention.svg")


def mobility_plot(events, output):
    departure, distance, delay = link_samples(events["MobileNodes"], listener=1).T
    fig, axes = plt.subplots(2, 1, sharex=True, figsize=(7.1, 4), layout="constrained")
    for axis, values, label in zip(axes, [distance, delay], ["Link distance (m)", "Delay (ms)"]):
        axis.scatter(departure, values, s=55, color=BLUE, zorder=3)
        axis.set_ylabel(label)
        axis.grid(alpha=0.25)
    axes[-1].set(xlabel="Packet departure time (s)", xlim=(0, RUN_SECONDS))
    save_svg(fig, output / "mobility.svg")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--results", type=Path, required=True, help="directory with run-0 .sca, .vec, and .log files")
    parser.add_argument("--output", type=Path, default=Path(__file__).parent / "doc" / "figures")
    args = parser.parse_args()
    inputs = [args.results / f"{config}-#0.{suffix}" for config in CONFIGS for suffix in ("sca", "vec")]
    for path in inputs:
        if not path.is_file():
            raise FileNotFoundError(path)
    results.set_inputs([str(path) for path in inputs])
    counts = results.get_scalars('name =~ "baselineReceived:count"', include_runattrs=True,
                                 include_config_entries=True)
    for config in CONFIGS:
        listener = 2 if config in ("Contention", "SimultaneousStart") else 1
        sample = select_run(counts, config, f"JanusNetwork.node[{listener}].app")
        if sample["sim-time-limit"] != f"{RUN_SECONDS}s":
            raise ValueError(f"Expected a {RUN_SECONDS} s run for {config}")
    busy = results.get_vectors('module =~ "**.node[1].mac" AND name =~ "energyBusy:vector"',
                               include_runattrs=True)
    events = {config: read_radio_events(args.results / f"{config}.log") for config in CONFIGS}

    args.output.mkdir(parents=True, exist_ok=True)
    plt.rcParams.update({"svg.hashsalt": "janus-showcases", "svg.fonttype": "none",
                         "axes.spines.top": False, "axes.spines.right": False,
                         "axes.axisbelow": True})
    propagation_plot(events, args.output)
    contention_plot(events, counts, busy, args.output)
    mobility_plot(events, args.output)


if __name__ == "__main__":
    main()
