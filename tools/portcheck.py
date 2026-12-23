#!/usr/bin/env python3
"""Report what keeps the C sources from compiling for the PC port targets. The sources are not changed.

usage: python3 -P tools/portcheck.py [--list] [--target NAME ...] [PATH ...]     (default: src/game, every target)
       python3 -P tools/portcheck.py --calls [--list] [PATH ...]

A temporary copy is stripped of the matching aids that a port can drop without reading the code (register pins and
asm statements with an empty template) and `long` becomes `long long`, because it has 64 bits on the PS2 and 32 on
Windows. Clang then checks the syntax of each unit. Units are counted as:
  ok      no error. This is not a proof that the code works: tools/lp64check.py lists truncated pointers
  asm     only assembly for the EE or VU0 is left: inline statements, or functions that are handwritten in assembly
  other   type or language errors
--list shows the errors with the number of units that they stop: type errors first, then the assembly.

--calls reports calls and results that only work because the EE passes them in registers, and exits with 1 if there are any:
  implicit    a call without a prototype
  mismatch    a declaration that disagrees with the definition in src/ about the result, the number of parameters, or
              whether a parameter is a pointer, a float, a double, a 64-bit or a 32-bit integer
  result      a function that leaves out the value it should return
  unset       a variable that is read before it is set
GNU nested functions, which clang does not know, are not counted as calls without a prototype.
Use it for src only: overlays have different functions with the same name.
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


DECL = re.compile(r"^([| `-]*)(TypedefDecl|FunctionDecl|CompoundStmt|BlockExpr) 0x[0-9a-f]+ (?:(?:parent|prev) 0x[0-9a-f]+ )*<([^>]*(?:<[^>]*>[^>]*)*)> ?(.*)$")
SPOT = re.compile(r"([^\s:<>,]+\.(?:c|h|inc)):(\d+):\d+|\bline:(\d+):\d+")
NEWLIB = ["-I" + os.path.join("src/sdk/newlib", d) for d in ("compiler", "libc/include", "libm/common")] + ["-D__IEEE_LITTLE_ENDIAN"]
KINDS = {"[-Wimplicit-function-declaration": "implicit", "[-Wreturn-type": "result", "[-Wreturn-mismatch": "result",
         "[-Wuninitialized": "unset", "[-Wsometimes-uninitialized": "unset"}
CLASS = {"void": "void", "float": "float", "double": "double", "...": "..."}
CLASS.update(dict.fromkeys(("int", "unsigned int", "short", "unsigned short", "char", "signed char", "unsigned char"), "int"))
CLASS.update(dict.fromkeys(("long long", "unsigned long long", "long", "unsigned long"), "int64"))


def declarations(dump):
    """Function declarations [(name, type, file, line, is definition, is static)] and typedefs of a clang AST dump."""
    functions, typedefs, last, depth = [], {}, None, 0
    file, line = None, 0
    for text in dump.splitlines():
        # The dump leaves out what did not change since the last place it printed, so read the places of every line.
        for m in SPOT.finditer(text.split("'", 1)[0]):
            file, line = (os.path.normpath(m[1]), int(m[2])) if m[1] else (file, int(m[3]))
        m = DECL.match(text)
        if not m:
            continue
        indent, kind, tail = len(m[1]), m[2], m[4]
        if kind == "TypedefDecl":
            t = re.search(r"(\w+) '([^']*)'(?::'([^']*)')?", tail)
            if t:
                typedefs[t[1]] = t[3] or t[2]
        elif kind == "FunctionDecl":
            t = re.search(r"(\w+) '([^']*)'(?::'([^']*)')?(.*)$", tail)
            last = [t[1], t[2] if "(" in t[2] else t[3] or "", file, line, False, " static" in t[4]] if t else None
            depth = indent
            if t and "(" in last[1] and " implicit " not in tail:
                functions.append(last)
        elif kind == "CompoundStmt" and last and indent == depth + 2:
            last[4] = True
    return functions, typedefs


def signature(text, typedefs):
    """(class of the result, [classes of the parameters] or None without a prototype)"""
    def cls(t):
        for _ in range(9):
            t = re.sub(r"\b(const|volatile|register|restrict|__restrict)\b", "", t).strip()
            if "*" in t or "[" in t or "(" in t:
                return "pointer"
            if t.startswith("enum") or typedefs.get(t, t) == t:
                break
            t = typedefs[t]
        return "int" if t.startswith("enum") else CLASS.get(t, t)

    text = re.sub(r"\s*__attribute__\(\(.*?\)\)", "", text)
    depth, i = 0, len(text)
    while True:
        i -= 1
        depth += (text[i] == ")") - (text[i] == "(")
        if not depth and text[i] == "(":
            break
    params, depth = [""], 0
    for c in text[i + 1:-1]:
        depth += (c in "([") - (c in ")]")
        if c == "," and not depth:
            params.append("")
        else:
            params[-1] += c
    params = [p.strip() for p in params]
    return cls(text[:i].strip()), None if params == [""] else [] if params == ["void"] else [cls(p) for p in params]


def check_calls(units, paths, cwd, listed):
    """units: every unit of src/ and of the paths, because the definitions can be anywhere. Only the paths are reported."""
    flags = ["clang", "--target=" + TARGETS["macos-arm64"], "-fsyntax-only", "-std=gnu89", "-fsigned-char", "-ffreestanding",
             "-ferror-limit=0", "-Wno-everything", "-Iinclude", "-Ioverlays", "-fno-color-diagnostics",
             "-Xclang", "-ast-dump"] + [w.replace("[", "", 1) for w in KINDS]

    def run(unit):
        p = subprocess.run(flags + (NEWLIB if unit.startswith("src/sdk/newlib/") else []) + [unit], capture_output=True, text=True, errors="replace", cwd=cwd)
        return (p.stderr,) + declarations(p.stdout)

    found, functions, typedefs = {}, set(), {}
    with ThreadPool(6) as pool:
        for unit, (messages, fs, ts) in zip(units, pool.imap(run, units)):
            functions.update((*f, unit if f[5] else None) for f in fs)
            typedefs.update(ts)
            nested = set()
            for m in re.finditer(r"^([^\s:]+):(\d+):(\d+): error: function definition is not allowed here", messages, re.M):
                # The error is at the opening brace: the name is before the parameters in front of it.
                lines = open(os.path.join(cwd, m[1]), errors="replace").read().split("\n")[:int(m[2])]
                lines[-1] = lines[-1][:int(m[3]) - 1]
                head = re.search(r"(\w+)\s*\([^()]*\)\s*$", "\n".join(lines[-5:]))
                if head:
                    nested.add(head[1])
            for m in re.finditer(r"^([^\s:]+):(\d+):\d+: warning: (.*) (\[-W[\w-]+)", messages, re.M):
                name = re.search(r"'(\w+)'", m[3])
                if m[4] in KINDS and not (KINDS[m[4]] == "implicit" and name and name[1] in nested):
                    found[os.path.normpath(m[1]), int(m[2]), KINDS[m[4]], m[3]] = 1
    defined = {}
    for name, text, file, line, body, static, unit in functions:
        if body:
            defined[name, unit] = (text, file, line)
    for name, text, file, line, body, static, unit in functions:
        d = defined.get((name, unit))
        if body or not d:
            continue
        a, b = signature(text, typedefs), signature(d[0], typedefs)
        if a[0] != b[0] or (a[1] or []) != (b[1] or []):
            found[file, line, "mismatch", f"{name}: {text}, defined as {d[0]} in {d[1]}:{d[2]}"] = 1
    paths = [os.path.normpath(p) for p in paths] + ["include"]
    found = sorted(f for f in found if any(f[0] == p or f[0].startswith(p + os.sep) or p == "." for p in paths))
    if listed:
        for file, line, kind, text in found:
            print(f"{file}:{line}: {kind}: {text}")
    count = collections.Counter(f[2] for f in found)
    print(f"{len(units)} units: " + ", ".join(f"{k}={count[k]}" for k in ("implicit", "mismatch", "result", "unset")))
    return bool(found)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("paths", nargs="*", default=["src/game"])
    ap.add_argument("--list", action="store_true")
    ap.add_argument("--calls", action="store_true")
    ap.add_argument("--target", action="append", choices=TARGETS)
    args = ap.parse_args()
    units = []
    for p in dict.fromkeys(args.paths + ["src"] * args.calls):
        p = os.path.relpath(os.path.join(ROOT, p), ROOT)
        if os.path.isfile(os.path.join(ROOT, p)):
            units.append(p)
        for d, _, names in os.walk(os.path.join(ROOT, p)):
            units += [os.path.relpath(os.path.join(d, n), ROOT) for n in names if n.endswith(".c") and not n.endswith(".inc.c")]
    units = list(dict.fromkeys(units))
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

        if args.calls:
            return check_calls(units, [os.path.relpath(os.path.join(ROOT, p), ROOT) for p in args.paths], tmp, args.list)

        def check(job):
            unit, triple = job
            cmd = ["clang", "--target=" + triple, "-fsyntax-only", "-std=gnu89", "-fsigned-char", "-ffreestanding",
                   "-ferror-limit=0", "-Wno-everything", "-Iinclude", "-Ioverlays", unit] + (NEWLIB if unit.startswith("src/sdk/newlib/") else [])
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
    raise SystemExit(main())
