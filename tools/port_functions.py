"""Split compiled C objects at sized ELF symbols. No original disc bytes are emitted."""
from collections import defaultdict
import re
import struct
import subprocess

from tools.port_units import (HI16, LO16, J26, GPREL16, LITERAL, MASK, R32, Object, candidates, locate,
                              merge, placement, read_object, signed, word)
from tools.verify_target import CROSS

TYPES = {J26: "R_MIPS_26", HI16: "R_MIPS_HI16", LO16: "R_MIPS_LO16", R32: "R_MIPS_32",
         GPREL16: "R_MIPS_GPREL16", LITERAL: "R_MIPS_LITERAL"}
POOLS = (".rodata", ".lit4")
MIN_UNANCHORED_SIZE = 64
MIN_SHORT_BODY = 24


def branch_high(text, relocs, index):
    """Find the identical LUI on the fall-through path of a branch with a LUI delay slot."""
    pos, _, symbol = relocs[index]
    if pos < 4 or word(text, pos) >> 26 != 15:
        return None
    branch = word(text, pos - 4)
    if branch >> 26 not in (4, 5):  # BEQ, BNE
        return None
    join = pos + 4 * signed(branch)
    if not pos + 4 < join < len(text) or word(text, join - 4) != word(text, pos):
        return None
    # Both paths reach the join with the same register and high addend.
    # Reuse the assembler's existing pair for the fall-through LUI.
    other = (join - 4, HI16, symbol)
    if other not in relocs[:index]:
        return None
    start = relocs.index(other)
    reg = word(text, pos) >> 16 & 31
    for row in relocs[start + 1:index]:
        if row is None:
            continue
        at, kind, name = row
        if kind == LO16 and name == symbol:
            if at >= join and reg and word(text, at) >> 21 & 31 == reg:
                return start
            break
    return None


def local_low(text, pos, positions):
    """Find one use of a trailing LUI within its register's local lifetime."""
    high = word(text, pos)
    reg = high >> 16 & 31
    if high >> 26 != 15 or not reg:
        return None
    # A new LUI starts a separate address even when both use the same
    # register and symbol. Keep ambiguous multi-field uses unresolved.
    uses = []
    for at, index in sorted(positions):
        if at <= pos or word(text, at) >> 21 & 31 != reg:
            continue
        if uses and any(word(text, pc) >> 16 == (0x3c00 | reg)
                        for pc in range(uses[0][0] + 4, at, 4)):
            break
        uses.append((at, index))
    if len(uses) != 1:
        return None
    at, index = uses[0]
    for pc in range(pos + 4, at, 4):
        ins = word(text, pc)
        op = ins >> 26
        if op in (9, 15) and ins >> 16 & 31 != reg:  # unrelated ADDIU or LUI
            continue
        if op == 0x3f and ins >> 21 & 31 == 29:  # SD to the stack
            continue
        if op == 3 and pc + 4 == at and reg != 31:  # JAL delay slot
            continue
        return None
    return index


def pair_highs(text, relocs):
    """Re-pair a trailing HI16 if the assembler put its LO16 in another function."""
    relocs = relocs.copy()
    lows = defaultdict(dict)
    positions = defaultdict(list)
    for i, (pos, kind, symbol) in enumerate(relocs):
        if kind == LO16:
            lows[symbol][word(text, pos) & 0xffff] = i
            positions[symbol].append((pos, i))
    before = defaultdict(list)
    for i, row in enumerate(relocs):
        pos, kind, symbol = row
        if kind != HI16 or not lows[symbol]:
            continue
        if len(lows[symbol]) == 1:
            index = next(iter(lows[symbol].values()))
        else:
            if any(j > i for _, j in positions[symbol]):
                continue
            shared = branch_high(text, relocs, i)
            if shared is not None:
                before[shared].append(row)
                relocs[i] = None
                continue
            index = local_low(text, pos, positions[symbol])
            if index is None:
                continue
        if i > index:
            before[index].append(row)
            relocs[i] = None
    ordered = []
    for i, row in enumerate(relocs):
        ordered.extend(before.get(i, ()))
        if row is not None:
            ordered.append(row)
    return ordered


def callback_symbols(parent, relocs):
    """Resolve LUI/ADDIU pairs loading function pointers relative to .text."""
    local = [(pos, kind) for pos, kind, symbol in relocs if symbol == ".text" and kind != J26]
    if not local:
        return {}
    # The assembler can reorder HI16 records. With identical high addends,
    # each LO16 determines the full offset independently of that ordering.
    highs = {word(parent.text, pos) & 0xffff for pos, kind in local if kind == HI16}
    if len(highs) != 1:
        raise ValueError("ambiguous local high addend")
    base = highs.pop() << 16
    pending = defaultdict(list)
    reusable = {}
    targets = {}
    for pos, kind in sorted(local):
        ins = word(parent.text, pos)
        src, dst = (ins >> 21) & 31, (ins >> 16) & 31
        if kind == HI16 and ins >> 26 == 15 and src == 0 and dst:
            # Alternative branches may load the same high half in both
            # delay slots before they join at a single ADDIU.
            reusable.pop(dst, None)
            pending[dst].append(pos)
        elif kind == LO16 and ins >> 26 == 9 and dst:
            address = base + signed(ins)
            names = [name for name, offset in parent.definitions.items() if offset == address]
            if (len(names) != 1 or names[0] not in parent.sizes or address % 4
                    or address + parent.sizes[names[0]] > len(parent.text)):
                raise ValueError("unresolved local function pointer")
            # A saved high register can feed several loads of one callback.
            # Different low addends need a new high relocation.
            name = names[0]
            if src not in pending and reusable.get(src) != name:
                raise ValueError("unpaired local function pointer")
            for high in pending.pop(src, []):
                targets[high] = name
            targets[pos] = name
            reusable[src] = name
            reusable.pop(dst, None)
        else:
            raise ValueError("unsupported local function pointer")
    if pending:
        raise ValueError("unpaired local function pointer")
    return targets


def fragment(parent, name):
    """Rebase section-relative jumps and tables without touching instruction selection."""
    if name not in parent.sizes:
        raise ValueError(f"{name}: missing sized global function")
    lo = parent.definitions[name]
    hi = lo + parent.sizes[name]
    if not 0 <= lo < hi <= len(parent.text) or lo % 4 or hi % 4:
        raise ValueError("invalid function bounds")
    text = bytearray(parent.text[lo:hi])
    tables = {}
    extras = {}
    relocations = []
    relocs = [row for row in parent.relocations if lo <= row[0] < hi]
    callbacks = callback_symbols(parent, relocs)
    for pos, kind, symbol in relocs:
        off = pos - lo
        if kind not in TYPES:
            raise ValueError("unsupported function relocation")
        if pos in callbacks:
            symbol = callbacks[pos]
            struct.pack_into("<I", text, off, word(text, off) & 0xffff0000)
        elif symbol == ".text" and kind == J26:
            ins = word(text, off)
            dst = (ins & MASK[J26]) << 2
            if lo <= dst < hi:
                addend = dst - lo
            else:
                targets = [n for n, at in parent.definitions.items() if at == dst]
                if len(targets) != 1:
                    raise ValueError("unresolved local jump")
                symbol, addend = targets[0], 0
            struct.pack_into("<I", text, off, (ins & ~MASK[J26]) | (addend >> 2))
        elif symbol.startswith(".rodata.cjt"):
            if symbol not in parent.extras:
                raise ValueError("missing jump table")
            symbol = tables.setdefault(symbol, f".rodata.cjt{len(tables)}")
        elif symbol in POOLS:
            data, rels = parent.extras.get(symbol, (b"", []))
            if not data or rels:
                raise ValueError("missing or relocated literal pool")
            ins = word(text, off)
            if symbol == ".lit4" and kind == LITERAL:
                # The synthetic object has a zero input GP. Preserve the
                # compiler's pool offset and let ld apply the release GP.
                offset = parent.gp + signed(ins)
                if offset % 4 or not 0 <= offset <= min(len(data) - 4, 0x7fff):
                    raise ValueError("literal outside .lit4")
                struct.pack_into("<I", text, off, (ins & 0xffff0000) | offset)
            elif symbol == ".rodata" and kind in (HI16, LO16):
                if (kind == HI16 and ins & 0xffff) or (kind == LO16 and not 0 <= signed(ins) < len(data)):
                    raise ValueError("literal outside .rodata")
            else:
                raise ValueError("unsupported literal relocation")
            extras[symbol] = data, rels
        elif symbol.startswith("."):
            raise ValueError("requires shared local data or code")
        relocations.append((off, kind, symbol))

    for original, local in tables.items():
        raw, rels = parent.extras[original]
        data = bytearray(raw)
        for pos, kind, symbol in rels:
            dest = word(raw, pos)
            if kind != R32 or symbol != ".text" or not lo <= dest < hi:
                raise ValueError("jump table outside function")
            struct.pack_into("<I", data, pos, dest - lo)
        extras[local] = bytes(data), rels
    return Object(bytes(text), {name: 0}, pair_highs(text, relocations), extras, 0)


def find_function(obj, reference, address):
    if address is None:
        if len(obj.text) < MIN_UNANCHORED_SIZE:
            raise ValueError("short function without an address")
        return locate(obj, reference)
    # A previous call may already have fixed this symbol, including short
    # accessors that are otherwise indistinguishable from their neighbours.
    base, text = reference[".text"]
    off = address - base
    block = text[off:off + len(obj.text)]
    if off < 0 or address % 4 or len(block) != len(obj.text):
        raise ValueError("invalid function address")
    masks = {pos: MASK[kind] for pos, kind, _ in obj.relocations}
    if len(masks) != len(obj.relocations):
        raise ValueError("overlapping relocations")
    if any((word(obj.text, i) ^ word(block, i)) & ~masks.get(i, 0)
           for i in range(0, len(block), 4)):
        raise ValueError("changed instructions at known address")
    return placement(obj, address, block, reference)


def neighbour_groups(unit, parent, entries, reference):
    """Try complete runs bounded by verified functions with the same displacement."""
    base, text = reference[".text"]
    ordered = sorted(parent.sizes, key=parent.definitions.get)
    anchors = []
    for i, name in enumerate(ordered):
        key = unit + ":" + name
        if key in entries:
            anchors.append((i, int(entries[key]["start"], 0) - parent.definitions[name]))
    for (left, delta), (right, other_delta) in zip(anchors, anchors[1:]):
        if delta != other_delta or right == left + 1:
            continue
        group = {}
        for i in range(left + 1, right + 1):
            # Only zero padding up to the next 16-byte boundary may separate
            # compiler symbols. Never skip unknown local code or changed bytes.
            previous, name = ordered[i-1], ordered[i]
            end = parent.definitions[previous] + parent.sizes[previous]
            start = parent.definitions[name]
            offset = end + delta - base
            padding = parent.text[end:start]
            if (not 0 <= start - end <= 12 or any(padding)
                    or text[offset:offset + len(padding)] != padding):
                break
            if i == right:
                yield group
                break
            try:
                obj = fragment(parent, name)
                entry, values = find_function(obj, reference, start + delta)
            except ValueError:
                break
            group[unit + ":" + name] = obj, entry, values


def referenced_entries(reference, verified):
    """Collect direct JAL destinations and pointers between two verified callbacks."""
    base, text = reference[".text"]
    entries = set()
    for i, (ins,) in enumerate(struct.iter_unpack("<I", text)):
        if ins >> 26 == 3:
            pc = base + 4 * (i + 1)
            entries.add((pc & 0xf0000000) | ((ins & MASK[J26]) << 2))
    data = reference.get(".data", (0, b""))[1]
    for pos in range(4, len(data) - 7, 4):
        if word(data, pos - 4) in verified and word(data, pos + 4) in verified:
            entries.add(word(data, pos))
    return entries


def short_placement(obj, reference, known, guesses, bounds, entries):
    """Accept an exact unique body only with independent address evidence."""
    base, text = reference[".text"]
    lower, upper = bounds
    size = len(obj.text)
    if obj.extras or (not obj.relocations and size < MIN_SHORT_BODY):
        return None
    if any(sym not in known for _, _, sym in obj.relocations):
        # To infer new symbols require all three: a neighbour prediction,
        # an incoming reference and a unique match even with relocations masked.
        if size < MIN_SHORT_BODY or not guesses.intersection(entries):
            return None
        try:
            entry, values = locate(obj, reference)
        except ValueError:
            return None
        address = int(entry["start"], 0)
        if address in guesses and address in entries and lower <= address <= upper - size:
            return obj, entry, values
        return None

    # A changed intervening function can shift both neighbours. Inside a
    # bounded gap also try independently referenced function starts.
    if lower > base and upper < base + len(text) and obj.relocations:
        try:
            guesses.update(addr for addr, _ in candidates(obj, (base, text)) if addr in entries)
        except ValueError:
            # A tiny accessor may lack a pair of fixed instructions.
            pass
    for address in sorted(guesses):
        if not lower <= address <= upper - size:
            continue
        try:
            entry, values = find_function(obj, reference, address)
        except ValueError:
            continue
        if any(known.get(sym) != v for sym, v in values.items() if sym not in obj.definitions):
            continue
        # All operands are fixed now. Include occupied ranges and overlapping
        # copies in the uniqueness check, even outside the current unit.
        start = address - base
        body = text[start:start + size]
        if text.find(body) == start and text.find(body, start + 1) < 0:
            return obj, entry, values
    return None


def short_matches(parents, combined, selected, short, reference):
    """Project offsets from the nearest accepted symbols in the same object."""
    verified = definitions(selected)
    entries = referenced_entries(reference, set(verified.values()))
    known = {name: int(value, 0) for name, value in combined["symbols"].items()}
    known.update(verified)
    base, text = reference[".text"]
    for unit, parent in parents.items():
        ordered = sorted(parent.sizes, key=parent.definitions.get)
        anchors = [i for i, name in enumerate(ordered) if unit + ":" + name in selected]
        for left, right in zip([-1, *anchors], [*anchors, len(ordered)]):
            if right == left + 1 or not anchors:
                continue
            sides = [ordered[i] for i in (left, right) if 0 <= i < len(ordered)]
            offsets = {known[s] - parent.definitions[s] for s in sides}
            lower = known[ordered[left]] + parent.sizes[ordered[left]] if left >= 0 else base
            upper = known[ordered[right]] if right < len(ordered) else base + len(text)
            for name in ordered[left + 1:right]:
                key = unit + ":" + name
                if key not in short or name in known:
                    continue
                guesses = {parent.definitions[name] + offset for offset in offsets}
                match = short_placement(short[key], reference, known, guesses, (lower, upper), entries)
                if match is not None:
                    yield key, match


def definitions(selected):
    return {name: values[name] for obj, _, values in selected.values() for name in obj.definitions}


def callback_matches(parents, combined, reference, hints):
    """A table slot predicts an address, never the bytes or the symbol itself."""
    for unit, parent in parents.items():
        for name in sorted(parent.sizes.keys() & hints.keys()):
            key = unit + ":" + name
            if key in combined["units"] or name in combined["symbols"]:
                continue
            try:
                obj = fragment(parent, name)
                entry, values = find_function(obj, reference, hints[name])
            except ValueError:
                continue
            yield key, (obj, entry, values)


def bounded_matches(short, selected, reference, catalogue, assembly):
    """Bridge a single short function across an object or handwritten-code boundary."""
    starts = {**assembly, **definitions(selected)}
    base, text = reference[".text"]
    for key, obj in short.items():
        name = key.split(":", 1)[1]
        if name in starts or name not in catalogue:
            continue
        (left, lo, left_size), (_, addr, size), (right, hi, _) = catalogue[name]
        if left not in starts or right not in starts or len(obj.text) != size:
            continue
        # Both immediate neighbours must imply the same placement. An
        # assembly layout supplies addresses only, never instruction bytes.
        delta = starts[left] - lo
        if starts[right] - hi != delta:
            continue
        start = addr + delta
        gap = addr - lo - left_size
        after = hi - addr - size
        if not (0 <= gap <= 12 and 0 <= after <= 12):
            continue
        off = start - base
        if off < gap or off + size + after > len(text):
            continue
        if any(text[off-gap:off]) or any(text[off+size:off+size+after]):
            continue
        try:
            entry, values = find_function(obj, reference, start)
        except ValueError:
            continue
        yield key, (obj, entry, values)


def neighbours(rows):
    """Index the PAL distances and sizes, including alignment between symbols."""
    return {middle[0]: (left, middle, right)
            for left, middle, right in zip(rows, rows[1:], rows[2:])}


def candidate_batches(parents, combined, selected, short, reference, callbacks, boundaries):
    """Exhaust each type of evidence before trying a weaker one."""
    groups = [group for unit, parent in parents.items()
              for group in neighbour_groups(unit, parent, combined["units"], reference)]
    if groups:
        yield {key: item for group in groups for key, item in group.items()}, groups
    if short:
        yield dict(short_matches(parents, combined, selected, short, reference)), ()
        if boundaries:
            yield dict(bounded_matches(short, selected, reference, *boundaries)), ()
    if callbacks is not None:
        # External symbols alone cannot anchor a callback table.
        hints = callbacks.hints(definitions(selected))
        yield dict(callback_matches(parents, combined, reference, hints)), ()


def discover_functions(layout, compiled, whole, reference, callbacks=None, boundaries=None):
    """Use the whole-unit conflict checks for individual function placements too."""
    old = layout.get("functions", {})
    found = {unit: whole[unit] for unit in layout["units"]}
    pinned = layout["units"].copy()
    rejected = {}
    parents = {}
    short = {}
    for name, item in old.items():
        unit = item["unit"]
        if unit in layout["units"]:
            # The entire unit now matches. Only promote at the same address.
            if found[unit][2].get(name) != int(item["start"], 0):
                raise ValueError(f"{unit}: changed address for {name}")
        else:
            pinned[unit + ":" + name] = {k: v for k, v in item.items() if k != "unit"}
    for unit, path in compiled.items():
        if unit in layout["units"]:
            continue
        parent = read_object(path.read_bytes(), partial=True)
        parents[unit] = parent
        for name in parent.sizes:
            key = unit + ":" + name
            try:
                obj = fragment(parent, name)
                addr = pinned[key]["start"] if key in pinned else layout["symbols"].get(name)
                if addr is None and len(obj.text) < MIN_UNANCHORED_SIZE:
                    short[key] = obj
                entry, values = find_function(obj, reference, int(addr, 0) if addr else None)
                if key in pinned and entry != pinned[key]:
                    raise ValueError("pinned function changed")
                found[key] = obj, entry, values
            except ValueError as exc:
                if key in pinned:
                    raise ValueError(f"{key}: {exc}") from exc
                rejected[key] = str(exc)
    if pinned.keys() - found.keys():
        raise ValueError(f"Missing functions: {sorted(pinned.keys() - found.keys())}")
    combined = merge(dict(units=pinned, symbols=layout["symbols"]), found, rejected)
    # Newly linked callers can fix a previously unknown callee address.
    # Keep conflict candidates too. A new pin can settle a disputed external
    # even when the candidate's own address was already unambiguous.
    tried = set(layout["symbols"])
    while True:
        new = combined["symbols"].keys() - tried
        retry = defaultdict(list)
        for key in rejected:
            unit, name = key.split(":", 1)
            if name in new:
                retry[unit].append(name)
        tried.update(new)
        # Check callees with newly established addresses together first.
        # A conflicting, unanchored candidate must not veto an anchored match.
        anchored = {key: found[key] for key in combined["units"]}
        for unit, names in retry.items():
            parent = parents[unit]
            for name in names:
                key = unit + ":" + name
                try:
                    obj = fragment(parent, name)
                    entry, values = find_function(obj, reference, int(combined["symbols"][name], 0))
                    anchored[key] = found[key] = obj, entry, values
                    del rejected[key]
                except ValueError as exc:
                    found.pop(key, None)
                    rejected[key] = str(exc)
        if retry:
            combined = merge(combined, anchored, rejected)
            continue
        for key in found:
            rejected.pop(key, None)
        previous = combined
        combined = merge(previous, found, rejected)
        if len(combined["units"]) != len(previous["units"]):
            continue

        selected = {key: found[key] for key in combined["units"]}
        batches = candidate_batches(parents, combined, selected, short, reference, callbacks, boundaries)
        for candidates, atomic in batches:
            if not candidates:
                continue
            conflicts = {}
            merged = merge(combined, {**selected, **candidates}, conflicts, groups=atomic)
            accepted = candidates.keys() - conflicts.keys()
            if accepted:
                combined = merged
                for key in accepted:
                    found[key] = candidates[key]
                    rejected.pop(key, None)
                break
        else:
            break
    functions = {}
    for key, entry in combined["units"].items():
        if ":" in key:
            unit, name = key.split(":", 1)
            functions[name] = dict(unit=unit, **entry)
    proposal = {**layout, "functions": functions, "symbols": combined["symbols"]}
    if callbacks is not None:
        proposal["callback_tables"] = callbacks.resolved(definitions(selected), layout.get("callback_tables"))
    return proposal, rejected


def assemble_functions(entries, compiled, work):
    """Put selected compiler bytes and REL records in independently placeable sections."""
    by_unit = defaultdict(list)
    for name, entry in entries.items():
        by_unit[entry["unit"]].append((name, entry))
    objfile = work / "functions.o"
    payload = work / "functions.bin"
    placements = []
    lines = []
    with payload.open("wb") as stream:
        for unit, items in by_unit.items():
            parent = read_object(compiled[unit].read_bytes(), partial=True)
            pools = {}
            for name, entry in items:
                obj = fragment(parent, name)
                table_addrs = entry.get("jump_tables", [])
                if len(table_addrs) != sum(s.startswith(".rodata.cjt") for s in obj.extras):
                    raise ValueError(f"{name}: changed jump tables")
                if any((s in obj.extras) != (s[1:] in entry) for s in POOLS):
                    raise ValueError(f"{name}: changed literal pools")
                labels = {".text": name}
                parts = [(".text", obj.text, obj.relocations, name, entry["start"], int(entry["size"], 0))]
                for section, (data, rels) in obj.extras.items():
                    if section in POOLS:
                        address = entry[section[1:]]
                        if section in pools:
                            labels[section], previous = pools[section]
                            if address != previous:
                                raise ValueError(f"{unit}: conflicting {section} addresses")
                            continue
                        label = f".Lpool{len(placements)}_{len(pools)}"
                        pools[section] = label, address
                    else:
                        i = int(section.removeprefix(".rodata.cjt"))
                        label = f".Ltable{len(placements)}_{i}"
                        address = table_addrs[i]
                    labels[section] = label
                    parts.append((section, data, rels, label, address, len(data)))
                for section, data, rels, label, addr, size in parts:
                    output = f".frag{len(placements)}"
                    flags = "ax" if section == ".text" else "a"
                    lines.append(f'.section {output},"{flags}",@progbits')
                    if section == ".text":
                        if not re.fullmatch(r"[A-Za-z_]\w*", name):
                            raise ValueError(f"Invalid function symbol {name}")
                        lines.extend([f".globl {name}", f".type {name},@function"])
                    lines.extend([f"{label}:", f'.incbin "{payload}",{stream.tell()},{len(data)}'])
                    stream.write(data)
                    for pos, kind, sym in rels:
                        target = labels.get(sym, sym)
                        if not re.fullmatch(r"[A-Za-z_.]\w*", target):
                            raise ValueError(f"Invalid relocation symbol {target}")
                        lines.append(f".reloc {label}+{pos}, {TYPES[kind]}, {target}")
                    if section == ".text":
                        lines.append(f".size {name}, .-{name}")
                    owner = None if section in POOLS else name
                    placements.append((int(addr, 0), size, objfile, section, unit, output, owner))
    subprocess.run([CROSS + "as", "-EL", "-march=r5900", "-mabi=eabi", "-G0",
                    "-no-pad-sections", "-o", objfile, "-"], input="\n".join(lines)+"\n",
                   text=True, check=True)
    return objfile, placements
