"""Read-only triage of unmatched EE functions against a release's verified ELF."""
from bisect import bisect_right
from collections import Counter, defaultdict
import hashlib
from pathlib import Path
import tempfile

from tools.port_functions import fragment
from tools.target_blocks import MAX_BODY, aligned_blocks, block_window
from tools.port_units import (J26, MASK, placement, read_object, signed, source_units,
                              word, write_json)
from tools.verify_target import compile_units, sections

# EE integer loads/stores, quadword transfers, and COP1/COP2 memory operations.
MEMORY = {
    0x1a: "ldl", 0x1b: "ldr", 0x1e: "lq", 0x1f: "sq", 0x20: "lb",
    0x21: "lh", 0x22: "lwl", 0x23: "lw", 0x24: "lbu", 0x25: "lhu",
    0x26: "lwr", 0x27: "lwu", 0x28: "sb", 0x29: "sh", 0x2a: "swl",
    0x2b: "sw", 0x2c: "sdl", 0x2d: "sdr", 0x2e: "swr", 0x31: "lwc1",
    0x36: "lqc2", 0x37: "ld", 0x39: "swc1", 0x3e: "sqc2", 0x3f: "sd",
}
IMMEDIATE = {8: "addi", 9: "addiu", 10: "slti", 11: "sltiu", 12: "andi",
             13: "ori", 14: "xori", 15: "lui", 24: "daddi", 25: "daddiu"}
BRANCH = {4: "beq", 5: "bne", 6: "blez", 7: "bgtz", 20: "beql", 21: "bnel",
          22: "blezl", 23: "bgtzl"}
# EE argument register holding the source line in each diagnostic call.
LINE_ARGS = {"movie_err": 6, "user_malloc": 7, "user_mallocD": 7,
             "Sg_MemCheck": 6, "Ch_Check": 5}


def constant(ins):
    """Recognize gcc's zero move as well as a load from the zero register."""
    op = ins >> 26
    if op in (9, 13, 25) and (ins >> 21) & 31 == 0:
        return (ins >> 16) & 31, ins & 0xffff if op == 13 else signed(ins)
    if (ins & ~0xf800) in (0x21, 0x25, 0x2d):
        return (ins >> 11) & 31, 0


def branch(ins):
    op = ins >> 26
    if op == 1 and (ins >> 16) & 31 in (0, 1, 2, 3, 16, 17, 18, 19):
        sub = (ins >> 16) & 31
        return ("bltz", "bgez")[sub & 1] + ("al" if sub & 16 else "") + ("l" if sub & 2 else "")
    if op in (16, 17, 18) and (ins >> 21) & 31 == 8:
        return f"bc{op - 16}" + ("t" if ins & 0x10000 else "f") + ("l" if ins & 0x20000 else "")
    return BRANCH.get(op)


def classify(x, y):
    """Describe a change at the same instruction offset in both images."""
    a, b = constant(x), constant(y)
    if a and b and a[0] == b[0] and a[1] != b[1]:
        return dict(kind="constant", register=a[0], before=a[1], after=b[1])
    bx, by = branch(x), branch(y)
    if bx and by:
        return dict(kind="branch", before=bx, after=by,
                    old_displacement=signed(x) * 4, new_displacement=signed(y) * 4)
    if (bx and not y) or (by and not x):
        return dict(kind="branch", before=bx or "nop", after=by or "nop")
    if x >> 16 != y >> 16:
        return dict(kind="other")
    op, base = x >> 26, (x >> 21) & 31
    if op in MEMORY:
        kind = "address" if base in (0, 28, 29, 30) else "memory_offset"
        return dict(kind=kind, op=MEMORY[op], base=base, before=signed(x), after=signed(y))
    if op in IMMEDIATE:
        kind = "comparison" if op in (10, 11) else "immediate"
        a, b = (x & 0xffff, y & 0xffff) if 12 <= op <= 15 else (signed(x), signed(y))
        return dict(kind=kind, op=IMMEDIATE[op], before=a, after=b)
    return dict(kind="other")


def sequence_hits(code, masks, text):
    """Find non-overlapping fixed sequences that occur once in target code."""
    if len(code) < 64:
        return
    offsets = []
    pos = 0
    while pos <= len(code) - 16:
        if any(i in masks for i in range(pos, pos + 16, 4)):
            pos += 4
        else:
            offsets.append(pos)
            pos += 16
    if len(offsets) < 2:
        return
    # Sample across the body so a changed prologue alone cannot locate a function.
    count = min(6, len(offsets))
    for i in range(count):
        off = offsets[i * (len(offsets) - 1) // (count - 1)]
        needle = code[off:off + 16]
        hit = text.find(needle)
        if hit >= 0 and hit % 4 == 0 and text.find(needle, hit + 1) < 0:
            yield off, hit


def infer_start(code, masks, text, *, anchors=None):
    """Require consensus unless the caller will also check the shifted anchors."""
    hits = list(sequence_hits(code, masks, text))
    if len(hits) < 2:
        return None
    off, hit = hits[0]
    start = hit - off
    if start < 0:
        return None
    if not all(y - x == start for x, y in hits):
        if anchors is None or off > min(64, len(code) // 3) or len(code) > MAX_BODY:
            return None
        if any(y < v + 16 for (_, v), (_, y) in zip(hits, hits[1:])):
            return None
    if anchors is not None:
        anchors.extend((x, y - start) for x, y in hits)
    return start


def compare_body(code, block, masks):
    """Compare only fixed bits. Never interpret relocation addends as constants."""
    counts = Counter()
    changes = []
    for i in range(0, len(code), 4):
        x, y = word(code, i), word(block, i)
        if not (x ^ y) & ~masks.get(i, 0):
            continue
        change = dict(kind="other") if i in masks else classify(x, y)
        counts[change["kind"]] += 1
        if len(changes) < 64:
            changes.append(dict(offset=hex(i), compiled=hex(x), target=hex(y), **change))
    return counts, changes


def preserves_register(ins, reg):
    """Conservative whitelist for straight-line argument setup."""
    op = ins >> 26
    if op in IMMEDIATE:
        return (ins >> 16) & 31 != reg
    if op == 0 and ins & 63 in (0, 0x10, 0x12, 0x21, 0x25, 0x2d):
        return (ins >> 11) & 31 != reg
    return op in (0x1f, 0x28, 0x29, 0x2b, 0x3f)  # sq, sb, sh, sw, sd


def mark_line_args(parent, lo, size, changes):
    """Recognize line numbers in a direct call's delay slot or argument setup."""
    calls = {}
    for pos, kind, name in parent.relocations:
        if (kind == J26 and name in LINE_ARGS and lo <= pos and pos + 8 <= lo + size
                and word(parent.text, pos) in (0x08000000, 0x0c000000)):  # tail jump or JAL
            calls[pos] = name
    for change in changes:
        if change["kind"] != "constant" or min(change["before"], change["after"]) <= 0:
            continue
        pos = lo + int(change["offset"], 0)
        reg = change["register"]
        for pc in (pos - 4, pos + 4, pos + 8, pos + 12, pos + 16):
            if pc not in calls:
                continue
            # Stop at the first call. For a load before JAL, check the
            # intervening instructions including its delay slot for clobbers.
            intervening = (word(parent.text, off) for off in range(pos + 4, pc + 8, 4) if off != pc)
            if LINE_ARGS[calls[pc]] == reg and all(preserves_register(ins, reg) for ins in intervening):
                change["line_call"] = calls[pc]
            break


def check_references(parent, name, addr, block, reference, known):
    """Separately check recovered references, including changes to known callees."""
    try:
        obj = fragment(parent, name)
        _, values = placement(obj, addr, block, reference)
    except ValueError as exc:
        return str(exc)
    for symbol, value in values.items():
        if symbol in known and known[symbol] != value:
            return f"{symbol} resolves to {value:#x}, expected {known[symbol]:#x}"


def inspect_function(unit, parent, name, reference, known, starts, ends):
    base, text = reference[".text"]
    lo, size = parent.definitions[name], parent.sizes[name]
    if lo % 4 or size % 4 or lo + size > len(parent.text):
        raise ValueError(f"{unit}: bad symbol bounds for {name}")
    code = parent.text[lo:lo + size]
    masks = {pos - lo: MASK[kind] for pos, kind, _ in parent.relocations if lo <= pos < lo + size}
    addr = known.get(name)
    inferred = addr is None
    anchors = []
    if inferred:
        pos = infer_start(code, masks, text, anchors=anchors)
        if pos is None:
            return None
        addr = base + pos
    pos = addr - base
    if pos < 0 or addr % 4 or pos >= len(text):
        return None
    # Do not silently include the start of another known function in the diff.
    i = bisect_right(starts, addr)
    if i and addr < ends[starts[i-1]]:
        return None
    if inferred and i and starts[i-1] == addr:
        return None
    limit = min(len(text), starts[i] - base) if i < len(starts) else len(text)
    window = text[pos:min(limit, pos + block_window(size))]
    evidence = "sequences" if inferred else "symbol"
    block = window[:size]
    if any(x != y for x, y in anchors) or len(block) < size:
        return block_report(unit, name, addr, evidence, code, window, masks, anchors)
    counts, changes = compare_body(code, block, masks)
    different = sum(counts.values())
    if not different:
        category = "masked_equal"
    elif counts["other"] or different * 4 > max(4, size // 4):
        category = "structural"
    elif "branch" in counts or "comparison" in counts:
        category = "conditional"
    elif "memory_offset" in counts:
        category = "offset"
    elif "address" in counts:
        category = "address"
    else:
        category = "constant"
    if category == "structural":
        aligned = block_report(unit, name, addr, evidence, code, window, masks, anchors)
        if aligned:
            return aligned
    if inferred and category in ("structural", "masked_equal"):
        return None
    row = dict(unit=unit, name=name, start=hex(addr), bytes=size,
               evidence=evidence,
               category=category, changed_words=different, counts=dict(counts), changes=changes)
    if category != "structural":
        problem = check_references(parent, name, addr, block, reference, known)
        if problem:
            row["reference_issue"] = problem
        elif counts["constant"]:
            mark_line_args(parent, lo, size, changes)
    return row


def block_report(unit, name, addr, evidence, code, window, masks, anchors):
    alignment = aligned_blocks(code, window, masks, branch, anchors)
    if alignment:
        return dict(unit=unit, name=name, start=hex(addr), bytes=len(code),
                    evidence=evidence, category="block", **alignment)


def complete_changes(row):
    return (row["category"] not in ("masked_equal", "structural", "block")
            and "reference_issue" not in row and row["changed_words"] == len(row["changes"]))


def operands(rows):
    for row in rows:
        if not complete_changes(row):
            continue
        for c in row["changes"]:
            kind = c["kind"]
            if kind == "immediate":
                # Address arithmetic can also be a field access. Ignore frame
                # adjustments, the global pointer and split high addresses.
                base = (int(c["compiled"], 0) >> 21) & 31
                if c["op"] not in ("addi", "addiu", "daddi", "daddiu") or base in (0, 28, 29, 30):
                    continue
            elif kind not in ("constant", "memory_offset", "comparison"):
                continue
            if "line_call" in c:
                kind = "source_line"
            yield row, kind, c


def operand_shifts(rows):
    """Group numeric differences without conflating field offsets and constants."""
    groups = defaultdict(list)
    for row, kind, c in operands(rows):
        key = row["unit"], kind, c["after"] - c["before"]
        groups[key].append(dict(function=row["name"], offset=c["offset"],
                                before=c["before"], after=c["after"]))
    result = []
    for (unit, kind, delta), sites in groups.items():
        if len(sites) < 2:
            continue
        sites.sort(key=lambda s: (s["function"], int(s["offset"], 0)))
        result.append(dict(unit=unit, kind=kind, delta=delta, sites=sites))
    return sorted(result, key=lambda g: (-len(g["sites"]), g["unit"], g["kind"], g["delta"]))


def repeated_offsets(rows):
    """Report recurring memory shifts within a source file, not inferred C types."""
    groups = defaultdict(set)
    for row, kind, change in operands(rows):
        if kind == "memory_offset":
            delta = change["after"] - change["before"]
            groups[row["unit"], delta].add(row["name"])
    shifts = [dict(unit=unit, delta=delta, functions=sorted(names))
              for (unit, delta), names in groups.items() if len(names) >= 2]
    return sorted(shifts, key=lambda x: (-len(x["functions"]), x["unit"], x["delta"]))


def analyze(key, blob, layout, compiled):
    reference = sections(blob)
    known = {name: int(addr, 0) for name, addr in layout["symbols"].items()}
    mapped = layout.get("functions", {})
    known.update({name: int(e["start"], 0) for name, e in mapped.items()})
    ends = {}
    for entries in (layout["units"], mapped):
        for entry in entries.values():
            start = int(entry["start"], 0)
            ends[start] = start + int(entry["size"], 0)
    # Bound windows by code symbols only. Data addresses are not function starts.
    starts = set(ends)
    parents = {unit: read_object(path.read_bytes(), partial=True)
               for unit, path in compiled.items() if unit not in layout["units"]}
    for parent in parents.values():
        starts.update(known[name] for name in parent.sizes if name in known)
    starts = sorted(starts)
    end = 0
    for start in starts:
        end = ends[start] = max(end, ends.get(start, 0))
    rows = []
    remaining = 0
    for unit, parent in parents.items():
        for name in parent.sizes:
            if name in mapped:
                continue
            remaining += 1
            row = inspect_function(unit, parent, name, reference, known, starts, ends)
            if row:
                rows.append(row)

    # Reject competing sequence-based identifications of the same range.
    ambiguous = set()
    active = []
    for row in sorted(rows, key=lambda r: int(r["start"], 0)):
        start = int(row["start"], 0)
        active = [r for r in active if int(r["start"], 0) + r.get("target_bytes", r["bytes"]) > start]
        if active:
            ambiguous.update(r["name"] for r in [*active, row] if r["evidence"] == "sequences")
        active.append(row)
    rows = [r for r in rows if r["name"] not in ambiguous]
    rows.sort(key=lambda r: (r["category"] in ("structural", "masked_equal"),
                              "reference_issue" in r, -r["bytes"], r["name"]))
    return dict(target=key, sha256=hashlib.sha256(blob).hexdigest(),
                remaining=remaining, unassessed=remaining - len(rows),
                categories=dict(sorted(Counter(r["category"] for r in rows).items())),
                repeated_offsets=repeated_offsets(rows), operand_shifts=operand_shifts(rows), functions=rows)


def report(key, blob, layout, compiled=None):
    folder = Path("build/targets") / key
    folder.mkdir(parents=True, exist_ok=True)
    units = [u for u in source_units({}, key) if u not in layout["units"]]
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        if compiled is None:
            compiled = compile_units(key, layout, Path(temp), units)
        result = analyze(key, blob, layout, compiled)
    path = folder / "differences.json"
    write_json(path, result)
    print(f"{key}: compared {len(result['functions'])}/{result['remaining']} unmatched functions. "
          f"Review only. See {path}")
    for item in result["operand_shifts"][:5]:
        print(f"  {item['unit']}: {item['kind']} {item['delta']:+#x} at {len(item['sites'])} sites")
    for row in result["functions"][:8]:
        if row["category"] == "block":
            print(f"  {row['start']} {row['name']} ({row['bytes']} -> {row['target_bytes']} B, "
                  f"{row['evidence']}): {len(row['blocks'])} block changes")
            continue
        print(f"  {row['start']} {row['name']} ({row['bytes']} B, {row['evidence']}): "
              f"{row['category']}, {row['changed_words']} changed words")
    return result


def shared_changes(reports):
    """Group identical instruction edits for the same function across distinct ELFs."""
    releases = defaultdict(list)
    groups = defaultdict(list)
    block_groups = defaultdict(list)
    sites = defaultdict(lambda: defaultdict(list))
    for result in reports:
        digest = result["sha256"]
        releases[digest].append(result["target"])
        if len(releases[digest]) > 1:
            continue
        for row, kind, c in operands(result["functions"]):
            key = row["unit"], row["name"], row["bytes"], c["offset"], c["compiled"], kind, c["before"]
            sites[key][c["after"]].append(digest)
        for row in result["functions"]:
            if row["category"] == "block":
                edits = tuple((b["compiled_offset"], b["target_offset"],
                               b["compiled_bytes"], b["target_bytes"]) for b in row["blocks"])
                block_groups[row["unit"], row["name"], row["bytes"], edits].append(digest)
                continue
            if not complete_changes(row):
                continue
            edits = tuple((c["offset"], c["compiled"], c["target"]) for c in row["changes"])
            signature = row["unit"], row["name"], row["bytes"], row["category"], edits
            groups[signature].append(digest)
    shared = []
    for (unit, name, size, category, edits), digests in groups.items():
        if len(digests) > 1:
            shared.append(dict(unit=unit, name=name, bytes=size, category=category,
                               changed_words=len(edits), releases=[releases[d] for d in digests]))
    shared.sort(key=lambda r: (-len(r["releases"]), -r["bytes"], r["name"]))
    variants = []
    for (unit, name, size, offset, compiled, kind, before), values in sorted(sites.items()):
        if sum(map(len, values.values())) < 2:
            continue
        variants.append(dict(unit=unit, name=name, bytes=size, offset=offset, compiled=compiled,
                             kind=kind, before=before,
                             values=[dict(after=v, delta=v-before, releases=[releases[d] for d in digests])
                                     for v, digests in sorted(values.items())]))
    # A common shape suggests where to review the source. It does not imply
    # that the inserted code or the destinations of calls are identical.
    shapes = []
    for (unit, name, size, edits), digests in block_groups.items():
        if len(digests) > 1:
            shapes.append(dict(unit=unit, name=name, bytes=size,
                               blocks=[dict(compiled_offset=x, target_offset=y,
                                            compiled_bytes=a, target_bytes=b) for x, y, a, b in edits],
                               releases=[releases[d] for d in digests]))
    shapes.sort(key=lambda r: (-len(r["releases"]), -r["bytes"], r["name"]))
    return dict(executables=dict(releases), shared=shared, operand_variants=variants, shared_blocks=shapes)


def write_summary(reports):
    if not reports:
        raise ValueError("No non-PAL reference files found")
    summary = shared_changes(reports)
    path = Path("build/targets/differences.json")
    write_json(path, summary)
    print(f"{len(summary['shared_blocks'])} common block layouts, "
          f"{len(summary['shared'])} common change patterns, "
          f"{len(summary['operand_variants'])} recurring operand sites across "
          f"{len(summary['executables'])} distinct EE programs. See {path}")
