"""Small synthetic fixtures for the experimental PAL effect build."""
import struct
from types import SimpleNamespace
import unittest

from tools.effect_exports import resolve
from tools.effect_boot import decode, encode
from tools.effect_fields import callbacks, ov
from tools.relink_effects import HI16, LO16, place, verify_fields


class LinkTests(unittest.TestCase):
    def test_compression_boundaries_and_overlapping_backreferences(self):
        literals = bytes(range(256))
        for data in (b"", literals[:125], literals, b"abc" * 60, b"a" * 259,
                     b"b" * 260, b"c" * 65536, literals + b"x" * 1792 + literals):
            with self.subTest(length=len(data)):
                self.assertEqual(decode(encode(data)), data)

    def test_only_owned_slots_and_allow_empty_rows(self):
        body = bytearray(256)
        addr = 0x26ad28
        struct.pack_into("<I", body, 0x48, addr)
        struct.pack_into("<I", body, 0x98, addr)
        struct.pack_into("<I", body, 0xb8, addr)  # first word is not a callback
        struct.pack_into("<I", body, 0xc0, addr)
        unit = SimpleNamespace(symbols={"particle_data_header": ov.BASE + 0x40})
        functions = {addr: "run"}
        self.assertEqual(callbacks(1, [], body, functions), {})
        self.assertEqual(callbacks(1, [unit], body, functions), {0x48: addr, 0x98: addr})
        struct.pack_into("<I", body, 0xf0, ov.BASE + 0x40)
        vector = SimpleNamespace(symbols={"g_particle_prop_ops_tbl": ov.BASE + 0xf0})
        self.assertEqual(callbacks(1, [vector], body, functions), {0x48: addr, 0x98: addr})

    def test_partial_overlap(self):
        image, mask = bytearray(12), bytearray(12)
        place(image, mask, 4, b"abcde")
        place(image, mask, 8, b"efgh")
        self.assertEqual(image[4:], b"abcdefgh")
        with self.assertRaises(ValueError):
            place(image, mask, 8, b"Efgh")

    def test_shared_low_and_local(self):
        refs = [(0, HI16, "v"), (4, HI16, "v"), (8, LO16, "v")]
        before = struct.pack("<III", 0x30, 0x30, 0x7ffc)
        after = struct.pack("<III", 0x31, 0x31, 0x80fc)
        verify_fields(before, after, refs, {"v": 0x307ffc}, {"v": 0x3080fc})
        with self.assertRaises(ValueError):
            verify_fields(before, after, refs, {"v": 0x1b00040}, {"v": 0x1b00040})
        with self.assertRaises(ValueError):
            verify_fields(before, after[:4] + before[4:8] + after[8:], refs,
                          {"v": 0x307ffc}, {"v": 0x3080fc})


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
