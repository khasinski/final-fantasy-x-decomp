"""Compiler evidence for tools/status.py. Run inside the build container."""
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import subprocess
import sys
import tempfile

from tools import overlay_targets as ov
from tools.targets import REGISTRY
from tools.verify_target import CC, sections, unit_defines, unit_flags, unit_source


def emitted_functions(text):
    """Report only compiler functions. File-scope assembly is outside .ent/.end."""
    result = {}
    current = None
    for line in text.splitlines():
        token = line.strip()
        if token.startswith(".ent\t") or token.startswith(".ent "):
            current = token.split()[1].split(",")[0]
            result[current] = False
        elif token.startswith(".end\t") or token.startswith(".end "):
            current = None
        elif token == "#APP" and current:
            result[current] = True
    return result


def probe(cc, flags, src):
    cmd = [cc, "-S", *flags, src, "-o", "-"]
    run = subprocess.run(cmd, capture_output=True)
    if run.returncode:
        raise ValueError(f"{src}: {run.stderr.decode(errors='replace')}")
    return emitted_functions(run.stdout.decode("latin1"))


def ee_job(job):
    key, unit, defines = job
    source = unit_source(unit)
    if source.suffix == ".S":
        return key, unit, {}
    flags = unit_flags(None if key == "pal" else key, unit)
    if not unit.startswith("sdk/newlib/"):
        flags += ["-g0", "-Iinclude", "-DINCLUDE_ASM_USE_MACRO_INC=0"]
        if key != "pal":
            flags.append("-DFFX_PARTIAL_EE")
    return key, unit, probe(CC, flags + ["-D" + d for d in defines], source)


def jobs(keys):
    for key in keys:
        if key == "pal":
            for line in Path("config/units.txt").read_text().splitlines():
                if line.strip() and not line.startswith("#"):
                    yield key, line.split()[0], []
        else:
            layout = json.loads(Path("config/targets", key + ".json").read_bytes())
            units = set(layout["units"]) | {f["unit"] for f in layout.get("functions", {}).values()}
            for unit in sorted(units):
                yield key, unit, unit_defines(key, layout, unit)


def sound_evidence():
    """Inspect the same IOP compiler assembly and objects used by the IRX verifier."""
    from iop import port_sound, verify_iopsound as sound
    from tools.status_sections import code_totals, symbols

    units = sound.load_units()
    result = {}
    layouts = {int(p.stem, 16): json.loads(p.read_bytes()) for p in port_sound.LAYOUTS.glob("*.json")}
    for version, layout in [(0x214, None), *sorted(layouts.items())]:
        records = []
        with tempfile.TemporaryDirectory() as temp:
            work = Path(temp)
            if layout:
                selected = [u for u in units if u["name"] in layout["units"]]
                objects = port_sound.compile_objects(selected, work, layout["stdio"], version=version)
            else:
                def compile_one(unit):
                    return unit["name"], sound._compile_object(unit, work, sound.PAL_RODATA)

                with ThreadPoolExecutor(6) as pool:
                    objects = dict(pool.map(compile_one, units))
            for obj in objects.values():
                evidence = emitted_functions(obj.with_suffix(".s").read_text())
                blob = obj.read_bytes()
                text = sections(blob)[".text"][1]
                functions = [(n, a, s) for n, a, s, info, index in symbols(blob)
                             if info & 15 == 2 and index not in (0, 0xfff1)]
                if {n for n, _, _ in functions} != evidence.keys():
                    raise ValueError(f"{obj}: compiler and assembler disagree on functions")
                # Some period objects omit st_size. The next symbol (or the
                # section end) bounds the body in these tightly packed units.
                functions.sort(key=lambda row: row[1])
                if not functions or functions[0][1]:
                    raise ValueError(f"{obj}: missing initial IOP symbol")
                ends = [addr for _, addr, _ in functions[1:]] + [len(text)]
                for (name, addr, size), end in zip(functions, ends):
                    if end <= addr or size not in (0, end - addr):
                        raise ValueError(f"{obj}: {name} has size {size}, span {end - addr}")
                    records.append(("c_with_asm" if evidence[name] else "c", end - addr))
        result[hex(version)] = code_totals(records)
    return result


def main(out):
    # The compiler-only tree has no Ninja build directory.
    from tools.pal_sine import generate
    generate()
    (out / "iop.json").write_text(json.dumps(sound_evidence()))
    keys = [k for k, s in REGISTRY.items() if "elf_sha256" in s and "layout" not in s]
    folder = out / "objects"
    folder.mkdir(exist_ok=True)
    overlay_jobs = {(ov.source_index(k, i), ov.variant(k, item["cid"] - ov.FIRST_PAL, u))
                    for i, u in enumerate(ov.RELEASE_UNITS) for k in keys
                    for item in ov.release_layouts(k, u)}

    def overlay_job(job):
        i, version = job
        cc, flags = ov.compile_options(i, version)
        evidence = probe(cc, flags, ov.RELEASE_UNITS[i]["src"])
        ov.compile_one(folder, i, version)
        return ov.object_name(i, version), evidence

    with ThreadPoolExecutor(8) as pool:
        ee = {k: {} for k in keys}
        for key, unit, evidence in pool.map(ee_job, jobs(keys)):
            ee[key][unit] = evidence
        (out / "ee.json").write_text(json.dumps(ee))
        print(f"Inspected EE compiler output for {len(keys)} layouts", flush=True)
        effects = dict(pool.map(overlay_job, sorted(overlay_jobs)))
        (out / "effects.json").write_text(json.dumps(effects))
        print(f"Inspected {len(effects)} effect objects", flush=True)


if __name__ == "__main__":
    main(Path(sys.argv[1]))
