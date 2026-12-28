"""Recover a fixed EE layout from target-compiled objects and a verified PS2 ELF."""
from collections import Counter, defaultdict
from dataclasses import dataclass, field
import json
from pathlib import Path
import struct
import tempfile

from tools.port_callbacks import CATALOG, CallbackTables, table_entries
from tools.verify_target import build, check_vu, compare, compile_units, elf_sections, sections, unit_source, verify

# ELF32 MIPS REL. The addends are in the original instructions.
R32, J26, HI16, LO16, GPREL16, LITERAL = 2, 4, 5, 6, 7, 8
MASK = {R32: 0xffffffff, J26: 0x03ffffff, HI16: 0xffff, LO16: 0xffff, GPREL16: 0xffff, LITERAL: 0xffff}


def word(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def signed(x):
    return ((x + 0x8000) & 0xffff) - 0x8000


def relocate(raw, relocs, symbols):
    """Apply ELF32 MIPS REL addends to compiler bytes. No reference bytes are inputs."""
    out = bytearray(raw)
    highs = defaultdict(list)
    seen = set()
    for pos, kind, name in relocs:
        if pos in seen:
            raise ValueError("Overlapping relocations")
        seen.add(pos)
        x = word(raw, pos)
        addr = symbols[name]
        if kind == J26:
            if addr & 3 or addr >> 28:
                raise ValueError("Invalid EE jump address")
            value = (x & MASK[J26]) + (addr >> 2)
        elif kind == HI16:
            highs[name].append(pos)
            continue
        elif kind == LO16:
            # One LO16 can complete several HI16s, including a signed carry.
            for hi in highs.pop(name, []):
                upper = word(raw, hi) + ((addr + signed(x) + 0x8000) >> 16)
                struct.pack_into("<H", out, hi, upper & 0xffff)
            value = x + addr
        elif kind == R32:
            value = x + addr
        else:
            raise ValueError(f"Unsupported EE relocation {kind}")
        struct.pack_into("<I", out, pos, (x & ~MASK[kind]) | (value & MASK[kind]))
    if highs:
        raise ValueError("Unpaired EE HI16")
    return bytes(out)


@dataclass
class Object:
    text: bytes
    definitions: dict
    relocations: list
    extras: dict
    gp: int
    sizes: dict = field(default_factory=dict)


def read_object(blob, *, partial=False):
    names = {}
    parts = {}
    for index, name, _, data in elf_sections(blob):
        names[index] = name
        parts[name] = data
    if not partial and ".ffx_omitted" in parts:
        raise ValueError("partial object with handwritten assembly omitted")
    text = parts[".text"]
    if (len(text) < 32 and not partial) or len(text) % 4:
        raise ValueError("short or empty text")
    if not partial and any(parts.get(s) for s in (".sdata", ".lit8")):
        raise ValueError("unsupported data section")
    symbols = []
    definitions = {}
    sizes = {}
    for start, value, size, info, _, section in struct.iter_unpack("<IIIBBH", parts[".symtab"]):
        name = parts[".strtab"][start:].split(b"\0", 1)[0].decode()
        if info & 15 == 3:  # STT_SECTION
            name = names.get(section, "")
        if info >> 4 == 1 and names.get(section) == ".text":
            definitions[name] = value
            if info & 15 == 2 and size:
                sizes[name] = size
        symbols.append(name)

    def relocations(section):
        result = []
        for off, info in struct.iter_unpack("<II", parts.get(".rel" + section, b"")):
            kind, index = info & 255, info >> 8
            if (off % 4 or off + 4 > len(parts[section]) or index >= len(symbols)
                    or not symbols[index] or kind not in MASK):
                raise ValueError("unsupported relocation")
            result.append((off, kind, symbols[index]))
        return result

    extras = {s: (data, relocations(s)) for s, data in parts.items()
              if data and (s in (".lit4", ".rodata") or s.startswith(".rodata.cjt"))}
    # Writable storage (including newlib's self-referencing malloc bins) must
    # be located and linked as a whole. A fragment cannot own a private copy.
    if not partial and parts.get(".data"):
        extras[".data"] = parts[".data"], relocations(".data")
    return Object(text, definitions, relocations(".text"), extras, word(parts[".reginfo"], 20), sizes)


def candidates(obj, section):
    """Search the longest fixed run, then check every non-relocated bit."""
    base, data = section
    offsets = {off: MASK[kind] for off, kind, _ in obj.relocations}
    if len(offsets) != len(obj.relocations):
        raise ValueError("overlapping relocations")
    stops = [-4, *sorted(offsets), len(obj.text)]
    lo, hi = max(zip(stops, stops[1:]), key=lambda pair: pair[1] - pair[0])
    lo += 4
    needle = obj.text[lo:hi]
    if len(needle) < 8:
        raise ValueError("no fixed instruction pair")
    pos = data.find(needle)
    while pos >= 0:
        start = pos - lo
        if start % 4 == 0 and 0 <= start <= len(data) - len(obj.text):
            block = data[start:start + len(obj.text)]
            if all((word(obj.text, i) ^ word(block, i)) & ~offsets.get(i, 0) == 0
                   for i in range(0, len(block), 4)):
                yield base + start, block
        pos = data.find(needle, pos + 1)


def resolve_relocations(obj, start, block, gp):
    """Recover symbol VMAs. A LO16 may serve several HI16s or reuse an earlier high."""
    values = {name: start + off for name, off in obj.definitions.items()}
    values[".text"] = start
    pending = defaultdict(list)
    lows = []

    def put(name, value):
        value &= 0xffffffff
        if values.setdefault(name, value) != value:
            raise ValueError("inconsistent relocation for " + name)

    for off, kind, name in obj.relocations:
        x, y = word(obj.text, off), word(block, off)
        if kind == J26:
            put(name, ((y - x) & MASK[J26]) << 2)
        elif kind == R32:
            put(name, y - x)
        elif kind == HI16:
            pending[name].append((y - x) << 16)
        elif kind == LO16:
            for delta in pending.pop(name, []):
                put(name, delta + signed(y) - signed(x))
            lows.append((name, (y - x) & 0xffff))
        elif kind == GPREL16 and not name.startswith(".") and (x >> 21) & 31 == 28:
            # External symbol. Section-relative addends would also need the input GP.
            put(name, gp + signed(y) - signed(x))
        elif kind == LITERAL and name == ".lit4":
            put(name, gp - obj.gp + signed(y) - signed(x))
        else:
            raise ValueError("unsupported text relocation")
    if pending or any(name not in values or values[name] & 0xffff != low for name, low in lows):
        raise ValueError("unresolved HI16/LO16")
    return values


def placement(obj, start, block, reference):
    gp = word(reference[".reginfo"][1], 20)
    values = resolve_relocations(obj, start, block, gp)
    entry = dict(start=hex(start), size=hex(len(block)))
    for section, (raw, relocs) in obj.extras.items():
        # Some newlib initializers are exported for use by other units only.
        # Require a unique, aligned occurrence of the complete initializer.
        if section == ".data" and section not in values and not relocs and len(raw) >= 16:
            base, data = reference[section]
            offset = data.find(raw)
            if offset >= 0 and (base + offset) % 4 == 0 and data.find(raw, offset + 1) < 0:
                values[section] = base + offset
        if section not in values:
            raise ValueError("no address for " + section)
        address = values[section]
        rebuilt = bytearray(raw)
        for offset, kind, symbol in relocs:
            if kind != R32 or symbol not in values:
                raise ValueError("unsupported table relocation")
            struct.pack_into("<I", rebuilt, offset, (word(raw, offset) + values[symbol]) & 0xffffffff)
        region = ".rodata" if section.startswith(".rodata.cjt") else section
        compare(section, reference[region], address, rebuilt, len(raw))
        if section == region:
            entry[section[1:]] = hex(address)
    tables = sum(s.startswith(".rodata.cjt") for s in obj.extras)
    if tables:
        entry["jump_tables"] = [hex(values[f".rodata.cjt{i}"]) for i in range(tables)]
    for name in [".text", *obj.extras]:
        values.pop(name)
    if any(name.startswith(".") for name in values):
        raise ValueError("unplaced local section")
    return entry, values


def locate(obj, reference):
    match = None
    reason = "no matching text"
    for start, block in candidates(obj, reference[".text"]):
        try:
            candidate = placement(obj, start, block, reference)
        except ValueError as exc:
            reason = str(exc)
            continue
        if match is not None:
            raise ValueError("ambiguous placement")
        match = candidate
    if match is None:
        raise ValueError(reason)
    return match


def merge(layout, found, rejected, *, groups=()):
    """Retain pinned addresses and reject contradictory inferences independent of scan order."""
    units = layout["units"].copy()
    symbols = {name: int(addr, 0) for name, addr in layout["symbols"].items()}
    defined = set()
    claims = defaultdict(set)
    definitions = {}
    ranges = []
    shared = defaultdict(lambda: defaultdict(list))
    for unit, (obj, entry, values) in found.items():
        pinned = unit in units
        for name, value in values.items():
            if pinned and symbols.setdefault(name, value) != value:
                raise ValueError(f"{unit}: existing symbol conflict for {name}")
            claims[name].add(value)
        for name in obj.definitions:
            if name in definitions:
                raise ValueError(f"{unit}: duplicate definition of {name}")
            definitions[name] = values[name]
        start = int(entry["start"], 0)
        ranges.append((start, start + len(obj.text), (unit,)))
        for section, (raw, _) in obj.extras.items():
            if section.startswith(".rodata.cjt"):
                address = entry["jump_tables"][int(section.removeprefix(".rodata.cjt"))]
            else:
                address = entry[section[1:]]
            start = int(address, 0)
            if section in (".lit4", ".rodata") and ":" in unit:
                # All fragments of a single object share its literal pool.
                shared[unit.split(":", 1)[0], section][start, start + len(raw)].append(unit)
            else:
                ranges.append((start, start + len(raw), (unit,)))

    for (owner, section), locations in shared.items():
        pinned = [span for span, keys in locations.items() if any(k in units for k in keys)]
        if len(pinned) > 1:
            raise ValueError(f"{owner}: conflicting pinned {section} addresses")
        for span, keys in locations.items():
            if len(locations) > 1 and span not in pinned:
                for key in keys:
                    rejected[key] = "conflicting address for " + section
            else:
                ranges.append((*span, tuple(keys)))

    # An existing address takes priority, then an actual definition. Without
    # either, all references to the same external must agree.
    for unit, (_, _, values) in found.items():
        if unit in units:
            continue
        for name, value in values.items():
            expected = symbols.get(name, definitions.get(name))
            if (expected is None and len(claims[name]) > 1) or (expected is not None and value != expected):
                rejected[unit] = f"conflicting address for {name} ({value:#x})"
                break

    active = []
    for start, end, keys in sorted(ranges):
        active = [(stop, prev) for stop, prev in active if stop > start]
        for _, others in active:
            for key in keys:
                if key not in units:
                    rejected[key] = "overlap with " + others[0]
            for key in others:
                if key not in units:
                    rejected[key] = "overlap with " + keys[0]
        active.append((end, keys))

    for group in groups:
        if any(key in rejected for key in group):
            for key in group:
                rejected.setdefault(key, "conflict between neighbouring functions")

    for unit, (obj, entry, values) in found.items():
        if unit in rejected:
            continue
        units[unit] = entry
        defined.update(obj.definitions)
        symbols.update(values)
    external = {name: hex(symbols[name]) for name in sorted(symbols.keys() - defined)}
    return {**layout, "units": units, "symbols": external}


def source_units(rejected, key=None):
    rows = Path("config/units.txt").read_text().splitlines()
    if key:
        for line in Path("config/extra_units.txt").read_text().splitlines():
            if line.strip() and not line.startswith("#"):
                release, unit, *_ = line.split()
                if release == key:
                    rows.append(unit)
    for line in rows:
        if not line.strip() or line.startswith("#"):
            continue
        unit = line.split()[0]
        source = unit_source(unit)
        if not source.is_file():
            rejected[unit] = "missing source"
        else:
            text = source.read_text()
            if "INCLUDE_ASM(" in text:
                rejected[unit] = "requires PAL assembly"
            else:
                yield unit


def discover(layout, compiled, reference, rejected):
    found = {}
    for unit, path in compiled.items():
        try:
            obj = read_object(path.read_bytes())
            if unit in layout["units"]:
                entry = layout["units"][unit]
                start = int(entry["start"], 0)
                base, text = reference[".text"]
                block = text[start - base:start - base + len(obj.text)]
                if start < base or len(block) != len(obj.text):
                    raise ValueError("invalid pinned range")
                inferred, values = placement(obj, start, block, reference)
                if inferred != entry:
                    raise ValueError("existing placement differs from inferred placement")
            else:
                entry, values = locate(obj, reference)
            found[unit] = obj, entry, values
        except ValueError as exc:
            if unit in layout["units"]:
                raise ValueError(f"{unit}: {exc}") from exc
            rejected[unit] = str(exc)
    return merge(layout, found, rejected), found


def write_json(path, data):
    with tempfile.NamedTemporaryFile(mode="w", dir=path.parent, delete=False) as out:
        json.dump(data, out, indent=2)
        out.write("\n")
    temp = Path(out.name)
    try:
        temp.chmod(path.stat().st_mode & 0o777 if path.exists() else 0o644)
        temp.replace(path)
    finally:
        temp.unlink(missing_ok=True)


def selected_objects(layout, found, compiled):
    for unit in layout["units"]:
        yield found[unit][0]
    if layout.get("functions"):
        from tools.port_functions import fragment
        parents = {}
        for name, entry in layout["functions"].items():
            unit = entry["unit"]
            if unit not in parents:
                parents[unit] = read_object(compiled[unit].read_bytes(), partial=True)
            yield fragment(parents[unit], name)


def port(key, blob, path, apply=False, functions=False):
    original = path.read_bytes() if path.exists() else None
    layout = json.loads(original) if original is not None else {"units": {}, "symbols": {}}
    folder = Path("build/targets") / key
    folder.mkdir(parents=True, exist_ok=True)
    rejected = {}
    units = list(source_units(rejected, key))
    missing = layout["units"].keys() - set(units)
    if missing:
        raise ValueError(f"Existing units unavailable: {sorted(missing)}")
    print(f"{key}: compiling {len(units)} source units", flush=True)
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        work = Path(temp)
        compiled = compile_units(key, layout, work, units)
        reference = sections(blob)
        proposal, found = discover(layout, compiled, reference, rejected)
        skipped_functions = {}
        catalog = {}
        if functions or layout.get("functions") or layout.get("callback_tables"):
            from tools.port_functions import discover_functions, neighbours
            catalog = json.loads(CATALOG.read_bytes())
            callbacks = CallbackTables(catalog, reference)
            rows = [(n, int(a, 0), int(s, 0)) for n, a, s in
                    (line.split() for line in Path("config/funcs.txt").read_text().splitlines())]
            policy = Path("config/hasm_targets", key + ".json")
            starts = json.loads(policy.read_bytes())["starts"] if policy.exists() else {}
            boundaries = neighbours(rows), {n: int(a, 0) for n, a in starts.items()}
            proposal, skipped_functions = discover_functions(proposal, compiled, found, reference, callbacks, boundaries)
        if apply:
            verify(key, blob, proposal, compiled)
            if (path.read_bytes() if path.exists() else None) != original:
                raise ValueError(f"{path} changed during discovery")
            if proposal != layout:
                write_json(path, proposal)
        else:
            check_vu(reference[".vutext"])
            build(key, proposal, work, reference, compiled)
            write_json(folder / "proposed.json", proposal)

        counts = Counter()
        for obj in selected_objects(proposal, found, compiled):
            counts.update(kind for _, kind, _ in obj.relocations)
            for _, relocs in obj.extras.values():
                counts.update(kind for _, kind, _ in relocs)

    added = sorted(proposal["units"].keys() - layout["units"].keys())
    singles = proposal.get("functions", {})
    tables = proposal.get("callback_tables", {})
    if tables:
        counts[R32] += sum(name is not None for _, names in table_entries(tables, catalog)
                           for name in names)
    new_functions = sorted(singles.keys() - layout.get("functions", {}).keys())
    labels = {R32: "R_MIPS_32", J26: "R_MIPS_26", HI16: "R_MIPS_HI16",
              LO16: "R_MIPS_LO16", GPREL16: "R_MIPS_GPREL16", LITERAL: "R_MIPS_LITERAL"}
    report = dict(target=key, applied=apply, added=added, rejected=dict(sorted(rejected.items())),
                  added_functions=new_functions, rejected_functions=dict(sorted(skipped_functions.items())),
                  relocations={labels[k]: n for k, n in sorted(counts.items())},
                  external_symbols=len(proposal["symbols"]), callback_tables=len(tables))
    write_json(folder / "port.json", report)
    print(f"{key}: {len(added)} units + {len(new_functions)} functions {'added' if apply else 'proposed'}, "
          f"{len(rejected)} units incomplete, {sum(counts.values()):,} relocations verified. See {folder}/port.json")
