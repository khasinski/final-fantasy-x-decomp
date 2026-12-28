#!/usr/bin/env python3
"""Publish reproducible build provenance or inspect the checked-in report."""
import argparse
from concurrent.futures import ProcessPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

if __name__ == "__main__":
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from tools.status_quality import clean, code_only, files, quality

REPORT = Path("docs/progress.json")
BEGIN = "<!-- status.py begin -->"
END = "<!-- status.py end -->"


def compiler_evidence(folder):
    # Copy the small source tree into the container. Compiler temporaries stay
    # outside the checkout, and no disc image is needed to emit assembly.
    subprocess.run([
        "docker", "run", "--rm", "--network", "none", "-v", f"{Path.cwd()}:/work:ro",
        "-v", f"{folder}:/out", "ffx-decomp", "sh", "-ec",
        "mkdir /tmp/measure && cp -R include src overlays config tools iop /tmp/measure/ "
        "&& cd /tmp/measure && python3 -B -m tools.status_probe /out",
    ], check=True, stdout=sys.stderr)


def sound_report(path, evidence):
    from iop.verify_iopsound import IrxImage, load_units

    irx = IrxImage(path)
    version = irx.iopmod["version"]
    if version == 0x214:
        units = load_units()
        size = sum(u["text_end"] - u["text_start"] for u in units)
    else:
        layout = json.loads(Path(f"iop/iopsound/layouts/{version:x}.json").read_bytes())
        units = layout["units"]
        size = layout["code_bytes"]
    code = evidence[hex(version)]
    if sum(entry["bytes"] for entry in code.values()) != size or size > irx.code_end:
        raise ValueError(f"{path}: invalid IOP object sizes")
    return dict(version=hex(version), units=len(units), code=code, c_unit_bytes=size,
                code_alignment=irx.code_end - size, import_table_bytes=irx.text_size - irx.code_end,
                import_stubs=len(irx.import_stubs), text_bytes=irx.text_size,
                source_data={n: irx.sections[n]["size"] for n in (".data", ".rodata")})


def measure(folder):
    from tools.status_effects import measure_effects, object_assembly
    from tools.status_sections import resident
    from tools.targets import REGISTRY, load_reference
    from tools.verify_target import check_vu, sections

    ee = json.loads((folder / "ee.json").read_bytes())
    sound = json.loads((folder / "iop.json").read_bytes())
    objects = folder / "objects"
    asm = object_assembly(objects, json.loads((folder / "effects.json").read_bytes()))
    known = {k: s for k, s in REGISTRY.items() if "elf_sha256" in s}
    unverified = sorted(k for k, s in REGISTRY.items() if not ({"alias", "elf_sha256"} & s.keys()))
    releases = {}
    with ProcessPoolExecutor(max_workers=3) as pool:
        effects = {k: pool.submit(measure_effects, (k, objects, asm)) for k in known}
        for key, spec in known.items():
            raw, driver = load_reference(key, spec)
            layout = spec.get("layout", key)
            releases[key] = dict(layout=layout, elf_sha256=spec["elf_sha256"],
                                 ee=resident(key, ee[layout]), iop=sound_report(driver, sound),
                                 vu1_instructions=check_vu(sections(raw)[".vutext"]))
        for key, job in effects.items():
            _, releases[key]["effects"] = job.result()
            print(f"{key}: verified build and overlay provenance", file=sys.stderr)
    return dict(schema=2, targets=releases, unverified=unverified, quality=quality(),
                whole_game_coverage_percent=None)


def data_summary(targets):
    """Split generated tables out of PAL source without changing the map totals."""
    rows = []
    for key in ["pal", *sorted(targets.keys() - {"pal"})]:
        data = targets[key]["ee"]["data"][".data"]
        counts = data["content"]
        if key == "pal":
            generated = data["generated_in_source"]
            linked = {k: counts["source"][k] - generated[k] for k in ("zero_bytes", "nonzero_bytes")}
            counts = dict(counts, linked=linked, generated=generated)
            groups = (("linked",), ("generated",), (), ("extracted_assets", "unclassified_blob"),
                      (), ("zero_fill",))
        else:
            groups = (("c_data", "linked"), ("generated",), ("callbacks", "recipe"),
                      ("pal_copy",), ("pal_relocated", "pal_converted"), ("zero_fill",))
        cells = []
        total = 0
        for group in groups:
            zeros = sum(counts[k]["zero_bytes"] for k in group)
            nonzero = sum(counts[k]["nonzero_bytes"] for k in group)
            total += zeros + nonzero
            cells.append(f"{zeros:,} / {nonzero:,}")
        if total != data["bytes"] or (key != "pal" and counts["regional_disc"]["bytes"]):
            raise ValueError(f"{key}: incomplete data summary")
        rows.append(f"| {key} | " + " | ".join(cells) + " |")
    return "\n".join(rows)


def summary(report):
    """Render the progress section from the published report."""
    targets = report["targets"]
    pal = targets["pal"]
    ee = pal["ee"]
    code = ee["code"]
    link = ee["link"]
    data = ee["data"][".data"]
    content = data["content"]
    overlay = pal["effects"]
    layouts = {v["layout"] for v in targets.values()}
    drivers = {v["iop"]["version"] for v in targets.values()}
    total = sum(targets[k]["effects"]["detected_functions"] for k in layouts)
    rows = []
    for label, field in (("C without emitted inline assembly", "c"),
                         ("C containing inline assembly", "c_with_asm"),
                         ("Assembly from repository sources", "source_assembly"),
                         ("Assembly generated from the retail ELF", "retail_assembly")):
        row = code[field]
        rows.append(f"| {label} | {row['functions']:,} | {row['bytes']:,} |")
    table = "\n".join(rows)
    return f"""## Progress

The discs use {len(layouts)} distinct EE layouts and {len(drivers)} distinct `IOPSOUND.IRX` drivers.
All of the rebuilt sound drivers match byte for byte.
The [release report](docs/progress.json) lists {len(report['unverified'])} unverified editions separately.
Run `make targets` to see which releases are available locally.

### PAL resident code

| Origin | Linked functions | Function bytes |
|---|---:|---:|
{table}

The [PAL catalogue](config/funcs.txt) counts {ee['catalogue']['c_functions']:,} C entries.
The table counts {code['c']['functions'] + code['c_with_asm']['functions']:,} linked C functions, including local functions.
An inline assembly instruction from a macro or inlined helper puts the entire
function in the second row. Pinning a variable to a register emits no inline
assembly, so functions that only use register pins stay in the first row.
The [source report](docs/progress.json) counts {report['quality']['total']['asm_register_pin']:,} register pins across the tree.
See [how the counts work](docs/REPORTING.md).

### Initialized data

Each cell counts **zero / nonzero bytes** in packed `.data`, including zeros
inside records. [Regional builds](docs/REGIONAL_DATA.md) compile C definitions
with each release's flags. Generated covers the two sine tables. Other source
covers regional callback tables and recipe initializers. The original PAL ELF
still supplies direct copies, pointers for relocation and records for conversion.
The nine other discs supply comparison references and contribute **zero input
bytes** to this section.

| Release | Linked C | Generated | Other source | PAL copy | PAL relocated or converted | Fill |
|---|---:|---:|---:|---:|---:|---:|
{data_summary(targets)}

Of {data['bytes']:,} PAL bytes, C including the sine arrays supplies {data['source']:,}
({content['source']['zero_spans']:,} in entirely zero spans and {content['source']['mixed_spans']:,} in other spans).
PAL copies include {data['extracted_assets']:,} bytes of [identified assets](docs/PAL_C_DATA.md)
and {data['unclassified_blob']:,} unclassified bytes, including {content['unclassified_blob']['zero_spans']:,} in entirely zero spans.
The [PAL data survey](docs/PAL_C_DATA_8C.md) separates generated tables
from manual definitions and describes the assets still counted in the
[unclassified remainder](docs/REPORTING.md#initialized-data-and-fixed-addresses).
The linker map covers {data['link_span']['bytes']:,} bytes, including
{data['link_span']['bytes'] - data['bytes']:,} trailing bytes outside the packed section.
The link has {link['absolute_globals']:,} absolute symbols among {link['globals']:,} globals and
{link['after_text_bytes']:,} bytes between linked `.text` and the fixed start of `.data`.

### Battle effects

Each unit or selected function is checked separately after relocation.
All {total:,} detected function instances match across the distinct layouts.
The denominator is heuristic. PAL has {overlay['detected_bytes']:,} detected function
bytes including repeated code and {overlay['distinct_bytes']:,} bytes after
[relocation-aware deduplication](docs/REPORTING.md#battle-effects).

PAL VU1 microcode builds from [assembly sources](vu) ({pal['vu1_instructions']:,} instructions).
The [Sony SDK modules](docs/IOP_VU_INVENTORY.md) are outside this scope.

Run `make progress` to regenerate the report and this section."""


def replace_block(text, start, stop, content):
    before, begin, rest = text.partition(start)
    _, end, after = rest.partition(stop)
    if not begin or not end or text.count(start) != 1 or text.count(stop) != 1:
        raise ValueError(f"Expected one generated section starting with {start}")
    return before + begin + "\n" + content + "\n" + end + after


def render(readme, report):
    intro = (f"The rebuilt main ELF matches the original byte for byte on all "
             f"{len(report['targets'])} identified discs.")
    readme = replace_block(readme, "<!-- status.py intro -->", "<!-- status.py /intro -->", intro)
    return replace_block(readme, BEGIN, END, summary(report))


def write_report(report, path):
    raw = json.dumps(report, indent=2, sort_keys=True) + "\n"
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(raw)


def publish(folder):
    report = measure(folder)
    path = Path("README.md")
    text = render(path.read_text(), report)
    write_report(report, REPORT)
    path.write_text(text)
    return report


def estimate():
    """Compatibility for old partial source trees without release layouts."""
    sizes = {n: int(size, 0) for n, addr, size in map(str.split, Path("config/funcs.txt").read_text().splitlines())
             if int(addr, 0) not in (0x17a600, 0x186c00)}
    policy = Path("config/handwritten.txt")
    hand = {l.split()[0] for l in policy.read_text().splitlines() if l and not l.startswith("#")} if policy.exists() else set()
    defined = set()
    for path in Path("src").rglob("*.c"):
        text = re.sub(r"^#(?:if|ifdef).*?^#else\n(.*?)^#endif", r"\1", clean(path.read_text()), flags=re.M | re.S)
        defined.update(re.findall(r"\b(\w+)\s*\([^;{}]*\)\s*\{", text))
    done = sizes.keys() & defined - hand
    matched = sum(sizes[n] for n in done)
    total = sum(sizes.values())
    result = dict(metric="Unverified source-only estimate", rom_verified=False, whole_game_coverage_percent=None,
                  known_ee_estimate=None, other_scopes={"IOP": {"coverage_percent": None}},
                  resident_elf=dict(c_functions=len(done), c_function_bytes=matched,
                                    policy_assembly_bytes=sum(sizes[n] for n in hand & sizes.keys()),
                                    coverage_percent=100 * matched / total))
    size = Path("docs/ee-overlay-code-size.json")
    audit = Path("docs/ee-overlay-audit.json")
    if size.exists() and audit.exists():
        counts = json.loads(size.read_text())["measurements"]
        matched += json.loads(audit.read_text())["build_status"]["matched_code_bytes"]
        result["known_ee_estimate"] = dict(
            coverage_percent=100 * matched / (total + counts["detected_instruction_bytes"]),
            span_scenario_percent=100 * matched / (total + counts["code_region_span_bytes"]),
            span_scenario_is_confidence_interval=False)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path("."))
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--write-report", type=Path)
    parser.add_argument("--debt", action="store_true")
    action = parser.add_mutually_exclusive_group()
    action.add_argument("--check", action="store_true")
    action.add_argument("--publish", action="store_true")
    action.add_argument("--grep-input", action="store_true")
    args = parser.parse_args()
    os.chdir(args.root)
    if args.grep_input:
        for _, text in files():
            print(code_only(clean(text)))
        return
    if args.publish:
        with tempfile.TemporaryDirectory() as work:
            folder = Path(work).resolve()
            compiler_evidence(folder)
            report = publish(folder)
    elif not Path("config/targets.json").exists() and not args.check:
        report = estimate()
    else:
        report = json.loads(REPORT.read_bytes())
    if args.check:
        text = Path("README.md").read_text()
        if render(text, report) != text:
            parser.error("README and docs/progress.json disagree. Run make progress.")
        print("README matches docs/progress.json")
        return
    if args.write_report:
        write_report(report, args.write_report)
    if args.json:
        print(json.dumps(report, indent=2))
    elif args.debt:
        for path, text in files():
            for n, line in enumerate(text.splitlines(), 1):
                for kind in re.findall(r"DEBT\((\w+)\)", line):
                    print(f"{kind} {path}:{n}")
    elif "targets" in report:
        print(summary(report))
    else:
        print(report["metric"])


if __name__ == "__main__":
    main()
