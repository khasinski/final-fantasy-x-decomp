#!/usr/bin/env python3
"""Report what keeps the C sources from compiling for the PC port targets. The sources are not changed.

usage: python3 -P tools/portcheck.py [--list] [--target NAME ...] [PATH ...]     (default: src/game, every target)

A temporary copy is stripped of the matching aids that a port can drop without reading the code (register pins and
asm statements with an empty template) and `long` becomes `long long`, because it has 64 bits on the PS2 and 32 on
Windows. Clang then checks the syntax of each unit. Units are counted as:
  ok      no error. This is not a proof that the code works: tools/lp64check.py lists truncated pointers
  asm     only assembly for the EE or VU0 is left: inline statements, or functions that are handwritten in assembly
  other   type or language errors
--list shows the errors with the number of units that they stop: type errors first, then the assembly.
"""
import argparse, collections, os, re, shutil, subprocess, tempfile
from multiprocessing.pool import ThreadPool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TARGETS = {"macos-arm64": "arm64-apple-macos14", "linux-arm64": "aarch64-linux-gnu",
           "linux-x64": "x86_64-linux-gnu", "windows-x64": "x86_64-pc-windows-msvc"}
PIN = re.compile(r'(register\b[^;=]*?|\b\w+\s*)__asm__\s*\(\s*"\$?[a-z]*\d*"\s*\)')
ASM = re.compile(r'\b(?:__asm__|asm)\b\s*(volatile|__volatile__)?\s*\(')
STRING = re.compile(r'"((?:[^"\\]|\\.)*)"')
EMPTY = re.compile(r'__asm__\s*(?:volatile|__volatile__)?\s*\(\s*""')


def closing(text, i):
    """Index of the parenthesis that closes the one at i, skipping string literals."""
    depth, quoted = 0, False
    while True:
        c = text[i]
        if quoted:
            if c == "\\":
                i += 1
            elif c == '"':
                quoted = False
        elif c == '"':
            quoted = True
        elif c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if not depth:
                return i
        i += 1


def strip(text):
    text = PIN.sub(lambda m: m[1], text)
    out, pos = [], 0
    for m in EMPTY.finditer(text):
        if m.start() >= pos:
            out.append(text[pos:m.start()] + "(void)0")
            pos = closing(text, text.index("(", m.start())) + 1
    text, out, pos = "".join(out) + text[pos:], [], 0
    # Clang does not read asm templates, so it accepts EE instructions on every host: make each statement an error.
    for m in ASM.finditer(text):
        end = closing(text, m.end() - 1)
        body = text[m.end():end]
        before = text[:m.start()].rstrip(" \t\n\\")[-1:]
        template = "".join(STRING.findall(body))
        if re.fullmatch(r"(?:\s|\\[nt]|\.(?:text|align|balign|p2align|space|include \\\"include/ee_labels\S*)\s*\w*)*", template):
            out.append(text[pos:m.start()])        # alignment and padding only
            pos = end + 1
        elif m[1] or before in ("", ";", "{", "}") or ":" in STRING.sub("", body) or re.search(r"\s|\\[nt]", template):
            out.append(text[pos:m.start()] + '_Static_assert(0, "asm")')
            pos = end + 1
    out = ["".join(out)]
    return re.sub(r"\blong long\b|\blong\b", "long long", "".join(out) + text[pos:])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*", default=["src/game"])
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--target", action="append", choices=TARGETS)
    args = ap.parse_args()
    units = []
    for p in args.paths:
        p = os.path.relpath(os.path.join(ROOT, p), ROOT)
        if os.path.isfile(os.path.join(ROOT, p)):
            units.append(p)
        for d, _, names in os.walk(os.path.join(ROOT, p)):
            units += [os.path.relpath(os.path.join(d, n), ROOT) for n in names if n.endswith(".c") and not n.endswith(".inc.c")]
    handwritten = {}
    for u in units:
        for i, line in enumerate(open(os.path.join(ROOT, u), encoding="utf-8", errors="replace"), 1):
            m = re.match(r"INCLUDE_H?ASM\(.*?, *(\w+)\)", line)
            if m:
                handwritten[f"{u}:{i}"] = "asm function " + m[1]
    with tempfile.TemporaryDirectory() as tmp:
        for top in ("src", "include", "overlays"):
            shutil.copytree(os.path.join(ROOT, top), os.path.join(tmp, top), ignore=shutil.ignore_patterns("__pycache__", "*.json"))
        for d, _, names in os.walk(tmp):
            for n in names:
                if n.endswith((".c", ".h", ".inc")):
                    f = os.path.join(d, n)
                    old = open(f, encoding="utf-8", errors="surrogateescape").read()
                    new = strip(old)
                    if new != old:
                        open(f, "w", encoding="utf-8", errors="surrogateescape").write(new)

        def check(job):
            unit, triple = job
            cmd = ["clang", "--target=" + triple, "-fsyntax-only", "-std=gnu89", "-fsigned-char", "-ffreestanding",
                   "-ferror-limit=0", "-Wno-everything", "-Iinclude", "-Ioverlays", unit]
            err = subprocess.run(cmd, capture_output=True, text=True, cwd=tmp).stderr
            return re.findall(r"^([^\s:]+:\d+):\d+: (?:fatal )?error: (.*)$", err, re.M)

        with ThreadPool(6) as pool:
            for name in args.target or TARGETS:
                count, seen = collections.Counter(), collections.defaultdict(set)
                for unit, errors in zip(units, pool.map(check, [(u, TARGETS[name]) for u in units])):
                    other = [e for e in errors if "asm" not in e[1]]
                    count["other" if other else "asm" if errors else "ok"] += 1
                    for e in errors:
                        seen[e[0], handwritten.get(e[0], e[1])].add(unit)
                print(f"{name}: {len(units)} units, ok={count['ok']} asm={count['asm']} other={count['other']}")
                if args.list:
                    for (where, msg), us in sorted(seen.items(), key=lambda x: ("asm" in x[0][1], -len(x[1]))):
                        print(f"  {len(us):4} {where} {msg}")


if __name__ == "__main__":
    main()
