from fractions import Fraction
from pathlib import Path
import tempfile
import unittest

from measurements import associate, occupancy, position_delivery_ratio, position_report_overlap, read_run


HEADER = 'RUN,1,"fixture",-3,0,"ship*","shore",0,0,""\n'
MATCH = ('ADMISSION,1,123456789,1,161975000,10\nTX,5,1,2,161975000,10,35\n'
         'RX,5,3,4,11,36,1,1e-10\nDELIVERY,3,123456789,1,162025000,11,36,36,1,2,3,4\n')


class MeasurementsTest(unittest.TestCase):
    def read(self, text):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'events.csv'
            path.write_text(text, encoding='utf-8')
            return read_run(path)

    def test_exact_join_and_frequency_diagnostic(self):
        run = self.read(HEADER + MATCH + 'COMPLETE,100\n')
        tx, delivered = associate(run)
        self.assertEqual(tx['fixture', 5][0].frequency, 161975000)
        self.assertEqual(delivered['fixture', 5, 3].frequency, 162025000)
        self.assertEqual(delivered['fixture', 5, 3].latitude, 1)
        other = self.read(HEADER.replace('fixture', 'other') + MATCH + 'COMPLETE,100\n')
        self.assertTrue(set(tx).isdisjoint(associate(other)[0]))

    def test_ordinary_loss_and_right_censoring(self):
        run = self.read(HEADER + MATCH.split('RX,')[0] + 'COMPLETE,100\n')
        self.assertEqual(position_delivery_ratio(run, 3, 0, 50, 50, {1}), (0, 1))
        with self.assertRaisesRegex(ValueError, 'drain'):
            position_delivery_ratio(run, 3, 0, 80, 50, {1})

    def test_ambiguous_failed_and_incomplete_reception_records(self):
        with self.assertRaisesRegex(ValueError, 'incomplete'):
            self.read(HEADER + MATCH)
        with self.assertRaisesRegex(ValueError, 'unterminated'):
            self.read(HEADER + MATCH + 'COMPLETE,10')
        with self.assertRaisesRegex(ValueError, 'found 0'):
            associate(self.read(HEADER + MATCH.replace(',36,1,1e', ',36,0,1e') + 'COMPLETE,100\n'))
        with self.assertRaisesRegex(ValueError, 'found 2'):
            associate(self.read(HEADER + MATCH + 'RX,5,3,9,11,36,1,1e-10\nCOMPLETE,100\n'))
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            associate(self.read(HEADER + MATCH + MATCH + 'COMPLETE,100\n'))

    def test_clipped_interval_union(self):
        self.assertEqual(occupancy([(10, 30), (50, 70)], 0, 100), Fraction(2, 5))
        self.assertEqual(occupancy([(10, 40), (30, 60)], 0, 100), Fraction(1, 2))
        self.assertEqual(occupancy([(-10, 20), (80, 120)], 0, 100), Fraction(2, 5))

    def test_overlap_uses_physical_frequency_and_excludes_touching_intervals(self):
        observations = (HEADER.replace('"shore",0', '"shore",1') + MATCH
                        + 'ARRIVAL,5,3,161975000,11,36\n'
                        + 'ADMISSION,2,123456780,5,161975000,0\nTX,6,2,4,161975000,0,10\n'
                        + 'ARRIVAL,6,3,161975000,1,11\n'
                        + 'ADMISSION,2,123456780,5,162025000,10\nTX,7,2,4,162025000,10,18\n'
                        + 'ARRIVAL,7,3,162025000,11,19\n')
        complete = 'COMPLETE,100\n'
        run = self.read(observations + complete)
        self.assertEqual(position_report_overlap(run, 3, 10, 35, 40, {1}), (0, 0))
        overlapping = ('ADMISSION,2,123456780,5,161975000,34\nTX,8,2,4,161975000,34,40\n'
                       'ARRIVAL,8,3,161975000,35,41\n')
        run = self.read(observations + overlapping + complete)
        self.assertEqual(position_report_overlap(run, 3, 10, 35, 40, {1}), (1, 1))


if __name__ == '__main__':
    unittest.main()
