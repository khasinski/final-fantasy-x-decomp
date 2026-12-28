"""Build and read back a local, disc-only PAL shift test. No ELF override."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

from tools.inventory_iop_vu import parse_iso9660_files
from tools.overlay_disc import effects, read_bundle, tables, bundle_digest
from tools.targets import REGISTRY, ROOT, digest

PAL_SHA256 = "fc4af9f66dbd14bbbf33d14c29e65eb3da10e85b1e514caccf57ded1d8362864"
LINK = "shift-140"
OUT = ROOT / "build/shift"
BUNDLE = OUT / "effects" / (LINK + ".zip")
ELF = REGISTRY["pal"]["elf"]


def resident():
    data = (OUT / (LINK + ".packed.elf")).read_bytes()
    link = json.loads((OUT / "links.json").read_text())[LINK]
    if hashlib.sha256(data).hexdigest() != link["sha256"]:
        raise ValueError("Unexpected resident link")
    # Keep the shift but remove even the unreachable return stub. The first
    # PT_LOAD starts at file offset 0x1000 and the insert follows crt0.
    start = 0x1000 + 0xc8
    probe = struct.pack("<II", 0x03e00008, 0x24020001) + bytes(0x140 - 8)
    if data[start:start+len(probe)] != probe:
        raise ValueError("Unexpected probe or padding")
    return data[:start] + bytes(len(probe)) + data[start+len(probe):]


def both(value):
    return struct.pack("<I", value) + struct.pack(">I", value)


def layout(path, size):
    _, entries = parse_iso9660_files(path)
    entry, = [e for e in entries if e["path"] == "/" + ELF]
    lba = entry["lba"]
    if lba != 345 or size > (2656 - lba)*2048:
        raise ValueError("Resident exceeds its PAL extent")
    with path.open("rb") as f:
        header = f.read(279*2048)
    name = (ELF + ";1").encode()
    record = header.index(name) - 33
    if (header.count(name) != 1 or header[record+2:record+18] !=
            both(lba) + both(entry["size"])):
        raise ValueError("Unexpected PAL directory record")
    return record + 10, lba*2048, entry["size"]


def unchanged(source, result, regions):
    """Compare every byte outside exact writes, including the end of each slot."""
    total = source.stat().st_size
    if result.stat().st_size != total:
        raise ValueError("Disc length changed")
    checked = 0
    pos = 0
    with source.open("rb") as a, result.open("rb") as b:
        for start, size in sorted(regions) + [(total, 0)]:
            if not pos <= start <= start + size <= total:
                raise ValueError("Overlapping or invalid disc writes")
            a.seek(pos)
            b.seek(pos)
            while pos < start:
                length = min(start-pos, 4*1024*1024)
                if a.read(length) != b.read(length):
                    raise ValueError(f"Unrelated bytes changed in [{pos},{pos+length})")
                checked += length
                pos += length
            pos += size
    return checked


def encode(encoder, kind, data):
    return subprocess.run([encoder, str(kind)], input=data, stdout=subprocess.PIPE,
                          check=True).stdout


def pack(source, result, encoder, jobs):
    elf = resident()
    directory, offset, _ = layout(source, len(elf))
    regions = []
    margins = []
    with source.open("rb") as retail, result.open("r+b") as output:
        fat, groups, origin = tables(retail, {})

        def write(start, data):
            output.seek(start)
            output.write(data)
            regions.append((start, len(data)))

        write(directory, both(len(elf)))
        write(offset, elf)

        def members():
            for n, data in read_bundle(BUNDLE):
                idx = groups[0x11] + n
                row = fat[idx]
                start = (row & 0x3fffff)*2048
                size = (fat[idx+1] & 0x3fffff)*2048 - start - (row >> 24)*8
                if row & 0xc00000 != 0x400000 or size <= 0 or origin:
                    raise ValueError(f"Invalid slot {n}")
                retail.seek(start)
                yield n, start, size, retail.read(1)[0], data

        def compress(item):
            n, start, size, kind, data = item
            block = encode(encoder, kind, data)
            if len(block) > size:
                raise ValueError(f"Effect {n} exceeds its original size by {len(block)-size}")
            return n, start, size, block

        with ThreadPoolExecutor(jobs) as pool:
            for n, start, size, block in pool.map(compress, members()):
                write(start, block)
                margins.append((size-len(block), n))

    checked = unchanged(source, result, regions)
    if layout(result, len(elf)) != (directory, offset, len(elf)):
        raise ValueError("Incorrect ISO9660 record")
    with result.open("rb") as f:
        f.seek(offset)
        if f.read(len(elf)) != elf:
            raise ValueError("ELF readback failed")
        actual = effects(f, *tables(f, {}))
        count = 0
        for found, expected in zip(actual, read_bundle(BUNDLE), strict=True):
            if found != expected:
                raise ValueError(f"Effect {expected[0]} readback failed")
            count += 1
    if count != 584:
        raise ValueError(f"Expected 584 effects, found {count}")
    return dict(effects=count, minimum_free_and_id=min(margins),
                compressed_bytes=sum(size for _, size in regions[2:]),
                unchanged_bytes_checked=checked, elf_bytes=len(elf),
                elf_sha256=hashlib.sha256(elf).hexdigest(), iso_sha256=digest(result))


def build(source, result, jobs):
    source = source.resolve(strict=True)
    result = result.absolute()
    parent = result.parent.resolve(strict=True)
    if ROOT == parent or ROOT in parent.parents:
        raise ValueError("Choose a temporary output outside the checkout")
    if result.exists() or result.is_symlink():
        raise FileExistsError(result)
    if digest(source) != PAL_SHA256:
        raise ValueError("Expected the original Europe / Australia image")
    report = json.loads((OUT / "effects/report.json").read_text())[LINK]
    if bundle_digest(read_bundle(BUNDLE)) != report["sha256"]:
        raise ValueError("Relink bundle differs from its report")
    with tempfile.TemporaryDirectory(dir=parent) as tmp:
        encoder = Path(tmp) / "encode"
        subprocess.run(["cc", "-std=c99", "-O3", ROOT / "tools/encode_effect.c",
                        "-o", encoder], check=True)
        path = Path(tmp) / "test.iso"
        shutil.copyfile(source, path)
        stats = pack(source, path, encoder, jobs)
        if digest(source) != PAL_SHA256:
            raise ValueError("Retail image changed during build")
        # Exclusive publication on the same filesystem. Never replace a file.
        result.hardlink_to(path)
    return stats


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("retail", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--jobs", default=4, type=int)
    args = parser.parse_args()
    print(json.dumps(build(args.retail, args.output, args.jobs), indent=2))
