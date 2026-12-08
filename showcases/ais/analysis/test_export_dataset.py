import csv
import hashlib
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest

from export_dataset import TABLES, export_dataset, project_dataset


LOG = '''RUN,1,"run,example",-12,9007199254740991,source*,sink*,0,0,
STATION,1,"source,station",120,Class A,1,0
STATION,2,sink,121,Class A,0,1
ADMISSION,1,120,1,161975000,9007199254740992
TX,1,1,7,161975000,9007199254740992,9007199254740993
RX,1,2,8,9007199254740994,9007199254740995,1,0.03
RX,1,2,9,9007199254740994,9007199254740995,0,0.02
DELIVERY,2,120,1,161975000,9007199254740994,9007199254740995,9007199254740996,54600000,108600000,1023,3600
DELIVERY,2,120,5,161975000,9007199254740994,9007199254740995,9007199254740996,,,,
ADMISSION,1,120,18,161975000,9007199254740997
TX,2,1,7,161975000,9007199254740997,9007199254740998
COMPLETE,9007199254740999
'''


class DatasetExportTests(unittest.TestCase):
    def setUp(self):
        temporary = TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.source = self.root / 'observations.csv'
        self.source.write_text(LOG)
        self.target = self.root / 'dataset'

    def compare_projection(self, manifest, tables):
        self.assertEqual(json.loads((self.target / 'manifest.json').read_text()), manifest)
        for filename, (header, expected) in tables.items():
            with (self.target / filename).open(newline='') as stream:
                reader = csv.reader(stream)
                self.assertEqual(next(reader), list(header))
                self.assertEqual(list(reader), [list(row) for row in expected])

    def test_raw_export_and_projection(self):
        self.target.mkdir()
        manifest = export_dataset(self.source, self.target, configuration='Demo', seed=9, revision='abc')
        expected, tables = project_dataset(self.source, configuration='Demo', seed=9, revision='abc')
        self.assertEqual(expected, manifest)
        self.compare_projection(manifest, tables)
        self.assertEqual({p.name for p in self.target.iterdir()},
                         {'manifest.json', *(filename for filename, _ in TABLES.values())})
        self.assertEqual(manifest['source_sha256'], hashlib.sha256(self.source.read_bytes()).hexdigest())
        self.assertEqual(manifest['row_counts']['receptions.csv'], 2)
        self.assertEqual(manifest['row_counts']['tracking.csv'], 0)
        self.assertEqual(tables['deliveries.csv'][1][0][-4:], ('54600000', '108600000', '1023', '3600'))
        self.assertEqual(tables['deliveries.csv'][1][1][-4:], ('', '', '', ''))
        self.assertEqual(tables['transmissions.csv'][1][0][-1], '9007199254740993')
        self.assertEqual(tables['stations.csv'][1][0][3], 'source,station')
        other = self.root / 'second'
        export_dataset(self.source, other, configuration='Demo', seed=9, revision='abc')
        self.assertEqual([(p.name, p.read_bytes()) for p in sorted(self.target.iterdir())],
                         [(p.name, p.read_bytes()) for p in sorted(other.iterdir())])

    def test_strict_association(self):
        manifest = export_dataset(self.source, self.target, position_associations=True)
        _, tables = project_dataset(self.source, position_associations=True)
        self.assertEqual(tables['position_associations.csv'][1], [('run,example', '0', '1', '2', '0', '0', '0')])
        self.assertEqual(manifest['row_counts']['position_associations.csv'], 1)
        self.compare_projection(manifest, tables)

    def test_unmatched_delivery_retained_only_in_raw_mode(self):
        self.source.write_text(LOG.replace('DELIVERY,2,120,1,', 'DELIVERY,2,999,1,'))
        with self.assertRaisesRegex(ValueError, 'Retry without --position-associations'):
            export_dataset(self.source, self.target, position_associations=True)
        self.assertFalse(self.target.exists())
        self.assertEqual(export_dataset(self.source, self.target)['row_counts']['deliveries.csv'], 2)
        before = (self.target / 'manifest.json').read_bytes()
        with self.assertRaisesRegex(ValueError, 'destination must be'):
            export_dataset(self.source, self.target)
        self.assertEqual((self.target / 'manifest.json').read_bytes(), before)

    def test_invalid_or_truncated_source_is_not_published(self):
        for contents in ('bad\n', LOG.rsplit('COMPLETE', 1)[0], LOG.rstrip('\n')):
            with self.subTest(contents=contents[-25:]):
                self.source.write_text(contents)
                with self.assertRaises(ValueError):
                    export_dataset(self.source, self.target)
                self.assertFalse(self.target.exists())
