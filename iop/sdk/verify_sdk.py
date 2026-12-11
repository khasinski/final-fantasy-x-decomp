#!/usr/bin/env python3
"""Byte-exact build verifier for the Sony SDK IOP modules on the FFX disc.

Each module lives in iop/sdk/<module>/ with a module.json:

    {
      "module": "EESYNC",                 # IOPRP234.IMG entry or standalone file name (e.g. "SIO2MAN.IRX")
      "units": [                          # link order of .text
        {"src": "eesync.c"},              # C, compiled with iop-gcc 2.8.1 -O2 -G0, assembled with gas 2.9.1 -g
        {"src": "tables.S"},              # assembly (export/import tables), run through cpp
        {"incbin": ["0x100", "0x180"]}    # not yet decompiled: original .text bytes
      ],
      "names": {"ioman_4": "open"},       # import stub names for tables generated with --gen-tables
      "align": 16                         # optional: pad every unit's sections to this boundary (Sony's objects
    }                                     # have 16-byte aligned sections; ours are 4-byte aligned); a unit may
                                          # override it with its own "align"

The modules are relocatable ELFs linked at 0, so linking the units at the original
section addresses reproduces the stored bytes (addends are kept in place). The
verifier compares .text, .rodata and .data byte for byte, and the relocation
entries (offset, type) of every C/asm unit against the original.

The Sony build assembled with -g (gas then leaves delay slots after macro
instructions such as `la` unfilled); without it fdputs in STDIO differs.

usage (inside the ffx-decomp container, from the repo root):
    python3 iop/sdk/verify_sdk.py                    # all modules
    python3 iop/sdk/verify_sdk.py EESYNC STDIO
    python3 iop/sdk/verify_sdk.py --extract          # write build/iopsdk/<MODULE>.irx from the ISO
    python3 iop/sdk/verify_sdk.py --gen-tables EESYNC START   # print tables.S for .text[START:]
    python3 iop/sdk/verify_sdk.py --diff EESYNC      # instruction diff of .text
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
SDK_DIR = ROOT / "iop" / "sdk"
ISO = ROOT / "baserom" / "Final Fantasy X (Europe, Australia).iso"
INVENTORY = ROOT / "docs" / "iop-vu-inventory.json"
OUT = ROOT / "build" / "iopsdk"

IOP_GCC = ROOT / "tools/cc/iop-gcc2.8.1/bin/iop-gcc"
IOP_GCC_B = ROOT / "tools/cc/iop-gcc2.8.1/lib/gcc-lib/mipsel-scei-elfl/2.8.1/"
IOP_AS = ROOT / "tools/cc/iop-as-2.9/as"
CFLAGS = ["-O2", "-G0"]
ASFLAGS = ["-EL", "-mcpu=r3000", "-G0", "-g"]

R_NAMES = {2: "R_MIPS_32", 4: "R_MIPS_26", 5: "R_MIPS_HI16", 6: "R_MIPS_LO16"}


# ---------------------------------------------------------------- module bytes

def inventory_entries() -> dict[str, dict]:
    inv = json.loads(INVENTORY.read_text())["iop"]
    out = {}
    for e in inv["standalone_irx"]:
        if e["classification"] == "sdk":
            out[e["name"]] = dict(e, lba=e["lba"], offset=0)
    for img in inv["ioprp_images"]:
        for m in img["modules"]:
            out[m["name"]] = dict(m, lba=img["lba"])
    return out


def module_bytes(name: str) -> bytes:
    path = OUT / f"{name}.irx"
    e = inventory_entries()[name]
    if not path.exists():
        with open(ISO, "rb") as f:
            f.seek(e["lba"] * 2048 + e["offset"])
            data = f.read(e["file_bytes"])
        OUT.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)
    data = path.read_bytes()
    if hashlib.sha256(data).hexdigest() != e["sha256"]:
        raise SystemExit(f"{name}: sha256 mismatch for {path}")
    return data


class Elf:
    def __init__(self, data: bytes):
        self.data = data
        shoff, = struct.unpack_from("<I", data, 32)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 46)
        hdrs = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
        stroff = hdrs[shstrndx][4]
        self.sec = {}
        self.order = []
        for i, h in enumerate(hdrs):
            nm = data[stroff + h[0]:data.index(b"\0", stroff + h[0])].decode()
            self.sec[nm] = dict(idx=i, type=h[1], addr=h[3], off=h[4], size=h[5], link=h[6], info=h[7])
            self.order.append(nm)

    def bytes(self, name: str) -> bytes:
        s = self.sec.get(name)
        if not s or s["type"] == 8:
            return b""
        return self.data[s["off"]:s["off"] + s["size"]]

    def relocs(self, target: str) -> list[tuple[int, int]]:
        """(offset, type) of REL entries applying to section `target`."""
        t = self.sec.get(target)
        out = []
        if not t:
            return out
        for s in self.sec.values():
            if s["type"] == 9 and s["info"] == t["idx"]:
                for i in range(0, s["size"], 8):
                    off, info = struct.unpack_from("<II", self.data, s["off"] + i)
                    out.append((off, info & 0xFF))
        return sorted(out)


# ---------------------------------------------------------------- tables generator

def gen_tables(name: str, start: int, names: dict[str, str]) -> str:
    """Assembly for the export/import tables at .text[start:] of the original module."""
    elf = Elf(module_bytes(name))
    text = elf.bytes(".text")
    rel = dict(elf.relocs(".text"))
    words = [struct.unpack_from("<I", text, i)[0] for i in range(0, len(text), 4)]
    lines = ["/* Generated by iop/sdk/verify_sdk.py --gen-tables; export/import tables. */",
             "    .text", "    .set noreorder", ""]
    i = start // 4
    n = len(words)
    local = {words[k // 4] for k in rel if k >= start and rel[k] == 2 and words[k // 4] >= start}
    while i < n:
        w = words[i]
        if i * 4 in local:
            lines.append(f"    .globl exp_{i * 4:x}")
            lines.append(f"exp_{i * 4:x}:")
        if w in (0x41C00000, 0x41E00000):
            lib = text[i * 4 + 12:i * 4 + 20].rstrip(b"\0").decode()
            ver = words[i + 2]
            kind = "export" if w == 0x41C00000 else "import"
            lines.append(f"    /* {kind} {lib} {ver >> 8}.{ver & 0xFF} */")
            if kind == "export":
                lines.append(f"    .globl _exp_{lib}")
                lines.append(f"_exp_{lib}:")
            lines.append(f"    .word 0x{w:08x}, 0x{words[i + 1]:x}, 0x{ver:x}")
            lines.append(f'    .ascii "{lib}"')
            lines.append(f"    .space {8 - len(lib)}")
            i += 5
            if kind == "export":
                k = 0
                while words[i] != 0 or (i * 4) in rel:
                    tgt = words[i]
                    if (i * 4) not in rel:
                        sym = f"0x{tgt:x}"
                    elif f"{lib}_exp_{k}" in names:
                        sym = names[f"{lib}_exp_{k}"]
                    elif tgt >= start:
                        sym = f"exp_{tgt:x}"
                    else:
                        sym = names.get(f"{lib}_exp_{k}", f"func_{tgt:06x}")
                    lines.append(f"    .word {sym}")
                    i += 1
                    k += 1
                lines.append("    .word 0")
                i += 1
            else:
                while words[i] != 0:
                    ordinal = words[i + 1] & 0xFFFF
                    sym = names.get(f"{lib}_{ordinal}", f"{lib}_{ordinal}")
                    lines.append(f"    .globl {sym}")
                    lines.append(f"{sym}:")
                    lines.append("    jr $31")
                    lines.append(f"    addiu $0, $0, {ordinal}")
                    i += 2
                lines.append("    .word 0, 0")
                i += 2
        elif w == 0:
            lines.append("    .word 0")
            i += 1
        else:
            lines.append(f"    .word 0x{w:08x}  /* code at 0x{i * 4:x} */")
            i += 1
    return "\n".join(lines) + "\n"


# ---------------------------------------------------------------- build

def assemble(src, obj):
    run([IOP_AS, *ASFLAGS, src, "-o", obj])
    # gas 2.9.1 writes a local symbol after sh_info; objcopy rewrites the symbol table for modern ld
    run(["mipsel-linux-gnu-objcopy", obj, obj])


def run(cmd, **kw):
    r = subprocess.run([str(c) for c in cmd], capture_output=True, text=True, **kw)
    if r.returncode:
        sys.stderr.write(r.stdout + r.stderr)
        raise SystemExit(f"command failed: {' '.join(map(str, cmd))}")
    return r.stdout


def build(name: str, mod: dict) -> tuple[Elf, list[tuple[int, int, str]]]:
    """Link the module; returns the linked ELF and the .text ranges of each unit."""
    mdir = SDK_DIR / mod["dir"]
    odir = OUT / "obj" / mod["dir"]
    odir.mkdir(parents=True, exist_ok=True)
    orig = Elf(module_bytes(name))
    otext = orig.bytes(".text")
    objs = []
    for k, u in enumerate(mod["units"]):
        if "incbin" in u:
            a, b = (int(x, 0) for x in u["incbin"])
            raw = odir / f"inc{k}.bin"
            raw.write_bytes(otext[a:b])
            s = odir / f"inc{k}.s"
            s.write_text(f'    .text\n    .incbin "{raw}"\n')
            o = odir / f"inc{k}.o"
            assemble(s, o)
            objs.append((o, f"incbin {u['incbin'][0]}..{u['incbin'][1]}"))
            continue
        src = mdir / u["src"]
        o = odir / (src.stem + ".o")
        if src.suffix == ".c":
            s = odir / (src.stem + ".s")
            run([IOP_GCC, f"-B{IOP_GCC_B}/", "-S", *u.get("cflags", CFLAGS), f"-I{mdir}", f"-I{SDK_DIR}", src, "-o", s])
        else:
            s = odir / (src.stem + ".pp.s")
            run(["cpp", "-P", f"-I{mdir}", src, "-o", s])
        assemble(s, o)
        objs.append((o, u["src"]))

    sec = {n: orig.sec[n]["addr"] for n in (".rodata", ".data", ".sbss", ".bss") if n in orig.sec}
    align = mod.get("align", 0)
    pad = f". = ALIGN({align}); " if align else ""
    pads = [f". = ALIGN({u.get('align', align)}); " if u.get("align", align) else "" for u in mod["units"]]
    objp = list(zip(pads, (o for o, _ in objs)))
    ld = ["SECTIONS {", "  .text 0 : {"] + [f"    {p}{o}(.text)" for p, o in objp] + [f"  {pad}}}"]
    for n in (".rodata", ".data"):
        if n in sec:
            ld.append(f"  {n} 0x{sec[n]:x} : {{ " + " ".join(f"{p}{o}({n})" for p, o in objp) + " . = ALIGN(16); }")
    # the kernel's LOADCORE does not pad its .bss between objects ("bss_align": 4)
    ba = mod.get("bss_align")
    bpad = (lambda p: f". = ALIGN({ba}); ") if ba else (lambda p: p)
    if ".sbss" in sec:
        ld.append(f"  .sbss 0x{sec['.sbss']:x} : {{ " + " ".join(f"{o}(.sbss .scommon)" for o, _ in objs) + " }")
    if ".bss" in sec:
        ld.append(f"  .bss 0x{sec['.bss']:x} : {{ " + " ".join(f"{bpad(p)}{o}(.sbss .bss .scommon)" for p, o in objp) + f" {bpad(pad)}*(COMMON) }}")
    ld.append("  /DISCARD/ : { *(.reginfo) *(.mdebug*) *(.pdr) *(.comment) *(.gnu.attributes) }")
    ld.append("}")
    # the symbols of Sony's link script, for the kernel modules that use them (LOADCORE)
    gp = sec.get(".sbss", sec.get(".bss"))
    ld.append("PROVIDE(_ftext = ADDR(.text)); PROVIDE(_etext = ADDR(.text) + SIZEOF(.text));")
    if gp is not None:
        last = ".bss" if ".bss" in sec else ".sbss"
        ld.append(f"PROVIDE(_gp = 0x{gp:x} + 0x7ff0); PROVIDE(_end = ADDR({last}) + SIZEOF({last}));")
    ldp = odir / "link.ld"
    ldp.write_text("\n".join(ld) + "\n")
    elf_path = odir / f"{name}.elf"
    run(["mipsel-linux-gnu-ld", "-EL", "--emit-relocs", "--no-check-sections", "-T", ldp, "-o", elf_path, *[o for o, _ in objs]])
    linked = Elf(elf_path.read_bytes())
    # unit ranges from the symbol-free layout: sizes of each object's .text, in order
    ranges, pos = [], 0
    for (o, label), u in zip(objs, mod["units"]):
        sz = Elf(Path(o).read_bytes()).sec.get(".text", {}).get("size", 0)
        ua = u.get("align", align)
        if ua:
            pos = (pos + ua - 1) & -ua
        ranges.append((pos, pos + sz, label))
        pos += sz
    return linked, ranges


def verify(name: str, mod: dict, diff: bool = False) -> bool:
    orig = Elf(module_bytes(name))
    linked, ranges = build(name, mod)
    ok = True
    for n in (".text", ".rodata", ".data"):
        a, b = orig.bytes(n), linked.bytes(n)
        if a != b:
            ok = False
            first = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))
            print(f"  {n}: DIFF (orig {len(a)} B, built {len(b)} B, first difference at 0x{first:x})")
    if ".bss" in orig.sec and orig.sec[".bss"]["size"] != linked.sec.get(".bss", {}).get("size", 0):
        ok = False
        print(f"  .bss size: orig {orig.sec['.bss']['size']}, built {linked.sec.get('.bss', {}).get('size', 0)}")
    # relocations inside decompiled/assembled units
    inc = [(a, b) for a, b, l in ranges if l.startswith("incbin")]
    def keep(off):
        return not any(a <= off < b for a, b in inc)
    for n in (".text", ".data"):
        ro = [r for r in orig.relocs(n) if n != ".text" or keep(r[0])]
        rl = [r for r in linked.relocs(n) if n != ".text" or keep(r[0])]
        if ro != rl:
            ok = False
            missing = sorted(set(ro) - set(rl))[:5]
            extra = sorted(set(rl) - set(ro))[:5]
            print(f"  {n} relocs differ: orig {len(ro)}, built {len(rl)}; missing {missing} extra {extra}")
    total = len(orig.bytes(".text"))
    done = total - sum(b - a for a, b, l in ranges if l.startswith("incbin"))
    print(f"{'OK ' if ok else 'BAD'} {name}: .text {done}/{total} B from source")
    if diff and not ok:
        a, b = orig.bytes(".text"), linked.bytes(".text")
        for i in range(0, max(len(a), len(b)), 4):
            wa, wb = a[i:i + 4], b[i:i + 4]
            if wa != wb:
                print(f"    {i:06x}: orig {wa[::-1].hex() if wa else '--------'}  built {wb[::-1].hex() if wb else '--------'}")
    return ok


def load_modules() -> dict[str, dict]:
    mods = {}
    for p in sorted(SDK_DIR.glob("*/module.json")):
        m = json.loads(p.read_text())
        m["dir"] = p.parent.name
        mods[m["module"]] = m
    return mods


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("modules", nargs="*")
    ap.add_argument("--extract", action="store_true")
    ap.add_argument("--gen-tables", nargs=2, metavar=("MODULE", "START"))
    ap.add_argument("--diff", action="store_true")
    a = ap.parse_args()
    if a.extract:
        for n in inventory_entries():
            module_bytes(n)
            print("extracted", n)
        return 0
    mods = load_modules()
    if a.gen_tables:
        n, start = a.gen_tables
        sys.stdout.write(gen_tables(n, int(start, 0), mods.get(n, {}).get("names", {})))
        return 0
    names = a.modules or list(mods)
    bad = [n for n in names if not verify(n, mods[n], a.diff)]
    print(f"{len(names) - len(bad)}/{len(names)} modules match")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
