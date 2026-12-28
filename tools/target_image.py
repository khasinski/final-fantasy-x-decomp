"""Build the resident EE image using linked sections and shared PAL data assets."""
import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path
import struct

from tools import ee_demo_data, ee_demo_ppp, ee_us_data
from tools.ee_elf import BASE, LAYOUTS, PAGE, pack
from tools.targets import REGISTRY, inputs
from tools.verify_target import sections, vu_programs

DATA = Path("config/ee_data")


def address(value, symbols):
    if value.startswith("0x"):
        return int(value, 16)
    if value not in symbols:
        raise ValueError(f"Unknown data anchor {value}")
    return int(symbols[value], 0)


def regions(spans, source, recipe, symbols):
    """Regions start at a target symbol and carry a PAL origin, or zero fill."""
    for name in (".data", ".rodata", ".lit4"):
        base, length = spans[name]
        origin, data = source[name]
        entries = [(address(label, symbols), int(old, 0) if old else None)
                   for label, old in recipe["regions"][name]]
        if not entries or entries[0][0] != base:
            raise ValueError(f"Missing start of {name}")
        for (start, old), (end, _) in zip(entries, entries[1:] + [(base + length, None)]):
            if start >= end or (old is not None and (old < origin or old + end - start > origin + len(data))):
                raise ValueError(f"Invalid {name} region at {start:#x}")
            yield name, start, end, old


def translate(addr, mapping):
    hits = {target + addr - start for start, end, target in mapping if start <= addr < end}
    if len(hits) != 1:
        raise ValueError(f"Missing or ambiguous PAL data address {addr:#x}")
    return hits.pop()


def pointer_sites(path):
    seen = set()
    for line in path.read_text().splitlines():
        row = line.partition("#")[0].split()
        if not row:
            continue
        location, kind, count, stride = row
        start, count, stride = int(location, 0), int(count), int(stride)
        if kind not in ("func", "data") or start % 4 or stride % 4 or stride < 4 or count < 1:
            raise ValueError(f"Invalid pointer run at {location}")
        for index in range(count):
            site = start + stride * index
            if site in seen:
                raise ValueError(f"Overlapping pointer runs at {site:#x}")
            seen.add(site)
            yield site, kind


def relocated_sites(pointers, recipe, mapping):
    """Omit only registered PAL fields whose storage is absent in this release."""
    omitted = set()
    for label, count in recipe.get("omitted_pointers", []):
        first = int(label, 0)
        if first % 4 or count < 1:
            raise ValueError(f"Invalid omitted pointer run at {label}")
        for site in range(first, first + count * 4, 4):
            if site in omitted or any(start < site + 4 and site < end for start, end, _ in mapping):
                raise ValueError(f"Overlapping omitted pointer at {site:#x}")
            omitted.add(site)
    for old_site, kind in pointers:
        if old_site in omitted:
            omitted.remove(old_site)
        else:
            yield translate(old_site, mapping), kind
    if omitted:
        raise ValueError(f"Unknown omitted PAL pointer at {min(omitted):#x}")


def linked_data(progress, linked, expected=()):
    """Consume the linker's real output for every registered initializer and jump table."""
    required = {item.address: item for item in expected}
    for i, item in enumerate(progress["ranges"]):
        name = item["section"].split(".cjt")[0]
        if name == ".text":
            continue
        addr, raw = linked.get(f".part{i}", (None, b""))
        if addr != int(item["start"], 0) or not raw or len(raw) != item["bytes"]:
            raise ValueError(f"{item['unit']}: missing or shifted {name} in linked output")
        if "input_section" in item:
            row = required.pop(addr, None)
            if (name != ".data" or row is None or row.size != len(raw)
                    or (row.unit, row.section) != (item["unit"], item["input_section"])):
                raise ValueError(f"Unexpected regional input at {addr:#x}")
            yield name, addr, raw, row.origin
        elif name == ".data" and item["unit"] == "callbacks" and expected:
            yield name, addr, raw, "callbacks"
        else:
            yield name, addr, raw
    if required:
        raise ValueError(f"Missing linked C data at {min(required):#x}")


def retail_slices(start, end, reserved):
    """Subtract sorted linked inputs, including ones across a region boundary."""
    for lo, hi in reserved:
        if lo >= end:
            break
        if start < lo:
            yield start, lo
        start = max(start, hi)
    if start < end:
        yield start, end


def assemble_data(spans, source, recipe, symbols, functions, linked, pointers, *, trace=None):
    """Only data sections from the PAL split are shared. Never import code from an ELF."""
    out = {name: bytearray(spans[name][1]) for name in (".data", ".rodata", ".lit4")}
    owned = {n: bytearray(len(buf)) for n, buf in out.items()}
    stats = Counter()

    def place(name, addr, raw, owner, *, from_pal=False):
        offset = addr - spans[name][0]
        end = offset + len(raw)
        if not raw or offset < 0 or end > len(out[name]) or any(owned[name][offset:end]):
            raise ValueError(f"{owner}: overlapping or invalid {name} at {addr:#x}")
        owned[name][offset:end] = b"\1" * len(raw)
        out[name][offset:end] = raw
        stats[owner] += len(raw)
        if trace is not None:
            trace(name, addr, len(raw), "pal_relocated" if from_pal else owner)

    # Reserve the regional inputs before copying the remaining retail ranges.
    # Keep the full translation map for pointers *to* those inputs.
    other = []
    reserved = []
    for name, addr, raw, *origin in linked:
        if origin and origin[0] in ("c_data", "generated"):
            place(name, addr, raw, origin[0])
            reserved.append((addr, addr + len(raw)))
        else:
            other.append((name, addr, raw, origin[0] if origin else "linked"))
    reserved.sort()
    mapping = []
    for name, start, end, old in regions(spans, source, recipe, symbols):
        if old is None:
            continue
        base, raw = source[name]
        mapping.append((old, old + end - start, start))
        for lo, hi in retail_slices(start, end, reserved):
            offset = lo - spans[name][0]
            src = old - base + lo - start
            out[name][offset:offset+hi-lo] = raw[src:src+hi-lo]
            if trace is not None:
                trace(name, lo, hi - lo, "pal_copy")

    for name, addr, raw, owner in other:
        place(name, addr, raw, owner)
    for label, value in recipe["settings"].items():
        place(".data", address(label, symbols), bytes([value]), "settings")
    def resolve(label):
        return address(label, symbols)

    if recipe.get("jp_initializers"):
        from tools import ee_jp_data
        for item in ee_jp_data.initializers(resolve, functions, source):
            place(*item)
    if "demo_initializers" in recipe:
        for item in ee_demo_data.initializers(resolve, functions, recipe["demo_initializers"]):
            place(*item)
        for item in ee_demo_ppp.initializers(resolve, source):
            place(*item)
    if recipe.get("us_initializers"):
        for item in ee_us_data.initializers(resolve, functions):
            place(*item)
        if recipe["us_initializers"] == "preview":
            for item in ee_us_data.preview_initializers(resolve):
                place(*item)
        elif recipe["us_initializers"] != "retail":
            raise ValueError("Invalid US initializer set")
    if "save_product" in recipe:
        product = recipe["save_product"].encode("ascii") + b"\0"
        if len(product) > 16:
            raise ValueError("Invalid save product length")
        place(".data", address("g_MenuSaveProductTestKr", symbols), product.ljust(16, b"\0"), "save_product")
    for slot, function in recipe.get("draw_handlers", {}).items():
        if function not in functions:
            raise ValueError(f"Unlinked draw handler {function}")
        addr = address("g_OppDrawHandlerTable", symbols) + 4 * int(slot)
        place(".data", addr, struct.pack("<I", int(functions[function], 0)), "func_pointers")
    if "strip_end_packet" in recipe:
        # DMA END with QWC=1, followed by a zero-loop GIF tag with EOP set.
        packet = struct.pack("<I12xI12x", (7 << 28) | 1, 1 << 15)
        place(".data", address(recipe["strip_end_packet"], symbols), packet, "strip_packet")
    for label, value in recipe["timestamps"].items():
        if len(value) != 21:
            raise ValueError(f"{label}: invalid build timestamp")
        place(".rodata", address(label, symbols), value.encode("ascii") + b"\0", "timestamps")

    bss = [(int(a, 0), int(b, 0), address(c, symbols)) for a, b, c in recipe["bss"]]
    pal_names = {int(row[1], 0): row[0] for line in Path("config/funcs.txt").read_text().splitlines()
                 if (row := line.partition("#")[0].split())}
    unused = set(recipe.get("unused_natives", []))
    for site, kind in relocated_sites(pointers, recipe, mapping):
        name = next(n for n, buf in out.items() if 0 <= site - spans[n][0] < len(buf))
        offset = site - spans[name][0]
        if site % 4 or offset + 4 > len(out[name]) or any(owned[name][offset:offset+4]):
            raise ValueError(f"Invalid or overlapping pointer at {site:#x}")
        old, = struct.unpack_from("<I", out[name], offset)
        if kind == "func":
            label = pal_names.get(old)
            if label in unused:
                if label in functions or not label.startswith("Native_"):
                    raise ValueError(f"Invalid unused native {label}")
                unused.remove(label)
                place(name, site, bytes(4), "unused_natives")
                continue
            if label not in functions:
                raise ValueError(f"Unlinked function {label} at {site:#x}")
            value = int(functions[label], 0)
        else:
            value = translate(old, mapping + bss)
        place(name, site, struct.pack("<I", value), kind + "_pointers", from_pal=True)

    if unused:
        raise ValueError(f"Missing native slots for {sorted(unused)}")
    stats["shared_and_padding"] = sum(map(len, out.values())) - sum(stats.values())
    return out, dict(stats)


def rebuild(key, folder, layout, *, trace=None):
    spans = layout.sections()
    if key == "pal":
        # The regular PAL build already links the complete load segment.
        rom = Path("build/SCES_504.90.rom").read_bytes()
        parts = {n: rom[a-BASE:a-BASE+size] for n, (a, size) in spans.items()}
        image = pack(layout, parts)
        if rom != image[PAGE:PAGE+len(rom)] or len(rom) != spans[".lit4"][0] + layout.lit4 - BASE:
            raise ValueError("Invalid PAL load segment or padding")
        return image, {}

    progress, assembly = (json.loads((folder / f"{n}.json").read_text()) for n in ("progress", "hasm"))
    for report in (progress, assembly):
        if report["target"] != key or report["sha256"] != REGISTRY[key]["elf_sha256"]:
            raise ValueError(f"{key}: stale EE report")
    text = (folder / "ee.text.bin").read_bytes()
    if assembly.get("full_text", {}).get("sha256") != hashlib.sha256(text).hexdigest():
        raise ValueError(f"{key}: missing or invalid full .text check")
    pal = REGISTRY["pal"]
    raw = inputs("pal", pal)[0].read_bytes()
    if hashlib.sha256(raw).hexdigest() != pal["elf_sha256"]:
        raise ValueError("Invalid PAL data source")
    source = {n: data for n, data in sections(raw).items() if n in (".data", ".rodata", ".lit4")}
    layout_key = REGISTRY[key].get("layout", key)
    recipe = json.loads((DATA / (layout_key + ".json")).read_text())
    symbols = json.loads(Path("config/targets", layout_key + ".json").read_text())["symbols"]
    functions = progress["functions"] | assembly["functions"]
    from tools.regional_data import plan
    expected = plan(layout_key, recipe, symbols)
    linked = linked_data(progress, sections((folder / "units.elf").read_bytes()), expected)
    parts, stats = assemble_data(spans, source, recipe, symbols, functions, linked,
                                 pointer_sites(DATA / "pal_pointers.tsv"), trace=trace)
    parts[".text"] = text
    parts[".vutext"], _ = vu_programs(spans[".vutext"][0])
    return pack(layout, parts), stats


def build_image(key):
    spec = REGISTRY[key]
    folder = Path("build/targets") / key
    folder.mkdir(parents=True, exist_ok=True)
    output, report = folder / "ee.elf", folder / "image.json"
    output.unlink(missing_ok=True)
    report.unlink(missing_ok=True)
    layout = LAYOUTS[spec.get("layout", key)]
    image, stats = rebuild(key, folder, layout)
    # The target file is used only for the final comparison.
    original = inputs(key, spec)[0].read_bytes()
    digest = hashlib.sha256(image).hexdigest()
    if image != original:
        pos = next((i for i, (a, b) in enumerate(zip(image, original)) if a != b), min(len(image), len(original)))
        raise ValueError(f"{key}: rebuilt ELF differs at file offset {pos:#x}")
    if digest != spec["elf_sha256"]:
        raise ValueError(f"{key}: unexpected ELF SHA-256")
    output.write_bytes(image)
    result = dict(target=key, sha256=digest, bytes=len(image), data_bytes=stats)
    report.write_text(json.dumps(result, indent=2) + "\n")
    print(f"{key}: MATCH complete EE ELF ({len(image):,} bytes), SHA-256 {digest}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=["pal", *[k for k, s in REGISTRY.items() if s.get("full_image")]])
    try:
        build_image(parser.parse_args().target)
    except (ValueError, OSError) as exc:
        raise SystemExit(str(exc))
