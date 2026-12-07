#!/usr/bin/env python3
# SPDX-License-Identifier: LGPL-3.0-or-later

"""Generate and validate the terrestrial AIS packet receiver's GMSK reference."""

import argparse
from concurrent.futures import ProcessPoolExecutor
import json
import math
from pathlib import Path

import numpy as np
from scipy.ndimage import convolve1d
from scipy.optimize import isotonic_regression


BIT_RATE = 9600
CHANNEL_BANDWIDTH = 25_000
TRAINING_BITS = 24
SAMPLES_PER_BIT = 16
LOCK_THRESHOLD = 0.80
TRANSMIT_BT = 0.4
RECEIVE_BT = 0.5
MODULATION_INDEX = 0.5
BACKGROUND_DBM = -117.0
TRIAL_COUNT = 2500
GRID = [-10.0, -8.0, -6.0, -5.0] + list(np.arange(-4.0, 8.5, 0.5)) + [9.0, 10.0]


def dbm_to_watts(dbm):
    return 10 ** ((dbm - 30) / 10)


def payload_bits(fields):
    bits = ''.join(f'{value:0{width}b}' for width, value in fields)
    assert len(bits) % 8 == 0
    return bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits), 8))


def frame(payload):
    """LSB-first HDLC octets, X.25 FCS, stuffing, and NRZI levels."""
    crc = 0xffff
    for octet in payload:
        crc ^= octet
        for _ in range(8):
            crc = (crc >> 1) ^ (0x8408 if crc & 1 else 0)
    data = payload + (crc ^ 0xffff).to_bytes(2, 'little')
    levels = [i % 2 for i in range(TRAINING_BITS)]
    flag = [0, 1, 1, 1, 1, 1, 1, 0]
    levels.extend(flag)
    consecutive = 0
    for octet in data:
        for bit in range(8):
            value = (octet >> bit) & 1
            levels.append(value)
            consecutive = consecutive + 1 if value else 0
            if consecutive == 5:
                levels.append(0)
                consecutive = 0
    levels.extend(flag)
    return np.bitwise_xor.accumulate(1 - np.asarray(levels, dtype=np.int8))


def message1(mmsi, longitude, latitude, course):
    return payload_bits([(6, 1), (2, 0), (30, mmsi), (4, 0), (8, 0), (10, 87), (1, 1),
                         (28, longitude), (27, latitude), (12, course), (9, course // 10), (6, 12),
                         (2, 0), (3, 0), (1, 0), (19, 0)])


def message5(mmsi, name):
    alphabet = '@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_ !"#$%&\'()*+,-./0123456789:;<=>?'
    def text(width, value):
        return [(6, alphabet.index(letter)) for letter in value.ljust(width, '@')]
    return payload_bits([(6, 5), (2, 0), (30, mmsi), (2, 0), (30, 0)] + text(7, 'CALL') +
                        text(20, name) + [(8, 70), (9, 20), (9, 30), (6, 5), (6, 5), (4, 1),
                        (4, 0), (5, 0), (5, 24), (6, 60), (8, 30)] + text(20, 'HARBOR') + [(1, 0), (1, 0)])


def message18(mmsi):
    return payload_bits([(6, 18), (2, 0), (30, mmsi), (8, 0), (10, 87), (1, 1), (28, 2712345),
                         (27, 31212345), (12, 1080), (9, 108), (6, 12), (2, 0), (1, 1),
                         (1, 0), (1, 0), (1, 0), (1, 1), (1, 0), (1, 0), (1, 0), (19, 0)])


FIT_PAYLOADS = [message1(244010123, 2712345, 31212345, 870), message1(244044444, 2999999, 31111001, 3590),
                message5(244010123, 'NORTH WIND'), message5(244044444, 'SOUTH STAR')]
VALIDATION_PAYLOADS = [(message1(244001001, 2701131, 31211049, 950), 8),
                       (message5(244001002, 'WEST CAPE'), 8), (message18(244001003), 3)]


def gaussian(bt, samples_per_bit):
    sigma = math.sqrt(math.log(2)) * samples_per_bit / (2 * math.pi * bt)
    half_length = math.ceil(4 * sigma)
    kernel = np.exp(-0.5 * (np.arange(-half_length, half_length + 1) / sigma) ** 2)
    return kernel / kernel.sum()


def waveform(levels, ramp, samples_per_bit):
    symbols = np.repeat(2 * levels - 1, samples_per_bit).astype(float)
    padded = np.pad(symbols, 2 * samples_per_bit)
    samples = modulated_samples(padded, samples_per_bit)
    samples = samples[2 * samples_per_bit:2 * samples_per_bit + len(symbols)]
    return np.r_[np.full(ramp * samples_per_bit, samples[0]), samples]


def modulated_samples(symbols, samples_per_bit):
    frequency = convolve1d(symbols, gaussian(TRANSMIT_BT, samples_per_bit), mode='constant')
    phase = np.r_[0.0, np.cumsum(frequency[:-1]) * (math.pi * MODULATION_INDEX / samples_per_bit)]
    return np.exp(1j * phase)


def trellis(samples_per_bit):
    """Four CPM phases, previous bit and current bit, with one bit of lookahead."""
    kernel = gaussian(RECEIVE_BT, samples_per_bit)
    templates = np.empty((16, 2, samples_per_bit), complex)
    incoming = np.empty((16, 2), int)
    for phase in range(4):
        for previous in range(2):
            for current in range(2):
                state = 4 * phase + 2 * previous + current
                for following in range(2):
                    levels = np.asarray([0, 0, 2 * previous - 1, 2 * current - 1, 2 * following - 1, 0, 0])
                    shape = modulated_samples(np.repeat(levels, samples_per_bit).astype(float), samples_per_bit)
                    filtered = convolve1d(shape, kernel, mode='constant')
                    templates[state, following] = (1j ** phase) * filtered[3 * samples_per_bit:4 * samples_per_bit]
                    successor = 4 * ((phase + 2 * previous - 1) % 4) + 2 * current + following
                    incoming[successor, previous] = 2 * state + following
    return templates.reshape(32, samples_per_bit), incoming


def decode(samples, levels, bank, incoming):
    count, length, samples_per_bit = samples.shape
    metrics = (samples @ bank.conj().T).real
    row = np.arange(count)
    history = np.empty((length, count, 16), bool)
    path = np.full((count, 16), -np.inf)
    initial_phase = int(np.sum(2 * levels[:TRAINING_BITS - 1] - 1)) % 4
    previous = int(levels[TRAINING_BITS - 1])
    initial_state = 4 * initial_phase + 2 * previous
    path[:, initial_state:initial_state + 2] = 0
    rows = row[:, None]
    states = np.arange(16)
    for k in range(length):
        scores = path[:, incoming // 2] + metrics[:, k, incoming]
        history[k] = scores[:, :, 1] > scores[:, :, 0]
        path = scores[rows, states, history[k].astype(int)]
    best = path.argmax(axis=1)
    result = np.empty((count, length), bool)
    for k in reversed(range(length)):
        result[:, k] = (best // 2) % 2
        best = incoming[best, history[k, row, best].astype(int)] // 2
    return result


def trials(payload, ramp, snr_db, trial_count, seed, interferer=None, samples_per_bit=SAMPLES_PER_BIT, noise_only=False):
    """Interferer tuple contains payload, ramp, offset in bits, and wanted/interferer dB."""
    levels = frame(payload)
    signal = waveform(levels, ramp, samples_per_bit)
    kernel = gaussian(RECEIVE_BT, samples_per_bit)
    other, offset, other_amplitude = None, 0, 0.0
    if interferer is not None:
        other_payload, other_ramp, offset_bits, ratio_db = interferer
        other = waveform(frame(other_payload), other_ramp, samples_per_bit)
        offset = round(offset_bits * samples_per_bit)
        other_amplitude = 10 ** (-ratio_db / 20)
    start = max(0, -offset) + 4 * samples_per_bit
    width = start + max(len(signal), 0 if other is None else offset + len(other)) + 6 * samples_per_bit
    wanted_index = start + np.arange(len(signal))
    candidate_starts = start + ramp * samples_per_bit + np.arange(samples_per_bit)
    training_width = (TRAINING_BITS - 2) * samples_per_bit
    training_offsets = candidate_starts[:, None] + np.arange(training_width)
    reference = convolve1d(signal, kernel, mode='constant')[ramp * samples_per_bit:ramp * samples_per_bit + training_width]
    data_offsets = np.arange(TRAINING_BITS * samples_per_bit, len(levels) * samples_per_bit)
    bank, incoming = trellis(samples_per_bit)
    rng = np.random.default_rng(seed)
    quadrature_std = math.sqrt(BIT_RATE * samples_per_bit / CHANNEL_BANDWIDTH * 10 ** (-snr_db / 10) / 2)
    acquisitions = successes = 0
    for first in range(0, trial_count, 128):
        count = min(128, trial_count - first)
        row = np.arange(count)[:, None]
        phase = rng.uniform(-math.pi, math.pi, count)
        jitter = rng.integers(samples_per_bit, size=count)
        received = quadrature_std * (rng.normal(size=(count, width)) + 1j * rng.normal(size=(count, width)))
        if not noise_only:
            received[row, wanted_index + jitter[:, None]] += np.exp(1j * phase[:, None]) * signal
        if other is not None:
            other_index = start + offset + np.arange(len(other))
            other_phase = rng.uniform(-math.pi, math.pi, count)
            received[row, other_index + jitter[:, None]] += other_amplitude * np.exp(1j * other_phase[:, None]) * other
        filtered = convolve1d(received, kernel, axis=1, mode='constant')
        training_samples = filtered[:, training_offsets]
        correlation = np.einsum('ijk,k->ij', training_samples, reference.conj())
        energy = np.linalg.norm(training_samples, axis=2) * np.linalg.norm(reference)
        score = np.divide(abs(correlation), energy, out=np.zeros_like(energy), where=energy > 0)
        best = score.argmax(axis=1)
        locked = score[row[:, 0], best] >= LOCK_THRESHOLD
        if noise_only:
            acquisitions += np.count_nonzero(locked)
            continue
        acquired = locked & (np.abs(best - jitter) <= samples_per_bit / 2)
        acquisitions += np.count_nonzero(acquired)
        if np.any(acquired):
            data_indices = candidate_starts[best[acquired], None] + data_offsets
            data = filtered[np.flatnonzero(acquired)[:, None], data_indices]
            data *= np.exp(-1j * np.angle(correlation[row[:, 0], best][acquired]))[:, None]
            decisions = decode(data.reshape(len(data), -1, samples_per_bit), levels, bank, incoming)
            successes += np.count_nonzero(np.all(decisions == levels[TRAINING_BITS:], axis=1))
    return int(acquisitions), int(successes)


def observation(job):
    payload, ramp, snr, seed, interferer = job
    acquired, correct = trials(payload, ramp, snr, TRIAL_COUNT, seed, interferer)
    return dict(payload=payload.hex(), encoded_bits=len(frame(payload)), ramp=ramp,
                snr_db=float(snr), trials=TRIAL_COUNT, seed=seed, acquired=acquired, correct=correct)


def wilson(successes, count):
    probability = successes / count
    z = 1.959963984540054
    denominator = 1 + z * z / count
    center = (probability + z * z / (2 * count)) / denominator
    half_width = z * math.sqrt(probability * (1 - probability) / count + z * z / (4 * count * count)) / denominator
    return max(0, center - half_width), min(1, center + half_width)


def fit_tables(observations):
    acquisition = []
    losses = []
    for snr_db in GRID:
        rows = [item for item in observations if item['snr_db'] == snr_db]
        acquired = sum(row['acquired'] for row in rows)
        acquisition.append(acquired / sum(row['trials'] for row in rows))
        if acquired < 40:
            continue
        # Binomial likelihood with success probability exp(-bits * loss). Half
        # counts keep the fit finite when all trials at a knot have one outcome.
        low, high = 0.0, 1.0
        for _ in range(45):
            loss = (low + high) / 2
            slope = sum((row['encoded_bits'] - TRAINING_BITS) *
                        ((row['acquired'] - row['correct'] + 0.5) /
                         math.expm1((row['encoded_bits'] - TRAINING_BITS) * loss) - (row['correct'] + 0.5))
                        for row in rows)
            if slope > 0:
                low = loss
            else:
                high = loss
        losses.append((snr_db, (low + high) / 2, acquired))
    acquisition = isotonic_regression(acquisition).x
    loss_snr, loss_values, weights = zip(*losses)
    loss_values = isotonic_regression(loss_values, weights=weights, increasing=False).x
    # Exact endpoints avoid draws at both ends of the validated operating range.
    low_rows = [item for item in observations if item['snr_db'] == GRID[0]]
    high_rows = [item for item in observations if item['snr_db'] == GRID[-1]]
    assert wilson(sum(row['acquired'] for row in low_rows), sum(row['trials'] for row in low_rows))[1] <= 0.01
    assert wilson(sum(row['trials'] - row['correct'] for row in high_rows), sum(row['trials'] for row in high_rows))[1] <= 0.01
    acquisition[0], acquisition[-1], loss_values[-1] = 0, 1, 0
    return dict(acquisition=list(zip(GRID, acquisition.tolist())), loss=list(zip(loss_snr, loss_values.tolist())), receiver_noise_w=0.0)


def prediction(tables, payload, ramp, wanted_dbm, noise_dbm, interferer=None):
    ax, ay = zip(*tables['acquisition'])
    lx, ly = zip(*tables['loss'])
    bit_count = len(frame(payload))
    start, end = ramp, ramp + bit_count
    training_end = start + TRAINING_BITS
    begin_interference = end_interference = end
    interference_watts = 0.0
    if interferer is not None:
        other, other_ramp, begin_interference, ci_db = interferer
        end_interference = begin_interference + other_ramp + len(frame(other))
        interference_watts = dbm_to_watts(wanted_dbm - ci_db)
    boundaries = sorted({start, training_end, end, max(start, min(end, begin_interference)),
                         max(start, min(end, end_interference))})
    training_snr, loss = math.inf, 0.0
    for left, right in zip(boundaries, boundaries[1:]):
        denominator = dbm_to_watts(noise_dbm) + tables['receiver_noise_w']
        if begin_interference <= left < end_interference:
            denominator += interference_watts
        snr = 10 * math.log10(dbm_to_watts(wanted_dbm) / denominator)
        if left < training_end:
            training_snr = min(training_snr, snr)
        else:
            loss += (right - left) * np.interp(snr, lx, ly)
    return float(1 - np.interp(training_snr, ax, ay, left=0) * math.exp(-loss))


def crossing(snr, per, target):
    monotone = isotonic_regression(per, increasing=False).x
    assert monotone[-1] < target < monotone[0], (target, monotone)
    return float(np.interp(target, monotone[::-1], snr[::-1]))


def write_header(path, tables):
    def knots(name, values):
        body = ''.join(f'    {{{x:.17g}, {y:.17g}}},\n' for x, y in values)
        return f'inline constexpr Knot {name}[] = {{\n{body}}};\n'
    path.write_text('// SPDX-License-Identifier: LGPL-3.0-or-later\n\n'
                    '// Generated by tests/protocol/ais/generate_gmsk_reference.py.\n\n'
                    '#ifndef __INET_AISGMSKDATA_H\n#define __INET_AISGMSKDATA_H\n\n'
                    'namespace inet::physicallayer::aisgmsk {\n\n'
                    'struct Knot { double snirDb; double value; };\n\n' +
                    f"inline constexpr double receiverNoiseWatts = {tables['receiver_noise_w']:.17g};\n\n" +
                    knots('acquisition', tables['acquisition']) + '\n' + knots('lossPerBit', tables['loss']) +
                    '\n} // namespace inet::physicallayer::aisgmsk\n\n#endif\n')


def generate(jobs):
    fit_jobs = [(payload, 8, snr, 1000 + k, None)
                for k, (payload, snr) in enumerate((p, s) for p in FIT_PAYLOADS for s in GRID)]
    validation_grid = list(np.arange(-1.0, 7.5, 0.5))
    validation_jobs = [(payload, ramp, snr, 2000 + k, None)
                       for k, (payload, ramp, snr) in enumerate((p, r, s) for p, r in VALIDATION_PAYLOADS for s in validation_grid)]
    one, two, _ = [item[0] for item in VALIDATION_PAYLOADS]
    scenarios = [
        ('sensitivity', one, -107.0, None),
        ('full_overlap', one, -101.0, (two, 8, -8, 10)),
        ('short_overlap', two, -101.0, (one, 8, 56, 6)),
        ('long_overlap', two, -101.0, (FIT_PAYLOADS[-1], 8, 56, 6)),
        ('training_overlap', one, -113.0, (two, 8, 4, -2)),
    ]
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        fit = list(pool.map(observation, fit_jobs))
        tables = fit_tables(fit)
        print('Finished fitting AWGN reference', flush=True)
        validation = list(pool.map(observation, validation_jobs))
        cases = list(pool.map(observation, [(payload, 8, wanted - BACKGROUND_DBM, 3000 + k, other)
                                             for k, (_, payload, wanted, other) in enumerate(scenarios)]))
    holdout_crossings = []
    for payload, ramp in VALIDATION_PAYLOADS:
        rows = [row for row in validation if row['payload'] == payload.hex()]
        observed = [1 - row['correct'] / row['trials'] for row in rows]
        expected = [prediction(tables, payload, ramp, BACKGROUND_DBM + snr, BACKGROUND_DBM) for snr in validation_grid]
        holdout_crossings.append(dict(payload=payload.hex(), crossings=[dict(
            per=p, reference_db=crossing(validation_grid, observed, p), model_db=crossing(validation_grid, expected, p))
            for p in (0.1, 0.2, 0.5, 0.9)]))
    for row, (name, payload, wanted, other) in zip(cases, scenarios):
        row.update(name=name, wanted_dbm=wanted, noise_dbm=BACKGROUND_DBM,
                   model_per=prediction(tables, payload, 8, wanted, BACKGROUND_DBM, other),
                   wilson_per=wilson(row['trials'] - row['correct'], row['trials']))
        if other is not None:
            row.update(interferer=other[0].hex(), interferer_ramp=other[1], offset_bits=other[2], ci_db=other[3])
    false_locks, _ = trials(one, 8, 0, TRIAL_COUNT, 4000, noise_only=True)
    # Check what happens if the nominal sensitivity limit is used as an exact
    # anchor. Keep this trial separate from fitting and the model holdouts.
    anchor_snr = next(item['reference_db'] for item in holdout_crossings[0]['crossings'] if item['per'] == 0.2)
    anchored_noise_dbm = -107 - anchor_snr
    _, payload, wanted, other = scenarios[1]
    anchor = observation((payload, 8, wanted - anchored_noise_dbm, 4500, other))
    anchor.update(wanted_dbm=wanted, equivalent_noise_dbm=anchored_noise_dbm, interferer=other[0].hex(),
                  interferer_ramp=other[1], offset_bits=other[2], ci_db=other[3],
                  model_per=prediction(tables, payload, 8, wanted, anchored_noise_dbm, other))
    return dict(bits_per_second=BIT_RATE, samples_per_bit=SAMPLES_PER_BIT, channel_bandwidth_hz=CHANNEL_BANDWIDTH,
                transmit_bt=TRANSMIT_BT, receive_bt=RECEIVE_BT, modulation_index=MODULATION_INDEX, threshold=LOCK_THRESHOLD,
                noise_only=dict(trials=TRIAL_COUNT, false_locks=false_locks, seed=4000), tables=tables, fit=fit,
                isolated_holdout=validation, isolated_crossings=holdout_crossings, scenarios=cases,
                sensitivity_anchor_diagnostic=anchor)


def validate(report):
    failures = []
    for item in report['isolated_holdout'] + report['scenarios']:
        low, high = wilson(item['trials'] - item['correct'], item['trials'])
        if (high - low) / 2 > 0.02:
            failures.append(f"Seed {item['seed']}: Wilson half-width exceeds 0.02")
    for frame_result in report['isolated_crossings']:
        for item in frame_result['crossings']:
            if abs(item['model_db'] - item['reference_db']) > 1:
                failures.append(f"{frame_result['payload']} at PER {item['per']}: {item['model_db']} vs {item['reference_db']} dB")
    for item in report['scenarios']:
        observed = 1 - item['correct'] / item['trials']
        print(f"{item['name']}: waveform PER {observed:.4f}, model PER {item['model_per']:.4f}")
        if abs(observed - item['model_per']) > 0.05:
            failures.append(f"{item['name']}: absolute error exceeds 0.05")
        if item['name'] in ('sensitivity', 'full_overlap') and max(observed, item['model_per']) > 0.20:
            failures.append(f"{item['name']}: reference or model PER exceeds 0.20")
    anchor = report['sensitivity_anchor_diagnostic']
    print(f"Exact sensitivity anchor: total noise {anchor['equivalent_noise_dbm']:.3f} dBm, "
          f"full overlap waveform PER {1 - anchor['correct'] / anchor['trials']:.4f}, model PER {anchor['model_per']:.4f}")
    return failures


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=int, default=1)
    parser.add_argument('--manifest', type=Path, default=Path(__file__).with_name('gmsk-reference.json'))
    parser.add_argument('--header', type=Path, help='Write installed C++ table after validation succeeds')
    parser.add_argument('--reuse', action='store_true', help='Validate a saved reference and regenerate only the header')
    args = parser.parse_args()
    if args.reuse:
        report = json.loads(args.manifest.read_text())
    else:
        report = generate(args.jobs)
        args.manifest.write_text(json.dumps(report, indent=2) + '\n')
    failures = validate(report)
    if failures:
        raise SystemExit('\n'.join(failures))
    if args.header:
        write_header(args.header, report['tables'])


if __name__ == '__main__':
    main()
