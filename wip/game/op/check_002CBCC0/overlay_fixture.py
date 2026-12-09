"""Build a retail/C comparison fixture for an effect overlay using the local EE toolchain."""
import re
import shutil
import tempfile
from pathlib import Path

import importlib.util

SUPPORT = Path(__file__).resolve().parent
ROOT = SUPPORT.parents[3]
SPEC = importlib.util.spec_from_file_location("ee_fixtures", SUPPORT / "check.py")
EE = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(EE)

def compare(cid, args, start, size, header, source, routine_name, callbacks, driver, entry_file, cases, control_offset, includes=(), cflags=()):
    aliases = dict(re.findall(r"^#define (\w+) ((?:D|func)_[0-9A-F]{8})$", header, re.M))
    original = 0x1B00000 + start
    routines = {name: int(name.split("_")[1], 16) for name in set(re.findall(r"func_[0-9A-F]{8}", source))}
    # Shared inline helpers can call routines absent from the controller source.
    for name in re.findall(r"\bhook_(func_[0-9A-F]{8})\s*\(", driver.read_text()):
        routines[name] = int(name.split("_")[1], 16)
    routines.update({key: int(sym.split("_")[1], 16) for key, sym in aliases.items()
                     if sym.startswith("func_") and key not in {routine_name, *callbacks}})
    with tempfile.TemporaryDirectory(prefix=f"ffx-fixture-{cid}-") as path:
        temp = Path(path).resolve()
        shutil.copyfile(SUPPORT / "build.sh", temp / "build.sh")
        for include in (SUPPORT / "compare_effect.inc.c", *includes):
            shutil.copyfile(include, temp / include.name)
        if cflags:
            (temp / "trial.cflags").write_text("".join(flag + "\n" for flag in cflags))
        (temp / "trial.c").write_text(header.replace(aliases[routine_name], "trial") + source)
        (temp / "driver.c").write_text(header + driver.read_text())
        data = (ROOT / f"build/overlay-audit/overlay-group11-file{cid:05}.bin").read_bytes()
        (temp / "original.bin").write_bytes(data[start:start+size])
        entry = entry_file.read_text()
        sections = [(original, '.original : { *(.original) }')]
        for name, addr in routines.items():
            section = f".hook{addr:x}"
            entry += f'\n.section {section},"ax"\nj hook_{name}\nnop\n'
            sections.append((addr, f"{section} : {{ *({section}) }}"))
        (temp / "entry.s").write_text(entry)
        sections.extend([(0x100000, ".start : { /tmp/job/entry.o(.text) }"),
                         (0x800000, ".text : { *(.text*) } .rodata : { *(.rodata*) } .data : { *(.data*) } .bss : { *(.bss*) *(COMMON) }")])
        lines = [f". = {addr:#x}; {spec}" for addr, spec in sorted(sections)]
        syms = set(aliases.values()) | {name for name in routines if name.startswith("func_")}
        lines += [f"{sym} = 0x{sym.split('_')[1]};" for sym in sorted(syms)]
        (temp / "layout.ld").write_text("ENTRY(_start)\nSECTIONS {\n" + "\n".join(lines) + f"\noriginal = {original:#x};\n}}\n")
        EE.compile_and_run(temp, args, original, tuple(routines.values()), cases, control_offset)
