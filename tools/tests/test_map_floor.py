"""Regression coverage for floor fitting on large inlier sets."""
import sys
from pathlib import Path
import unittest
from unittest.mock import patch

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import run_to_2d_map


class FloorFitTests(unittest.TestCase):
    def test_large_floor_inlier_fit_uses_thin_svd(self):
        rng = np.random.default_rng(7)
        xy = rng.uniform(-4.0, 4.0, size=(700, 2))
        floor = np.column_stack((xy, np.full(len(xy), 1.25)))
        clutter_xy = rng.uniform(-4.0, 4.0, size=(300, 2))
        clutter = np.column_stack((clutter_xy, rng.uniform(1.6, 2.0, size=300)))
        points = np.vstack((floor, clutter))

        real_svd = np.linalg.svd
        calls = []

        def checked_svd(a, *args, **kwargs):
            calls.append((a.shape, kwargs.get('full_matrices')))
            self.assertIs(kwargs.get('full_matrices'), False)
            return real_svd(a, *args, **kwargs)

        with patch.object(run_to_2d_map.np.linalg, 'svd', side_effect=checked_svd):
            normal, offset, fraction = run_to_2d_map.fit_floor(points, np.random.default_rng(11))

        self.assertEqual(len(calls), 3)
        self.assertTrue(all(shape[1] == 3 for shape, _ in calls))
        self.assertAlmostEqual(float(normal[0]), 0.0, places=10)
        self.assertAlmostEqual(float(normal[1]), 0.0, places=10)
        self.assertAlmostEqual(float(normal[2]), 1.0, places=10)
        self.assertAlmostEqual(float(-offset / normal[2]), 1.25, places=10)
        self.assertGreater(fraction, 0.69)


if __name__ == '__main__':
    unittest.main(verbosity=2)
