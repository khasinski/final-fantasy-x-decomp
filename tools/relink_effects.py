"""Rebuild group 0x11 in place in copies of the unpacked PAL containers."""
from collections import Counter
from contextlib import nullcontext
import json
from pathlib import Path
import struct
import tempfile
from zipfile import ZIP_DEFLATED, ZipFile

from tools import overlay_targets as ov
from tools.effect_exports import export_maps
from tools.effect_fields import inventory
from tools.port_units import HI16, LO16, J26, R32, signed, word
from tools.shift_pal import OUT

FOLDER = OUT / "effects"
BUNDLE = Path("baserom/group11.zip")


def place(result, claimed, start, part):
    end = start + len(part)
    if start < 0 or start % 4 or end > len(result):
        raise ValueError(f"Bad placement at {start:#x}")
    if 1 in claimed[start:end]:
        for pos in range(start, end):
            if claimed[pos] and result[pos] != part[pos - start]:
                raise ValueError(f"Conflicting placements at {pos:#x}")
    result[start:end] = part
    claimed[start:end] = b"\1" * len(part)


def verify_fields(old, new, refs, original, mapped):
    """Check linked words independently of the object relocator, including addends."""
    pending = {}
    for off, kind, name in refs:
        before, after = word(old, off), word(new, off)
        addr = original[name]
        delta = mapped[name] - addr
        if ov.is_local(addr) or not delta:
            if after != before:
                raise ValueError(f"Moved local or fixed target {name}")
            continue
        if kind == J26:
            if delta % 4 or after != before + delta // 4:
                raise ValueError(f"Bad jump to {name}")
        elif kind == R32:
            if after != before + delta:
                raise ValueError(f"Bad word for {name}")
        elif kind == HI16:
            pending.setdefault(name, []).append((before, after))
        elif kind == LO16:
            if after != ((before & 0xffff0000) | ((before + delta) & 0xffff)):
                raise ValueError(f"Bad low half for {name}")
            for hi, moved in pending.pop(name, []):
                base = ((hi & 0xffff) << 16) + signed(before)
                if moved >> 16 != hi >> 16 or ((moved & 0xffff) << 16) + signed(after) != base + delta:
                    raise ValueError(f"Bad carry for {name}")
        else:
            raise ValueError(f"Unknown relocation {kind}")
    if pending:
        raise ValueError("Missing low half")


def rebuild(entries, data, exports, fixed, callbacks, stats):
    result = bytearray(data)
    claimed = bytearray(len(data))
    seen = {}
    for entry in entries:
        obj = entry.obj
        syms = {".text": ov.BASE + entry.offset, **entry.symbols}
        mapped = {k: v if ov.is_local(v) else exports[v] for k, v in syms.items()}
        relocs = [obj.relocations] + [r for _, r in obj.extras.values()]
        for (start, part), refs in zip(ov.linked_parts(obj, mapped), relocs, strict=True):
            place(result, claimed, start, part)
            before = data[start:start + len(part)]
            verify_fields(before, part, refs, syms, mapped)
            for off, kind, name in refs:
                site = start + off
                addr = syms[name]
                group = "local" if ov.is_local(addr) else "external" if addr in fixed else "resident"
                if site in seen:
                    if seen[site] != (group, kind):
                        raise ValueError(f"Conflicting site classification at {site:#x}")
                    stats["duplicates"] += 1
                    continue
                seen[site] = group, kind
                stats[group] += 1
                if before[off:off+4] != part[off:off+4]:
                    stats["changed"] += 1
                    if kind == HI16:
                        stats["high_changes"] += 1
    # Compare against a second image built by replacing only verified fields.
    expected = bytearray(data)
    for site, (group, _) in seen.items():
        if group == "resident":
            expected[site:site+4] = result[site:site+4]
    if result != expected:
        raise ValueError("Changed bytes outside resident relocations")
    for site, addr in callbacks.items():
        if any(claimed[site:site+4]) or word(data, site) != addr:
            raise ValueError(f"Bad callback ownership at {site:#x}")
        struct.pack_into("<I", result, site, exports[addr])
        stats["callbacks"] += 1
        stats["changed_callbacks"] += exports[addr] != addr
    stats["compiled_bytes"] += claimed.count(1)
    stats["containers"] += 1
    stats["bytes"] += len(data)
    stats["changed_containers"] += result != data
    return bytes(result)


def build(objects):
    FOLDER.mkdir(parents=True, exist_ok=True)
    summary = FOLDER / "report.json"
    summary.unlink(missing_ok=True)
    groups = ov.placements(objects)
    layout = json.loads(ov.layout_path("pal", {}).read_bytes())
    original = ov.verify("pal", groups, layout, ov.read_bundle(BUNDLE))
    if ov.registered(original) != layout["expected"]:
        raise ValueError("Changed PAL coverage")
    fields, targets, counts = inventory(groups, BUNDLE, FOLDER)
    maps = export_maps(groups, FOLDER, targets)
    fixed = {addr for addr, value in maps["shifted"].items() if addr == value}
    reports = dict(fields=counts, placements=ov.registered(original))
    for name, exports in maps.items():
        stats = Counter()
        path = FOLDER / f"{name}.zip"

        def containers():
            for n, data in ov.read_bundle(BUNDLE):
                try:
                    built = rebuild(groups[n], data, exports, fixed, fields[n], stats)
                except ValueError as exc:
                    raise ValueError(f"{name} file {ov.FIRST_PAL+n}: {exc}") from exc
                if (data == built) != (name == "control"):
                    raise ValueError(f"{name} file {ov.FIRST_PAL+n}: unexpected match state")
                if archive is not None:
                    archive.writestr(f"{n}.bin", built)
                yield n, built

        with (nullcontext() if name == "control" else
              ZipFile(path, "w", ZIP_DEFLATED, compresslevel=1)) as archive:
            digest = ov.bundle_digest(containers())
        if (digest == layout["sha256"]) != (name == "control"):
            raise ValueError("Unexpected group digest")
        if name != "control" and digest != ov.bundle_digest(ov.read_bundle(path)):
            raise ValueError(f"{name}: stored bundle mismatch")
        reports[name] = dict(stats, sha256=digest)
        print(name, reports[name], flush=True)
    summary.write_text(json.dumps(reports, indent=2) + "\n")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as work:
        ov.compile_objects(Path(work), ["pal"])
        build(Path(work))
