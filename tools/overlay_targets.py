"""Port and check fixed-base battle effect code with release-specific MIPS relocations."""
from bisect import bisect_left
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

from overlays.verify_overlays import BASE, OVERLAY_UNITS, load_funcs_txt, resident_symbol, unit_layouts
from tools.overlay_disc import bundle_digest, read_bundle, reference_path
from tools.overlay_map import function_ranges
from tools.port_units import (Object, candidates, read_object, relocate,
                              resolve_relocations, word, write_json)
from tools.verify_target import CC, CROSS, sections

LAYOUTS = Path("config/overlay_targets")
FIRST_PAL = 9044
# Both character command libraries occur on the original Japanese disc.
CLOTH = "overlays/group11/09047/ovl_09047_chr.c"
JP_CLOTH_RESET2 = {70, 150, 152, 178, 420, 478, 533, 570, 597}
JP_EFFECTS = {
    "ovl_09053_f3_01b01428", "ovl_09053_01b01498", "ovl_09053_01b03288",
    "ovl_09047_ray", "ovl_09065_tu0",
    "ovl_09168_next500_runtime", "ovl_09169_next500_runtime",
    "ovl_09125_o0_7f98",
}
# JP uses the same unscheduled shard and triangle routines as PAL effect 0.
JP_SOURCES = {
    "ovl_09065_shard_init": "ovl_09044_1a60",
    "ovl_09065_draw_shards": "ovl_09044_draw_shards",
    "ovl_09065_p1_7938": "ovl_09044_p1_7518",
}
SOURCE_INDEX = {Path(u["src"]).stem: i for i, u in enumerate(OVERLAY_UNITS)}

# Korean effect 662 uses the earlier compiler for these shared units.
TITLE = {
    "ovl_09706_0658", "ovl_09706_0848", "ovl_09706_0900", "ovl_09706_math",
    "ovl_09706_0c98", "ovl_09473_0c58", "ovl_09142_next500_ring",
    "ovl_09706_0a90", "ovl_09473_norm",
}


# Wakka's earlier slot code sends only the reel symbols to the battle system.
EARLY_REELS = {
    "ovl_09609_20c0", "ovl_09609_01b02168", "ovl_09609_2248_p1", "ovl_09609_35f0",
}


def variant(key, effect, unit):
    if key in ("jp", "usa", "oct26", "sep28", "opm", "eudemo", "eubeta"):
        stem = Path(unit["src"]).stem
        if effect == 662 and key != "jp":
            if stem in ("ovl_09706_0658", "ovl_09706_0c98"):
                return "earlytitle"
            if stem in ("ovl_09706_0848", "ovl_09706_0900", "ovl_09706_0a90", "ovl_09473_0c58"):
                return "title"
        if stem in EARLY_REELS:
            return "reels"
        if stem in ("ovl_09304_5778", "ovl_09434_0ed8", "ovl_09436_1450"):
            return "early"
    if key == "oct26" and Path(unit["src"]).stem in ("ovl_09065_a008", "ovl_09065_sprites_cmd"):
        return "sprites"
    if (key in ("jp", "sep28", "opm", "eudemo", "eubeta") and not 691 <= effect <= 698
            and unit["src"].endswith("ovl_09053_pool.c")):
        return "pool"
    if key == "jp" and Path(unit["src"]).stem in JP_EFFECTS:
        # These copies omit the arc solver's diagnostic print.
        if unit["src"].endswith("ovl_09047_ray.c") and effect in (178, 179, 420, 478):
            return ""
        return "jpeffect"
    if key == "jp" and unit["src"] == CLOTH and effect not in JP_CLOTH_RESET2:
        return "cloth"
    if (key == "jp" and effect not in (162, 304, 430, 596, 598)
            and unit["src"].endswith("ovl_09053_f3_01b022c0.c")):
        return "cloth"
    if key == "jp-intl" and unit["src"].endswith("_formation_scene.c"):
        return "formation"
    if key == "intl" and effect == 662 and Path(unit["src"]).stem in TITLE:
        return "title"
    return ""


def object_name(i, version):
    return f"{version}{i}.o"


def source_index(key, i):
    if key == "jp":
        alt = JP_SOURCES.get(Path(OVERLAY_UNITS[i]["src"]).stem)
        if alt:
            return SOURCE_INDEX[alt]
    return i


def compile_one(folder, i, version):
    unit = OVERLAY_UNITS[i]
    obj = folder / object_name(i, version)
    flags = unit.get("cflags", ["-O2"])
    cc = unit.get("cc", CC)
    if version == "sprites":
        flags = [*flags, "-DFFX_EFFECT_EARLY_SPRITES"]
    elif version == "early":
        flags = [*flags, "-DFFX_EFFECT_EARLY"]
    elif version == "reels":
        flags = [*flags, "-DFFX_EFFECT_EARLY_REELS"]
    elif version == "pool":
        flags = [*flags, "-DFFX_EFFECT_EARLY_POOL"]
    elif version == "jpeffect":
        flags = [*flags, "-DFFX_EFFECT_JP"]
    elif version == "cloth":
        flags = [*flags, "-DFFX_EFFECT_CLOTH_RESET"]
    elif version == "formation":
        flags = [*flags, "-DFFX_TARGET_JP_INTL"]
    elif version == "earlytitle":
        cc, flags = CC, ["-O2", "-DFFX_EFFECT_EARLY_TITLE"]
    elif version == "title":
        cc, flags = CC, ["-O2", "-DFFX_TARGET_INTL"]
    cmd = [cc, "-c", *flags, "-G0", "-g0", "-Iinclude", "-Ioverlays", unit["src"], "-o", obj]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode:
        raise ValueError(f"{unit['src']}: {result.stderr}")
    subprocess.run([CROSS + "objcopy", obj, obj], check=True)


def compile_objects(folder, keys):
    """Compile each source and flag combination once across all selected releases."""
    jobs = {(source_index(k, i), variant(k, item["cid"] - FIRST_PAL, u))
            for i, u in enumerate(OVERLAY_UNITS) for item in unit_layouts(u) for k in keys}
    print(f"Compiling {len(jobs)} overlay objects", flush=True)
    with ThreadPoolExecutor(10) as pool:
        list(pool.map(lambda job: compile_one(folder, *job), sorted(jobs)))


@dataclass
class Placement:
    src: str
    obj: Object
    offset: int
    symbols: dict


def read_source(path, funcs):
    blob = path.read_bytes()
    obj = read_object(blob, partial=True)
    parts = sections(blob)
    if ".ffx_omitted" in parts or any(parts.get(k, (0, b""))[1] for k in (".data", ".sdata", ".lit8")):
        raise ValueError(f"{path}: unexpected data or incomplete assembly")
    names = {name for _, _, name in obj.relocations}
    for _, relocs in obj.extras.values():
        names.update(name for _, _, name in relocs)
    if any(n.startswith(".") and n not in (".text", ".rodata") for n in names):
        raise ValueError(f"{path}: unsupported input section")
    return obj, {s: resident_symbol(s, funcs) for s in names if not s.startswith(".")}


def placements(folder, key="pal"):
    """Index the PAL manifests by effect number, independent of absolute file indices."""
    funcs = load_funcs_txt()
    groups = defaultdict(list)
    for i, unit in enumerate(OVERLAY_UNITS):
        cache = {}
        source = source_index(key, i)
        for item in unit_layouts(unit):
            start = item["text_start"]
            effect = item["cid"] - FIRST_PAL
            version = variant(key, effect, unit)
            if version not in cache:
                cache[version] = read_source(folder / object_name(source, version), funcs)
            obj, resident = cache[version]
            if source == i and not version and len(obj.text) != item["text_end"] - start:
                raise ValueError(f"{unit['src']}: unexpected text size")
            syms = {s: item["syms"].get(s, v) for s, v in resident.items()}
            if ".rodata" in obj.extras:
                syms[".rodata"] = item.get("rodata_start", unit.get("rodata_start"))
                if version and syms[".rodata"] is None:
                    # A variant can introduce a literal with no PAL address.
                    syms[".rodata"] = f".rodata@{start - BASE}"
            if None in syms.values():
                raise ValueError(f"{unit['src']}: unknown symbol or input section")
            groups[effect].append(Placement(OVERLAY_UNITS[source]["src"], obj, start - BASE, syms))
    for group in groups.values():
        group.sort(key=lambda p: (p.offset, p.src))
    return groups


def linked_parts(obj, symbols):
    yield symbols[".text"] - BASE, relocate(obj.text, obj.relocations, symbols)
    for name, (raw, relocs) in obj.extras.items():
        yield symbols[name] - BASE, relocate(raw, relocs, symbols)


def matches(obj, symbols, data):
    return all(pos >= 0 and not pos % 4 and data[pos:pos + len(part)] == part
               for pos, part in linked_parts(obj, symbols))


def candidate(entry, offset, data):
    """Infer a proposal only. The final check uses the stored symbol map and a fresh link."""
    obj = entry.obj
    block = data[offset:offset + len(obj.text)]
    if len(block) != len(obj.text):
        return None
    symbols = resolve_relocations(obj, BASE + offset, block, 0)
    if any(n not in symbols for n in entry.symbols):
        return None
    if not matches(obj, symbols, data):
        return None
    moves = {BASE + entry.offset: BASE + offset}
    for name, old in entry.symbols.items():
        new = symbols[name]
        if is_local(old) != is_local(new) or new >= 0x02100000 or moves.setdefault(old, new) != new:
            return None
    return moves


def locate(entry, data):
    try:
        moves = candidate(entry, entry.offset, data)
        if moves:
            return moves
    except ValueError:
        pass
    if len(entry.obj.text) < 32:
        return None
    found = None
    try:
        for addr, _ in candidates(entry.obj, (BASE, data)):
            try:
                moves = candidate(entry, addr - BASE, data)
            except ValueError:
                continue
            if moves:
                if found is not None:
                    return None
                found = moves
    except ValueError:
        return None
    return found


def code_end(data):
    boundary = word(data, 28) - BASE
    return boundary if 0x100 < boundary <= len(data) else len(data) & ~3


def is_local(addr):
    return isinstance(addr, str) or BASE <= addr < 0x2000000


def local_key(addr):
    return addr if isinstance(addr, str) else str(addr - BASE)


def anchored_offset(start, anchors, locations):
    """Use a direct pointer or two surrounding addresses that moved by the same amount."""
    i = bisect_left(anchors, start)
    if i < len(anchors) and anchors[i] == start:
        return locations[start] - BASE
    if 0 < i < len(anchors):
        left, right = anchors[i-1:i+1]
        shift = locations[left] - left
        if locations[right] - right == shift:
            return start + shift - BASE
    return None


def discover(groups, effects, known=None):
    """Require one address per resident symbol and per effect-local symbol."""
    if known is None:
        known = {}
    claims = defaultdict(set)
    possible = {}
    for effect, data in effects:
        prefix = data[:code_end(data)]
        entries = groups.get(effect, ())
        for idx, entry in enumerate(entries):
            moves = locate(entry, prefix)
            if moves and not any(a in known and known[a] != v for a, v in moves.items()):
                possible[effect, idx] = moves
                for addr, target in moves.items():
                    claims[effect if is_local(addr) else None, addr].add(target)
        # A run of short callbacks can move with the next unit. Require a
        # placed predecessor too, and check its aligned end against the run.
        anchors = [i for i in range(len(entries)) if (effect, i) in possible]
        for left, right in zip(anchors, anchors[1:]):
            if right == left + 1:
                continue
            prev, nxt = entries[left], entries[right]
            cursor = possible[effect, left][BASE + prev.offset] - BASE + len(prev.obj.text)
            cursor = (cursor + 7) & ~7
            stop = possible[effect, right][BASE + nxt.offset] - BASE
            run = {}
            for idx in range(left + 1, right):
                p = entries[idx]
                addr = stop + p.offset - nxt.offset
                if (p.obj.relocations or p.obj.extras or len(p.obj.text) >= 32 or addr < 0
                        or addr != run.get(p.offset, cursor)
                        or prefix[addr:addr + len(p.obj.text)] != p.obj.text):
                    break
                run[p.offset] = addr
                cursor = addr + len(p.obj.text)
            else:
                if cursor == stop:
                    for idx in range(left + 1, right):
                        pos = entries[idx].offset
                        possible[effect, idx] = {BASE + pos: BASE + run[pos]}
                        claims[effect, BASE + pos].add(BASE + run[pos])

        # Multiple identical copies of the child-list helpers are common.
        # Anchor their position using the relocated references from other units.
        locations = {}
        for idx in range(len(entries)):
            for a in possible.get((effect, idx), {}):
                if isinstance(a, int) and is_local(a) and len(claims[effect, a]) == 1:
                    locations[a] = next(iter(claims[effect, a]))
        anchors = sorted(locations)
        for idx, entry in enumerate(entries):
            if (effect, idx) in possible:
                continue
            offset = anchored_offset(BASE + entry.offset, anchors, locations)
            if offset is None or offset < 0:
                continue
            try:
                moves = candidate(entry, offset, prefix)
            except ValueError:
                continue
            if not moves or any(a in known and known[a] != v for a, v in moves.items()):
                continue
            targets = {(effect if is_local(a) else None, a): v for a, v in moves.items()}
            if any(claims[k] and claims[k] != {v} for k, v in targets.items()):
                continue
            possible[effect, idx] = moves
            for k, v in targets.items():
                claims[k].add(v)

    resident = {}
    layouts = {}
    for effect, entries in groups.items():
        selected = []
        local = {}
        for idx, entry in enumerate(entries):
            moves = possible.get((effect, idx))
            if not moves or any(len(claims[effect if is_local(a) else None, a]) != 1 for a in moves):
                continue
            selected.append(idx)
            for addr, target in moves.items():
                if not is_local(addr):
                    resident[hex(addr)] = hex(target)
                elif addr != target:
                    local[local_key(addr)] = target - BASE
        if selected:
            layouts[str(effect)] = dict(units=compact(selected), moves=local)
    return dict(resident=resident, effects=layouts)


def compact(indices):
    """Inclusive runs of indices in each effect's ordered source list."""
    runs = []
    for i in indices:
        if runs and runs[-1][1] == i - 1:
            runs[-1][1] = i
        else:
            runs.append([i, i])
    return runs


def indices(runs, size):
    prev = -1
    for start, stop in runs:
        if not prev < start <= stop < size:
            raise ValueError("Invalid overlay placement run")
        yield from range(start, stop + 1)
        prev = stop


def union(spans):
    result = []
    for a, b in sorted(spans):
        if result and result[-1][1] >= a:
            result[-1] = (result[-1][0], max(result[-1][1], b))
        else:
            result.append((a, b))
    return result


def known_addresses(key, spec):
    """Use independently linked EE definitions and pinned EE externals as anchors."""
    path = Path("build/targets") / key / "progress.json"
    progress = json.loads(path.read_bytes())
    if progress["sha256"] != spec["elf_sha256"]:
        raise ValueError(f"{key}: stale EE report")
    layout = json.loads(Path("config/targets", spec.get("layout", key) + ".json").read_bytes())
    funcs = load_funcs_txt()
    known = {}
    for name, addr in {**layout["symbols"], **progress.get("text_objects", {}), **progress["functions"]}.items():
        old = resident_symbol(name, funcs)
        if old is not None and not is_local(old):
            known[old] = int(addr, 0)
    return known


def build_effect(entries, item, resident, data, pal=False):
    """Validate all sections including literals before crediting any function."""
    spans = []
    moves = item["moves"]
    units = 0
    for i in indices(item["units"], len(entries)):
        unit = entries[i]
        symbols = {".text": BASE + unit.offset, **unit.symbols}
        if not pal:
            for name, value in symbols.items():
                if is_local(value):
                    if local_key(value) in moves:
                        symbols[name] = BASE + moves[local_key(value)]
                    elif isinstance(value, str):
                        raise ValueError(f"Unplaced section {value} in {unit.src}")
                else:
                    symbols[name] = resident[value]
        if not matches(unit.obj, symbols, data):
            raise ValueError(f"Mismatch in {unit.src} at {symbols['.text']:#x}")
        start = symbols[".text"] - BASE
        spans.append((start, start + len(unit.obj.text)))
        units += 1
    return union(spans), units


def function_stats(data, ranges):
    end = code_end(data)
    words = struct.unpack_from(f"<{end//4}I", data)
    _, _, spans = function_ranges(words, end)
    count = matched = total = covered = 0
    for start, stop in spans:
        if stop <= start:
            continue
        count += 1
        total += stop - start
        if any(lo <= start and stop <= hi for lo, hi in ranges):
            matched += 1
            covered += stop - start
    if not count:
        raise ValueError("No functions found in overlay")
    return dict(functions=count, matched=matched, code_bytes=total, matched_bytes=covered)


def verify(key, groups, layout, effects):
    """Rebuild only from the fixed layout. The disc supplies comparison bytes."""

    pal = key == "pal"
    numbers = set(layout.get("effects", {}))
    resident = {int(a, 0): int(v, 0) for a, v in layout.get("resident", {}).items()}
    stats = Counter()
    details = {}

    def check():
        for number, data in effects:
            yield number, data
            entries = groups.get(number, [])
            if pal:
                item = dict(units=[[0, len(entries) - 1]], moves={})
            else:
                item = layout["effects"].get(str(number), dict(units=[], moves={}))
            try:
                ranges, units = build_effect(entries, item, resident, data, pal)
                counts = function_stats(data, ranges)
            except ValueError as exc:
                raise ValueError(f"{key} effect {number}: {exc}") from exc
            numbers.discard(str(number))
            stats.update(counts)
            stats.update(units=units, containers=1, complete=int(counts["matched"] == counts["functions"]))
            details[str(number)] = dict(file=layout["first"] + number, units=units, **counts, ranges=ranges)

    actual = bundle_digest(check())
    if numbers or actual != layout["sha256"]:
        raise ValueError(f"{key}: missing or changed overlay references")
    if pal and stats["functions"] != stats["matched"]:
        raise ValueError("Incomplete PAL effect coverage")
    return dict(target=key, sha256=actual, **stats, effects=details)


def layout_path(key, spec):
    return LAYOUTS / (spec.get("layout", key) + ".json")


def registered(report):
    """Pin the exact credited intervals as well as aggregate counts."""
    fields = ("units", "containers", "complete", "functions", "matched", "code_bytes", "matched_bytes")
    ranges = {n: item["ranges"] for n, item in report["effects"].items()}
    digest = hashlib.sha256(json.dumps(ranges, sort_keys=True).encode()).hexdigest()
    return dict(ranges_sha256=digest, **{k: report[k] for k in fields})


def check_release(key, objects, *, port=False, apply=False):
    from tools.targets import REGISTRY, load_reference

    spec = REGISTRY[key]
    folder = Path("build/targets") / key
    folder.mkdir(parents=True, exist_ok=True)
    output = folder / "overlays.json"
    if not port:
        output.unlink(missing_ok=True)
    load_reference(key, spec)
    path = layout_path(key, spec)
    original = path.read_bytes()
    layout = json.loads(original)
    expected = layout["expected"]
    bundle = reference_path(key, spec)
    groups = placements(objects, key)
    if port:
        if key == "pal" or key != spec.get("layout", key):
            raise ValueError("Port a non-PAL layout using its primary release key")
        layout.update(discover(groups, read_bundle(bundle), known_addresses(key, spec)))
    report = verify(key, groups, layout, read_bundle(bundle))
    actual = registered(report)
    if port:
        layout["expected"] = actual
        if apply:
            previous = json.loads(original)
            for effect, old in previous["effects"].items():
                n = len(groups[int(effect)])
                new = layout["effects"].get(effect, {"units": []})
                if set(indices(old["units"], n)) - set(indices(new["units"], n)):
                    raise ValueError(f"{key} effect {effect}: lost previously registered units")
            if actual["matched_bytes"] < expected["matched_bytes"] or path.read_bytes() != original:
                raise ValueError("Overlay coverage decreased or layout changed during discovery")
            write_json(path, layout)
        else:
            write_json(folder / "overlays-proposed.json", layout)
            output = folder / "overlays-preview.json"
    elif actual != expected:
        raise ValueError(f"{key}: verified overlay ranges changed")
    write_json(output, report)
    print(f"{key}: {actual['matched']:,}/{actual['functions']:,} discovered functions, "
          f"{actual['matched_bytes']:,}/{actual['code_bytes']:,} code bytes, "
          f"{actual['complete']}/{actual['containers']} effects with all discovered code matched",
          flush=True)


def main():
    import argparse
    from tools.overlay_disc import extract
    from tools.targets import REGISTRY, resolve

    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("verify-all")
    for action in ("extract", "verify", "port"):
        cmd = sub.add_parser(action)
        cmd.add_argument("target", choices=REGISTRY)
        if action == "extract":
            cmd.add_argument("image", type=Path)
        if action == "port":
            cmd.add_argument("--apply", action="store_true")
    args = parser.parse_args()
    if args.action == "verify-all":
        keys = []
        for k, spec in REGISTRY.items():
            if "alias" in spec:
                continue
            if "elf_sha256" not in spec:
                print(f"{k}: unverified disc")
            elif not reference_path(k, spec).is_file():
                print(f"{k}: missing group 0x11 inputs")
            else:
                keys.append(k)
        if not keys:
            raise ValueError("No group 0x11 inputs found. Run make extract-target-overlays first")
    else:
        key, spec = resolve(args.target)
        if "elf_sha256" not in spec:
            raise ValueError(f"{key}: unverified disc")
        if args.action == "extract":
            extract(key, spec, args.image, json.loads(layout_path(key, spec).read_bytes()))
            return
        if not reference_path(key, spec).is_file():
            raise ValueError(f"Run make extract-target-overlays TARGET={key} ISO=/path/to/disc.iso first")
        keys = [key]
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        compile_objects(folder, keys)
        for k in keys:
            check_release(k, folder, port=args.action == "port", apply=getattr(args, "apply", False))


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as exc:
        raise SystemExit(str(exc))
