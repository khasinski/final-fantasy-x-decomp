"""Check both generators against the disc independently of the link."""
from pathlib import Path
import struct
import unittest

from tools.pal_sine import effect_sine, quarter_sine
from tools.verify_target import sections

PAL = Path("baserom/SCES_504.90")


class SineTables(unittest.TestCase):
    def test_rounding(self):
        quarter = list(quarter_sine())
        self.assertEqual(len(quarter), 8192)
        self.assertEqual((quarter[0], quarter[3086], quarter[-1]), (0, 18278, 32768))
        full = list(effect_sine())
        self.assertEqual(len(full), 4096)
        self.assertEqual(full[::1024], [0, 1, 2259 / 2**64, -1])

    @unittest.skipUnless(PAL.is_file(), "needs the PAL executable")
    def test_every_byte(self):
        base, data = sections(PAL.read_bytes())[".data"]
        for address, raw in [(0x4F4610, struct.pack("<4096f", *effect_sine())),
                             (0x561F28, struct.pack("<8192H", *quarter_sine()))]:
            with self.subTest(address=hex(address)):
                offset = address - base
                self.assertEqual(raw, data[offset:offset+len(raw)])
