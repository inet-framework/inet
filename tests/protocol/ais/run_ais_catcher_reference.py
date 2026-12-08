#!/usr/bin/env python3
"""Run the pinned AIS-catcher AWGN campaign against the AIS PHY reference."""

import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

import numpy as np
import scipy

from compare_gmsk_observations import EXPECTED_WAVEFORM, compare_observations
from generate_gmsk_reference import ONE_SLOT, frame, waveform


AIS_CATCHER_COMMIT = 'a3cb3bf8f30b462dff58c9b874dd9d932b45406a'
SAMPLE_RATE = 192000
CHANNEL_BANDWIDTH = 25000
SAMPLES_PER_BIT = 20
RAMP = 8
GUARD_SAMPLES = SAMPLE_RATE // 4
TRIALS = 1000
COMMAND = ('-r', 'CF32', 'trial.iq', '-s', '192K', '-c', 'AB', '-m', '2', '-n')


def parse_vdm(line):
    match = re.fullmatch(rb'!([A-Z]{2}VDM,[1-9],[1-9],[0-9]?,[AB],[0-W`-w]+,[0-5])\*([0-9a-fA-F]{2})', line)
    if not match:
        raise ValueError('invalid VDM envelope')
    body, checksum = match.groups()
    xor = 0
    for octet in body:
        xor ^= octet
    if xor != int(checksum, 16):
        raise ValueError('invalid VDM checksum')
    _, count, index, _, channel, armored, fill = body.split(b',')
    if int(index) > int(count) or (index != count and int(fill) != 0):
        raise ValueError('invalid VDM fragment fields')
    bits = ''.join(f'{octet - (48 if octet <= 87 else 56):06b}' for octet in armored)
    padding = int(fill)
    if padding and '1' in bits[-padding:]:
        raise ValueError('nonzero VDM fill bits')
    return channel, count == b'1', bits[:len(bits) - padding]


def observe_output(stdout, wanted_bits=None):
    counts = Counter(correct=0, malformed_vdm=0, unexpected_vdm=0, duplicate_exact=0, false_vdm=0)
    for line in stdout.splitlines():
        if not (line.startswith(b'!') and line[3:7] == b'VDM,'):
            continue
        try:
            channel, single, bits = parse_vdm(line)
        except ValueError:
            counts['malformed_vdm'] += 1
            continue
        if wanted_bits is None:
            counts['false_vdm'] += 1
        elif channel == b'A' and single and bits == wanted_bits:
            if counts['correct']:
                counts['duplicate_exact'] += 1
            counts['correct'] = 1
        else:
            counts['unexpected_vdm'] += 1
    return counts


def reference_channel_snr(signal_power, sample_noise_power):
    return 10 * math.log10(signal_power / (sample_noise_power * CHANNEL_BANDWIDTH / SAMPLE_RATE))


def sample_trial(burst, rng, target_snr=None, noise_only=False):
    # Leave a complete quarter-second guard even when the burst start jitters.
    size = 2 * GUARD_SAMPLES + SAMPLES_PER_BIT - 1 + len(burst)
    phase = rng.uniform(-np.pi, np.pi)
    start = GUARD_SAMPLES + rng.integers(SAMPLES_PER_BIT)
    signal_power = float(np.mean(np.abs(burst[RAMP * SAMPLES_PER_BIT:]) ** 2))
    if target_snr is None:
        samples = np.zeros(size, dtype=complex)
        noise_power = 0.0
    else:
        sigma = math.sqrt(signal_power * SAMPLE_RATE / CHANNEL_BANDWIDTH * 10 ** (-target_snr / 10) / 2)
        samples = sigma * (rng.normal(size=size) + 1j * rng.normal(size=size))
        noise_power = float(np.mean(np.abs(samples) ** 2))
    if not noise_only:
        indices = np.arange(start, start + len(burst))
        samples[indices] += burst * np.exp(1j * (phase - 2 * np.pi * 25000 * indices / SAMPLE_RATE))
    return samples, signal_power, noise_power


def run_campaign(binary, output_dir):
    binary = Path(binary).resolve(strict=True)
    output_dir = Path(output_dir)
    if output_dir.exists() or output_dir.is_symlink():
        raise ValueError('campaign output directory must be new')
    version = subprocess.run([binary, '-h'], capture_output=True, timeout=15)
    banner = (version.stdout + version.stderr).decode('utf-8', errors='replace').partition('\n')[0]
    if not re.search(r'\bv0\.71(?:$|[- ])', banner):
        raise ValueError(f'expected AIS-catcher v0.71, got {banner}')
    encoded = frame(ONE_SLOT)
    burst = waveform(encoded, RAMP, SAMPLES_PER_BIT)
    wanted_bits = ''.join(f'{byte:08b}' for byte in ONE_SLOT)
    with TemporaryDirectory(prefix='.ais-catcher-', dir=output_dir.parent) as temp:
        staging = Path(temp)

        def decode(samples, wanted):
            samples.astype('<c8').tofile(staging / 'trial.iq')
            result = subprocess.run([binary, *COMMAND], cwd=staging, capture_output=True, timeout=15)
            if result.returncode:
                raise ValueError(f'AIS-catcher process failed ({result.returncode}): {result.stderr.decode(errors="replace")}')
            return observe_output(result.stdout, wanted)

        noiseless = decode(sample_trial(burst, np.random.default_rng(98))[0], wanted_bits)
        noise = decode(sample_trial(burst, np.random.default_rng(99), 0, noise_only=True)[0], None)
        if noiseless['correct'] != 1 or noise['false_vdm']:
            raise ValueError('noiseless or noise-only control failed')
        points = []
        records = []
        for nominal_snr, seed in zip((-2, 2, 6), (100, 101, 102)):
            rng = np.random.default_rng(seed)
            counters = Counter()
            signal_sum = 0.0
            noise_sum = 0.0
            for _ in range(TRIALS):
                samples, signal_power, noise_power = sample_trial(burst, rng, nominal_snr)
                signal_sum += signal_power
                noise_sum += noise_power
                counters.update(decode(samples, wanted_bits))
            measured = reference_channel_snr(signal_sum, noise_sum)
            if abs(measured - nominal_snr) > 0.1:
                raise ValueError(f'measured SNR {measured} differs from nominal {nominal_snr}')
            points.append(dict(nominal_snr_db=nominal_snr, measured_snr_db=measured, seed=seed, trials=TRIALS,
                               signal_power=signal_sum / TRIALS, sample_noise_power=noise_sum / TRIALS, counts=counters))
            records.append(dict(id=f'awgn_{nominal_snr:+d}_db', payload_hex=ONE_SLOT.hex(),
                                encoded_bits=len(encoded), ramp_bits=RAMP, trials=TRIALS,
                                correct=counters['correct'], channel_model='awgn', frequency_offset_hz=0,
                                wanted_dbm=-117 + measured, noise_dbm=-117, nominal_snr_db=nominal_snr))
        campaign = dict(
            receiver='AIS-catcher', version=banner, expected_source_commit=AIS_CATCHER_COMMIT,
            binary_sha256=hashlib.sha256(binary.read_bytes()).hexdigest(), invocation=[str(binary), *COMMAND],
            numpy=np.__version__, scipy=scipy.__version__, waveform=EXPECTED_WAVEFORM,
            payload_hex=ONE_SLOT.hex(), sample_rate_hz=SAMPLE_RATE, noise_reference_hz=CHANNEL_BANDWIDTH,
            noise_power_units='normalized complex sample power before receiver filtering',
            controls=dict(noiseless=noiseless, noise_only=noise, seeds=[98, 99]), points=points,
            limitations='Exact channel A VDM output observes payload recovery, with no view of training locks or CRC rejects.')
        result_dir = staging / 'result'
        result_dir.mkdir()
        campaign_bytes = (json.dumps(campaign, indent=2, sort_keys=True) + '\n').encode()
        (result_dir / 'campaign.json').write_bytes(campaign_bytes)
        provenance = dict(
            EXPECTED_WAVEFORM, receiver='AIS-catcher engine v1', tool='AIS-catcher', tool_version='0.71',
            experiment='One isolated Message 1 in synthetic AWGN', trial_set='1000 independent trials per SNR',
            success_definition='At least one exact wanted payload on channel A per trial',
            noise_measurement='Pooled generated complex sample power scaled by 25000/192000 before receiver filtering',
            source_artifact_sha256=hashlib.sha256(campaign_bytes).hexdigest(), seeds=[100, 101, 102],
            sample_rate_hz=SAMPLE_RATE, noise_reference_hz=CHANNEL_BANDWIDTH, normalization='reference_channel')
        experiment = dict(schema_version=1, success_criterion='exact_wanted_payload', provenance=provenance, records=records)
        experiment_path = result_dir / 'experiment.json'
        experiment_path.write_text(json.dumps(experiment, indent=2, sort_keys=True) + '\n', encoding='utf-8')
        compare_observations(experiment_path, result_dir / 'comparison')
        result_dir.replace(output_dir)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--ais-catcher', type=Path, required=True)
    parser.add_argument('--output-dir', type=Path, required=True)
    args = parser.parse_args(argv)
    try:
        run_campaign(args.ais_catcher, args.output_dir)
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        parser.exit(1, f'{parser.prog}: {error}\n')


if __name__ == '__main__':
    main()
