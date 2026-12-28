"""Place relocation-free C inputs using the regional PAL correspondence."""
from bisect import bisect_right
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
import json
from pathlib import Path
import subprocess

from tools.ee_elf import LAYOUTS
from tools.pal_fields import fields
from tools.pal_sine import GENERATED_SECTIONS, generate
from tools.target_image import DATA, regions
from tools.targets import REGISTRY
from tools.verify_target import CROSS, compile_unit, elf_sections, elf_symbols, unit_defines


@dataclass(frozen=True)
class Input:
    unit: str
    section: str
    address: int
    size: int

    @property
    def origin(self):
        return "generated" if self.section in GENERATED_SECTIONS else "c_data"


def destination(start, size, mapping):
    """Every byte needs exactly one translation and the same displacement."""
    cursor = start
    delta = None
    for lo, hi, dest in sorted(mapping):
        left, right = max(lo, start), min(hi, start + size)
        if left >= right:
            continue
        if left != cursor or delta not in (None, dest - lo):
            raise ValueError(f"Ambiguous or discontinuous data mapping at {left:#x}")
        cursor, delta = right, dest - lo
    if size <= 0 or cursor != start + size:
        raise ValueError(f"Missing data mapping at {cursor:#x}")
    return start + delta


def plan(key, recipe, symbols):
    policy = recipe.get("c_data")
    if policy is None:
        return []
    # Only lengths enter the correspondence. Neither PAL ELF is an object source.
    bounds = {n: (a, range(z)) for n, (a, z) in LAYOUTS["pal"].sections().items()}
    mapping = [(old, old + end - addr, addr) for name, addr, end, old in
               regions(LAYOUTS[key].sections(), bounds, recipe, symbols)
               if name == ".data" and old is not None]
    excluded = {int(a, 0) for a in policy["exclude"]}
    selected = []
    sites = sorted(fields())
    for line in Path("config/c_data.tsv").read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        unit, section, addr, length, *aliases = line.split()
        start, size = int(addr, 0), int(length, 0)
        i = bisect_right(sites, start - 4)
        if i < len(sites) and sites[i] < start + size:
            continue
        if start in excluded:
            excluded.remove(start)
            continue
        target = destination(start, size, mapping)
        for alias in aliases:
            name, offset = alias.split("=")
            if name in symbols and int(symbols[name], 0) != target + int(offset, 0):
                raise ValueError(f"{unit}: conflicting regional alias {name}")
        selected.append(Input(unit, section, target, size))
    if (excluded or len(selected) != policy["objects"]
            or sum(r.size for r in selected) != policy["bytes"]):
        raise ValueError(f"{key}: unexpected C data inventory")
    return selected


def check_input(item, parts):
    if len(parts.get(item.section, (0, b""))[1]) != item.size:
        raise ValueError(f"{item.unit}: missing or wrong size for {item.section}")
    if any(prefix + item.section in parts for prefix in (".rel", ".rela")):
        raise ValueError(f"{item.unit}: unexpected relocation in {item.section}")


def check_object(blob, items, addresses):
    inputs = {item.section: item for item in items}
    by_index = {}
    parts = {}
    for index, name, addr, raw in elf_sections(blob):
        if name in inputs:
            if name in parts:
                raise ValueError(f"Duplicate regional input {name}")
            by_index[index] = inputs[name]
        parts[name] = addr, raw
    for item in items:
        check_input(item, parts)
    for name, offset, _, _, index in elf_symbols(blob):
        if index in by_index and name in addresses:
            if int(addresses[name], 0) != by_index[index].address + offset:
                raise ValueError(f"Conflicting regional symbol {name}")


def compile_data(key, layout, work):
    # Shared layouts use one placement policy. The compiler still receives
    # the disc's own defines and flags below.
    layout_key = REGISTRY.get(key, {}).get("layout", key)
    path = DATA / f"{layout_key}.json"
    if not path.is_file():
        return [], []
    requested = plan(layout_key, json.loads(path.read_bytes()), layout["symbols"])
    if not requested:
        return [], []
    generate()
    owners = defaultdict(list)
    for item in requested:
        owners[item.unit].append(item)

    def compile_owner(job):
        i, (unit, items) = job
        obj = work / f"data{i}.o"
        compile_unit(unit, obj, unit_defines(key, layout, unit), key, data_only=True)
        check_object(obj.read_bytes(), items, layout["symbols"])
        # Retain no code, unrelated data or symbols that could change the text link.
        keep = ["--only-section=" + item.section for item in items]
        subprocess.run([CROSS + "objcopy", "--strip-all", *keep, obj], check=True)
        return obj, [(r.address, r.size, obj, ".data", unit, r.section, None) for r in items]

    objects, placements = [], []
    with ThreadPoolExecutor(max_workers=6) as pool:
        for obj, extra in pool.map(compile_owner, enumerate(owners.items())):
            objects.append(obj)
            placements.extend(extra)
    return objects, placements
