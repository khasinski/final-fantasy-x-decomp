"""Small synthetic fixtures for the experimental PAL effect build."""
import unittest

from tools.effect_exports import resolve


class ExportTests(unittest.TestCase):
    def test_owner_address_wins_over_historical_name(self):
        old = {"dpadd": (0x2ebbb0, 1), "dpsub": (0x2ebc08, 1)}
        new = {"dpadd": (0x2ebcb0, 1), "dpsub": (0x2ebd08, 1)}
        row, = resolve({0x2ebc08: {"dpadd"}}, old, new)
        self.assertEqual(row[1:3], (0x2ebd08, "dpsub"))

    def test_member_and_external(self):
        old = {"g_OpusHandlePool": (0x703e20, 6), "debug": (0x2008250, 0xfff1)}
        new = dict(old, g_OpusHandlePool=(0x703f20, 6))
        rows = list(resolve({0x703e24: {"ovl"}, 0x2008250: {"debug"}}, old, new))
        self.assertEqual(rows[0][1:5], (0x703f24, "g_OpusHandlePool", 4, False))
        self.assertTrue(rows[1][4])
        with self.assertRaises(ValueError):
            list(resolve({0x703e25: {"guess"}}, old, new))

    def test_split_aliases_are_ambiguous(self):
        old = {"a": (0x100100, 1), "b": (0x100100, 1)}
        with self.assertRaises(ValueError):
            list(resolve({0x100100: {"a"}}, old, dict(old, b=(0x100200, 1))))
