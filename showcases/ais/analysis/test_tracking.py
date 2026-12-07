from fractions import Fraction
import unittest

from measurements import Track
from tracking import age_integral, aggregate_aoi, position_availability, summarize_samples


class TrackingAnalysisTest(unittest.TestCase):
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
