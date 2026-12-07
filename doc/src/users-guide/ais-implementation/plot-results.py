#!/usr/bin/env python3
"""Reproduce the figures from the Cmdenv runs described in the AIS guide."""

import argparse
from pathlib import Path

import matplotlib

matplotlib.use("Agg")

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd
from omnetpp.scave import results


HARBOR = "CongestedHarbor"
SHORE_COUNT = "reportsReceived:count"
TX_COUNT = "reportsTransmitted:count"
SHORE_VECTOR = "reportsReceived:vector(count)"
MOBILITY_RUNS = {"OpposingTraffic": 240, "HarborManeuver": 360}
SEEDS = range(1, 11)


def save_figure(fig, output, name):
    fig.savefig(output / name, dpi=170)
    plt.close(fig)


def plot_harbor(input_dir, output):
    results.set_inputs(sorted(str(path) for path in (input_dir / HARBOR).glob("*/*.sca")))
    counts = results.get_scalars(
        'name =~ "reportsReceived:count" AND module =~ "AisHarbor.shore.reporting"'
        ' OR name =~ "reportsTransmitted:count" AND module =~ "AisHarbor.ship[*].mac"',
        include_runattrs=True, include_itervars=True,
    )
    rows = []
    for (fleet, seed), run in counts.groupby(["fleetSize", "seedset"]):
        size = int(fleet)
        shore = run.loc[run.name == SHORE_COUNT, "value"]
        vessels = run.loc[run.name == TX_COUNT]
        if (len(shore) != 1 or len(vessels) != size or vessels.module.nunique() != size
                or run.runID.nunique() != 1 or set(run.configname) != {HARBOR}):
            raise ValueError(f"Unexpected harbor data for fleet {size}, seed {seed}")
        sent = int(vessels.value.sum())
        received = int(shore.iloc[0])
        if not 0 <= received <= sent or sent == 0:
            raise ValueError(f"Invalid harbor counts for fleet {size}, seed {seed}")
        rows.append((int(seed), size, sent, received, 100 * received / sent))

    data = pd.DataFrame(rows, columns=["seed", "vessels", "sent", "received", "delivery_pct"])
    data = data.sort_values(["seed", "vessels"])
    expected = {(seed, size) for seed in SEEDS for size in (2, 12)}
    if set(zip(data.seed, data.vessels)) != expected:
        raise ValueError("Expected seeds 1–10 for both fleet sizes")
    data.to_csv(output / "harbor-runs.csv", index=False, float_format="%.4f")
    paired = data.pivot(index="seed", columns="vessels", values="delivery_pct")

    fig, ax = plt.subplots(figsize=(8, 4.5), layout="constrained")
    for seed, row in paired.iterrows():
        ax.plot([2, 12], row, color="#72a5b1", alpha=0.55, linewidth=1.2,
                marker="o", markersize=4, label="Matched seed" if seed == 1 else None)
    means = paired.mean()
    ax.scatter(means.index, means, marker="D", s=70, color="#102d4c",
               zorder=3, label="Mean across seeds")
    for size, mean in means.items():
        ax.annotate(f"{mean:.1f}%", (size, mean), xytext=(10, 8), textcoords="offset points")
    ax.set(title="Shore delivery in CongestedHarbor", ylabel="Vessel reports decoded at shore (%)",
           xlabel="Class A vessels", xticks=[2, 12], xlim=(0, 15),
           ylim=(np.floor(paired.min().min()) - 1, 102))
    ax.legend(loc="lower left", frameon=False)
    save_figure(fig, output, "harbor-delivery.png")


def plot_mobility(input_dir, output):
    files = [str(path) for config in MOBILITY_RUNS
             for path in sorted((input_dir / config).glob("*.*"))
             if path.suffix in {".sca", ".vec"}]
    results.set_inputs(files)
    selector = 'module =~ "AisVesselMobilityShowcase.shore.reporting"'
    vectors = results.get_vectors(f'{selector} AND name =~ "{SHORE_VECTOR}"', include_runattrs=True)
    counts = results.get_scalars(f'{selector} AND name =~ "{SHORE_COUNT}"')
    if len(vectors) != len(MOBILITY_RUNS) or len(counts) != len(MOBILITY_RUNS):
        raise ValueError("Expected one vector and one scalar per mobility run")

    fig, axes = plt.subplots(2, 1, figsize=(9, 6), sharex=True, sharey=True, layout="constrained")
    fig.suptitle("Vessel reports decoded at shore")
    for ax, (config, duration) in zip(axes, MOBILITY_RUNS.items()):
        (vector,) = list(vectors[vectors.configname == config].itertuples())
        (count,) = counts.loc[counts.runID == vector.runID, "value"]
        times = vector.vectime
        cumulative = vector.vecvalue
        # Some OMNeT++ versions record an initial zero for a count recorder.
        if len(cumulative) and cumulative[0] == 0:
            times, cumulative = times[1:], cumulative[1:]
        if (str(vector.seedset) != "1" or not len(times) or not np.isfinite(times).all()
                or times[0] < 60 or times[-1] > duration or np.any(np.diff(times) < 0)
                or not np.array_equal(cumulative, np.arange(1, count + 1))):
            raise ValueError(f"Unexpected report timeline for {config}")
        ax.axvspan(0, 60, color="#dce8f0", label="Vessels listen")
        if config == "HarborManeuver":
            ax.axvspan(200, 260, color="#f4e3bd", label="Vessel stopped")
        ax.step(np.r_[0, times, duration], np.r_[0, cumulative, count],
                where="post", linewidth=2, color="#175c73")
        ax.annotate(f"{int(count)} at {duration} s", (duration, count), xytext=(-8, 7),
                    textcoords="offset points", ha="right")
        ax.set(title=config, ylabel="Reports", xlim=(0, 360), ylim=(0, 52))
        ax.legend(loc="upper left", frameon=False)
    axes[-1].set_xlabel("Simulation time (s)")
    save_figure(fig, output, "mobility-reports.png")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input_dir", type=Path)
    parser.add_argument("output_dir", type=Path)
    args = parser.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=True)
    plt.rcParams.update({
        "font.size": 11,
        "axes.spines.top": False,
        "axes.spines.right": False,
        "axes.grid": True,
        "axes.axisbelow": True,
        "grid.alpha": 0.22,
        "axes.titleweight": "bold",
    })
    plot_harbor(args.input_dir, args.output_dir)
    plot_mobility(args.input_dir, args.output_dir)


if __name__ == "__main__":
    main()
