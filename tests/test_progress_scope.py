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

    def test_host_fallback_does_not_count_as_compiled_ee_code(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            self.fixture(root)
            (root / "config/handwritten.txt").write_text("func_00101000 convention\n")
            (root / "src/sample.c").write_text(
                '#ifdef __R5900__\nINCLUDE_HASM("sample", func_00101000);\n#else\n'
                'void func_00101000(void) {}\n#endif\nvoid func_00102000(void) {}\n')
            metrics = self.run_status(root)["resident_elf"]
            self.assertEqual(metrics["policy_assembly_bytes"], 100)
            self.assertEqual(metrics["c_function_bytes"], 300)

    def test_release_signatures_with_a_shared_body(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            self.fixture(root)
            (root / "src/sample.c").write_text(
                "#ifdef FFX_TARGET_JP\nvoid earlier(void)\n#else\n"
                "void func_00101000(int value)\n#endif\n{\n}\n"
                "void func_00102000(void);\n")
            self.assertEqual(self.run_status(root)["resident_elf"]["c_functions"], 1)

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
    def test_full_rebuilt_handwritten_alias(self):
        spec = importlib.util.spec_from_file_location('overlay_map', REPO/'tools/overlay_map.py')
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        name, address = 'sample_hasm', 0x101000
        body = bytes(range(16))
        # ELF32 section table followed by executable text, symbol names and one function symbol.
        text_offset = 52 + 4 * 40
        strings = b'\0' + name.encode() + b'\0'
        names_offset = text_offset + len(body)
        symbol_offset = names_offset + len(strings)
        header = struct.pack('<16sHHIIIIIHHHHHH', b'\x7fELF\x01\x01\x01', 2, 8, 1, address,
                             0, 52, 0, 52, 0, 0, 40, 4, 0)
        sections = bytes(40) + struct.pack('<10I', 0, 1, 6, address, text_offset, len(body), 0, 0, 4, 0)
        sections += struct.pack('<10I', 0, 3, 0, 0, names_offset, len(strings), 0, 0, 1, 0)
        sections += struct.pack('<10I', 0, 2, 0, 0, symbol_offset, 32, 2, 1, 4, 16)
        symbol = struct.pack('<IIIBBH', 1, address, len(body), 0x12, 0, 1)
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for subdir in ('config', 'build', 'overlays'):
                (root/subdir).mkdir()
            (root/'build/SCES_504.90.elf').write_bytes(header + sections + body + strings + bytes(16) + symbol)
            (root/'sample.c').write_text(f'INCLUDE_HASM("sample", {name});\n')
            (root/'config/handwritten.txt').write_text(f'{name} cop2\n')
            (root/'config/funcs.txt').write_text(f'{name} {address:#x} {len(body):#x}\n')
            (root/'overlays/handwritten_aliases.json').write_text(json.dumps({
                'resident_symbol': name, 'resident_source': 'sample.c', 'containers_by_offset': {'0x4': [1]}}))
            overlay = root/'overlay-group11-file00001.bin'
            overlay.write_bytes(b'head' + body + b'tail')
            self.assertEqual(module.verify_placements(root, root), {(1, 4): (name, len(body))})
            for changed in (body[:-1] + bytes([body[-1] ^ 1]), body[:-1]):
                overlay.write_bytes(b'head' + changed)
                with self.assertRaisesRegex(ValueError, 'complete bytes differ'):
                    module.verify_placements(root, root)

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
