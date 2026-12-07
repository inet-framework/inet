#!/usr/bin/env python3
#
# SPDX-License-Identifier: LGPL-3.0-or-later
#

import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from prepare_geo_map import publish_files, raster_height


class PrepareGeoMapTest(unittest.TestCase):
    def test_reference_dimensions_and_shallow_crop(self):
        self.assertEqual(raster_height((-8.55, 43.28, -8.25, 43.55), 1800), 2230)
        with self.assertRaisesRegex(ValueError, "rounds to zero"):
            raster_height((-8.55, 43.28, -8.25, 43.28001), 1800)

    def test_failed_publication_restores_previous_output_set(self):
        for existing in (False, True):
            with self.subTest(existing=existing), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                outputs = {}
                for name in ("coruna.png", "coruna.ini", "coruna.json"):
                    destination = root / name
                    staged = root / f"{name}.staged"
                    if existing:
                        destination.write_bytes(b"previous")
                    staged.write_bytes(b"new")
                    outputs[destination] = staged

                replace = Path.replace

                def fail_second_replacement(path, destination):
                    if path.name == "coruna.ini.staged":
                        raise PermissionError("injected replacement failure")
                    return replace(path, destination)

                with patch.object(Path, "replace", fail_second_replacement):
                    with self.assertRaisesRegex(PermissionError, "injected replacement failure"):
                        publish_files(outputs)
                for destination in outputs:
                    if existing:
                        self.assertEqual(destination.read_bytes(), b"previous")
                    else:
                        self.assertFalse(destination.exists())
