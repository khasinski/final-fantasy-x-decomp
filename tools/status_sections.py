"""Measure resident code and initialized data from linker artifacts."""
from collections import Counter
import hashlib
import json
from pathlib import Path
import re
import struct

from tools import target_image
from tools.ee_elf import LAYOUTS
from tools.pal_sine import GENERATED_SECTIONS
from tools.target_hasm import sources
from tools.targets import REGISTRY
from tools.verify_target import elf_symbols as symbols, sections

DATA = (".data", ".rodata", ".lit4")
KINDS = ("c", "c_with_asm", "source_assembly", "retail_assembly")


def link_facts(elf, script):
    globals_ = [index for _, _, _, info, index in symbols(elf) if info >> 4 == 1]
    parts = sections(elf)
    start, body = parts[".text"]
    text = re.sub(r"/\*.*?\*/", "", script, flags=re.S)
    # A bare dot assigns the location counter, counted under section_addresses.
    assignment = r"^\s*(?!\.\s*=)[\w.$]+\s*=\s*0x[\da-fA-F]+\s*;"
    includes = {p: len(re.findall(assignment, Path(p).read_text(), re.M))
                for p in re.findall(r"^INCLUDE\s+(\S+)", text, re.M)}
    fallback = Path("build/pal_data.ld").read_text()
    return dict(globals=len(globals_), absolute_globals=globals_.count(0xfff1),
                symbol_addresses=len(re.findall(assignment, text, re.M)),
                included_addresses=includes,
                fallback_addresses=len(re.findall(r"^PROVIDE\(\S+ = 0x\w+\);", fallback, re.M)),
                section_addresses=len(re.findall(r"^\s*\.\s*=\s*0x\w+\s*;", text, re.M)),
                relative_placements=len(re.findall(r"^\s*\.\s*=\s*0x\w+\s*-\s*0x\w+\s*;", text, re.M)),
                after_text_bytes=parts[".data"][0] - start - len(body))


def data_totals(tags):
    counts = Counter(tags)
    return dict(bytes=len(tags), source=counts[1], retail_elf=counts[2] + counts[3] + counts[4],
                zero_fill=counts[0], retail_copy=counts[2], retail_relocated=counts[3],
                retail_converted=counts[4])


def pal_assets(addresses, base, raw, tags):
    """Count only identified, disc-backed spans within packed PAL .data."""
    assets = {}
    end = base
    for name in ("g_AbmapMapBoardModel", "g_AbmapMapBoardModelAlt",
                 "g_OpEncounterOef2Buf", "g_OpEtTexOef2"):
        start = addresses[name]
        data = memoryview(raw)[start - base:]
        if name.startswith("g_Abmap"):
            # OmdH with packed xyz vertices and no normals.
            va, na, vc, nc = struct.unpack_from("<II2xhh", data, 8)
            if nc or vc <= 0 or va + 6 * vc != na:
                raise ValueError(f"{name}: unexpected board model layout")
            size = na
        else:
            # op_oef2_set resolves texture payloads from the relocation header.
            # Stop at the last payload, excluding any unproven trailing space.
            tables = struct.unpack_from("<16I", data)
            textures, reloc = tables[2], tables[15]
            directory = struct.unpack_from("<16I16H", data, reloc)
            offsets, count = reloc + directory[2], directory[16 + 2]
            size = max(reloc + struct.unpack_from("<I", data, offsets + i * 4)[0]
                       + struct.unpack_from("<I", data, textures + i * 32 + 16)[0]
                       for i in range(count))
        if (start < end or start + size > base + len(tags)
                or tags.count(2, start - base, start - base + size) != size):
            raise ValueError(f"{name}: invalid or overlapping retail asset")
        end = start + size
        assets[name] = size
    return assets


def content_counts(raw, cuts, spans):
    """Split each origin at symbol boundaries, retaining the zero bytes in mixed records."""
    counts = {}
    for kind, start, end in spans:
        row = counts.setdefault(kind, dict(zero_spans=0, mixed_spans=0, zero_bytes=0, nonzero_bytes=0))
        for stop in [x for x in cuts if start < x < end] + [end]:
            size = stop - start
            zeros = raw.count(0, start, stop)
            row["zero_spans" if zeros == size else "mixed_spans"] += size
            row["zero_bytes"] += zeros
            row["nonzero_bytes"] += size - zeros
            start = stop
    return counts


def pal_content(objects, base, raw, tags, assets, addresses):
    # Keep the original catalogue stable as objects move from split inputs to C.
    catalogue = Path("config/symbol_addrs.txt").read_text()
    cuts = {int(a, 16) - base for a in re.findall(r"^\w+ = (0x\w+);", catalogue, re.M)
            if base <= int(a, 16) < base + len(tags)}
    for _, addr, size, info, _ in objects:
        if info & 15 == 1 and size and base <= addr < base + len(tags) and tags[addr - base] == 1:
            cuts.update((addr - base, addr - base + size))
    for name, size in assets.items():
        off = addresses[name] - base
        tags[off:off+size] = b"\x03" * size
    kinds = ("zero_fill", "source", "unclassified_blob", "extracted_assets")
    spans = [(kinds[m[0][0]], m.start(), m.end())
             for m in re.finditer(rb"\x00+|\x01+|\x02+|\x03+", tags)]
    return content_counts(raw, sorted(cuts), spans)


def pal_data(elf, link_map):
    """Use actual input section extents. Ignore the discarded section list."""
    report = {}
    for name in DATA:
        base, raw = sections(elf)[name]
        packed = LAYOUTS["pal"].sections()[name][1]
        body = link_map.split("\n" + name + " ", 1)[1].split("\n.", 1)[0]
        tags = bytearray(len(raw))
        generated = {}
        inputs = re.findall(r"^ (\.\S+)\s+(0x\w+)\s+(0x\w+) (build/\S+\.o)$", body, re.M)
        for section, addr, size, path in inputs:
            off, length = int(addr, 0) - base, int(size, 0)
            if not length:
                continue
            if off < 0 or off + length > len(tags) or any(tags[off:off+length]):
                raise ValueError(f"{name}: invalid map entry for {path}")
            tag = 1 if path.startswith("build/src/") else 2
            if section in GENERATED_SECTIONS:
                if name != ".data" or tag != 1 or section in generated or off + length > packed:
                    raise ValueError(f"Unexpected sine input {section}")
                generated[section] = raw[off:off+length]
            tags[off:off+length] = bytes([tag]) * length
        if not inputs or any(x for x, tag in zip(raw, tags) if not tag):
            raise ValueError(f"Unattributed bytes in {name}")
        report[name] = dict(data_totals(tags[:packed]), link_span=data_totals(tags))
        if name == ".data":
            if generated.keys() != GENERATED_SECTIONS:
                raise ValueError("Missing linked sine tables")
            tables = b"".join(generated.values())
            zeros = tables.count(0)
            report[name]["generated_in_source"] = dict(
                bytes=len(tables), zero_bytes=zeros, nonzero_bytes=len(tables) - zeros)
            objects = list(symbols(elf))
            addresses = {name: addr for name, addr, *_ in objects}
            assets = pal_assets(addresses, base, raw, tags[:packed])
            count = sum(assets.values())
            report[name].update(assets=assets, extracted_assets=count,
                                unclassified_blob=report[name]["retail_elf"] - count,
                                content=pal_content(objects, base, raw, tags[:packed], assets, addresses))
    return report


class Provenance:
    """Follow writes, including overrides of a previously copied PAL interval."""
    DATA_ORIGINS = ("zero_fill", "linked", "c_data", "generated", "callbacks",
                    "recipe", "pal_copy", "pal_relocated", "pal_converted", "regional_disc")

    def __init__(self, spans):
        self.spans = spans
        self.tags = {k: bytearray(spans[k][1]) for k in DATA}
        self.data_origins = bytearray(spans[".data"][1])
        self.pieces = Counter()

    def place(self, section, addr, size, owner):
        tag = {"pal_copy": 2, "pal_relocated": 3, "menu_shapes": 4, "grid_particles": 4}.get(owner, 1)
        off = addr - self.spans[section][0]
        self.tags[section][off:off+size] = bytes([tag]) * size
        if section == ".data":
            kind = "pal_converted" if tag == 4 else owner
            if kind not in self.DATA_ORIGINS:
                kind = "recipe"
            self.data_origins[off:off+size] = bytes([self.DATA_ORIGINS.index(kind)]) * size
        self.pieces[owner] += 1

    def report(self):
        return {k: data_totals(v) for k, v in self.tags.items()}

    def content(self, raw):
        """Count each final byte once, even when an initializer overwrote a copy."""
        if len(raw) != len(self.data_origins):
            raise ValueError("Invalid regional .data length")
        zeros = Counter(tag for tag, value in zip(self.data_origins, raw) if not value)
        result = {}
        for i, origin in enumerate(self.DATA_ORIGINS):
            size = self.data_origins.count(i)
            result[origin] = dict(bytes=size, zero_bytes=zeros[i], nonzero_bytes=size - zeros[i])
        return result


def code_totals(records):
    sizes = Counter()
    counts = Counter()
    for kind, size in records:
        sizes[kind] += size
        counts[kind] += 1
    return {k: dict(functions=counts[k], bytes=sizes[k]) for k in KINDS}


def resident_code(elf, text, evidence, asm, retail, extra=None):
    """Charge each nonempty STT_FUNC once. Only .text is in scope."""
    inline = {n for names in evidence.values() for n, uses in names.items() if uses}
    emitted = {n for names in evidence.values() for n in names}
    if len(emitted) != sum(map(len, evidence.values())):
        raise ValueError("Ambiguous compiler function names across units")
    start, raw = text
    tags = bytearray(len(raw))
    records = []

    def mark(addr, size, tag):
        off = addr - start
        if off < 0 or off + size > len(tags) or any(tags[off:off+size]):
            raise ValueError(f"Overlapping or invalid symbol at {addr:#x}")
        tags[off:off+size] = bytes([tag]) * size

    for name, addr, size, info, index in symbols(elf):
        if not size or index == 0xfff1 or not start <= addr < start + len(raw):
            continue
        if info & 15 == 1 and name in ("g_YiAsciiFont8x16", "g_YiAsciiFont8x8"):
            mark(addr, size, 2)
        if info & 15 != 2:
            continue
        if name in retail:
            kind = "retail_assembly"
        elif name in asm:
            kind = "source_assembly"
        elif name in emitted:
            kind = "c_with_asm" if name in inline else "c"
        else:
            raise ValueError(f"No compiler evidence for {name} at {addr:#x}")
        mark(addr, size, 1)
        records.append((kind, size))
    if extra:
        for addr, size in extra.values():
            mark(addr, size, 1)
            records.append(("retail_assembly", size))
    if any(b for b, tag in zip(raw, tags) if not tag):
        raise ValueError("Nonzero .text outside classified symbols")
    return dict(code_totals(records), text_bytes=len(raw), embedded_data=tags.count(2),
                zero_fill=tags.count(0))


def resident(key, evidence):
    folder = Path("build/targets") / key
    spec = REGISTRY[key]
    layout = LAYOUTS[spec.get("layout", key)]
    data = Provenance(layout.sections())
    image, _ = target_image.rebuild(key, folder, layout, trace=data.place)
    if hashlib.sha256(image).hexdigest() != spec["elf_sha256"] or image != (folder / "ee.elf").read_bytes():
        raise ValueError(f"{key}: rebuild or saved image differs from registered ELF")
    text = sections(image)[".text"]
    catalogue = {n: int(size, 0) for n, addr, size in map(str.split, Path("config/funcs.txt").read_text().splitlines())
                 if int(addr, 0) not in (0x17a600, 0x186c00)}
    # The Japanese kernel wrappers have leading underscores. In that
    # layout the public names are C functions, unlike PAL's syscall stubs.
    wrappers = set(re.findall(r'INCLUDE_HASM\("sdk/libkernl/tty", (\w+)\)',
                              Path("src/sdk/libkernl/tty.c").read_text()))
    services = wrappers - evidence["sdk/libkernl/tty"].keys()
    if key == "pal":
        elf = Path("build/SCES_504.90.elf").read_bytes()
        for name, (_, raw) in sections(image).items():
            if name in (*DATA, ".text") and sections(elf)[name][1][:len(raw)] != raw:
                raise ValueError(f"PAL link output differs in {name}")
        asm = {l.split()[0] for l in Path("config/handwritten.txt").read_text().splitlines()
               if l.strip() and not l.startswith("#")}
        code = resident_code(elf, text, evidence, asm, set(sources()) | services)
        return dict(code=code, data=pal_data(elf, Path("build/SCES_504.90.map").read_text()),
                    link=link_facts(elf, Path("config/SCES_504.90.link.ld").read_text()),
                    catalogue=dict(functions=len(catalogue), c_functions=len(catalogue.keys() - asm),
                                   policy_assembly=len(catalogue.keys() & asm)))
    progress = json.loads((folder / "progress.json").read_bytes())
    hasm = json.loads((folder / "hasm.json").read_bytes())
    split = {n: (int(v, 0), catalogue[n]) for n, v in hasm["functions"].items()}
    elf = (folder / "units.elf").read_bytes()
    asm = (set(progress["assembly_functions"]) - wrappers) | services
    code = resident_code(elf, text, evidence, asm, set(), split)
    ranges = progress["ranges"]
    units = sum(r["section"] == ".text" and "function" not in r for r in ranges)
    singles = sum(r["section"] == ".text" and "function" in r for r in ranges)
    pieces = dict(whole_units=units, individual_functions=singles, retail_functions=len(split),
                  text_total=units + singles + len(split), linked_data_ranges=len(ranges)-units-singles,
                  data_writes_by_origin=dict(data.pieces))
    report = data.report()
    if data.pieces["c_data"] or data.pieces["generated"]:
        report[".data"]["content"] = data.content(sections(image)[".data"][1])
    return dict(code=code, data=report, fixed=pieces, retail_input="pal")
