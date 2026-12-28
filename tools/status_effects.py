"""Recheck the saved effect placements and measure detected instruction spans."""
from collections import Counter
import json
import struct

from tools import overlay_targets as ov
from tools.overlay_map import normalize
from tools.status_sections import code_totals, symbols
from tools.targets import REGISTRY


def object_assembly(folder, evidence):
    """Key by compiler invocation, since one source can produce several objects."""
    result = {}
    for file, functions in evidence.items():
        inline = {n for n, flag in functions.items() if flag}
        spans = {}
        if inline:
            for name, addr, size, info, index in symbols((folder / file).read_bytes()):
                if info & 15 == 2 and index != 0xfff1 and size and name in inline:
                    spans[name] = (addr, size)
            if inline - spans.keys():
                raise ValueError(f"{file}: missing assembly-bearing symbols {inline - spans.keys()}")
        result[file] = spans
    return result


def inline_spans(entries, item, assembly):
    for entry in ov.selected_entries(entries, item):
        dest = item["moves"].get(str(entry.offset), entry.offset)
        spans = assembly[entry.object_file]
        if not entry.obj.sizes and len(entry.obj.definitions) == 1:
            # fragment() rebases a single symbol and strips unrelated definitions.
            if next(iter(entry.obj.definitions)) in spans:
                yield dest, dest + len(entry.obj.text)
        else:
            for addr, size in spans.values():
                yield dest + addr, dest + addr + size


def measure_effects(job):
    key, folder, assembly = job
    spec = REGISTRY[key]
    layout = json.loads(ov.layout_path(key, spec).read_bytes())
    groups = ov.placements(folder, key)
    sizes = Counter()
    unique = set()

    def effects():
        for number, body in ov.read_bundle(ov.reference_path(key, spec)):
            yield number, body
            entries = groups.get(number, [])
            if key == "pal":
                item = dict(units=[[0, len(entries) - 1]], moves={})
            else:
                item = layout["effects"].get(str(number), dict(units=[], moves={}))
            spans = list(inline_spans(entries, item, assembly))
            for src, donor in item.get("imports", {}).items():
                spans.extend(inline_spans(groups[int(src)], donor, assembly))
            end = ov.code_end(body)
            words = struct.unpack_from(f"<{end//4}I", body)
            for start, stop in ov.function_ranges(words, end)[2]:
                if start >= stop:
                    continue
                has_asm = any(a < stop and start < b for a, b in spans)
                sizes["c_with_asm" if has_asm else "c", stop - start] += 1
                # Preserve resident addresses, just as overlay_map.py does for hash_res.
                normalized = normalize(words, start, stop)[1]
                unique.add(struct.pack(f"<{len(normalized)}I", *normalized))

    report = ov.verify(key, groups, layout, effects())
    if (ov.registered(report) != layout["expected"] or report["matched"] != sum(sizes.values())
            or report["matched_bytes"] != report["code_bytes"]):
        raise ValueError(f"{key}: stale or incomplete effect layout")
    return key, dict(containers=report["containers"], units_checked=report["units"],
                     detected_functions=report["functions"], detected_bytes=report["code_bytes"],
                     distinct_functions=len(unique), distinct_bytes=sum(map(len, unique)),
                     code=code_totals(sizes.elements()))
