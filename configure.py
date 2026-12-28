#!/usr/bin/env python3
"""Generate build.ninja for SCES_504.90 (FFX PAL).

Pipeline: splat -> asm/*.s (+ src/*.c as functions get matched) -> objects -> ld -> objcopy -> sha1 check.
Compiler: ee-gcc 2.9-991111-01, -O2 -G0 (confirmed by matching real functions).
Run the generated build inside the Docker image: `make build`.
"""
import glob, os, re, json
import ninja_syntax
from tools.ffxsyms import load_applied
from tools.pal_fields import CALLBACKS, POINTERS, preserve_words

CC = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
CROSS = "mipsel-linux-gnu-"
CFLAGS = "-O2 -G0 -g0 -Iinclude -DINCLUDE_ASM_USE_MACRO_INC=0"
ASFLAGS = "-EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -I include"

# link script: .text lists the units (translation units and assembler objects, config/units.txt,
# src/game/... and src/sdk/..., docs/LAYOUT.md) in address order; every src/**/*.c must be one of them
chunks = [l.split("\t")[0] for l in open("config/units.txt") if l.strip() and not l.startswith("#")]
# src/sdk/newlib/libc/string has newlib's portable C versions of the routines in machine/r5900/*.S. The program does not
# link them: they are for other platforms.
R5900 = "sdk/newlib/libc/machine/r5900/"
PORTABLE = {c for c in (f"src/sdk/newlib/libc/string/{os.path.basename(f)[:-2]}.c" for f in glob.glob(f"src/{R5900}*.S"))
            if os.path.exists(c)}
OTHER_RELEASES = {"src/" + line.split()[1] + ".c" for line in open("config/extra_units.txt")
                  if line.strip() and not line.startswith("#")}
NON_PAL = PORTABLE | OTHER_RELEASES
SOURCES = [c for c in sorted(glob.glob("src/**/*.[cS]", recursive=True)) if c not in NON_PAL]
SOURCE = {os.path.relpath(c, "src")[:-2]: c for c in SOURCES}
_srcs = set(SOURCE)
if _srcs != set(chunks):
    raise SystemExit(f"configure.py: src/ and config/units.txt disagree: only in src {sorted(_srcs - set(chunks))[:5]}, "
                     f"only in units {sorted(set(chunks) - _srcs)[:5]}")
text_inputs = []
for chunk in chunks:
    if chunk == "sdk/libgraph/libgraph_2E9828":
        # The original archive leaves 12 zero bytes after sqrtf (ends at 0x2e981c).
        text_inputs.append("        . = 0x2e9828 - 0x100000;")
    text_inputs.append(f"        build/{SOURCE[chunk]}.o(.text)")
text_objs = "\n".join(text_inputs)

# Whole input sections replace their exact ranges in the PAL split.
SECTION_FILES = ("config/newlib_sections.tsv", "config/c_data.tsv")
OWNED_SECTIONS, DATA_ALIASES = [], {}
for path in SECTION_FILES:
    for line in open(path):
        if not line.strip() or line.startswith("#"):
            continue
        unit, section, addr, size, *aliases = line.split()
        addr, size = int(addr, 0), int(size, 0)
        OWNED_SECTIONS.append((unit, section, addr, size))
        for alias in aliases:
            name, offset = alias.split("=")
            if not section.startswith(".data") or not 0 <= int(offset, 0) < size:
                raise ValueError(f"Invalid data alias {alias} in {path}")
            DATA_ALIASES.setdefault(addr, []).append((name, int(offset, 0)))

# Explicit ownership of compiler-emitted literal blocks, verified by ccwrap.
C_RODATA = json.load(open("config/c_rodata.json")) if os.path.exists("config/c_rodata.json") else {}
C_PIECES = {}
C_SKIP_PIECES = set()
_layout_pieces = {l.split()[1] for l in open("config/rodata_layout.txt")}


def longer(piece, end):
    """Does the splat piece have data (more than zero words of padding) at end or behind it?"""
    path = f"asm/data/rodata/{piece}.s"
    return os.path.exists(path) and any(int(a, 16) >= end for a in re.findall(r"/\* [0-9A-F]+ ([0-9A-F]{8})(?! 0{8} )", open(path).read()))


for _unit, _v in C_RODATA.items():
    _plist = _v["piece"] if isinstance(_v["piece"], list) else [_v["piece"]]
    if _plist[0] not in _layout_pieces or longer(_plist[-1], _v["address"] + _v["size"]):
        # inside or at the start of a longer piece of an older split: cut out of it like a newlib section
        OWNED_SECTIONS.append((_unit, ".rodata", _v["address"], _v["size"]))
        continue
    C_PIECES[_plist[0]] = (_unit, _v)
    C_SKIP_PIECES.update(_plist[1:])
OWNED_SECTIONS.sort(key=lambda n: n[2])

# Explicit ownership of compiler-emitted .lit4 blocks (-G4/-G8), verified by ccwrap.
C_LIT4 = json.load(open("config/c_lit4.json")) if os.path.exists("config/c_lit4.json") else {}
LIT4_START, LIT4_END = 0x57C680, 0x57CB0C
LIT4_GAPS = []


def lit4_objs():
    if not C_LIT4:
        return "        build/asm/data/lit4.data.s.o(.data)"
    items = sorted(((v["address"], v["size"], unit) for unit, v in C_LIT4.items()))
    out, cur = [], LIT4_START
    for addr, size, unit in items:
        assert addr >= cur, f"configure.py: overlapping c_lit4 at {addr:#x} for {unit}"
        if addr > cur:
            gap_s = f"build/lit4_gap_{cur:06x}.s"
            os.makedirs("build", exist_ok=True)
            with open(gap_s, "w") as gf:
                gf.write(f'.section .data, "wa"\n.incbin "baserom/SCES_504.90", {cur - 0xFF000:#x}, {addr - cur:#x}\n')
            LIT4_GAPS.append(gap_s)
            out.append(f"        . = {cur:#x} - 0x57c680;\n        build/{gap_s}.o(.data)")
        out.append(f"        . = {addr:#x} - 0x57c680;\n        build/src/{unit}.c.o(.lit4)")
        cur = addr + size
    if cur < LIT4_END:
        gap_s = f"build/lit4_gap_{cur:06x}.s"
        os.makedirs("build", exist_ok=True)
        with open(gap_s, "w") as gf:
            gf.write(f'.section .data, "wa"\n.incbin "baserom/SCES_504.90", {cur - 0xFF000:#x}, {LIT4_END - cur:#x}\n')
        LIT4_GAPS.append(gap_s)
        out.append(f"        . = {cur:#x} - 0x57c680;\n        build/{gap_s}.o(.data)")
    return "\n".join(out)


CUT = {}    # splat file that newlib sections overlap -> the files with the rest of it
ADDR = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8})")


def cut(path, base, ranges):
    """Write the parts of a splat data file that lie in the address ranges to build/cut/. Returns [(address, file)]."""
    out = [(lo, f"build/cut/{os.path.basename(path)[:-2]}_{lo:08X}.s") for lo, hi in ranges]
    CUT[path] = [f for _, f in out]
    newest = max(os.path.getmtime(f) for f in (path, *SECTION_FILES, "config/c_rodata.json",
                                              "configure.py", "tools/pal_fields.py", CALLBACKS, POINTERS))
    if all(os.path.exists(f) and os.path.getmtime(f) > newest for _, f in out):
        return out
    lines = preserve_words(open(path).read()).split("\n")
    first = next(i for i, l in enumerate(lines) if l.startswith((".org", "nonmatching")))
    os.makedirs("build/cut", exist_ok=True)
    cursor = first
    for (lo, hi), (_, name) in zip(ranges, out):
        res, label, open_labels = lines[:first], [], set()
        if lo % 4:
            # MIPS gas otherwise aligns .word and .short against offset
            # zero in this fragment, even when the final VA is aligned.
            res.append(".align 0")
        first_address = True
        # Ranges are sorted. Scan the large split once, retaining labels
        # only when the directive they precede belongs to this fragment.
        while cursor < len(lines):
            l = lines[cursor]
            m = ADDR.search(l)
            if m:
                address = int(m[1], 16)
                if address >= hi:
                    break
                if lo <= address:
                    if (first_address and address > lo) or (lo % 8 and any(x.startswith(".align") for x in label)):
                        # The assembler aligns relative to the fragment start.
                        # Restore the original padding before the next symbol.
                        res.append(f".org {address - lo:#x}")
                        label = [x for x in label if not x.startswith(".align")]
                    first_address = False
                    res += label + [l]
                    open_labels.update(x.split()[1] for x in label if x.startswith("dlabel"))
                label = []
            elif l.startswith((".align", "nonmatching", "dlabel")):
                label.append(l)
            elif l.startswith("enddlabel"):
                if l.split()[1] in open_labels:
                    res.append(l)
            elif l.startswith(".org"):
                offset = int(l.split()[1], 16) + base - lo
                if 0 <= offset < hi - lo:
                    res.append(f".org {offset:#x}")
            cursor += 1
        content = "\n".join(res) + "\n"
        if not os.path.exists(name) or open(name).read() != content:
            open(name, "w").write(content)
    return out


def around(section, lo, hi):
    """Return remaining blob ranges and the units whose input sections start here."""
    rest, inside, start = [], [], lo
    for unit, name, address, size in OWNED_SECTIONS:
        if name == section and lo < address + size and address < hi:
            if address >= start:
                inside.append((address, unit))
            if address - lo >= 8:       # less than that is padding
                rest.append((lo, address))
            lo = address + size
    if lo == start or hi - lo >= 8:
        rest.append((lo if lo == start else (lo + 7) & ~7, hi))
    return rest, inside


DATA_START, DATA_END = 0x300500, 0x568F00


def data_objs():
    rest, parts, seen = [], {}, set()
    start = DATA_START
    for unit, section, addr, size in OWNED_SECTIONS:
        if section == ".rodata":
            continue
        if (not re.fullmatch(r"\.data(?:\.\w+)?", section) or (unit, section) in seen
                or addr < start or size <= 0 or addr + size > DATA_END):
            raise ValueError(f"Invalid PAL data placement: {unit} {section} {addr:#x} {size:#x}")
        seen.add((unit, section))
        if start < addr:
            rest.append((start, addr))
        start = addr + size
        parts[addr] = (f"build/{SOURCE[unit]}.o({section})", size)
    if start < DATA_END:
        rest.append((start, DATA_END))
    for addr, path in cut("asm/data/data.data.s", DATA_START, rest):
        parts[addr] = (f"build/{path}.o(.data)", None)
    lines = []
    for addr, (obj, size) in sorted(parts.items()):
        lines.append(f"        . = {addr:#x} - {DATA_START:#x};")
        for name, offset in DATA_ALIASES.get(addr, []):
            lines.append(f"        {name} = . + {offset:#x};")
        lines.append(f"        {obj}")
        if size:
            lines.append(f'        ASSERT(. == ADDR(.data) + {addr + size - DATA_START:#x}, "Wrong size: {obj}");')
    return "\n".join(lines)


def rodata_input(address, obj):
    lines = [f"        . = {address:#x} - 0x568f00;"]
    unit = obj.removeprefix("build/src/").removesuffix(".c.o")
    if unit in C_RODATA:
        literal = C_RODATA[unit]
        assert literal["address"] == address
        for symbol, offset in literal["symbols"].items():
            lines.append(f"        {APPLIED.get(symbol, symbol)} = . + {offset:#x};")
    lines.append(f"        {obj}(.rodata)")
    return "\n".join(lines)


def rodata_objs():
    """.rodata in original order: blob pieces, and each jump table either from its INCLUDE_RODATA
    section (function still asm) or from the chunk's own .rodata (function is C: gcc emitted it)."""
    src = {c: open(SOURCE[c]).read() for c in chunks}
    out, nown = [], {}
    layout = [l.split() for l in open("config/rodata_layout.txt")]
    ends = [int(f[-1], 16) for f in layout[1:]] + [0x578E00]
    for f, end in zip(layout, ends):
        rest, inside = around(".rodata", int(f[-1], 16), end)
        if inside or rest != [(int(f[-1], 16), end)]:
            parts = [(a, f"build/{SOURCE[u]}.o") for a, u in inside]
            if f[0] == "piece":
                parts += [(a, f"build/{c}.o") for a, c in cut(f"asm/data/rodata/{f[1]}.s", int(f[2], 16), rest)]
            out += [rodata_input(a, o) for a, o in sorted(parts)]
            continue
        if f[0] == "piece":
            if f[1] in C_SKIP_PIECES:
                continue
            if f[1] in C_PIECES:
                unit, literal = C_PIECES[f[1]]
                assert int(f[2], 16) == literal["address"]
                out.append(rodata_input(literal["address"], f"build/src/{unit}.c.o"))
            else:
                out.append(f"        . = {f[2]} - 0x568f00;\n        build/asm/data/rodata/{f[1]}.s.o(.rodata)")
            continue
        _, tbl, chunk, addr = f
        # Split units may still include assembly from their original directory.
        if re.search(r'\bINCLUDE_RODATA\("[^"\n]+",\s*' + re.escape(tbl) + r'\)', src[chunk]):
            out.append(f"        . = {addr} - 0x568f00;\n        build/src/{chunk}.c.o(.rodata.{tbl})")
        else:   # C function: tools/ccwrap.py names the k-th gcc table of the chunk .rodata.cjt<k> (source order)
            k = nown.get(chunk, 0); nown[chunk] = k + 1
            out.append(f"        . = {addr} - 0x568f00;\n        build/src/{chunk}.c.o(.rodata.cjt{k})")
    return "\n".join(out)


# C_RODATA has the original D_ labels: use the names that tools/apply_names.py gave them.
names = load_applied()
APPLIED = {row["old"]: row["new"] for row in names}

# A fresh split may emit an original D_ label. Prefer real definitions.
os.makedirs("build", exist_ok=True)
# Keep the retail address catalogue for other releases. PAL already defines
# the byte fields in the split, including CD, IOP and video state.
text_aliases = []
functions = [(name, int(addr, 0), int(size, 0)) for name, addr, size in
             map(str.split, open("config/funcs.txt"))]
with open("build/pal_externals.ld", "w") as external:
    for line in open("config/undefined_syms_auto.txt"):
        address = int(line.split()[2].rstrip(";"), 0)
        if not DATA_START <= address <= 0x7953e8:
            external.write(line)
    for line in open("config/undefined_funcs_auto.txt"):
        label, _, value = line.split()
        address = int(value.rstrip(";"), 0)
        if 0x100000 <= address < DATA_START:
            owner, = [(name, start) for name, start, size in functions if start <= address < start + size]
            text_aliases.append(f"        {label} = {owner[0]} + {address - owner[1]:#x};")
        else:
            external.write(line)
with open("build/pal_data.ld", "w") as data_symbols:
    for row in names:
        if row["kind"] == "data":
            data_symbols.write(f'PROVIDE({row["new"]} = {row["old"]});\n')

open("config/SCES_504.90.link.ld", "w").write(
    open("config/SCES_504.90.link.ld.in").read().replace("@TEXT_OBJS@", text_objs)
    .replace("@TEXT_ALIASES@", "\n".join(text_aliases))
    .replace("@RODATA_OBJS@", rodata_objs())
    .replace("@DATA_OBJS@", data_objs())
    .replace("@LIT4_OBJS@", lit4_objs()))

# compiler flags of a unit or, with a slash at the end, of a directory: "<unit> <flags...>" (a few objects were built with
# other options)
EXTRA = {}
if os.path.exists("config/cflags.txt"):
    for l in open("config/cflags.txt"):
        if l.strip() and not l.startswith("#"):
            k, _, v = l.strip().partition(" "); EXTRA[k] = v


def extra(unit):
    return " ".join(v for k, v in EXTRA.items() if k == unit or k.endswith("/") and unit.startswith(k))


n = ninja_syntax.Writer(open("build.ninja", "w"))
n.variable("ld_script", "config/SCES_504.90.link.ld")
n.rule("as", command=f"{CROSS}as {ASFLAGS} $in -o $out", description="as $in")
# the period as writes a symtab modern ld rejects; objcopy rewrites it
n.rule("cc", command=f"python3 tools/ccwrap.py $cc $in $out {CFLAGS} $extra && {CROSS}objcopy $out $out", description="cc $in")
# Newlib objects, C or assembly: the compiler driver alone, as in newlib's own makefile
n.rule("newlib", command=f"{CC} -c $in -o $out -O2 -G0 $extra && {CROSS}objcopy $out $out", description="newlib $in")
n.rule("ld", command=f"{CROSS}ld -EL -T $ld_script -T build/pal_data.ld -Map $map --no-check-sections -o $out",
       description="ld $out")
# gas rounds the last .data object up to 16 bytes (lit4 is 0x48c long), so cut the
# image to the original LOAD segment size.
ROM_SIZE = 0x47CB0C
n.rule("rom", command=f"{CROSS}objcopy -O binary $in $out && truncate -s {ROM_SIZE} $out",
       description="rom $out")
n.rule("vu1asm", command="python3 tools/vu1asm.py build $in -o $out", description="vu1asm $out")
n.rule("check", command="python3 tools/check.py $in", description="sha1 check")

objs = []
for s in sorted(glob.glob("asm/**/*.s", recursive=True)):
    if s == "asm/text.s":
        continue  # The EE startup is assembled from src/sdk/crt0.S.
    if s in {f"asm/data/rodata/{piece}.s" for piece in (set(C_PIECES) | C_SKIP_PIECES)}:
        continue  # this exact block now comes from the compiler
    if C_LIT4 and s == "asm/data/lit4.data.s":
        continue  # replaced by c_lit4.json slices + gap blobs
    if s.startswith(("asm/nonmatchings/", "asm/matchings/")):
        continue  # C units include any required assembly through INCLUDE_ASM or INCLUDE_HASM
    if s in CUT:
        continue  # overlaps newlib objects: the rest of it is in build/cut
    source = s
    if s.startswith("asm/data/rodata/"):
        raw = open(s).read()
        filtered = preserve_words(raw)
        if filtered != raw:
            source = f"build/cut/{os.path.basename(s)}"
            with open(source, "w") as out:
                out.write(filtered)
    o = f"build/{s}.o"; n.build(o, "as", source); objs.append(o)
for s in sorted(f for fs in CUT.values() for f in fs):
    o = f"build/{s}.o"; n.build(o, "as", s); objs.append(o)
for gap_s in LIT4_GAPS:
    o = f"build/{gap_s}.o"; n.build(o, "as", gap_s, implicit=["baserom/SCES_504.90"]); objs.append(o)
SINE_INPUTS = {"game/op/opf_2B0FC0": "build/pal_sine_effect.inc",
               "game/tk/tk_2D41A8": "build/pal_sine_quarter.inc"}
n.rule("sine", command="python3 $in", description="Generate PAL sine tables")
n.build(list(SINE_INPUTS.values()), "sine", "tools/pal_sine.py")
NEWLIB_DEPS = sorted(glob.glob("src/sdk/newlib/**/*.h", recursive=True)) + ["src/sdk/newlib/libc/stdlib/mallocr.c"]
for stem, c in sorted(SOURCE.items()):
    o = f"build/{c}.o"
    if stem == "sdk/crt0":
        n.build(o, "newlib", c, implicit=["config/cflags.txt"], variables={"extra": extra(stem)})
        objs.append(o)
        continue
    if stem.startswith("sdk/newlib/"):
        n.build(o, "newlib", c, implicit=[d for d in NEWLIB_DEPS if d != c] + ["config/cflags.txt"], variables={"extra": extra(stem)})
        objs.append(o)
        continue
    deps = ["include/ee_labels.inc"] + glob.glob("include/*.h") + glob.glob("include/ffx/*.h")
    deps += glob.glob(os.path.join(os.path.dirname(c), "*.h"))
    if stem in SINE_INPUTS:
        deps.append(SINE_INPUTS[stem])
    # A split chunk may retain INCLUDE_ASM bodies in its original folder.
    source = open(c).read()
    folders = set(re.findall(r'INCLUDE_(?:ASM|RODATA)\("([^\"]+)"', source))
    folders.update("build/ee_hasm/" + name for name in re.findall(r'INCLUDE_HASM\("([^"]+)"', source))
    for folder in folders:
        deps += glob.glob(f"{folder}/**/*.s", recursive=True)
    if "-Btools/cc/ee-as-delay/" in extra(stem):
        deps.append("tools/cc/ee-as-delay/as")
    if "-Btools/cc/ee-as-delay-r5900/" in extra(stem):
        deps.append("tools/cc/ee-as-delay-r5900/as")
    n.build(o, "cc", c, implicit=deps + ["config/cflags.txt", "tools/ccwrap.py"] + (["config/c_rodata.json"] if C_RODATA else []), variables={"extra": extra(stem), "cc": CC}); objs.append(o)
VU1_SRCS = ["vu/vu1_prog1.vsm", "vu/vu1_prog2.vsm"]
HAS_VU1_SRC = all(os.path.exists(p) for p in VU1_SRCS)
if HAS_VU1_SRC:
    n.build("build/vu/vutext.bin", "vu1asm", VU1_SRCS, implicit=["tools/vu1asm.py"])

for b in sorted(glob.glob("assets/*.bin")):
    # wrap raw blobs in a tiny .s so they get the same r5900/eabi flags as everything else
    src_bin = "build/vu/vutext.bin" if (b == "assets/vutext.bin" and HAS_VU1_SRC) else b
    wrap = f"build/{b}.s"
    os.makedirs(os.path.dirname(wrap), exist_ok=True)
    with open(wrap, "w") as f:
        f.write(".section .data\n")
        if b == "assets/vutext.bin":
            # The first DMA REF points at this packet's payload. Leave the
            # VIF codes and both microprograms exactly as assembled.
            f.write(".globl g_ChrVu1SetupRefTag\ng_ChrVu1SetupRefTag:\n")
            f.write(f'.incbin "{src_bin}", 0, 4\n.word g_ChrVu1SetupRefTag + 16\n')
            f.write(f'.incbin "{src_bin}", 8\n')
        else:
            f.write(f'.incbin "{src_bin}"\n')
    o = f"build/{b}.o"; n.build(o, "as", wrap, implicit=[src_bin]); objs.append(o)

n.build("build/SCES_504.90.elf", "ld", objs, implicit=["config/SCES_504.90.link.ld", "build/pal_data.ld",
        "build/pal_externals.ld"],
        variables={"map": "build/SCES_504.90.map"})
n.build("build/SCES_504.90.rom", "rom", "build/SCES_504.90.elf")
n.build("check", "check", "build/SCES_504.90.rom", implicit_outputs=[])
n.default("check")
