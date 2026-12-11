#!/usr/bin/env python3
"""Dump full original/built disassembly for a 9431 unit (helper for wip work).

usage: overlays/wip/09431/ovdump.py <src.c> <start> <end> <outprefix>
Writes <outprefix>.orig.s and <outprefix>.built.s and prints LEV.
Overlay-local D_/func_01Bxxxxx symbols are resolved from their names.
"""
import re
import subprocess
import sys
import tempfile
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]


def main(argv):
    if sys.platform != "linux":
        r = subprocess.run(["docker", "run", "--rm", "-v", f"{ROOT}:/work", "-w", "/work", "ffx-decomp",
                            "python3", "overlays/wip/09431/ovdump.py", *argv], capture_output=True, text=True)
        sys.stdout.write("".join(l + "\n" for l in r.stdout.splitlines() if not l.startswith("WARNING")))
        sys.stderr.write("".join(l + "\n" for l in r.stderr.splitlines() if not l.startswith("WARNING")))
        return r.returncode
    import os
    os.chdir(ROOT)
    sys.path.insert(0, str(ROOT / "overlays"))
    sys.path.insert(0, str(ROOT / "tools"))
    import verify_overlays as V
    import ovdiff
    src, ts, te, pre = argv[0], int(argv[1], 0), int(argv[2], 0), argv[3]
    text = Path(src).read_text()
    syms = {m: int(m.split("_")[1], 16) for m in set(re.findall(r"\b(?:D|func)_01B[0-9A-Fa-f]{5}\b", text))}
    out = Path(tempfile.mkdtemp(prefix="dump", dir=ROOT / "build" / "overlays"))
    try:
        cc = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
        obj, elf, ld, tbin = out / "u.o", out / "u.elf", out / "u.ld", out / "u.bin"
        r = subprocess.run([cc, "-c", "-O2", "-G0", "-g0", "-Iinclude", "-Ioverlays", src, "-o", str(obj)],
                           capture_output=True, text=True)
        sys.stdout.write(r.stderr)
        if r.returncode:
            print("COMPILE FAILED")
            return 1
        subprocess.run(["mipsel-linux-gnu-objcopy", str(obj), str(obj)], check=True)
        undef = subprocess.run(["mipsel-linux-gnu-nm", "-u", str(obj)], check=True,
                               capture_output=True, text=True).stdout.split()
        funcs = V.load_funcs_txt()
        resident = {}
        for n in undef:
            if n == "U":
                continue
            a = V.resident_symbol(n, funcs)
            if a is not None:
                resident[n] = a
        allsyms = {**V.RESIDENT_SYMS, **resident, **syms}
        lines = [f"{k} = 0x{v:08x};" for k, v in sorted(allsyms.items())]
        ld.write_text("SECTIONS\n{\n" f"    . = 0x{ts:08x};\n"
                      f"    .text : {{ {obj.as_posix()}(.text) }}\n"
                      "    /DISCARD/ : { *(*) }\n}\n" + "\n".join(lines) + "\n")
        r = subprocess.run(["mipsel-linux-gnu-ld", "-EL", "-T", str(ld), "-o", str(elf)],
                           capture_output=True, text=True)
        if r.returncode:
            print(r.stderr[-600:])
            return 1
        subprocess.run(["mipsel-linux-gnu-objcopy", "-O", "binary", str(elf), str(tbin)], check=True)
        built = tbin.read_bytes()
        orig = (ROOT / "build" / "overlay-audit" / "overlay-group11-file09431.bin").read_bytes()[ts - 0x01B00000:te - 0x01B00000]

        def dis(data, name):
            p = out / name
            p.write_bytes(data)
            t = subprocess.run(["mipsel-linux-gnu-objdump", "-D", "-z", "-b", "binary", "-m", "mips:5900", "-EL",
                                f"--adjust-vma={ts}", str(p)], capture_output=True, text=True).stdout
            res = []
            for l in t.splitlines():
                parts = l.split("\t")
                if len(parts) >= 3 and parts[0].strip().endswith(":"):
                    addr = int(parts[0].strip()[:-1], 16)
                    ins = " ".join(parts[2:]).strip()
                    ins = re.sub(r"0x([0-9a-f]{7})\b", lambda m: "L%03x" % ((int(m.group(1), 16) - ts) // 4)
                                 if ts <= int(m.group(1), 16) < ts + len(data) else m.group(0), ins)
                    res.append(f"{(addr - ts) // 4:03x}: {ins}")
            return res

        a, b = dis(orig, "o.bin"), dis(built, "b.bin")
        Path(pre + ".orig.s").write_text("\n".join(a) + "\n")
        Path(pre + ".built.s").write_text("\n".join(b) + "\n")
        print(f"built {len(built):#x} expected {len(orig):#x}")
        print(f"LEV {ovdiff.lev(ovdiff.words(orig), ovdiff.words(built))}")
        return 0
    finally:
        shutil.rmtree(out, True)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
