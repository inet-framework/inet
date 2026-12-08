#!/usr/bin/env python3
"""Compare external packet recovery observations with the bundled AIS PHY model."""

import argparse
import csv
import hashlib
import json
import math
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

from generate_gmsk_reference import TRAINING_BITS, dbm_to_watts, frame, prediction, scenario_interferer, wilson


MODEL_MANIFEST = Path(__file__).with_name('gmsk-reference.json')
FIELDS = ('id', 'trials', 'correct', 'observed_failure_rate', 'wilson95_lower', 'wilson95_upper', 'model_per',
          'observed_minus_model_per', 'prediction_domain', 'reference_interference_scenario', 'reason')
EXPECTED_WAVEFORM = dict(waveform='ais_m1371', modulation='gmsk', bits_per_second=9600,
                         transmit_bt=0.4, modulation_index=0.5, training_bits=TRAINING_BITS)
SUCCESS_CRITERIA = {'exact_wanted_payload', 'training_lock', 'any_decoded_report', 'other'}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def nonblank(value):
    return isinstance(value, str) and bool(value.strip())


def integer(value, minimum=0):
    return type(value) is int and value >= minimum


def finite(value):
    return type(value) in (float, int) and math.isfinite(value)


def payload_bytes(value):
    require(isinstance(value, str) and re.fullmatch(r'(?:[0-9a-fA-F]{2})+', value),
            'payload_hex must contain full hexadecimal octets')
    return bytes.fromhex(value)


def validate_provenance(data):
    require(isinstance(data, dict), 'provenance must be an object')
    for key in ('receiver', 'tool', 'tool_version', 'experiment', 'trial_set', 'success_definition',
                'noise_measurement', 'waveform', 'modulation'):
        require(nonblank(data.get(key)), f'provenance.{key} must be a nonblank string')
    digest = data['source_artifact_sha256']
    require(isinstance(digest, str) and re.fullmatch(r'[0-9a-f]{64}', digest), 'invalid source_artifact_sha256')
    require(isinstance(data['seeds'], list) and all(integer(seed) for seed in data['seeds']), 'invalid seeds')
    for key in ('bits_per_second', 'training_bits'):
        require(integer(data.get(key), 1), f'{key} must be a positive integer')
    for key in ('transmit_bt', 'modulation_index', 'sample_rate_hz'):
        value = data[key]
        require((key == 'sample_rate_hz' and value is None) or (finite(value) and value > 0),
                f'{key} must be positive and finite')
    normalization = data['normalization']
    reference = data['noise_reference_hz']
    require((normalization == 'reference_channel' and finite(reference) and reference == 25000)
            or (normalization == 'unknown' and reference is None), 'invalid noise normalization or reference bandwidth')


def parse_record(record):
    require(isinstance(record, dict), 'record must be an object')
    require(nonblank(record.get('id')), 'id must be a nonblank string')
    payload = payload_bytes(record['payload_hex'])
    for key, minimum in (('encoded_bits', 1), ('trials', 1), ('ramp_bits', 0), ('correct', 0)):
        require(integer(record.get(key), minimum), f'invalid {key}')
    require(record['correct'] <= record['trials'], 'correct exceeds trials')
    require(finite(record.get('frequency_offset_hz')), 'invalid frequency_offset_hz')
    require(record.get('channel_model') in ('awgn', 'other', 'unknown'), 'invalid channel_model')
    for key in ('wanted_dbm', 'noise_dbm'):
        require(record[key] is None or finite(record[key]), f'invalid {key}')
    if 'nominal_snr_db' in record:
        require(finite(record['nominal_snr_db']), 'invalid nominal_snr_db')
    interferer = None
    if 'interferer' in record:
        item = record['interferer']
        require(isinstance(item, dict), 'interferer must be an object')
        require(integer(item.get('ramp_bits')) and type(item.get('offset_bits')) is int
                and finite(item.get('ci_db')), 'invalid interferer ramp, offset or ci_db')
        interferer = (payload_bytes(item['payload_hex']), item['ramp_bits'], item['offset_bits'], item['ci_db'])
    return payload, interferer


def model_grid_status(tables, encoded_bits, ramp, wanted_dbm, noise_dbm, interferer):
    """Classify the same evaluated time intervals as the reference predictor."""
    end = ramp + encoded_bits
    training_end = ramp + TRAINING_BITS
    boundaries = {ramp, training_end, end}
    interference_watts = 0.0
    begin_overlap = end_overlap = end
    if interferer is not None:
        other, other_ramp, offset, ci_db = interferer
        begin_overlap = max(ramp, offset)
        end_overlap = min(end, offset + other_ramp + len(frame(other)))
        if begin_overlap < end_overlap:
            boundaries.update((begin_overlap, end_overlap))
            interference_watts = dbm_to_watts(wanted_dbm - ci_db)
            require(math.isfinite(interference_watts) and interference_watts > 0, 'unrepresentable interference power')
        else:
            interferer = None
    wanted = dbm_to_watts(wanted_dbm)
    noise = dbm_to_watts(noise_dbm)
    require(math.isfinite(wanted) and wanted > 0 and math.isfinite(noise) and noise > 0, 'unrepresentable power')
    training = math.inf
    post_training = []
    for left in sorted(boundaries)[:-1]:
        denominator = noise + tables['receiver_noise_w']
        if begin_overlap <= left < end_overlap:
            denominator += interference_watts
        require(math.isfinite(denominator) and denominator > 0, 'unrepresentable denominator')
        ratio = wanted / denominator
        require(math.isfinite(ratio) and ratio > 0, 'unrepresentable power ratio')
        snir = 10 * math.log10(ratio)
        if left < training_end:
            training = min(training, snir)
        else:
            post_training.append(snir)
    acquisition, loss = tables['acquisition'], tables['loss']
    in_grid = (acquisition[0][0] <= training <= acquisition[-1][0]
               and all(loss[0][0] <= value <= loss[-1][0] for value in post_training))
    return in_grid, interferer


def compare_row(record, criterion, provenance, reference, payload, interferer):
    errors = record['trials'] - record['correct']
    observed = errors / record['trials']
    low, high = wilson(errors, record['trials'])
    row = dict(id=record['id'], trials=record['trials'], correct=record['correct'],
               observed_failure_rate=observed, wilson95_lower=low, wilson95_upper=high,
               model_per=None, observed_minus_model_per=None, prediction_domain='unsupported_model',
               reference_interference_scenario=None, reason='')
    wanted_dbm, noise_dbm = record['wanted_dbm'], record['noise_dbm']
    if criterion != 'exact_wanted_payload':
        row['reason'] = 'incompatible_success_criterion'
    elif interferer is not None and payload == interferer[0]:
        row['reason'] = 'ambiguous_payload_attribution'
    elif any(provenance[key] != value for key, value in EXPECTED_WAVEFORM.items()):
        row['reason'] = 'incompatible_waveform'
    elif record['channel_model'] != 'awgn' or record['frequency_offset_hz'] != 0:
        row['reason'] = 'incompatible_channel'
    elif provenance['normalization'] != 'reference_channel' or wanted_dbm is None or noise_dbm is None:
        row['reason'] = 'unavailable_reference_power'
    else:
        encoded = len(frame(payload))
        require(encoded == record['encoded_bits'], 'encoded_bits disagrees with reference framing')
        if (not 56 <= 8 * len(payload) <= 1008 or encoded < 112
                or encoded > 512 and (payload[0] >> 2 != 8 or encoded > 1252)):
            row['reason'] = 'unsupported_ais_frame_size'
            return row
        in_grid, effective = model_grid_status(reference['tables'], encoded, record['ramp_bits'],
                                                wanted_dbm, noise_dbm, interferer)
        if not in_grid and effective is None:
            row['reason'] = 'isolated_outside_grid'
            return row
        model = prediction(reference['tables'], payload, record['ramp_bits'], wanted_dbm, noise_dbm, effective)
        if effective is not None:
            row['reference_interference_scenario'] = int(any(
                (bytes.fromhex(case['payload']), case['ramp'], case['wanted_dbm'], case['noise_dbm'],
                 scenario_interferer(case)) == (payload, record['ramp_bits'], wanted_dbm, noise_dbm, effective)
                for case in reference['scenarios']))
        row.update(model_per=model, observed_minus_model_per=observed-model,
                   prediction_domain='in_grid' if in_grid else 'overlap_endpoint_possible')
    return row


def compare_observations(input_path, output_dir, threshold=None):
    if threshold is not None:
        require(finite(threshold) and 0 <= threshold <= 1, 'threshold must be in [0,1]')
    raw = Path(input_path).read_bytes()
    model_raw = MODEL_MANIFEST.read_bytes()
    experiment, reference = json.loads(raw), json.loads(model_raw)
    require(isinstance(experiment, dict) and type(experiment.get('schema_version')) is int
            and experiment['schema_version'] == 1, 'expected experiment schema version 1')
    criterion = experiment['success_criterion']
    require(isinstance(criterion, str) and criterion in SUCCESS_CRITERIA, 'invalid success_criterion')
    provenance, records = experiment['provenance'], experiment['records']
    validate_provenance(provenance)
    require(isinstance(records, list) and records, 'records must be a nonempty array')
    rows, seen = [], set()
    for index, record in enumerate(records, 1):
        label = record.get('id', index) if isinstance(record, dict) else index
        try:
            payload, interferer = parse_record(record)
            require(record['id'] not in seen, 'duplicate id')
            seen.add(record['id'])
            rows.append(compare_row(record, criterion, provenance, reference, payload, interferer))
        except (ValueError, KeyError, OverflowError) as error:
            raise ValueError(f'record {label}: {error}') from error
    manifest = dict(schema_version=1, provenance={**provenance, 'success_criterion': criterion},
                    source_sha256=hashlib.sha256(raw).hexdigest(),
                    model_manifest_sha256=hashlib.sha256(model_raw).hexdigest(),
                    row_count=len(rows), confidence_level=0.95)
    if threshold is not None:
        manifest['max_absolute_per_error'] = threshold
    output_dir = Path(output_dir)
    require(not output_dir.exists() and not output_dir.is_symlink(), 'output directory must be new')
    with TemporaryDirectory(prefix='.gmsk-comparison-', dir=output_dir.parent) as temp:
        staging = Path(temp) / 'comparison'
        staging.mkdir()
        with (staging / 'comparison.csv').open('w', encoding='utf-8', newline='') as stream:
            writer = csv.DictWriter(stream, FIELDS)
            writer.writeheader()
            writer.writerows(rows)
        (staging / 'manifest.json').write_text(json.dumps(manifest, indent=2, sort_keys=True) + '\n', encoding='utf-8')
        staging.replace(output_dir)
    if threshold is not None:
        eligible = [row for row in rows if row['prediction_domain'] == 'in_grid']
        if not eligible:
            print('No in-grid comparisons are eligible for the threshold.', file=sys.stderr)
            return 1
        for row in eligible:
            if abs(row['observed_minus_model_per']) > threshold:
                print(f"{row['id']}: absolute PER difference exceeds {threshold}", file=sys.stderr)
                return 1
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--input', required=True, type=Path)
    parser.add_argument('--output-dir', required=True, type=Path)
    parser.add_argument('--max-absolute-per-error', type=float)
    args = parser.parse_args(argv)
    try:
        return compare_observations(args.input, args.output_dir, args.max_absolute_per_error)
    except (OSError, KeyError, ValueError, OverflowError) as error:
        parser.exit(1, f'{parser.prog}: {error}\n')


if __name__ == '__main__':
    raise SystemExit(main())
