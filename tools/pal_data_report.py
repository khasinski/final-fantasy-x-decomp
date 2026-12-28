"""Audit the PAL C data manifest and trace corresponding regional bytes.

Run python3 -B -m tools.pal_data_report after the regional image checks.
Only metadata and counts are printed. No source or binary data is emitted.
"""
from collections import Counter
import csv
import hashlib
import json
from pathlib import Path
import struct
import sys

from tools import target_image
from tools.ee_elf import LAYOUTS
from tools.pal_fields import fields
from tools.status_sections import symbols
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections


def objects():
    elf = Path("build/SCES_504.90.elf").read_bytes()
    base, data = sections(elf)[".data"]
    names = {addr: (name, size) for name, addr, size, info, _ in symbols(elf)
             if info & 15 == 1 and size}
    for line in Path("config/c_data.tsv").read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        unit, section, address, length, *_ = line.split()
        start = int(address, 0)
        end = start + int(length, 0)
        obj = sections(Path(f"build/src/{unit}.c.o").read_bytes())
        rel = struct.iter_unpack("<II", obj.get(".rel" + section, (0, b""))[1])
        sites = Counter((start + offset, info & 255) for offset, info in rel)
        known = Counter((site, 2) for site in fields() if start <= site < end)
        if len(obj[section][1]) != end - start or sites != known:
            raise ValueError(f"{unit} {section}: size or relocations differ from PAL inventory")
        while start < end:
            name, size = names[start]
            count = sum(start <= site < start + size for site, _ in sites)
            raw = data[start-base:start-base+size]
            if start + size > end or len(raw) != size:
                raise ValueError(f"{name}: object crosses manifest boundary")
            yield unit, name, start, size, count, size - raw.count(0)
            start += size


def regional(key, source, rows):
    """Project only bytes covered by the registered region correspondence."""
    spec = REGISTRY[key]
    layout = spec.get("layout", key)
    spans = LAYOUTS[layout].sections()
    base, size = spans[".data"]
    tags = bytearray(b"Z" * size)

    def trace(section, address, length, owner):
        if section == ".data":
            kind = {"pal_copy": b"P", "pal_relocated": b"R", "linked": b"L",
                    "callbacks": b"L", "c_data": b"L", "generated": b"G"}.get(owner, b"I")
            tags[address-base:address-base+length] = kind * length

    image, _ = target_image.rebuild(key, Path("build/targets") / key, LAYOUTS[layout], trace=trace)
    if hashlib.sha256(image).hexdigest() != spec["elf_sha256"]:
        raise ValueError(f"{key}: regional image mismatch")
    recipe = json.loads(Path(f"config/ee_data/{layout}.json").read_bytes())
    syms = json.loads(Path(f"config/targets/{layout}.json").read_bytes())["symbols"]
    ranges = [(old, old + end - addr, addr - base) for name, addr, end, old in
              target_image.regions(spans, source, recipe, syms) if name == ".data" and old is not None]
    for _, _, start, length, *_ in rows:
        # A few recipes reuse zero padding from a neighbouring PAL
        # table. Count multiply mapped bytes once, in their own category.
        mapped = bytearray(b"-" * length)
        for old, end, dest in ranges:
            for site in range(max(start, old), min(start + length, end)):
                offset = site - start
                mapped[offset] = tags[dest + site - old] if mapped[offset] == ord("-") else ord("M")
        counts = Counter(mapped.decode("ascii"))
        yield " ".join(f"{counts[k]}{k}" for k in "LGPRIZM-" if counts[k])


def report(stream):
    rows = list(objects())
    source = sections(inputs("pal", REGISTRY["pal"])[0].read_bytes())
    targets = {k: list(regional(k, source, rows)) for k, s in REGISTRY.items()
               if "elf_sha256" in s and k != "pal"}
    writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
    writer.writerow(("unit", "symbol", "PAL", "bytes", "pointers", "nonzero_bytes", *targets))
    for i, (unit, name, addr, size, count, nonzero) in enumerate(rows):
        writer.writerow((unit, name, hex(addr), size, count, nonzero, *(t[i] for t in targets.values())))


if __name__ == "__main__":
    report(sys.stdout)
