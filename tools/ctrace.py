#!/usr/bin/env python3
"""Show why the compiler chose the registers and the instruction order of one function.

    python3 -P tools/ctrace.py src/game/op/op_2B6B50.c op_md_tex0_change_tbp_cbp
    python3 -P tools/ctrace.py FILE.c FUNCTION --all       # also the parts of the trace that agree
    python3 -P tools/ctrace.py FILE.c FUNCTION --rev HEAD~3

Compiles the committed file (the matching code) and the one in the working tree, prints the difference in
assembly, and then the trace of the working-tree version. It needs a cc1 with tracing in build/ctrace/cc1
(docs/COMPILER_TRACE.md). A quick experiment, not a proof of a match: verify the unit afterwards.
"""
import argparse, difflib, os, pathlib, re, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
CC = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
FLAGS = "-O2 -G0 -g0 -Iinclude -Ioverlays -DINCLUDE_ASM_USE_MACRO_INC=0"


def function(asm, name):
    """The instructions of one function, with labels numbered from the start of the function."""
    m = re.search(rf"^{re.escape(name)}:\n(.*?)^\s*\.end\s+{re.escape(name)}\b", asm, re.M | re.S)
    if not m:
        sys.exit(f"{name}: not in the compiled file")
    labels = {}
    out = []
    for line in m[1].split("\n"):
        line = re.sub(r"\$L\w+", lambda x: labels.setdefault(x[0], f"L{len(labels)}"), line.split("#")[0]).strip()
        if line and not re.match(r"\.(frame|mask|fmask|p2align|align|loc)\b", line):
            out.append(re.sub(r"\s+", " ", line))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("function")
    ap.add_argument("--rev", default="HEAD", help="revision with the matching code")
    ap.add_argument("--all", action="store_true", help="trace both versions, not only the new one")
    a = ap.parse_args()
    work = ROOT / "build/ctrace"
    if not (work / "cc1").exists():
        sys.exit("build/ctrace/cc1 is missing, see docs/COMPILER_TRACE.md")
    (work / "include").mkdir(exist_ok=True)
    src = pathlib.Path(a.file)
    ref = src.with_name(f".ctrace_{os.getpid()}.c")
    old = subprocess.run(["git", "show", f"{a.rev}:{src}"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    names = [f"{os.getpid()}.{v}" for v in ("old", "new")]
    try:
        (ROOT / ref).write_text(old)
        cmd = "; ".join(f"EE_TRACE=build/ctrace/{n}.txt {CC} -S -Bbuild/ctrace/ {FLAGS} -I{src.parent} {f} -o build/ctrace/{n}.s"
                        for n, f in zip(names, (ref, src)))
        r = subprocess.run(["docker", "run", "--rm", "-v", f"{ROOT}:/work", "-w", "/work", "ffx-decomp", "sh", "-c", cmd],
                           capture_output=True, text=True)
        try:
            asm = [function((work / f"{n}.s").read_text(), a.function) for n in names]
            trace = [(work / f"{n}.txt").read_text() for n in names]
        except FileNotFoundError:
            sys.exit(r.stderr)
    finally:
        (ROOT / ref).unlink()
        for n in names:
            for ext in ("s", "txt"):
                (work / f"{n}.{ext}").unlink(missing_ok=True)
    if asm[0] == asm[1]:
        print(f"{a.function}: same assembly, {len(asm[0])} lines")
    else:
        print("\n".join(difflib.unified_diff(*asm, "matching", "working tree", lineterm="", n=2)))
    for title, text in list(zip(("matching", "working tree"), trace))[0 if a.all else 1:]:
        print(f"\n######## trace, {title}")
        for part in text.split("\n== ")[1:]:
            if part.split(" ", 1)[0] == a.function:
                print("== " + part.rstrip())


if __name__ == "__main__":
    main()
