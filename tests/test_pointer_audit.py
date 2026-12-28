"""PAL mixed-table checks, including a lost entry absent from the catalogue."""
from pathlib import Path
import struct
import unittest

from tools import pointer_audit as audit
from tools.pal_fields import fields
from tools.shift_audit import moves


class PointerAuditTest(unittest.TestCase):
    def test_endless_loop_alignment_and_delay_slot(self):
        # Branch / nonzero delay / alignment / new stack frame. The function
        # and the table word are both missing, as in the original bridge bug.
        entry = 0x123450
        ins = {entry-12: 0x1000fffc, entry-8: 0x0240202d, entry-4: 0, entry: 0x27bdffe0}
        words = {0x400000: ('.data', 0x123000, 'moved'),
                 0x400010: ('.data', entry, 'stale'),
                 0x400020: ('.data', 0x123800, 'moved')}
        with self.assertRaisesRegex(ValueError, '0x400010 -> 0x123450, stride 16, backedge'):
            audit.check_tables(words, {}, ins)
        words[0x400010] = ('.data', entry, 'moved')
        self.assertFalse(list(audit.mixed(words, {}, ins)))
        ins[entry-12] = 0x03e00008
        self.assertEqual(audit.boundary(ins, entry), 'return')
        ins[entry-4] = 1
        self.assertFalse(audit.boundary(ins, entry))

    def test_table_end_and_interior_data_pointer(self):
        words = {0x310000: ('.rodata', 0x565000, 'moved'),
                 0x310004: ('.rodata', 0x566000, 'moved'),
                 0x310008: ('.rodata', 0x56600b, 'stale')}
        with self.assertRaisesRegex(ValueError, 'Mixed pointer table at 0x310008'):
            audit.check_tables(words, {}, {})

    def test_distinguish_halfword_offsets_from_callbacks(self):
        words = {0x3736f8: ('.data', 0x2b0050, 'moved'),
                 0x373708: ('.data', 0x2ac078, 'moved'),
                 0x373718: ('.data', 0x300030, 'stale')}
        self.assertEqual(audit.stride_evidence(words, 0x373718, True), 16)
        self.assertFalse(list(audit.mixed(words, {}, {})))

    def test_catalogue_and_callback_columns(self):
        funcs = audit.catalogue(Path('config/funcs.txt'))
        self.assertEqual(funcs[0x2d1e68], ('TkPowerOffCallback', 8))
        self.assertEqual(funcs[0x2f9240], ('InitThread', 0xd4))
        for base, count, step in ((0x30aa5c, 5, 16), (0x325918, 10, 28), (0x373728, 20, 4)):
            self.assertFalse(set(range(base, base + count*step, step)) - fields())

    @unittest.skipUnless(Path('baserom/SCES_504.90').exists(), 'needs retail PAL')
    def test_owner_tables_before_link(self):
        # Exercise the actual owner masks even in a checkout with no shift build.
        parts = audit.sections(Path('baserom/SCES_504.90').read_bytes())
        ins = audit.instructions(parts['.text'])
        funcs = audit.catalogue(Path('config/funcs.txt'))
        owners = fields()
        for section in ('.data', '.rodata'):
            base, raw = parts[section]
            words = {}
            for i, (value,) in enumerate(struct.iter_unpack('<I', raw[:len(raw)//4*4])):
                if moves(value):
                    site = base + 4*i
                    result = 'moved' if site in owners else 'stale'
                    words[site] = (section, value, result)
            for site, value, stride in audit.mixed(words, funcs, ins):
                self.fail(f'Mixed {section} table at {site:#x} -> {value:#x}, stride {stride}')

    @unittest.skipUnless((audit.OUT / 'words.tsv').exists(), 'run make shift-pal for the full link')
    def test_real_growth_tables(self):
        words = audit.slots(audit.OUT / 'words.tsv')
        funcs = audit.catalogue(Path('config/funcs.txt'))
        ins = audit.instructions(audit.sections((audit.OUT / 'control.elf').read_bytes())['.text'])
        audit.check_tables(words, funcs, ins)
        # Regress both the owner and the link, leaving the neighbouring rows intact.
        del funcs[0x133a10]
        words[0x30aa7c] = ('.data', 0x133a10, 'stale')
        with self.assertRaisesRegex(ValueError, '0x30aa7c -> 0x133a10, stride 16, backedge'):
            audit.check_tables(words, funcs, ins)
