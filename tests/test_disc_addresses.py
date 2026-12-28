"""Screen synthetic file data without a disc image."""
import struct
import unittest

from tools.disc_addresses import actor_tables, screen


class DiscAddressesTest(unittest.TestCase):
    def test_event_destinations_are_bounded_by_code_bytes(self):
        blob = bytearray(128)
        struct.pack_into('<I', blob, 0, 0x100200)
        struct.pack_into('<HI', blob, 54, 1, 60)
        struct.pack_into('<HH', blob, 68, 1, 1)
        struct.pack_into('<II', blob, 92, 112, 116)
        struct.pack_into('<II', blob, 112, 0x100108, 0x100178)
        self.assertEqual(actor_tables(blob), (1, {112, 116}))
        self.assertEqual(screen(blob, {0x100108, 0x100178})['adjacent_entries'], 1)
        struct.pack_into('<I', blob, 116, 0x100200)
        with self.assertRaisesRegex(ValueError, 'beyond bytecode'):
            actor_tables(blob)
        with self.assertRaisesRegex(ValueError, 'Truncated'):
            actor_tables(blob[:56])

    def test_repeated_values_and_framed_calls(self):
        starts = (0x100108, 0x100178, 0x1001b8)
        call = 0x0c000000 | (starts[0] >> 2)
        raw = struct.pack('<7I', *starts, starts[-1], 0x27bdffe0, call, call)
        result = screen(raw, set(starts))
        self.assertEqual(result['triples'], 2)
        self.assertEqual(result['distinct_triples'], 1)
        self.assertEqual(result['framed_jal'], 2)
        self.assertEqual(result['nearby_jal'], 1)
