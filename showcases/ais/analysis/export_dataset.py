#!/usr/bin/env python3
"""Export an AIS observation run as versioned CSV tables."""

import argparse
import csv
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from measurements import associate, read_run


TABLES = {
    'STATION': ('stations.csv', 'module_id module_path mmsi profile is_source is_receiver'),
    'ADMISSION': ('admissions.csv', 'source_module_id mmsi message_id frequency_hz tick'),
    'TX': ('transmissions.csv', 'transmission_id source_module_id transmitter_radio_id frequency_hz start_tick end_tick'),
    'RX': ('receptions.csv', 'transmission_id receiver_module_id receiver_radio_id arrival_start_tick arrival_end_tick phy_success desired_power_w'),
    'DELIVERY': ('deliveries.csv', 'receiver_module_id mmsi message_id indicated_frequency_hz arrival_start_tick arrival_end_tick delivery_tick latitude_ais longitude_ais sog_ais cog_ais'),
    'ARRIVAL': ('arrivals.csv', 'transmission_id receiver_module_id frequency_hz arrival_start_tick arrival_end_tick'),
    'TRACK': ('tracking.csv', 'receiver_module_id source_module_id sample_tick status reception_age_ticks observed_lat_deg observed_lon_deg predicted_lat_deg predicted_lon_deg'),
}


def project_dataset(input_path, *, position_associations=False, configuration=None, seed=None, revision=None):
    """Return the manifest and CSV-ready projection from a complete source file."""
    input_path = Path(input_path)
    run = read_run(input_path)
    records = {filename: (fields, run.records[kind]) for kind, (filename, fields) in TABLES.items()}
    if position_associations:
        try:
            enriched, matched = associate(run)
        except ValueError as error:
            raise ValueError(f'{error}. Retry without --position-associations for the raw tables') from error
        indices = {
            kind: {id(record): index for index, record in enumerate(run.records[kind])}
            for kind in ('DELIVERY', 'ADMISSION', 'TX')
        }
        rows = []
        for (_, transmission_id, receiver_id), delivery in sorted(matched.items()):
            transmission, admission = enriched[run.id, transmission_id]
            rows.append((transmission_id, receiver_id, indices['DELIVERY'][id(delivery)],
                         indices['ADMISSION'][id(admission)], indices['TX'][id(transmission)]))
        records['position_associations.csv'] = (
            'transmission_id receiver_module_id delivery_record_index admission_record_index transmission_record_index', rows)
    tables = {
        filename: (('run_id', 'record_index', *fields.split()),
                   [(run.id, str(index), *('' if value is None else str(value) for value in record))
                    for index, record in enumerate(rows)])
        for filename, (fields, rows) in records.items()
    }
    digest = hashlib.sha256()
    with input_path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    manifest = dict(
        export_schema_version=1, source_observation_schema_version=1, run_id=run.id,
        time_scale_exponent=run.scale, first_tick=run.start, last_tick=run.end, complete=True,
        sources=run.sources, receivers=run.receivers, record_arrivals=run.record_arrivals,
        tracker_sample_interval_ticks=run.tracker_sample_interval, tracking_sources=run.tracking_sources,
        source_path=str(input_path.resolve()), source_sha256=digest.hexdigest(), position_associations=position_associations,
        row_counts={filename: len(rows) for filename, (_, rows) in tables.items()},
    )
    manifest.update({key: value for key, value in dict(configuration=configuration, seed=seed, revision=revision).items()
                     if value is not None})
    return manifest, tables


def export_dataset(input_path, output_dir, **options):
    manifest, tables = project_dataset(input_path, **options)
    output_dir = Path(output_dir)
    if output_dir.is_symlink() or output_dir.exists() and (not output_dir.is_dir() or any(output_dir.iterdir())):
        raise ValueError(f'{output_dir}: destination must be new or an empty directory')
    with TemporaryDirectory(prefix='.ais-dataset-', dir=output_dir.parent) as temp:
        staging = Path(temp) / 'dataset'
        staging.mkdir()
        for filename, (header, rows) in tables.items():
            with (staging / filename).open('w', encoding='utf-8', newline='') as stream:
                writer = csv.writer(stream, lineterminator='\r\n')
                writer.writerow(header)
                writer.writerows(rows)
        (staging / 'manifest.json').write_text(json.dumps(manifest, indent=2, sort_keys=True) + '\n', encoding='utf-8')
        staging.replace(output_dir)
    return manifest


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--input', required=True, type=Path)
    parser.add_argument('--output-dir', required=True, type=Path)
    parser.add_argument('--position-associations', action='store_true')
    parser.add_argument('--configuration')
    parser.add_argument('--seed', type=int)
    parser.add_argument('--revision')
    args = parser.parse_args(argv)
    try:
        export_dataset(args.input, args.output_dir, position_associations=args.position_associations,
                       configuration=args.configuration, seed=args.seed, revision=args.revision)
    except (OSError, ValueError, csv.Error) as error:
        parser.exit(1, f'{parser.prog}: {error}\n')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
