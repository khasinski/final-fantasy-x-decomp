"""Reporting checks that run without disc inputs or the PS2 toolchains."""
from collections import Counter
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

from tools.ee_elf import LAYOUTS
from tools.status import render
from tools.status_probe import emitted_functions
from tools.status_quality import clean, counts
from tools.status_sections import DATA, KINDS, Provenance, content_counts, link_facts

ROOT = Path(__file__).resolve().parents[1]


class PublishedReport(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = json.loads((ROOT / "docs/progress.json").read_bytes())
        cls.readme = (ROOT / "README.md").read_text()

    def test_readme_matches_published_report(self):
        self.assertEqual(self.readme, render(self.readme, self.report))

    def test_regional_data_origins(self):
        for key, target in self.report["targets"].items():
            if key == "pal":
                continue
            with self.subTest(target=key):
                data = target["ee"]["data"][".data"]
                rows = data["content"]
                recipe = ROOT / f"config/ee_data/{target['layout']}.json"
                policy = json.loads(recipe.read_bytes())["c_data"]
                self.assertEqual(rows["c_data"]["bytes"] + rows["generated"]["bytes"], policy["bytes"])
                self.assertEqual(rows["generated"]["nonzero_bytes"], 32646)
                self.assertEqual(rows["regional_disc"]["bytes"], 0)
                for row in rows.values():
                    self.assertEqual(row["zero_bytes"] + row["nonzero_bytes"], row["bytes"])
                self.assertEqual(sum(r["bytes"] for r in rows.values()), data["bytes"])
                for name in ("pal_copy", "pal_relocated", "pal_converted", "zero_fill"):
                    self.assertEqual(rows[name]["bytes"], data[name.replace("pal_", "retail_")])
        rows = self.report["targets"]["intl"]["ee"]["data"][".data"]["content"]
        self.assertEqual(sum(r["nonzero_bytes"] for r in rows.values()), 467890)
        self.assertEqual(rows["c_data"]["nonzero_bytes"], 8005)

    def test_pal_asset_accounting(self):
        data = self.report["targets"]["pal"]["ee"]["data"][".data"]
        self.assertEqual(data["generated_in_source"], dict(bytes=32768, zero_bytes=122, nonzero_bytes=32646))
        self.assertEqual(sum(data["assets"].values()), data["extracted_assets"])
        self.assertEqual(data["retail_elf"], data["extracted_assets"] + data["unclassified_blob"])
        for kind, row in data["content"].items():
            self.assertEqual(row["zero_spans"] + row["mixed_spans"], data[kind])
            self.assertEqual(row["zero_bytes"] + row["nonzero_bytes"], data[kind])
        self.assertEqual(sum(r["nonzero_bytes"] for r in data["content"].values()), 467811)

    def test_check_rejects_stale_number(self):
        with tempfile.TemporaryDirectory() as d:
            root = Path(d)
            (root / "docs").mkdir()
            (root / "README.md").write_text(self.readme)
            report = json.loads((ROOT / "docs/progress.json").read_bytes())
            report["targets"]["pal"]["ee"]["code"]["c"]["bytes"] += 1
            (root / "docs/progress.json").write_text(json.dumps(report))
            run = subprocess.run([sys.executable, "-I", ROOT / "tools/status.py", "--root", d, "--check"],
                                 capture_output=True, text=True)
            self.assertNotEqual(run.returncode, 0)
            self.assertIn("README and docs/progress.json disagree", run.stderr)

    def test_every_registered_release(self):
        specs = json.loads((ROOT / "config/targets.json").read_bytes())
        targets = self.report["targets"]
        self.assertEqual(set(targets), {k for k, s in specs.items() if "elf_sha256" in s})
        self.assertEqual(self.report["unverified"],
                         sorted(k for k, s in specs.items() if k not in targets and "alias" not in s))
        for key, target in targets.items():
            with self.subTest(target=key):
                self.assertEqual(target["elf_sha256"], specs[key]["elf_sha256"])
                layout = specs[key].get("layout", key)
                spans = LAYOUTS[layout].sections()
                ee = target["ee"]
                code = ee["code"]
                self.assertEqual(sum(code[k]["bytes"] for k in KINDS)
                                 + code["embedded_data"] + code["zero_fill"], spans[".text"][1])
                for name in DATA:
                    data = ee["data"][name]
                    self.assertEqual(data["bytes"], spans[name][1])
                    self.assertEqual(data["bytes"], data["source"] + data["retail_elf"] + data["zero_fill"])
                    self.assertEqual(data["retail_elf"], sum(data[k] for k in
                                     ("retail_copy", "retail_relocated", "retail_converted")))
                if key == "pal":
                    self.assertGreaterEqual(ee["data"][".data"]["link_span"]["bytes"], spans[".data"][1])
                    self.assertLessEqual(ee["link"]["absolute_globals"], ee["link"]["globals"])
                else:
                    self.assertEqual(ee["retail_input"], "pal")
                    fixed = ee["fixed"]
                    self.assertEqual(fixed["retail_functions"], code["retail_assembly"]["functions"])
                    self.assertEqual(fixed["text_total"], fixed["whole_units"] +
                                     fixed["individual_functions"] + fixed["retail_functions"])
                expected = json.loads((ROOT / f"config/overlay_targets/{layout}.json").read_bytes())["expected"]
                effects = target["effects"]
                for field, name in (("bytes", "code_bytes"), ("functions", "functions")):
                    total = effects["detected_" + field]
                    self.assertEqual(total, expected[name])
                    self.assertEqual(total, sum(effects["code"][k][field] for k in KINDS))
                    self.assertLessEqual(effects["distinct_" + field], total)
                    self.assertGreater(effects["distinct_" + field], 0)
                self.assertGreater(effects["code"]["c_with_asm"]["bytes"], 0)
                sound = target["iop"]
                self.assertEqual(sound["c_unit_bytes"], sum(sound["code"][k]["bytes"] for k in KINDS))
                self.assertEqual(sound["text_bytes"], sound["c_unit_bytes"] + sound["code_alignment"]
                                 + sound["import_table_bytes"])

    def test_directory_totals(self):
        q = self.report["quality"]
        counts = Counter()
        for row in q["directories"].values():
            counts.update(row)
        self.assertEqual(counts, Counter(q["total"]))


class Classification(unittest.TestCase):
    def test_zero_storage_and_zero_bytes_are_different(self):
        counts = content_counts(b"\0\0A\0\0\0B", [2, 6], [("source", 0, 4), ("blob", 4, 7)])
        self.assertEqual(counts["source"], dict(zero_spans=2, mixed_spans=2, zero_bytes=3, nonzero_bytes=1))
        self.assertEqual(counts["blob"], dict(zero_spans=2, mixed_spans=1, zero_bytes=2, nonzero_bytes=1))

    def test_section_starts_are_not_symbol_addresses(self):
        script = ". = 0x100000;\nflag = 0x300500;\n . = 0x300500;\n"
        parts = {".text": (0x100000, b""), ".data": (0x300500, b"")}
        with patch("tools.status_sections.symbols", return_value=[]), \
                patch("tools.status_sections.sections", return_value=parts), \
                patch.object(Path, "read_text", return_value="PROVIDE(flag = D_00300500);"):
            result = link_facts(b"", script)
        self.assertEqual(result["section_addresses"], 2)
        self.assertEqual(result["symbol_addresses"], 1)
        self.assertEqual(result["fallback_addresses"], 0)

    def test_compiler_markers_after_inlining(self):
        assembly = """
#APP
.include "hand.s"
#NO_APP
.ent plain
plain:
    jr $31
.end plain
.ent	caller
caller:
#APP
    lqc2 $vf01, 0($4)
#NO_APP
.end caller
.ent barrier
#APP
#NO_APP
.end barrier
"""
        self.assertEqual(emitted_functions(assembly), {"plain": False, "caller": True, "barrier": True})

    def test_overrides_replace_pal_bytes(self):
        trace = Provenance({k: (100, 24) for k in DATA})
        trace.place(".data", 100, 20, "pal_copy")
        trace.place(".data", 100, 4, "linked")
        trace.place(".data", 104, 4, "pal_relocated")
        trace.place(".data", 108, 4, "menu_shapes")
        self.assertEqual(trace.report()[".data"], dict(bytes=24, source=4, retail_elf=16,
                         zero_fill=4, retail_copy=8, retail_relocated=4, retail_converted=4))
        trace.place(".data", 112, 4, "grid_particles")
        rows = trace.content(bytes(range(16)) + bytes(8))
        self.assertEqual(rows["pal_converted"], dict(bytes=8, zero_bytes=0, nonzero_bytes=8))
        self.assertEqual(rows["recipe"]["bytes"], 0)

    def test_instruction_fragments_are_not_empty_barriers(self):
        text = r'''
#define LOAD(n) "lqc2 $vf" #n ", 0(%0)\n\t"
#define MOVE(n) LOAD(n) "vadd.xyz $vf1, $vf2, $vf3"
#define VU() __asm__ volatile(MOVE(2) : : "r" (ptr))
#define SAVE(base, slot) "sq $16, " #slot "(" #base ")"
asm volatile(SAVE(%0, %1) : : "r"(p), "i"(off));
'''
        self.assertEqual(counts(clean(text)), Counter(asm_vu0_mmi=1, asm_plain_mips=1))

    def test_header_helpers(self):
        for name in ("include/vu0.h", "overlays/shared/draw/vu0_overlay.h"):
            with self.subTest(header=name):
                row = counts(clean((ROOT / name).read_text()))
                self.assertGreater(row["asm_vu0_mmi"], 0)

    def test_comments_literals_and_multiline_templates(self):
        text = r'''
/* goto; asm("nop"); */ const char *s = "// goto temp_f";
#define OP() __asm__ volatile ("" \
   "lqc2 $vf1, 0(%0)\n" \
   "vadd.xyz $vf2,$vf1,$vf0" : : "r" (ptr))
register int x asm("$3");
asm volatile("" ::: "memory");
extern int y __asm__("alias");
asm("syscall");
asm("nop");
*(volatile int *)(ptr + 0x10) = 1; // var_test
goto finish;
(int *)0xb0001000; (void *)0; (T *)0x1234UL;
'''
        self.assertEqual(counts(clean(text)), Counter(
            asm_vu0_mmi=1, asm_register_pin=1, asm_empty_barrier=1, asm_symbol_alias=1,
            asm_system=1, asm_plain_mips=1, goto=1, offset_deref=1, pointer_mmio=1,
            pointer_null=1, pointer_literal=1))
