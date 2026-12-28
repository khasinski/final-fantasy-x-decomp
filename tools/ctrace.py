#!/usr/bin/env python3
"""Show why the compiler chose the registers and the instruction order of one function.

    python3 -P tools/ctrace.py src/game/op/op_md.c op_md_tex0_change_tbp_cbp
    python3 -P tools/ctrace.py FILE.c FUNCTION --all       # also the parts of the trace that agree
    python3 -P tools/ctrace.py FILE.c FUNCTION --rev HEAD~3
    python3 -P tools/ctrace.py FILE.c FUNCTION --dump L      # the compiler's own dump of a pass instead of the trace:
                                 r rtl, j jump, s cse, G gcse, L loop, t cse2, f flow, c combine, S sched, l lreg, g greg, R sched2
    python3 -P tools/ctrace.py FILE.c FUNCTION --try variants.c    # compare many versions at once
    python3 -P tools/ctrace.py FILE.c FUNCTION --try variants.c --show TITLE --context 3    # and the whole diff of some of them

A variants file holds complete definitions of the function, each after a line "//// title". A variant may start with
its own static inline helpers. Every one replaces the function in the working-tree file and is compiled there.

Without --try: compiles the committed file (the matching code) and the one in the working tree, prints the difference in
assembly, and then the trace of the working-tree version. It needs a cc1 with tracing in build/ctrace/cc1
(docs/COMPILER_TRACE.md). A quick experiment, not a proof of a match: verify the unit afterwards.
"""
import argparse, difflib, hashlib, json, os, pathlib, re, shutil, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
CC = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
FLAGS = "-O2 -G0 -g0 -Iinclude -Ioverlays -DINCLUDE_ASM_USE_MACRO_INC=0"


def overlay_unit(path):
    """The entry of an overlay source in the units.json files, {} for other files."""
    path = pathlib.Path(path)
    if path.parts[0] != "overlays":
        return {}
    source = (ROOT / path).resolve()
    for table in sorted((ROOT / "overlays/group11").glob("*/units.json")):
        if table.exists():
            units = json.loads(table.read_text())
            for unit in units if isinstance(units, list) else units.get("units", []):
                if (table.parent / unit["src"]).resolve() == source:
                    return unit
    return {}


def compiler(path):
    """The compiler driver of the file. There is a tracing cc1 only for the usual version, others give assembly without a trace."""
    own = overlay_unit(path).get("cc", CC)
    if own != CC:
        print(f"{path}: built with {own}, no trace", file=sys.stderr)
    return own if own != CC else f"{CC} -Bbuild/ctrace/"


def unit_flags(path):
    """The flags of config/cflags.txt that change the compiler output of a source file (not those for the assembler)."""
    unit = str(path).split("src/", 1)[-1].removesuffix(".c")
    flags = [f for f in overlay_unit(path).get("cflags", []) if not f.startswith(("-B", "-Wa,")) and f != "-g"]
    for line in (ROOT / "config/cflags.txt").read_text().splitlines():
        name, _, extra = line.partition(" ")
        if name and (unit == name or name.endswith("/") and unit.startswith(name)):
            flags += [f for f in extra.split() if not f.startswith(("-B", "-Wa,"))]
    return " ".join(flags)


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


def definition(text, name):
    """Start and end of the function's definition, from the line with its name to the closing brace."""
    for m in re.finditer(rf"^[^\s#/{{}}][^;\n]*\b{re.escape(name)}\s*\(", text, re.M):
        head = text[m.start():text.find("{", m.start())]
        if ";" not in head and "{" in text[m.start():]:
            return m.start(), text.index("\n}", m.start()) + 3
    sys.exit(f"{name}: definition not found")


def old_headers(rev):
    """-I options for the shared headers of the revision with the matching code, so that headers can change too."""
    names = subprocess.run(["git", "ls-tree", "--name-only", rev, "include", "overlays/"], cwd=ROOT, capture_output=True, text=True,
                           check=True).stdout.split()
    names = [n for n in names if n in ("include", "overlays/types", "overlays/shared")
             or n.endswith((".h", ".inc.c", ".inc"))]
    tree = subprocess.run(["git", "ls-tree", rev, *names], cwd=ROOT, capture_output=True, check=True).stdout
    ref = f"build/ctrace/ref-{hashlib.sha1(tree).hexdigest()[:12]}"
    if not (ROOT / ref).exists():
        part = ROOT / f"{ref}.{os.getpid()}"
        part.mkdir()
        tar = subprocess.run(["git", "archive", rev, *names], cwd=ROOT, capture_output=True, check=True).stdout
        subprocess.run(["tar", "-x", "-C", part], input=tar, check=True)
        try:
            part.rename(ROOT / ref)
        except OSError:                 # another run was faster
            shutil.rmtree(part)
    return f"-I{ref}/include -I{ref}/overlays "


def compile_all(sources, src, old):
    """Compile (path, output) pairs, variants of src, at most three at a time. The first one uses the headers in the options `old`."""
    jobs = "\n".join(f"EE_TRACE=build/ctrace/{o}.txt {compiler(src)} -S {'' if i else old}{FLAGS} {unit_flags(src)} -I{src.parent} {f} -o build/ctrace/{o}.s 2>build/ctrace/{o}.err"
                     for i, (f, o) in enumerate(sources))
    subprocess.run(["docker", "run", "-i", "--rm", "-v", f"{ROOT}:/work", "-w", "/work", "ffx-decomp", "sh", "-c",
                    "xargs -P3 -d '\\n' -n1 sh -c"], input=jobs, capture_output=True, text=True)


def try_variants(a, src, old, work):
    text = (ROOT / src).read_text()
    begin, end = definition(text, a.function)
    parts = re.split(r"^////[ \t]*(.*)\n", pathlib.Path(a.variants).read_text(), flags=re.M)
    tries = [("working tree", text[begin:end])] + list(zip(parts[1::2], parts[2::2]))
    tag = f"{os.getpid()}"
    files = [(src.with_name(f".ctrace_{tag}_{i}.c"), f"{tag}.{i}") for i in range(len(tries) + 1)]
    try:
        for (f, _), body in zip(files, [None] + [b for _, b in tries]):
            (ROOT / f).write_text(old if body is None else text[:begin] + body.strip("\n") + "\n" + text[end:])
        compile_all(files, src, old_headers(a.rev))
        asm = []
        for (_, o) in files:
            s = work / f"{o}.s"
            asm.append(function(s.read_text(), a.function) if s.exists() else None)
        if asm[0] is None:
            sys.exit((work / f"{files[0][1]}.err").read_text())
        rows = []
        for (title, _), got, (_, o) in zip(tries, asm[1:], files[1:]):
            if got is None:
                err = re.findall(r":(\d+: .*)", (work / f"{o}.err").read_text())
                rows.append((9999, title, "does not compile: " + next((e for e in err if "warning" not in e), "?")))
                continue
            d = [l for l in difflib.unified_diff(asm[0], got, lineterm="", n=0) if not re.match(r"---|\+\+\+|@@", l)]
            n = sum(max(b - a, d_ - c) for op, a, b, c, d_ in difflib.SequenceMatcher(None, asm[0], got, False).get_opcodes() if op != "equal")
            rows.append((n, title, " ; ".join(d[:8]) if d else "MATCH"))
        for n, title, note in sorted(rows, key=lambda r: r[0]):
            print(f"{n:5} {title}: {note}")
        for (title, _), got in zip(tries[1:], asm[2:]):
            if got is not None and a.show and a.show in title:
                print(f"\n======== {title}")
                print("\n".join(difflib.unified_diff(asm[0], got, "original", "variant", lineterm="", n=a.context)))
    finally:
        for f, o in files:
            (ROOT / f).unlink(missing_ok=True)
            for ext in ("s", "txt", "err"):
                (work / f"{o}.{ext}").unlink(missing_ok=True)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file")
    ap.add_argument("function")
    ap.add_argument("--rev", default="HEAD", help="revision with the matching code")
    ap.add_argument("--all", action="store_true", help="trace both versions, not only the new one")
    ap.add_argument("--try", dest="variants", metavar="FILE", help="compile every variant in FILE and rank them")
    ap.add_argument("--show", metavar="TITLE", help="with --try: print the whole diff of the variants with this text in the title")
    ap.add_argument("--context", type=int, default=1, metavar="N", help="with --show: lines around each difference (default 1)")
    ap.add_argument("--dump", default="", metavar="LETTERS", help="print these compiler dumps (gcc -d) of the function")
    a = ap.parse_args()
    work = ROOT / "build/ctrace"
    if not (work / "cc1").exists():
        sys.exit("build/ctrace/cc1 is missing, see docs/COMPILER_TRACE.md")
    (work / "include").mkdir(exist_ok=True)
    src = pathlib.Path(a.file)
    if src.is_absolute():
        src = src.relative_to(ROOT)
    ref = src.with_name(f".ctrace_{os.getpid()}.c")
    old = subprocess.run(["git", "show", f"{a.rev}:{src}"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    if a.variants:
        return try_variants(a, src, old, work)
    names = [f"{os.getpid()}.{v}" for v in ("old", "new")]
    dump = "-d" + a.dump if a.dump else ""
    new = src if not a.dump else src.with_name(ref.stem + "_new.c")
    dumps = {}
    try:
        (ROOT / ref).write_text(old)
        if new != src:
            (ROOT / new).write_text((ROOT / src).read_text())
        cmd = "; ".join(f"EE_TRACE=build/ctrace/{n}.txt {compiler(src)} -S {h}{FLAGS} {unit_flags(src)} {dump} -I{src.parent} {f} -o build/ctrace/{n}.s"
                        for n, f, h in zip(names, (ref, new), (old_headers(a.rev), "")))
        r = subprocess.run(["docker", "run", "--rm", "-v", f"{ROOT}:/work", "-w", "/work", "ffx-decomp", "sh", "-c", cmd],
                           capture_output=True, text=True)
        try:
            asm = [function((work / f"{n}.s").read_text(), a.function) for n in names]
            trace = [(work / f"{n}.txt").read_text() for n in names]
        except FileNotFoundError:
            sys.exit(r.stderr)
        for i, f in enumerate((ref, new) if a.dump else ()):
            for d in sorted(ROOT.glob(f.name + ".*")):
                part = re.search(rf"^;; Function {re.escape(a.function)}\n(.*?)(?=^;; Function |\Z)", d.read_text(errors="replace"), re.M | re.S)
                dumps[i, d.name[len(f.name) + 1:]] = part[1] if part else "(nothing)"
    finally:
        (ROOT / ref).unlink()
        if new != src:
            (ROOT / new).unlink()
            for f in (ref, new):
                for d in ROOT.glob(f.name + ".*"):
                    d.unlink()
        for n in names:
            for ext in ("s", "txt"):
                (work / f"{n}.{ext}").unlink(missing_ok=True)
    if asm[0] == asm[1]:
        print(f"{a.function}: same assembly, {len(asm[0])} lines")
        if not a.all and not a.dump:
            return
    else:
        print("\n".join(difflib.unified_diff(*asm, "matching", "working tree", lineterm="", n=2)))
    for (i, name), text in dumps.items():
        if i or a.all:
            print(f"\n######## {name}, {('matching', 'working tree')[i]}\n{text}")
    if a.dump:
        return
    for title, text in list(zip(("matching", "working tree"), trace))[0 if a.all else 1:]:
        print(f"\n######## trace, {title}")
        for part in text.split("\n== ")[1:]:
            if part.split(" ", 1)[0] == a.function:
                print("== " + part.rstrip())


if __name__ == "__main__":
    main()
