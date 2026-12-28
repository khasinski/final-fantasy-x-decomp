#!/usr/bin/env python3
"""Merge overlay units whose sources are the same code under different addresses.

Two sources are merged when, after dropping comments, they differ only in the
address-based names of symbols (func_XXXXXXXX / D_XXXXXXXX) and in Ovl<container>
type names. The first source (lowest container) stays; every container of the copy
becomes a `container_layouts` entry of it, with the copy's symbol addresses mapped onto
the reference's names. The copy's file and manifest entry are removed. A merge is kept
only when the reference unit still matches every container byte for byte.

usage (inside the ffx-decomp image): python3 tools/merge_units.py [--jobs N] [--dry-run]
"""
import hashlib, json, os, re, shutil, sys, tempfile
from collections import defaultdict
from multiprocessing import Pool
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
os.chdir(ROOT)
sys.path.insert(0, str(ROOT / "tools"))
import dehack as dh  # noqa: E402
vo = dh.vo

SYM = re.compile(r"\b(?:func|D)_[0-9A-Fa-f]{8}\b")
OVLT = re.compile(r"\bOvl0?9\d{3}\w*")
TOK = re.compile(r"[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+|\d+\.?\d*[fF]?|\S")


def strip_comments(t):
    return re.sub(r"/\*.*?\*/|//[^\n]*", " ", t, flags=re.S)


def tokens(t):
    return TOK.findall(strip_comments(t))


def norm_key(t):
    return hashlib.md5(" ".join("S" if SYM.fullmatch(x) else "T" if OVLT.fullmatch(x) else x
                                for x in tokens(t)).encode()).hexdigest()


def hx(v):
    return f"0x{v:08X}"


def load_manifests():
    man = {}
    for p in sorted(ROOT.glob("overlays/group11/*/units.json")):
        man[p] = json.loads(p.read_text())
    return man


def layouts_of(entry):
    return [dict(x) for x in vo.unit_layouts(vo._decode_addresses(entry))]


def plan():
    man = load_manifests()
    by_src = {}
    for p, entries in man.items():
        for e in entries:
            by_src.setdefault(str((p.parent / e["src"]).resolve().relative_to(ROOT)), []).append((p, e))
    included = set()
    for f in list(ROOT.glob("overlays/**/*.c")) + list(ROOT.glob("overlays/**/*.h")):
        if f.name.startswith("."):
            continue
        for inc in re.findall(r'#include\s+"([^"]+\.c)"', f.read_text(errors="replace")):
            for base in (f.parent, ROOT / "include", ROOT / "overlays"):
                target = (base / inc).resolve()
                if target.is_file():
                    included.add(str(target.relative_to(ROOT)))
                    break
    groups = defaultdict(list)
    for src, owners in by_src.items():
        if len(owners) != 1 or src in included:
            continue
        p, e = owners[0]
        t = (ROOT / src).read_text(errors="replace")
        key = (norm_key(t), e.get("cc", ""), tuple(e.get("cflags", ["-O2"])), "rodata_start" in json.dumps(e))
        groups[key].append(src)
    def n_layouts(s):
        e = by_src[s][0][1]
        return len(e.get("container_layouts") or e["containers"])
    # tiny stubs placed thousands of times are cheaper to leave than to re-verify on every merge
    return man, by_src, [sorted(v) for v in groups.values() if len(v) > 1 and sum(map(n_layouts, v)) <= 500]


def symbol_map(ref_t, x_t):
    a, b = tokens(ref_t), tokens(x_t)
    if len(a) != len(b):
        return None
    m = {}
    for r, x in zip(a, b):
        if r == x:
            continue
        if SYM.fullmatch(r) and SYM.fullmatch(x) or OVLT.fullmatch(r) and OVLT.fullmatch(x):
            if m.setdefault(r, x) != x:
                return None
            continue
        return None
    return m


def defined_names(t):
    return set(re.findall(r"^[A-Za-z_][\w \*]*?\b((?:func|D)_[0-9A-Fa-f]{8})\s*(?:\(|\[|=)", strip_comments(t), re.M))


def merge_group(job):
    srcs, man_entries = job
    ref = srcs[0]
    ref_t = (ROOT / ref).read_text()
    ref_p, ref_e = man_entries[ref]
    lay = layouts_of(ref_e)
    merged = []
    wd = Path(tempfile.mkdtemp(prefix="merge-"))
    try:
        for x in srcs[1:]:
            x_t = (ROOT / x).read_text()
            mp = symbol_map(ref_t, x_t)
            if mp is None:
                continue
            x_p, x_e = man_entries[x]
            x_def = defined_names(x_t)
            new = []
            ok = True
            for L in layouts_of(x_e):
                syms = {}
                xs = L["syms"]
                # names the reference uses that this layout must resolve
                for r in set(SYM.findall(strip_comments(ref_t))):
                    xn = mp.get(r, r)
                    if xn in x_def:
                        continue
                    if xn in xs:
                        syms[r] = xs[xn]
                    else:
                        addr = vo.resident_symbol(xn, dh.FUNCS)
                        if addr is None:
                            ok = False
                            break
                        if r != xn:
                            syms[r] = addr
                for k, v in xs.items():
                    if not SYM.fullmatch(k) and k not in syms:
                        syms[k] = v
                if not ok:
                    break
                new.append({"cid": L["cid"], "text_start": L["text_start"], "text_end": L["text_end"],
                            **({"rodata_start": L["rodata_start"]} if L.get("rodata_start") is not None else {}),
                            "syms": syms})
            if not ok:
                continue
            trial = vo._decode_addresses(json.loads(json.dumps(ref_e)))
            trial["container_layouts"] = lay + new
            trial["containers"] = [l["cid"] for l in trial["container_layouts"]]
            if dh.check([trial], ref_t, ROOT / ref, wd):
                lay = lay + new
                merged.append(x)
        return ref, merged, lay
    finally:
        shutil.rmtree(wd, True)


def encode(v):
    if isinstance(v, dict):
        return {k: encode(x) for k, x in v.items()}
    if isinstance(v, list):
        return [encode(x) for x in v]
    if isinstance(v, int) and not isinstance(v, bool) and v >= 0x01000000:
        return hx(v)
    return v


def main():
    jobs = int(sys.argv[sys.argv.index("--jobs") + 1]) if "--jobs" in sys.argv else os.cpu_count()
    dry = "--dry-run" in sys.argv
    man, by_src, groups = plan()
    ent = {s: o[0] for s, o in by_src.items()}
    print(f"{len(groups)} groups, {sum(len(g) - 1 for g in groups)} candidate copies", flush=True)
    results = []
    with Pool(jobs) as pool:
        for ref, merged, lay in pool.imap_unordered(merge_group, [(g, {s: ent[s] for s in g}) for g in groups]):
            print(f"{ref}: merged {len(merged)}", flush=True)
            if merged:
                results.append((ref, merged, lay))
    if dry:
        print("TOTAL", sum(len(m) for _, m, _ in results))
        return
    changed = set()
    for ref, merged, lay in results:
        rp, re_ = ent[ref]
        changed.add(rp)
        lay_enc = []
        for L in lay:
            d = {"cid": L["cid"], "text_start": hx(L["text_start"]), "text_end": hx(L["text_end"])}
            if L.get("rodata_start") is not None:
                d["rodata_start"] = hx(L["rodata_start"])
            d["syms"] = {k: hx(v) if isinstance(v, int) else v for k, v in L["syms"].items()}
            lay_enc.append(d)
        re_["container_layouts"] = lay_enc
        re_["containers"] = [L["cid"] for L in lay]
        for x in merged:
            xp, xe = ent[x]
            man[xp].remove(xe)
            changed.add(xp)
            (ROOT / x).unlink()
    for p in changed:
        entries = man[p]
        if entries:
            p.write_text(json.dumps(entries, indent=2) + "\n")
        else:
            p.unlink()
    print("TOTAL merged", sum(len(m) for _, m, _ in results), flush=True)


if __name__ == "__main__":
    main()
