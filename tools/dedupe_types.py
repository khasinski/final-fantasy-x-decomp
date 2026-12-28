#!/usr/bin/env python3
"""Give every overlay/IOP typedef one definition.

A typedef name defined in several source files gets:
  * one shared header for every body that occurs in two or more files
    (overlays/types/<Name>.h, iop/iopsound/types/<Name>.h); the files include it
    in place of their copy;
  * a container-qualified name for an overlay body that only one file uses
    (OvlCtx in 09513 becomes Ovl09513Ctx, Node becomes Node09513), following
    the existing Ovl09494Work convention.
IOP variants that differ are partial views of one structure and are left for a
proper merge.

usage: python3 -P tools/dedupe_types.py [--apply] [--area overlays|iop] [--renames]
Writes the list of changed sources to build/dedupe_changed.txt.
"""
import collections, os, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
APPLY = "--apply" in sys.argv
RENAMES = "--renames" in sys.argv
AREAS = [sys.argv[sys.argv.index("--area") + 1]] if "--area" in sys.argv else ["overlays", "iop"]

TD_START = re.compile(r"^typedef\s+(struct|union)\b[^;{]*\{", re.M)


def typedefs(text):
    """[(start, end, name, body_text)] for top-level `typedef struct/union {...} Name;`."""
    out = []
    for m in TD_START.finditer(text):
        i, depth = m.end(), 1
        while i < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        tail = re.match(r"\s*([A-Za-z_]\w*)\s*;[ \t]*(/\*[^\n]*?\*/)?[ \t]*\n?", text[i:])
        if not tail or depth:
            continue
        end = i + tail.end()
        out.append((m.start(), end, tail.group(1), text[m.start():end]))
    return out


def norm(body):
    b = re.sub(r"/\*.*?\*/|//[^\n]*", "", body, flags=re.S)
    return re.sub(r"\s+", " ", b).strip()


def cid_of(path):
    m = re.search(r"group11/(\d{5})(?:_[a-z0-9_]+)?/", path)
    return m.group(1) if m else None


def qualified(name, path, taken):
    cid = cid_of(path) or "Shared"
    if name.startswith("Ovl") and not re.match(r"Ovl\d", name):
        base = f"Ovl{cid}{name[3:]}"
    else:
        base = f"{name}_{cid}"
    new = base
    k = 2
    while new in taken:
        new = f"{base}_{Path(path).stem.split('_')[-1]}" if k == 2 else f"{base}_{k}"
        k += 1
    taken.add(new)
    return new


def main():
    changed = set()
    headers = {}
    stats = collections.Counter()
    for area in AREAS:
        files = sorted(p for p in Path(area).rglob("*") if p.suffix in (".c", ".h") and "/wip/" not in str(p)
                       and not p.name.startswith(".dehack_"))
        texts = {str(p): p.read_text(errors="replace") for p in files}
        defs = collections.defaultdict(list)
        all_names = set()
        for p, t in texts.items():
            for s, e, n, body in typedefs(t):
                defs[n].append((p, s, e, body))
                all_names.add(n)
        taken = set(all_names)
        for t in texts.values():
            taken.update(re.findall(r"\b[A-Za-z_]\w*\b", t))
        edits = collections.defaultdict(list)   # path -> [(start, end, replacement)]
        renames = collections.defaultdict(dict)  # path -> {old: new}
        for name, ds in sorted(defs.items()):
            if len(ds) < 2 or len({d[0] for d in ds}) < 2:
                continue
            groups = collections.defaultdict(list)
            for d in ds:
                groups[norm(d[3])].append(d)
            shared_owner = [d for d in ds if d[0].endswith(".h") or d[0].endswith(".inc.c")]
            canon = None
            if shared_owner:
                canon = norm(shared_owner[0][3])
            else:
                canon = max(groups, key=lambda k: len(groups[k]))
            for body, members in groups.items():
                cfiles = [m for m in members if m[0].endswith(".c") and not m[0].endswith(".inc.c")]
                if body == canon and shared_owner:
                    continue  # the header keeps it; .c copies of the same body stay (their includes differ)
                if len(members) >= 2 and all(m in cfiles for m in members) and (body == canon or area == "overlays"):
                    tname = name if body == canon else qualified(name, members[0][0], taken)
                    hdir = Path(area) / ("types" if area == "overlays" else "iopsound/types")
                    hpath = hdir / f"{tname}.h"
                    guard = re.sub(r"\W", "_", f"{area}_TYPES_{tname}_H").upper()
                    btxt = members[0][3]
                    if tname != name:
                        btxt = re.sub(rf"\b{name}\b", tname, btxt)
                    headers[str(hpath)] = (f"#ifndef {guard}\n#define {guard}\n\n"
                                           "/* Uses the fixed-width types from common.h; included where the type was defined. */\n\n"
                                           f"{btxt.rstrip()}\n\n#endif\n")
                    for p, s, e, _ in members:
                        rel = os.path.relpath(hpath, Path(p).parent)
                        edits[p].append((s, e, f'#include "{rel}"\n'))
                        if tname != name:
                            renames[p][name] = tname
                    stats["moved"] += len(members) - (1 if body == canon else 0)
                    stats["headers"] += 1
                elif body != canon and area == "overlays" and RENAMES:
                    for p, s, e, _ in cfiles:
                        renames[p][name] = qualified(name, p, taken)
                        stats["renamed"] += 1
        for p in set(edits) | set(renames):
            t = texts[p]
            for s, e, rep in sorted(edits.get(p, []), reverse=True):
                t = t[:s] + rep + t[e:]
            for old, new in renames.get(p, {}).items():
                t = re.sub(rf"\b{old}\b", new, t)
            if t != texts[p]:
                changed.add(p)
                if APPLY:
                    Path(p).write_text(t)
    if APPLY:
        for h, txt in headers.items():
            Path(h).parent.mkdir(parents=True, exist_ok=True)
            Path(h).write_text(txt)
    Path("build").mkdir(exist_ok=True)
    Path("build/dedupe_changed.txt").write_text("\n".join(sorted(changed)) + "\n")
    print(dict(stats), "files changed:", len(changed), "headers:", len(headers))


if __name__ == "__main__":
    main()
