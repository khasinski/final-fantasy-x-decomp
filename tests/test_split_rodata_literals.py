"""Literal ownership survives regeneration of the assembly data pieces."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]

class LiteralSplitTest(unittest.TestCase):
    def test_literal_names_start_at_the_compiler_block(self):
        layout = json.loads((ROOT / "config/c_rodata.json").read_text())
        for unit, item in layout.items():
            pieces = item["piece"]
            first = pieces[0] if isinstance(pieces, list) else pieces
            self.assertEqual(first, f'piece_{item["address"]:08X}', unit)

    def test_switch_tail_stays_in_compiler_table(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "config").mkdir()
            (root / "asm/data").mkdir(parents=True)
            (root / "config/funcs.txt").write_text("")
            layout = ("jtbl jtbl_005697E0 game/chr/ch_physics 0x5697e0\n"
                      "jtbl jtbl_005699D0 game/chr/ch_physics 0x5699d0\n")
            (root / "config/rodata_layout.txt").write_text(layout)
            blob = '.section .rodata, "a"\n'
            for name in ("jtbl_005697E0", "D_005699AC", "jtbl_005699D0"):
                blob += f"nonmatching {name}\ndlabel {name}\n.word 0\nenddlabel {name}\n"
            (root / "asm/data/rodata.rodata.s").write_text(blob)
            subprocess.run([sys.executable, str(ROOT / "tools/split_rodata.py")],
                           cwd=root, check=True, capture_output=True)
            self.assertEqual((root / "config/rodata_layout.txt").read_text(), layout)

    def test_literal_is_separate_from_neighboring_data(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "config").mkdir()
            (root / "asm/data").mkdir(parents=True)
            (root / "config/funcs.txt").write_text("")
            (root / "config/c_rodata.json").write_text(json.dumps({
                "unit": {"address": 0x1008, "size": 8}
            }))
            blob = '.section .rodata, "a"\n'
            for address in (0x1000, 0x1008, 0x1010):
                name = f"D_{address:08X}"
                blob += f"nonmatching {name}\ndlabel {name}\n.word 1, 2\nenddlabel {name}\n"
            (root / "asm/data/rodata.rodata.s").write_text(blob)
            subprocess.run([sys.executable, str(ROOT / "tools/split_rodata.py")], cwd=root, check=True, capture_output=True)
            self.assertEqual((root / "config/rodata_layout.txt").read_text().splitlines(), [
                "piece piece_00001000 0x1000", "piece piece_00001008 0x1008", "piece piece_00001010 0x1010"
            ])
            literal = (root / "asm/data/rodata/piece_00001008.s").read_text()
            self.assertIn("dlabel D_00001008", literal)
            self.assertNotIn("D_00001000", literal)
            self.assertNotIn("D_00001010", literal)

    def test_cached_old_table_owner_and_leading_padding(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "config").mkdir()
            (root / "config/funcs.txt").write_text("")
            layout = "piece piece_00001000 0x1000\njtbl jtbl_00001008 game/current 0x1008\n"
            (root / "config/rodata_layout.txt").write_text(layout)
            stale = root / "asm/nonmatchings/game/old"
            stale.mkdir(parents=True)
            (stale / "func_00001100.s").write_text(".word jtbl_00001008\n")
            data = root / "asm/data"
            data.mkdir()
            (data / "rodata.rodata.s").write_text(
                '.section .rodata, "a"\n'
                'nonmatching D_00001000\ndlabel D_00001000\n.word 1\nenddlabel D_00001000\n'
                '    /* 001004 00001004 00000000 */ .word 0x00000000\n'
                '.align 3\nnonmatching jtbl_00001008\ndlabel jtbl_00001008\n'
                '    /* 001008 00001008 */ .word .L00001100\nenddlabel jtbl_00001008\n'
            )
            subprocess.run([sys.executable, str(ROOT / "tools/split_rodata.py")],
                           cwd=root, check=True, capture_output=True)
            self.assertEqual((root / "config/rodata_layout.txt").read_text(), layout)
            table = root / "asm/nonmatchings/game/current/rodata/jtbl_00001008.s"
            self.assertNotIn("00001004", table.read_text())
            self.assertIn(".org 0x0", table.read_text())

if __name__ == "__main__":
    unittest.main()
