"""Exact AIS age integrals and reductions of actual tracker samples."""

import math
from fractions import Fraction
from typing import NamedTuple

from measurements import associate


def valid_position(delivery):
    return (delivery.latitude is not None and -54000000 <= delivery.latitude <= 54000000
            and delivery.longitude is not None and -108000000 <= delivery.longitude <= 108000000)


class AgeMetrics(NamedTuple):
    mean: Fraction | None
    coverage: Fraction | None
    peak: int | None
    freshness: Fraction | None


def _age_intervals(observations, start, end):
    """Yield the starting age and duration of each defined interval in ticks.

    An observation is (reception_tick, generation_tick). Pre-window delivery
    history initializes the age when available.
    """
    if end <= start:
        raise ValueError('age window must be positive')
    newest = None
    current = start
    for received, generated in sorted(observations):
        if received < generated:
            raise ValueError('reception precedes generation')
        if received >= end:
            break
        if newest is not None and generated <= newest:
            continue
        boundary = max(start, received)
        if newest is not None and boundary > current:
            yield current - newest, boundary - current
        current, newest = boundary, generated
    if newest is not None:
        yield current - newest, end - current


def age_integral(observations, start, end):
    """Return doubled age integral and defined duration in integer tick units."""
    intervals = list(_age_intervals(observations, start, end))
    return (sum(2 * age * duration + duration**2 for age, duration in intervals),
            sum(duration for _, duration in intervals))


def aggregate_age_metrics(observations_by_pair, start, end, threshold=None):
    """Reduce age over eligible pair-time, counting undefined time as non-fresh."""
    if end <= start or (threshold is not None and threshold < 0):
        raise ValueError('age window must be positive and threshold nonnegative')
    integral_twice = defined = possible = fresh = 0
    peak = None
    for observations in observations_by_pair:
        possible += end - start
        for age, duration in _age_intervals(observations, start, end):
            integral_twice += 2 * age * duration + duration**2
            defined += duration
            peak = age + duration if peak is None else max(peak, age + duration)
            if threshold is not None:
                fresh += max(0, min(duration, threshold - age))
    return AgeMetrics(Fraction(integral_twice, 2 * defined) if defined else None,
                      Fraction(defined, possible) if possible else None,
                      peak,
                      Fraction(fresh, possible) if possible and threshold is not None else None)


def aggregate_aoi(observations_by_pair, start, end):
    metrics = aggregate_age_metrics(observations_by_pair, start, end)
    return metrics.mean, metrics.coverage


def delivered_age_metrics(run, receiver, sources, start, end, threshold=None):
    if not run.start <= start < end <= run.end:
        raise ValueError('age window falls outside complete recording')
    transmissions, deliveries = associate(run)
    by_source = {source: [] for source in sources}
    for (run_id, transmission, station), delivery in deliveries.items():
        tx, _ = transmissions[run_id, transmission]
        if station == receiver and tx.station in by_source and valid_position(delivery):
            by_source[tx.station].append((delivery.time, tx.start))
    return aggregate_age_metrics(by_source.values(), start, end, threshold)


def delivered_aoi(run, receiver, sources, start, end):
    metrics = delivered_age_metrics(run, receiver, sources, start, end)
    return metrics.mean, metrics.coverage


def sampled_freshness(samples, threshold):
    """Return reception-age freshness and tracker awareness over eligible samples."""
    if threshold < 0:
        raise ValueError('freshness threshold must be nonnegative')
    count = fresh = aware = 0
    for sample in samples:
        count += 1
        if sample.latitude is not None:
            fresh += sample.age is not None and sample.age <= threshold
            aware += sample.status == 1  # AisVesselTracker::Freshness::FRESH
    return (Fraction(fresh, count) if count else None,
            Fraction(aware, count) if count else None)


def position_availability(receptions, start, end, expiry):
    """Exact availability for a controlled sequence of valid observations."""
    from measurements import occupancy
    return occupancy(((time, time + expiry) for time in receptions), start, end)


def geographic_error(first, second):
    latitude1, longitude1 = map(math.radians, first)
    latitude2, longitude2 = map(math.radians, second)
    haversine = (math.sin((latitude2 - latitude1) / 2)**2
                 + math.cos(latitude1) * math.cos(latitude2) * math.sin((longitude2 - longitude1) / 2)**2)
    return 2 * 6371008.7714 * math.asin(math.sqrt(min(1, haversine)))


def summarize_samples(samples, ground_truth):
    """Summarize actual position and prediction availability and conditional errors.

    ground_truth(source_id, tick) returns an independently obtained latitude and
    longitude in degrees. Its lookup must cover every available estimate.
    """
    samples = list(samples)
    observed_errors, prediction_errors = [], []
    for sample in samples:
        if sample.latitude is not None:
            truth = ground_truth(sample.source, sample.time)
            observed_errors.append(geographic_error((sample.latitude, sample.longitude), truth))
            if sample.prediction_latitude is not None:
                prediction_errors.append(geographic_error((sample.prediction_latitude, sample.prediction_longitude), truth))
    return {
        'sample_count': len(samples),
        'tracking_availability': Fraction(len(observed_errors), len(samples)) if samples else None,
        'prediction_availability': Fraction(len(prediction_errors), len(samples)) if samples else None,
        'mean_position_error_m': math.fsum(observed_errors) / len(observed_errors) if observed_errors else None,
        'mean_prediction_error_m': math.fsum(prediction_errors) / len(prediction_errors) if prediction_errors else None,
    }
