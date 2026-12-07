from fractions import Fraction
import unittest

from measurements import Admission, Delivery, Reception, Run, Track, Transmission
from tracking import (age_integral, aggregate_age_metrics, aggregate_aoi, delivered_age_metrics,
                      position_availability, sampled_freshness, summarize_samples)


class TrackingAnalysisTest(unittest.TestCase):
    def test_exact_fresh_time_peak_and_undefined_time(self):
        metrics = aggregate_age_metrics([[(1, 0), (11, 10), (21, 20)]], 1, 21, 6)
        self.assertEqual(metrics, (6, 1, 11, Fraction(1, 2)))
        metrics = aggregate_age_metrics([[(5, 4)]], 0, 10, 4)
        self.assertEqual(metrics, (Fraction(7, 2), Fraction(1, 2), 6, Fraction(3, 10)))
        self.assertEqual(aggregate_age_metrics([[]], 0, 10, 4), (None, 0, None, 0))
        self.assertEqual(aggregate_age_metrics([], 0, 10, 4), (None, None, None, None))
        self.assertEqual(aggregate_age_metrics([[(1, 0), (7, 0)]], 1, 11, 6).mean, 6)
        self.assertEqual(aggregate_age_metrics([[(1, 0)]], 5, 10, 6).mean, Fraction(15, 2))
        self.assertEqual(position_availability([1], 1, 11, 5), Fraction(1, 2))
        self.assertEqual(aggregate_age_metrics([[(0, 0)], [(90, 75)]], 0, 100).coverage, Fraction(11, 20))
        # Defined times of 100 and 10 ticks with conditional means of 5 and 20.
        periodic = [(t, t) for t in range(0, 100, 10)]
        self.assertEqual(aggregate_age_metrics([periodic, [(90, 75)]], 0, 100).mean, Fraction(70, 11))

    def test_invalid_position_and_tracker_removal_do_not_reset_historical_age(self):
        frequency = 161975000
        run = Run('fixture', 0, 0, 11, 'ship', 'shore', False, {
            'ADMISSION': [Admission(1, 123, 1, frequency, t) for t in (0, 5)],
            'TX': [Transmission(t, 1, 2, frequency, t, t + 1) for t in (0, 5)],
            'RX': [Reception(t, 3, 4, t, t + 1, 1, 1e-10) for t in (0, 5)],
            'DELIVERY': [Delivery(3, 123, 1, frequency, 0, 1, 1, 0, 0, 0, 0),
                         Delivery(3, 123, 1, frequency, 5, 6, 6, 54600000, 0, 0, 0)],
            'TRACK': [Track(3, 1, 8, 0, None, None, None, None, None)],
        })
        self.assertEqual(delivered_age_metrics(run, 3, {1}, 1, 11, 6), (6, 1, 11, Fraction(1, 2)))

    def test_reception_freshness_and_awareness_have_distinct_criteria(self):
        samples = [Track(3, 1, 0, 1, 2, 0, 0, None, None),
                   Track(3, 2, 0, 2, 4, 0, 0, None, None),
                   Track(3, 3, 0, 3, 5, None, None, None, None),
                   Track(3, 4, 0, 0, None, None, None, None, None)]
        self.assertEqual(sampled_freshness(samples, 4), (Fraction(1, 2), Fraction(1, 4)))
        self.assertEqual(sampled_freshness(samples, 1), (0, Fraction(1, 4)))
        self.assertEqual(sampled_freshness([], 4), (None, None))

    def test_equal_delivery_ratio_differs_in_age_and_availability(self):
        dispersed = [(t + 1, t) for t in range(0, 120, 10) if t % 30 != 20]
        burst = [(t + 1, t) for t in range(0, 80, 10)]
        for observations, age, availability in ((dispersed, Fraction(28, 3), 1),
                                                 (burst, Fraction(43, 3), Fraction(19, 24))):
            self.assertEqual(len(observations), 8)
            self.assertEqual(aggregate_aoi([observations], 1, 121), (age, 1))
            self.assertEqual(position_availability([r for r, _ in observations], 1, 121, 25), availability)

    def test_prewindow_and_out_of_order_generation(self):
        self.assertEqual(age_integral([(3, 2), (6, 2), (7, 1)], 5, 10), (55, 5))
        self.assertEqual(aggregate_aoi([[], [(7, 5)]], 5, 10), (Fraction(7, 2), Fraction(3, 10)))
        self.assertEqual(aggregate_aoi([[]], 5, 10), (None, 0))
        self.assertEqual(aggregate_aoi([], 5, 10), (None, None))

    def test_missing_estimates_are_counted_only_for_availability(self):
        samples = [Track(1, 2, 0, 3, 10, None, None, None, None),
                   Track(1, 2, 1, 1, 0, 0.0, 0.001, 0.0, 0.0)]
        summary = summarize_samples(samples, lambda _, __: (0.0, 0.0))
        self.assertEqual(summary['tracking_availability'], Fraction(1, 2))
        self.assertEqual(summary['prediction_availability'], Fraction(1, 2))
        self.assertAlmostEqual(summary['mean_position_error_m'], 111.195, places=3)
        self.assertEqual(summary['mean_prediction_error_m'], 0)


if __name__ == '__main__':
    unittest.main()
