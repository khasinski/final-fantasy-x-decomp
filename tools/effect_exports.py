"""Resolve group 0x11 imports through the matching and experimental PAL links."""
import hashlib
import json

from tools import overlay_targets as ov
from tools.shift_pal import OUT, SHIFTS
from tools.status_sections import symbols
from tools.targets import REGISTRY
from tools.verify_target import sections

# Members without their own STB_GLOBAL in the resident link. Keep offsets
# explicit so an unrelated nearby label cannot silently become an owner.
MEMBERS = {
    0x313e4c: ("g_RcefMainCaster", 4),  # RcefMainCtx.target_count
    0x313e50: ("g_RcefMainCaster", 8),  # first target
    0x6f2d10: ("g_GsEnvFrameEntry", 16),  # following GS ZBUF entry
    0x703e24: ("g_OpusHandlePool", 4),  # HandlePool.ovl
}


def imports(groups):
    result = {}
    for entries in groups.values():
        for entry in entries:
            for name, addr in entry.symbols.items():
                if not ov.is_local(addr):
                    result.setdefault(addr, set()).add(name)
    return result


def linked(name, meta):
    raw = (OUT / (name + ".elf")).read_bytes()
    packed = (OUT / (name + ".packed.elf")).read_bytes()
    if hashlib.sha256(packed).hexdigest() != meta["sha256"]:
        raise ValueError(f"{name}: packed image changed")
    parts = sections(raw)
    for section in (".text", ".data", ".rodata", ".vutext", ".lit4"):
        start, data = parts[section]
        # The packed PAL load begins at file offset 0x1000. Use the actual
        # input extent, including zero padding before the next section.
        off = 0x1000 + start - 0x100000
        if data != packed[off:off + len(data)]:
            raise ValueError(f"{name}: stale link for {section}")
    return {n: (v, index) for n, v, _, info, index in symbols(raw)
            if info >> 4 == 1 and index and not n.endswith(".NON_MATCHING")}


def resolve(needed, control, target):
    """The placement's retail value disambiguates historic spellings and aliases."""
    by_address = {}
    for name, (value, _) in control.items():
        by_address.setdefault(value, []).append(name)
    for addr, names in sorted(needed.items()):
        if addr in MEMBERS:
            owner, offset = MEMBERS[addr]
        else:
            candidates = sorted(by_address.get(addr, ()), key=lambda n: (n not in names, n))
            if not candidates:
                raise ValueError(f"Unbound PAL export at {addr:#x}: {sorted(names)}")
            owner, offset = candidates[0], 0
            if len({target[n][0] for n in candidates}) != 1:
                raise ValueError(f"Aliases split at {addr:#x}")
        old, index = control[owner]
        new, section = target[owner]
        fixed = index == 0xfff1
        if old + offset != addr or index != section or (fixed and new != old):
            raise ValueError(f"Inconsistent link owner for {owner}")
        yield addr, new + offset, owner, offset, fixed, sorted(names)


def export_maps(groups, folder, callbacks):
    links = json.loads((OUT / "links.json").read_bytes())
    if links["control"]["sha256"] != REGISTRY["pal"]["elf_sha256"]:
        raise ValueError("Wrong retail EE image")
    needed = imports(groups)
    for addr, name in callbacks.items():
        needed.setdefault(addr, set()).add(name)
    base = linked("control", links["control"])
    maps = {}
    for key in ("control", *SHIFTS):
        image = linked(key, links[key])
        rows = list(resolve(needed, base, image))
        exports = {}
        for old, new, owner, offset, fixed, aliases in rows:
            if (old == new) != (fixed or key == "control"):
                raise ValueError(f"{key}: unexpected movement of {owner}")
            exports[hex(old)] = dict(address=hex(new), owner=owner, offset=offset,
                                     fixed=fixed, imports=aliases)
        manifest = dict(image=key, sha256=links[key]["sha256"], exports=exports)
        (folder / f"{key}.exports.json").write_text(json.dumps(manifest, indent=2) + "\n")
        maps[key] = {old: new for old, new, *_ in rows}
    return maps
