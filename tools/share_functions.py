#!/usr/bin/env python3
"""Replace copies of one overlay function (same text, other addresses) by one shared .inc.c.

Copies may differ only in the overlay symbols they reference (func_/D_ with 8 hex digits);
those become SHARED_* macros the includer defines, like overlays/shared/draw/arcs_draw.inc.c does.
Use --dry-run to list groups. Pass --apply a JSON object mapping selected group keys
to descriptive paths relative to overlays/, then verify with tools/dehack.py.
"""
import collections, hashlib, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
FN = re.compile(r"^([A-Za-z_][\w \*]*?\b)(\w+)(\s*\([^;]*\)\s*)(/\*.*\*/)?\s*\{?\s*$")
SYM = re.compile(r"\b(?:func|D)_[0-9A-Fa-f]{8}\b")


def functions(path):
    L = path.read_text(errors="replace").split("\n")
    i = 0
    while i < len(L):
        m = FN.match(L[i])
        if m and not L[i].startswith(("static inline", "extern", "typedef", "#")) and not L[i].rstrip().endswith(";"):
            j = i
            while j < len(L) and L[j] != "}":
                j += 1
            if j < len(L):
                # leading comment block directly above
                k = i
                while k > 0 and (L[k - 1].lstrip().startswith(("/*", "*")) or L[k - 1].rstrip().endswith("*/")) and L[k - 1].strip():
                    k -= 1
                yield k, i, j, m.group(2), L
            i = j
        i += 1


def norm(text, name):
    t = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    t = re.sub(r"\b" + re.escape(name) + r"\b", "@@", t)
    return re.sub(r"\s+", " ", t).strip()


def plan():
    groups = collections.defaultdict(list)
    sources = ROOT.glob("overlays/**/*.c")
    for p in sorted(sources):
        if p.name.startswith(".") or p.name.endswith(".inc.c"):
            continue
        for k, i, j, name, L in functions(p):
            body = "\n".join(L[i:j + 1])
            n = norm(body, name)
            s = SYM.sub("SYM", n)
            if len(s) > 200:
                groups[hashlib.md5(s.encode()).hexdigest()].append(dict(path=p, k=k, i=i, j=j, name=name, body=body, n=n))
    out = []
    for v in groups.values():
        if len(v) < 2 or len({c["path"] for c in v}) != len(v):
            continue
        syms = [SYM.findall(c["n"]) for c in v]
        if len({len(s) for s in syms}) != 1:
            continue
        tuples = list(zip(*syms))
        macro = {}
        for t in tuples:
            if len(set(t)) > 1 and t not in macro:
                macro[t] = f"SHARED_S{len(macro) + 1}"
        # the reference's own symbol must map to one tuple only
        ref = {}
        ok = True
        for t in tuples:
            if t in macro:
                if ref.setdefault(t[0], t) != t:
                    ok = False
            elif t[0] in ref:
                ok = False
        if ok:
            out.append((v, macro, ref))
    return out


def rewrite(group, destination):
    v, macro, ref = group
    r = v[0]
    body = re.sub(r"\b" + re.escape(r["name"]) + r"\b", "SHARED_FN", r["body"])
    for s, t in ref.items():
        body = re.sub(r"\b" + s + r"\b", macro[t], body)
    comments = max((c for c in v), key=lambda c: c["i"] - c["k"])
    lead = comments["path"].read_text().split("\n")[comments["k"]:comments["i"]]
    inc = ROOT / "overlays" / destination
    users = ", ".join(sorted(c["path"].parent.name for c in v))
    hdr = [f"/* One function shared by containers {users}: the includer defines SHARED_FN"
           + (" and SHARED_S*, the overlay symbols it uses," if macro else "")
           + " and declares the types and externs. */"]
    files = {}
    for idx, c in enumerate(v):
        names = SYM.findall(c["n"])
        defs = [f"#define SHARED_FN {c['name']}"]
        seen = set()
        for t, m in macro.items():
            pos = [x for x in range(len(names)) if tuple(SYM.findall(x2["n"])[x] for x2 in v) == t]
            sym = names[pos[0]]
            if m not in seen:
                defs.append(f"#define {m} {sym}")
                seen.add(m)
        undefs = ["#undef " + d.split()[1] for d in defs]
        files[c["path"]] = (c["k"], c["j"], defs + [f'#include "{destination}"'] + undefs)
    return inc, hdr + lead + [body, ""], files


def main():
    if sys.argv[1:] != ["--dry-run"] and not (len(sys.argv) == 3 and sys.argv[1] == "--apply"):
        sys.exit(f"{__doc__}\nusage: share_functions.py --dry-run | --apply names.json")
    dry = sys.argv[1] == "--dry-run"
    groups = plan()
    print(len(groups), "groups,", sum(len(g[0]) - 1 for g in groups), "copies", flush=True)
    keyed = {}
    for group in groups:
        first = group[0][0]
        key = f"{first['path'].relative_to(ROOT)}:{first['name']}"
        if key in keyed:
            sys.exit(f"Ambiguous group {key}")
        keyed[key] = group
    if dry:
        for key in keyed:
            print(key)
        return
    names = json.loads(Path(sys.argv[2]).read_text())
    seen = set()
    for key, path in names.items():
        if key not in keyed:
            sys.exit(f"Unknown group {key}")
        if not re.fullmatch(r"(?:shared|families|group11)/(?:[a-z0-9_]+/)+[a-z][a-z0-9_]*\.inc\.c", path):
            sys.exit(f"Expected a descriptive fragment path under an overlay subject: {path}")
        if path in seen or (ROOT / "overlays" / path).exists():
            sys.exit(f"Duplicate fragment {path}")
        seen.add(path)
    # apply per file (several groups may touch one file): edit bottom-up
    edits = collections.defaultdict(list)
    incs = []
    for key, path in names.items():
        inc, text, files = rewrite(keyed[key], path)
        inc.parent.mkdir(parents=True, exist_ok=True)
        inc.write_text("\n".join(text))
        incs.append((inc, list(files)))
        for p, e in files.items():
            edits[p].append(e)
    for p, es in edits.items():
        L = p.read_text().split("\n")
        for k, j, new in sorted(es, reverse=True):
            L[k:j + 1] = new
        p.write_text("\n".join(L))
    lst = ROOT / "build/share_verify.txt"
    lst.write_text("\n".join(str(p.relative_to(ROOT)) for p in edits) + "\n")
    print("wrote", len(incs), "shared files,", len(edits), "sources changed", flush=True)


if __name__ == "__main__":
    main()
