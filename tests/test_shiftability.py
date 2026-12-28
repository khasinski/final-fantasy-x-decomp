"""Synthetic checks for the PAL growth experiment. No retail inputs needed."""
import struct
import unittest
from unittest.mock import Mock, patch

from tools import shift_audit as audit
from tools import shift_pal as pal
from tools.pal_fields import preserve_words
from tools.shift_boot import progressing, sample


class ShiftTest(unittest.TestCase):
    def test_bridge_vibration_callback(self):
        # ATEL native 0x01eb follows a non-returning debug loop. Losing the
        # function boundary makes this result callback a literal again.
        from tools.ffxsyms import Syms
        name = "Native_01eb_VibrateSetStreamCommon"
        self.assertIn((name, 0x133a10, 0x40), Syms().funcs)
        symbol = f"/* 20BA7C 0030AA7C 103A1300 */ .word {name}"
        self.assertEqual(preserve_words(symbol), symbol)

    def test_scene_needs_continuous_progress(self):
        run = [(2, 1, 5), (4, 1, 55), (6, 1, 105)]
        self.assertTrue(progressing(run))
        self.assertFalse(progressing([run[0], (4, 0, 55), run[2]]))
        self.assertFalse(progressing([run[0], run[0], run[2]]))
        self.assertFalse(progressing(run[::-1]))

    def test_read_only_pine_request(self):
        client = Mock()
        client.recv.return_value = struct.pack("<IBII", 13, 0, 1, 15)
        self.assertEqual(sample(client, 0x580f4c, 0x30802c), (1, 15))
        client.sendall.assert_called_once_with(struct.pack("<IBIBI", 14, 2, 0x580f4c, 2, 0x30802c))
        client.recv.return_value = b""
        with self.assertRaises(ValueError):
            sample(client, 0x580f4c, 0x30802c)

    def test_only_documented_split_pointers_relocate(self):
        symbol = "/* 211234 00310234 03002000 */ .word D_00200000 + 0x3"
        with patch("tools.pal_fields.fields", return_value={0x310234}):
            self.assertEqual(preserve_words(symbol), symbol)
            other = symbol.replace("00310234", "00310238")
            self.assertTrue(preserve_words(other).endswith(".word 0x00200003"))
            self.assertEqual(preserve_words(".word local_label"), ".word local_label")

    def test_control_and_insertion(self):
        template = """build/src/sdk/crt0.S.o(.text)
. = 0x2e9828 - 0x100000;
. = 0x300500;
. = 0x568f00;
. = 0x578e00;
. = 0x57c680;
. = 0x57cb80;
_gp = . + 0x7ff0;
. = 0x567eb8 - 0x300500;
"""
        control = pal.script(template, 0, True)
        self.assertNotIn(".text.probe", control)
        self.assertEqual(control.count("ALIGN(128)"), 5)
        self.assertIn(". += 12;", control)
        self.assertIn(". = 0x567eb8 - 0x300500;", control)
        self.assertIn("_gp = . + 0x7ff0;", control)
        fixed = pal.script(template, 0x100, False)
        self.assertIn("probe-100.o(.text.probe)", fixed)
        self.assertIn("_gp = 0x00584670;", fixed)
        for bad in (template * 2, template.replace("crt0", "crt1")):
            with self.assertRaises(ValueError):
                pal.script(bad, 0x100, True)

    def test_frame_counter_carry(self):
        pal.check_pair(0x3c020030, 0x8c437f2c, 0x3c020031, 0x8c439f2c, 0x2000)
        with self.assertRaises(ValueError):
            pal.check_pair(0x3c020030, 0x8c437f2c, 0x3c020030, 0x8c439f2c, 0x2000)

    def test_address_limits(self):
        self.assertEqual(pal.displacement(pal.INSERT, 0x140), 0x140)
        self.assertEqual(pal.displacement(0x17a540, 0x140), 0x140)
        self.assertEqual(pal.displacement(pal.FONT, 0x140), 0x100)
        self.assertEqual(pal.displacement(0x300500, 0x140), 0x100)
        self.assertEqual(pal.displacement(0x7953e8, 0x2000), 0x2000)
        self.assertEqual(audit.shift(pal.INSERT - 4), pal.INSERT - 4)
        self.assertEqual(audit.shift(pal.INSERT), pal.INSERT + pal.DELTA)
        self.assertEqual(audit.shift(audit.END), audit.END + pal.DELTA)
        self.assertEqual(audit.shift(0x1b00000), 0x1b00000)

    def test_reuse_and_clobber(self):
        # lui v0,0x31 / lw v1,-8(v0) / addiu v0,v0,-4 / lw v1,0(v0)
        code = [0x3c020031, 0x8c43fff8, 0x2442fffc, 0x8c430000]
        self.assertEqual(list(audit.instructions(code, 0, 16)),
                         [("pair", 0, 4, 0x30fff8), ("pair", 0, 8, 0x30fffc)])
        self.assertEqual(audit.combine(code[0], 0x3443fff8), 0x31fff8)  # ori
        self.assertEqual(list(audit.instructions(code, 4, 16)), [])

    def test_gp_jump_and_unused_high(self):
        code = [0x3c020031, 0xc7808010, 0x0c040040]
        self.assertEqual(list(audit.instructions(code, 0, 12)), [
            ("gp", 4, 4, -0x7ff0), ("jump", 8, 8, 0x100100),
            ("high_only", 0, 0, 0x310000)])

    def test_absolute_relocation(self):
        syms = [("", 0, 0, 0, 0), ("fn", 0x101000, 4, 18, audit.ABS)]
        rel = struct.pack("<II", 0x102000, (1 << 8) | audit.J26)
        records = audit.relocations({".rel.text": (0, rel)}, syms)
        self.assertEqual(records[0x102000], ("26", "fn", 0x101000, True))
        with self.assertRaises(ValueError):
            audit.relocations({".rel.text": (0, rel + rel)}, syms)
