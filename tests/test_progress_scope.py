import importlib.util
import json
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

REPO = Path(__file__).resolve().parents[1]


class ProgressScopeTests(unittest.TestCase):
    def fixture(self, root, overlays=True, matched=0):
        for name in ('config', 'src', 'docs'):
            (root/name).mkdir()
        (root/'config/funcs.txt').write_text('func_00101000 0x101000 0x64\nfunc_00102000 0x102000 0x12c\n')
        (root/'src/sample.c').write_text('void func_00101000(void) {}\nINCLUDE_ASM("sample", func_00102000);\n')
        if overlays:
            (root/'docs/ee-overlay-code-size.json').write_text(json.dumps({'measurements': {
                'detected_instruction_bytes': 600, 'code_region_span_bytes': 1000,
                'exact_byte_distinct_inferred_routine_piece_bytes': 1}}))
            (root/'docs/ee-overlay-audit.json').write_text(json.dumps({
                'conclusions': {'battle_containers': 2, 'unique_battle_payload_sha256': 2},
                'build_status': {'matched_code_bytes': matched, 'matched_containers': int(matched>0)}}))

    def run_status(self, root, *extra):
        result = subprocess.run([sys.executable, '-I', str(REPO/'tools/status.py'),
                                 '--root', str(root), '--json', *extra],
                                capture_output=True, text=True, check=True)
        return json.loads(result.stdout)

    def test_weighted_bytes_and_repeated_overlay_bytes(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d);self.fixture(root)
            r=self.run_status(root)
            self.assertEqual(r['resident_elf']['coverage_percent'], 25)
            self.assertEqual(r['known_ee_estimate']['coverage_percent'], 10)
            self.assertAlmostEqual(r['known_ee_estimate']['span_scenario_percent'], 100/14)
            self.assertFalse(r['known_ee_estimate']['span_scenario_is_confidence_interval'])
            self.assertIsNone(r['whole_game_coverage_percent'])
            self.assertIsNone(r['other_scopes']['IOP']['coverage_percent'])
            self.assertFalse(r['rom_verified'])

    def test_nested_function_has_its_own_catalogue_entry(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            self.fixture(root)
            (root/'src/sample.c').write_text(
                'void func_00101000(void) {\n'
                '    void func_00102000(void) { }\n'
                '    func_00102000();\n}\n')
            self.assertEqual(self.run_status(root)['resident_elf']['c_functions'], 2)

    def test_missing_overlay_inventory_is_unknown(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d);self.fixture(root, overlays=False)
            r=self.run_status(root)
            self.assertIsNone(r['known_ee_estimate'])
            self.assertIsNone(r['whole_game_coverage_percent'])

    def test_partial_overlay_progress_and_saved_json(self):
        with tempfile.TemporaryDirectory() as d:
            root=Path(d);self.fixture(root, matched=120)
            destination=root/'report.json'
            r=self.run_status(root, '--debt', '--write-report', str(destination))
            self.assertEqual(r['known_ee_estimate']['coverage_percent'], 22)
            self.assertEqual(json.loads(destination.read_text()), r)


class OverlayClassificationTests(unittest.TestCase):
    def test_jump_to_conditional_fallthrough(self):
        spec = importlib.util.spec_from_file_location('overlay_map', REPO/'tools/overlay_map.py')
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        target = (module.BASE + 0x50) >> 2
        words = [0] * 16 + [0x08000000 | target, 0, 0x14400003, 0,
                            0x24020001, 0, 0x03e00008, 0]
        seen, calls = module.trace(words, len(words) * 4, [0x40, 0x48])
        self.assertIn(0x50, seen)
        self.assertNotIn(0x50, calls)
        words[16] = 0x0c000000 | target
        self.assertIn(0x50, module.trace(words, len(words) * 4, [0x40])[1])

    def test_compiler_emitted_mmi(self):
        spec = importlib.util.spec_from_file_location('overlay_map', REPO/'tools/overlay_map.py')
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        # por t6,zero,zero followed by a quadword store.
        self.assertEqual(module.classify_policy_asm([0x700074A9, 0x7C4E0000]), [])
        # mult1, div1 and mflo1 in the matching C body at 09397:01B02C30.
        self.assertEqual(module.classify_policy_asm([0x72028018, 0x7203001A, 0x70008012]), [])
        self.assertEqual(module.classify_policy_asm([0x710974A9]), ['mmi'])


class DecoderTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        spec=importlib.util.spec_from_file_location('overlay_audit', REPO/'tools/audit_overlays.py')
        cls.module=importlib.util.module_from_spec(spec);spec.loader.exec_module(cls.module)

    def test_both_backreference_formats_and_prefix(self):
        for kind, command in [(1, 0x88), (2, 0x90)]:
            packet=bytes([kind])+struct.pack('<I', 7)+b'\x03abc'+bytes([command,2,0])
            self.assertEqual(self.module.decode(packet), b'abcabca')
            self.assertEqual(self.module.decode(packet, 4), b'abca')

    def test_zero_history_and_rle(self):
        for kind in [1, 2]:
            packet=bytes([kind])+struct.pack('<I', 9)+b'\x80\x00\x7e\x00A\x7f\x02\x00B\x00'
            self.assertEqual(self.module.decode(packet), b'\0\0\0AAAABB')


if __name__=='__main__':
    unittest.main()
