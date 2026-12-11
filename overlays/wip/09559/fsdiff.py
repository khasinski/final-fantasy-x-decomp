#!/usr/bin/env python3
"""Measure the formation scene drafts: fsdiff.py [9559|9655|9711|9712 ...] [--ctx N] [--full]
Like tools/ovdiff.py, plus -Btools/cc/ee-as-delay-r5900/, the switch table placed at its retail
.rodata address, and automatic overlay-local symbol resolution."""
import re, subprocess, sys, os, difflib, shutil, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
BASE = 0x01B00000
RANGES = {9559: (0x01B072A8, 0x01B0AD84, 0x01B0B760), 9655: (0x01B072A8, 0x01B0AC0C, 0x01B0B640),
          9711: (0x01B06DD0, 0x01B0A6BC, 0x01B0B080), 9712: (0x01B06DD0, 0x01B0A544, 0x01B0AF50)}
EXTRA = {"dpadd": 0x2EBBB0, "dpsub": 0x2EBC08, "dpmul": 0x2EBC70, "dptoli": 0x2EC2A0,
         "dptofp": 0x2EC440, "fptodp": 0x2ED038}


def inner(src, cid, ctx):
    os.chdir(ROOT)
    sys.path.insert(0, str(ROOT / "overlays"))
    sys.path.insert(0, str(ROOT / "tools"))
    import verify_overlays as V
    from ovdiff import words, lev
    ts, te, rs = RANGES[cid]
    (ROOT / "build" / "overlays").mkdir(parents=True, exist_ok=True)
    out = Path(tempfile.mkdtemp(prefix="fsdiff", dir=ROOT / "build" / "overlays"))
    try:
        cc = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
        obj, elf, ld, tbin, rbin = out / "u.o", out / "u.elf", out / "u.ld", out / "u.bin", out / "r.bin"
        r = subprocess.run([cc, "-Btools/cc/ee-as-delay-r5900/", "-c", "-O2", "-G0", "-g0", "-Iinclude",
                            "-Ioverlays", src, "-o", str(obj)], capture_output=True, text=True)
        sys.stdout.write(r.stderr)
        if r.returncode:
            print("COMPILE FAILED")
            return 1
        subprocess.run(["mipsel-linux-gnu-objcopy", str(obj), str(obj)], check=True)
        undef = subprocess.run(["mipsel-linux-gnu-nm", "-u", str(obj)], check=True,
                               capture_output=True, text=True).stdout.split()
        funcs = V.load_funcs_txt()
        syms = {}
        for n in undef:
            if n == "U":
                continue
            a = V.resident_symbol(n, funcs)
            m = re.fullmatch(r"(?:D|func)_([0-9A-Fa-f]{8})", n)
            if a is not None:
                syms[n] = a
            elif m:
                syms[n] = int(m[1], 16)
            elif n in EXTRA:
                syms[n] = EXTRA[n]
        allsyms = {**V.RESIDENT_SYMS, **syms}
        lines = [f"{k} = 0x{v:08x};" for k, v in sorted(allsyms.items())]
        ld.write_text("SECTIONS\n{\n"
                      f"    . = 0x{ts:08x};\n"
                      f"    .text : {{ {obj.as_posix()}(.text) }}\n"
                      f"    . = 0x{rs:08x};\n"
                      f"    .rodata : {{ {obj.as_posix()}(.rodata) }}\n"
                      "    /DISCARD/ : { *(*) }\n}\n" + "\n".join(lines) + "\n")
        r = subprocess.run(["mipsel-linux-gnu-ld", "-EL", "-T", str(ld), "-o", str(elf)],
                           capture_output=True, text=True)
        un = sorted({l.split("`")[-1].rstrip("'") for l in r.stderr.splitlines() if "undefined reference" in l})
        if un:
            print("UNRESOLVED:", " ".join(un))
        if r.returncode:
            print(r.stderr[-600:])
            return 1
        subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".text", str(elf), str(tbin)], check=True)
        subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", "-j", ".rodata", str(elf), str(rbin)], check=True)
        built, rod = tbin.read_bytes(), rbin.read_bytes()
        cont = (ROOT / "build" / "overlay-audit" / f"overlay-group11-file{cid:05d}.bin").read_bytes()
        orig = cont[ts - BASE:te - BASE]
        print(f"built {len(built):#x} bytes, expected {len(orig):#x}; rodata {len(rod):#x} "
              f"{'ok' if cont[rs - BASE:rs - BASE + len(rod)] == rod else 'MISMATCH'}")
        if built == orig and cont[rs - BASE:rs - BASE + len(rod)] == rod:
            print("IDENTICAL")
            print("LEV 0")
            return 0

        def dis(data, name):
            p = out / name
            p.write_bytes(data)
            t = subprocess.run(["mipsel-linux-gnu-objdump", "-D", "-b", "binary", "-m", "mips:5900", "-EL",
                                f"--adjust-vma={ts}", str(p)], capture_output=True, text=True).stdout
            res = []
            for l in t.splitlines():
                parts = l.split("\t")
                if len(parts) >= 3 and parts[0].strip().endswith(":"):
                    res.append(f"{parts[0].strip():>9} {parts[1].strip()} {parts[2].strip()} {' '.join(parts[3:]).strip()}")
            return res

        a, b = dis(orig, "o.bin"), dis(built, "b.bin")
        sa = [l.split(None, 1)[1] for l in a]
        sb = [l.split(None, 1)[1] for l in b]
        n = 0
        # annotate hunks with the original address
        sm = difflib.SequenceMatcher(None, sa, sb, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == "equal":
                continue
            print(f"@@ orig {a[i1].split()[0] if i1 < len(a) else 'end'} built {b[j1].split()[0] if j1 < len(b) else 'end'}")
            for k in range(max(0, i1 - ctx), i1):
                print("  " + a[k])
            for k in range(i1, i2):
                print("- " + a[k])
            for k in range(j1, j2):
                print("+ " + b[k])
            for k in range(i2, min(len(a), i2 + ctx)):
                print("  " + a[k])
            n += 1
            if n > 200:
                print("... truncated")
                break
        print(f"LEV {lev(words(orig), words(built))}")
        return 1
    finally:
        shutil.rmtree(out, True)


if os.environ.get("FSDIFF_INNER"):
    a = sys.argv[1:]
    sys.exit(inner(a[0], int(a[1]), int(a[2])))

args = sys.argv[1:]
ctx = "2"
if "--ctx" in args:
    i = args.index("--ctx"); ctx = args[i + 1]; del args[i:i + 2]
full = "--full" in args
srcdir = None
if "--src" in args:
    i = args.index("--src"); srcdir = args[i + 1]; del args[i:i + 2]
args = [a for a in args if a != "--full"]
cids = [int(a) for a in args] or list(RANGES)
procs = []
for cid in cids:
    src = f"overlays/wip/{cid:05}/ovl_{cid:05}_formation_scene.c"
    if srcdir:
        src = f"{srcdir}/ovl_{cid:05}_formation_scene.c"
    cmd = ["docker", "run", "--rm", "-e", "FSDIFF_INNER=1", "-v", f"{ROOT}:/work", "-w", "/work", "ffx-decomp",
           "python3", "overlays/wip/09559/fsdiff.py", src, str(cid), ctx]
    procs.append((cid, subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, text=True)))
for cid, p in procs:
    out = p.communicate()[0]
    out = "".join(l + "\n" for l in out.splitlines() if not l.startswith("WARNING"))
    lev = re.findall(r"^LEV (\d+)", out, re.M)
    if full or len(cids) == 1:
        sys.stdout.write(out)
    print(f"== {cid}: LEV {lev[-1] if lev else '?'}")
