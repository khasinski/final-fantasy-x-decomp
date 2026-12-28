"""Small synthetic checks for the local PAL image builder."""
from pathlib import Path
import tempfile
import unittest

from tools.pal_disc import both, build, unchanged


class DiscTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.source = Path(temp.name) / "disc"
        self.copy = Path(temp.name) / "copy"
        self.source.write_bytes(bytes(range(32)))
        self.copy.write_bytes(self.source.read_bytes())

    def test_existing_files(self):
        for target in (self.source, self.copy):
            with self.assertRaises(FileExistsError):
                build(self.source, target, 1)
            self.assertEqual(target.read_bytes(), bytes(range(32)))

    def test_boundaries(self):
        data = bytearray(self.source.read_bytes())
        regions = [(20, 2), (5, 8)]
        data[5:13] = both(0x12345678)
        self.assertEqual(data[5:13].hex(), "7856341212345678")
        data[20:22] = b"ab"
        self.copy.write_bytes(data)
        self.assertEqual(unchanged(self.source, self.copy, regions), 22)
        for i in (0, 4, 13, 19, 22, 31):
            change = data.copy()
            change[i] ^= 1
            self.copy.write_bytes(change)
            with self.assertRaises(ValueError):
                unchanged(self.source, self.copy, regions)
        self.copy.write_bytes(data[:-1])
        with self.assertRaises(ValueError):
            unchanged(self.source, self.copy, regions)

    def test_invalid_ranges(self):
        for regions in ([(0, 8), (7, 1)], [(31, 2)], [(-1, 1)], [(2, -1)]):
            with self.assertRaises(ValueError):
                unchanged(self.source, self.copy, regions)
