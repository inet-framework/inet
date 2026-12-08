#!/usr/bin/env python3
"""Render traffic-density figures from the recorded matched-seed reductions."""

import argparse
import csv
from pathlib import Path

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt


def paired_plot(data, cases, labels, fields, heading, output):
    rows = (len(fields) + 1) // 2
    figure, axes = plt.subplots(rows, 2, figsize=(7.8, 2.8 * rows + 0.6), layout='constrained')
    for axis, (metric, title, unit) in zip(axes.flat, fields):
        for seed in range(5):
            axis.plot(range(len(cases)), [data[case, seed, metric] for case in cases],
                      marker='o', label=f'Seed {seed}')
        axis.set(title=title, ylabel=unit, xticks=range(len(cases)), xticklabels=labels)
        axis.set_ylim(bottom=0)
        axis.grid(axis='y', alpha=.3)
    handles, legend = axes.flat[0].get_legend_handles_labels()
    figure.legend(handles, legend, loc='outside lower center', ncols=5, frameon=False)
    figure.suptitle(heading)
    figure.savefig(output, dpi=180)
    plt.close(figure)


def plot_topologies(output):
    figure, axes = plt.subplots(1, 3, figsize=(9.5, 3.65), layout='constrained')
    for axis, total, offset, title in zip(axes, (101, 501, 501), (0, 0, 30),
                                          ('101 compact', '501 compact', '501 separated')):
        original = range(100)
        additional = range(100, total - 1)
        axis.scatter([.05 * (i % 25) for i in original], [.05 * (i // 25) for i in original],
                     s=8, label='Common Class A')
        axis.scatter([.05 * (i % 25) for i in additional],
                     [offset + .05 * (i // 25) for i in additional], s=7, label='Added Class A')
        axis.scatter([.05 * ((total - 1) % 25)], [offset + .05 * ((total - 1) // 25)],
                     marker='D', s=28, label='Class B SO')
        axis.scatter([.25], [.25], marker='^', s=45, c='black', label='Shore')
        axis.set(title=title, xlabel='Scene X (km)', ylabel='Scene Y (km)',
                 xlim=(-.05, 1.25), ylim=(-.05 if not offset else -1, 1.08 if not offset else 32))
        axis.grid(alpha=.22)
    handles, labels = axes[-1].get_legend_handles_labels()
    figure.legend(handles, labels, loc='outside lower center', ncols=4, frameon=False)
    figure.suptitle('Initial vessel and shore positions')
    figure.savefig(output, dpi=180)
    plt.close(figure)


def plot_packet_flow(data, output):
    figure, axis = plt.subplots(figsize=(9.5, 3.15), layout='constrained')
    axis.set(xlim=(0, 1), ylim=(0, 1))
    axis.axis('off')
    positions = (.27, .49, .71, .91)
    axis.set_title('Position reports from the common 100 Class A vessels at seed 0')
    for y, case, label in [(.70, 'compact', '501 compact'), (.30, 'spread', '501 separated')]:
        axis.text(.015, y, label, ha='left', va='center', weight='bold')
        labels = (('RF starts', 'starts'), ('Cached shore arrivals', 'cached_arrivals'),
                  ('Failed PHY records', 'phy_failure'), ('Decoded reports', 'delivered'))
        for x, (text, metric) in zip(positions, labels):
            axis.text(x, y, f'{text}\n{data[case, 0, metric]:,.0f}', ha='center', va='center',
                      bbox=dict(boxstyle='round,pad=.5', facecolor='#eef5f9', edgecolor='#63829a'))
        for left, right in zip(positions[:2], positions[1:3]):
            axis.annotate('', xy=(right - .09, y), xytext=(left + .09, y), arrowprops={'arrowstyle': '->'})
        axis.annotate('', xy=(positions[-1] - .07, y - .11), xytext=(positions[1], y - .11),
                      arrowprops={'arrowstyle': '->', 'connectionstyle': 'arc3,rad=.18'})
    figure.savefig(output, dpi=180)
    plt.close(figure)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path, help='Showcase media directory')
    args = parser.parse_args()
    args.output.mkdir(parents=True, exist_ok=True)
    data = {'load': {}, 'geometry': {}, 'trace': {}}
    with Path(__file__).with_name('comparison-results.csv').open() as stream:
        for row in csv.DictReader(stream):
            key = row['configuration'], int(row['seed']), row['metric']
            data[row['comparison']][key] = float(row['value'])
    paired_plot(data['load'], ('low', 'compact'), ('101 vessels', '501 vessels'),
                [('delivery_pct', 'Shore delivery', '%'), ('mean_aoi_s', 'Mean age of information', 's'),
                 ('true_freshness_pct', 'True-information freshness', '%'), ('awareness_pct', 'Tracker awareness', '%')],
                'Fleet load and shore tracking', args.output / 'load-and-freshness.png')
    paired_plot(data['geometry'], ('low', 'compact', 'spread'), ('101 compact', '501 compact', '501 separated'),
                [('delivery_pct', 'All position reports', '%'),
                 ('delivery_given_overlap_pct', 'Reports with a same-channel overlap', '%')],
                'Delivery from the common 100 Class A vessels', args.output / 'geometry-delivery.png')
    plot_topologies(args.output / 'fleet-topologies.png')
    plot_packet_flow(data['trace'], args.output / 'shore-packet-flow.png')


if __name__ == '__main__':
    main()
