from pathlib import Path
import tempfile
import unittest

from measurements import associate, position_delivery_ratio, read_run


HEADER = 'RUN,1,"fixture",-3,0,"ship*","shore"\n'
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

if __name__ == '__main__':
    unittest.main()
