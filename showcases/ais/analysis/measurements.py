"""Read version 1 AIS observations. Times are integer simulation ticks."""

from bisect import bisect_left, bisect_right
import csv
from collections import defaultdict
from dataclasses import dataclass
from fractions import Fraction
import os
from typing import NamedTuple


POSITION_MESSAGES = {1, 2, 3, 18}


class Station(NamedTuple):
    station: int
    path: str
    mmsi: int
    profile: str
    source: int
    receiver: int


class Admission(NamedTuple):
    station: int
    mmsi: int
    message: int
    frequency: int
    time: int


class Transmission(NamedTuple):
    id: int
    station: int
    radio: int
    frequency: int
    start: int
    end: int


class Reception(NamedTuple):
    transmission: int
    station: int
    radio: int
    start: int
    end: int
    success: int
    power: float


def optional_int(value):
    return int(value) if value else None


def optional_float(value):
    return float(value) if value else None


class Delivery(NamedTuple):
    station: int
    mmsi: int
    message: int
    frequency: int
    start: int
    end: int
    time: int
    latitude: int | None
    longitude: int | None
    speed: int | None
    course: int | None


class Arrival(NamedTuple):
    transmission: int
    station: int
    frequency: int
    start: int | None
    end: int | None


class Track(NamedTuple):
    receiver: int
    source: int
    time: int
    status: int
    age: int | None
    latitude: float | None
    longitude: float | None
    prediction_latitude: float | None
    prediction_longitude: float | None


RECORD_TYPES = {
    'STATION': Station, 'ADMISSION': Admission, 'TX': Transmission,
    'RX': Reception, 'DELIVERY': Delivery, 'ARRIVAL': Arrival, 'TRACK': Track,
}
OPTIONAL_CONVERTERS = {int | None: optional_int, float | None: optional_float}


@dataclass(frozen=True)
class Run:
    id: str
    scale: int
    start: int
    end: int
    sources: str
    receivers: str
    record_arrivals: bool
    records: dict
    tracker_sample_interval: int = 0
    tracking_sources: str = ''


def read_run(path):
    with open(path, 'rb') as raw:
        if raw.seek(0, os.SEEK_END) == 0:
            raise ValueError(f'{path}: empty observation file')
        raw.seek(-1, os.SEEK_END)
        if raw.read(1) != b'\n':
            raise ValueError(f'{path}: unterminated observation record')
    with open(path, newline='', encoding='utf-8') as stream:
        rows = csv.reader(stream, strict=True)
        header = next(rows, [])
        if len(header) != 10 or header[:2] != ['RUN', '1']:
            raise ValueError(f'{path}: expected a version 1 RUN record')
        _, _, run_id, scale, start, sources, receivers, record_arrivals, sample_interval, tracking_sources = header
        tables = {kind: [] for kind in RECORD_TYPES}
        end = None
        for kind, *fields in rows:
            if end is not None:
                raise ValueError(f'{path}: data after COMPLETE record')
            if kind == 'COMPLETE' and len(fields) == 1:
                end = int(fields[0])
                continue
            record = RECORD_TYPES.get(kind)
            if record is None or len(fields) != len(record._fields):
                raise ValueError(f'{path}:{rows.line_num}: invalid {kind} record')
            tables[kind].append(record(*(OPTIONAL_CONVERTERS.get(field_type, field_type)(value)
                                         for field_type, value in zip(record.__annotations__.values(), fields))))
        if end is None or end < int(start):
            raise ValueError(f'{path}: incomplete observation window')
        return Run(run_id, int(scale), int(start), end, sources, receivers,
                   bool(int(record_arrivals)), tables, int(sample_interval), tracking_sources)


def unique_index(records, key, label):
    index = {}
    for record in records:
        identity = key(record)
        if identity in index:
            raise ValueError(f'duplicate or ambiguous {label}: {identity}')
        index[identity] = record
    return index


def associate(run):
    """Return enriched TX and exact position delivery indexes for one run.

    Keys include the run ID. A delivery's indicated frequency is diagnostic.
    """
    admissions = unique_index(run.records['ADMISSION'],
                              lambda a: (a.station, a.frequency, a.time), 'admission')
    tx_by_id = unique_index(run.records['TX'], lambda t: t.id, 'transmission')
    unique_index(tx_by_id.values(), lambda t: (t.station, t.frequency, t.start), 'RF start')
    enriched = {}
    for tx in tx_by_id.values():
        key = tx.station, tx.frequency, tx.start
        if key not in admissions:
            raise ValueError(f'transmission {tx.id} without exact admission {key}')
        enriched[run.id, tx.id] = tx, admissions.pop(key)
    if admissions:
        raise ValueError('admission without exact RF start')

    candidates = {}
    receptions = unique_index(run.records['RX'], lambda r: (r.transmission, r.radio), 'reception')
    for rx in receptions.values():
        key = run.id, rx.transmission
        if rx.success and key in enriched:
            _, admission = enriched[key]
            if admission.message in POSITION_MESSAGES:
                identity = rx.station, rx.start, rx.end, admission.mmsi, admission.message
                candidates.setdefault(identity, []).append(key)

    matched = {}
    for delivery in run.records['DELIVERY']:
        if delivery.message not in POSITION_MESSAGES:
            continue
        identity = delivery.station, delivery.start, delivery.end, delivery.mmsi, delivery.message
        matches = candidates.get(identity, ())
        if len(matches) != 1:
            raise ValueError(f'expected one reception for delivery {identity}, found {len(matches)}')
        key = *matches[0], delivery.station
        if key in matched:
            raise ValueError(f'duplicate delivery for {key}')
        matched[key] = delivery
    return enriched, matched


def _position_delivery_selection(run, start, end, drain, source_stations):
    if not run.start <= start < end <= run.end or drain < 0 or end + drain > run.end:
        raise ValueError('observation window does not cover the requested outcome drain')
    enriched, matched = associate(run)
    selected = [key for key, (tx, admission) in enriched.items()
                if tx.station in source_stations and admission.message in POSITION_MESSAGES
                and start <= tx.start < end]
    return enriched, matched, selected


def position_delivery_ratio(run, receiver, start, end, drain, source_stations):
    """Return delivered and eligible counts after verifying the drain window.

    The caller establishes the drain bound for its geometry and burst lengths.
    """
    _, matched, selected = _position_delivery_selection(run, start, end, drain, source_stations)
    return sum((*key, receiver) in matched for key in selected), len(selected)


def position_report_overlap(run, receiver, start, end, drain, source_stations):
    """Return counts of overlapping position reports and their deliveries.

    Any recorded burst on the same physical frequency can overlap a selected
    report. Reports are eligible by their RF start. Arrival intervals are half-open.
    """
    enriched, matched, selected = _position_delivery_selection(run, start, end, drain, source_stations)
    if not run.record_arrivals:
        raise ValueError('overlap analysis requires cached arrival observations')
    arrivals = unique_index(run.records['ARRIVAL'],
                            lambda a: (a.transmission, a.station), 'arrival interval')
    intervals_by_band = defaultdict(list)
    for tx, _ in enriched.values():
        interval = _arrival_interval(arrivals, tx, receiver)
        if interval[0] < interval[1]:
            intervals_by_band[tx.frequency].append(interval)
    boundaries = {frequency: (sorted(left for left, _ in intervals), sorted(right for _, right in intervals))
                  for frequency, intervals in intervals_by_band.items()}
    overlapping = delivered = 0
    for key in selected:
        tx, _ = enriched[key]
        left, right = _arrival_interval(arrivals, tx, receiver)
        if left < right:
            starts, ends = boundaries[tx.frequency]
            # The count includes the report itself.
            if bisect_left(starts, right) - bisect_right(ends, left) > 1:
                overlapping += 1
                delivered += (*key, receiver) in matched
    return overlapping, delivered


def occupancy(intervals, start, end):
    """Return the exact occupied fraction for one receiver and frequency."""
    if end <= start:
        raise ValueError('occupancy window must be positive')
    clipped = sorted((max(start, left), min(end, right)) for left, right in intervals
                     if left < right and left < end and start < right)
    occupied = 0
    covered_until = start
    for left, right in clipped:
        occupied += max(0, right - max(left, covered_until))
        covered_until = max(covered_until, right)
    return Fraction(occupied, end - start)


def arrival_occupancy(run, receiver, frequency, start, end):
    if not run.record_arrivals or not run.start <= start < end <= run.end:
        raise ValueError('arrival observations do not cover the requested window')
    arrivals = unique_index(run.records['ARRIVAL'],
                            lambda a: (a.transmission, a.station), 'arrival interval')
    intervals = [_arrival_interval(arrivals, tx, receiver) for tx in run.records['TX'] if tx.frequency == frequency]
    return occupancy(intervals, start, end)


def _arrival_interval(arrivals, tx, receiver):
    arrival = arrivals.get((tx.id, receiver))
    if arrival is None or arrival.frequency != tx.frequency or arrival.start is None or arrival.end is None:
        raise ValueError(f'missing cached arrival for TX {tx.id}, receiver {receiver}')
    return arrival.start, arrival.end
