#!/usr/bin/env python3
"""Compile one chunk with ee-gcc, giving every gcc-emitted jump table its own input section.

usage: ccwrap.py <cc> <src.c> <out.o> <cflags...>

gcc 2.9 emits each `switch` table as a `.rdata` block (`.align 4`, `$Ln:`, `.word $Lm`...) in the middle of
the function, so a chunk's tables all end up in one .rodata input section and the linker could only place
them together.  This wrapper runs `gcc -S`, renames the k-th table block of the chunk to
`.rodata.cjt<k>` (k counts from 0 in emission order = source order) and assembles the result.  The object
is otherwise byte-identical to a direct `gcc -c` (checked).  configure.py maps `.rodata.cjt<k>` to the
k-th C-owned table of the chunk in config/rodata_layout.txt, so tables of one chunk may be separated
by any amount of other rodata.

Other .rdata blocks stay in plain `.rodata`. The PAL build requires an explicit
layout. The multi-release linker verifies these literals at their relocated addresses.
"""
import atexit, os, re, shutil, subprocess, sys, tempfile, json, struct

cc, src, out, *flags = sys.argv[1:]
# The multi-release linker compares every emitted literal at its target VMA.
defer_literals = "--target-literals" in flags
if defer_literals:
    flags.remove("--target-literals")
tmp = tempfile.mkdtemp()
atexit.register(shutil.rmtree, tmp, True)   # the permuter calls this thousands of times a minute
s = os.path.join(tmp, "x.s")
subprocess.run([cc, "-S", *flags, src, "-o", s], check=True)
lines = open(s).read().split("\n")
res, k, i = [], 0, 0
other = False
while i < len(lines):
    l = lines[i]
    if l.strip() in (".rdata", ".section .rodata", ".section\t.rodata"):
        j = i + 1
        while j < len(lines) and not re.match(r"\s*(\.text|\.section|\.data|\.sdata|\.rdata|\.lit4|\.lit8|\.bss|\.sbss)\b", lines[j]):
            j += 1
        body = lines[i + 1:j]
        body_nc = [b for b in body if b.strip()]
        table = body_nc and all(re.match(r"\s*(\.align\s+\d+|\$L\d+:|\.word\s+\$L\d+)\s*$", b) for b in body_nc) \
            and any(b.strip().startswith(".word") for b in body_nc)
        if table:
            res.append(f'\t.section .rodata.cjt{k},"a"')
            k += 1
        else:
            other = True
            res.append(l)
        res.extend(body)
        i = j
        continue
    res.append(l)
    i += 1
literal_layout = json.load(open("config/c_rodata.json")) if os.path.exists("config/c_rodata.json") else {}
unit = os.path.normpath(src).removeprefix("src/").removesuffix(".c")
literal = literal_layout.get(unit)
if other and literal is None and not defer_literals:
    sys.stderr.write(f"ccwrap: {src}: non-jump-table .rodata emitted by gcc (string literal / float constant?); "
                     "configure.py cannot place it. Use extern data from the existing rodata.\n")
    sys.exit(1)
open(s, "w").write("\n".join(res))
r = subprocess.run([cc, "-c", *[f for f in flags if not f.startswith("-I") and not f.startswith("-D")], s, "-o", out])
lit4_layout = json.load(open("config/c_lit4.json")) if os.path.exists("config/c_lit4.json") else {}
lit4 = lit4_layout.get(unit)
if r.returncode == 0 and not defer_literals and (literal is not None or lit4 is not None):
    # Refuse unplanned literals or padding changes before linking other units.
    blob = open(out, "rb").read()
    shoff = struct.unpack_from("<I", blob, 32)[0]
    stride, count, names_index = struct.unpack_from("<HHH", blob, 46)
    sections = [struct.unpack_from("<10I", blob, shoff + i * stride) for i in range(count)]
    names = sections[names_index]
    names = blob[names[4]:names[4] + names[5]]
    original = open("baserom/SCES_504.90", "rb").read()
    if literal is not None:
        contents = []
        for section in sections:
            name = names[section[0]:].split(b"\0", 1)[0]
            if name == b".rodata":
                contents.append(blob[section[4]:section[4] + section[5]])
        start = literal["address"] - 0xff000
        expected = original[start:start + literal["size"]]
        if contents != [expected]:
            os.unlink(out)
            sys.exit(f"ccwrap: {src}: literal block differs from its original {literal['piece']}")
    if lit4 is not None:
        l4 = []
        for section in sections:
            name = names[section[0]:].split(b"\0", 1)[0]
            if name == b".lit4":
                l4.append(blob[section[4]:section[4] + section[5]])
        start = lit4["address"] - 0xff000
        expected = original[start:start + lit4["size"]]
        if l4 != [expected]:
            os.unlink(out)
            sys.exit(f"ccwrap: {src}: .lit4 block differs from original {lit4['address']:#x} ({lit4['size']} B)")
sys.exit(r.returncode)
