#!/usr/bin/env python3
"""List the code that only works with 32-bit pointers: a syntax-only pass of the host's clang for an LP64 MIPS target.

usage: python3 -P tools/lp64check.py [--list] [--all-kinds] [PATH ...]     (PATH: files or directories, default overlays/group11 and overlays/shared)

Nothing is generated or changed; the matching build does not use this. Reported kinds:
  ptr2int   (int)ptr, (u32)&x          the value loses its upper half     -> uptr, or a pointer-typed field/parameter
  int2ptr   (T *)intValue              an address kept in a 32-bit int    -> the same
  implicit  pointer <-> int without a cast (argument, assignment, return)  -> correct the declaration
  other     (--all-kinds) remaining errors, mostly GNU C 2.9 dialect
A finding in a header or .inc.c is counted once, however many units include it.
"""
import collections, os, re, subprocess, sys
from multiprocessing.pool import ThreadPool

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CMD = ["clang", "--target=mips64el-linux-gnuabi64", "-fsyntax-only", "-std=gnu89", "-fsigned-char", "-ferror-limit=0",
       "-Wno-everything", "-Wpointer-to-int-cast", "-Wint-to-pointer-cast", "-Wint-conversion",
       "-Iinclude", "-Ioverlays"]
NEWLIB = ["-I" + os.path.join("src/sdk/newlib", d) for d in ("compiler", "libc/include", "libm/common")] + ["-D__IEEE_LITTLE_ENDIAN"]
KIND = (("ptr2int", "-Wpointer-to-int-cast"), ("ptr2int", "-Wvoid-pointer-to-int-cast"),
        ("int2ptr", "-Wint-to-pointer-cast"), ("int2ptr", "-Wint-to-void-pointer-cast"), ("implicit", "-Wint-conversion"))


def check(f):
    p = subprocess.run(CMD + (NEWLIB if f.startswith("src/sdk/newlib/") else []) + [f], capture_output=True, text=True, cwd=ROOT)
    return [m.groups() for m in re.finditer(r"^([^\s:]+):(\d+):(\d+): (?:warning|error|fatal error): (.*)$", p.stderr, re.M)]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")] or ["overlays/group11", "overlays/shared"]
    files = []
    for a in args:
        a = os.path.relpath(os.path.abspath(a), ROOT)
        if os.path.isdir(os.path.join(ROOT, a)):
            for d, _, fs in os.walk(os.path.join(ROOT, a)):
                files += [os.path.relpath(os.path.join(d, x), ROOT) for x in fs if x.endswith(".c") and not x.endswith(".inc.c")]
        else:
            files.append(a)
    found = {}
    with ThreadPool(min(6, os.cpu_count() or 1)) as pool:
        for res in pool.imap_unordered(check, sorted(files)):
            for f, line, col, msg in res:
                kind = next((k for k, w in KIND if w in msg), "other")
                found[(os.path.normpath(f), int(line), int(col), msg)] = kind
    shown = {k: v for k, v in found.items() if v != "other" or "--all-kinds" in sys.argv}
    if "--list" in sys.argv:
        for (f, line, col, msg), kind in sorted(shown.items()):
            print(f"{f}:{line}:{col}: {kind}: {msg}")
    per = collections.defaultdict(collections.Counter)
    for (f, *_), kind in shown.items():
        per[f][kind] += 1
    if "--list" not in sys.argv:
        for f, c in sorted(per.items(), key=lambda x: (-sum(x[1].values()), x[0])):
            print(f"{sum(c.values()):4} {f}  " + " ".join(f"{k}={n}" for k, n in sorted(c.items())))
    tot = collections.Counter(found.values())
    print(f"{len(files)} units, {len(per)} files with findings: " + ", ".join(f"{k}={tot[k]}" for k in ("ptr2int", "int2ptr", "implicit", "other")))


if __name__ == "__main__":
    main()
