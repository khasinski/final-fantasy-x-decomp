"""Read group 0x11 by effect number, accounting for the demo archive's sector origin."""
import hashlib
from pathlib import Path
import struct
import tempfile
from zipfile import ZIP_DEFLATED, ZipFile

from tools.audit_overlays import BASE, decode
from tools.targets import inputs, inspect_disc

MAX_SIZE = 0x02000000 - BASE


def reference_path(key, spec):
    return inputs(key, spec)[0].parent / "group11.zip"


def read_block(stream, sector, size):
    if sector < 0 or not 0 < size <= MAX_SIZE:
        raise ValueError(f"Invalid overlay sector or length at {sector}")
    stream.seek(sector * 2048)
    block = stream.read(size)
    if len(block) != size:
        raise ValueError(f"Short overlay read at sector {sector}")
    return block


def tables(stream, records):
    def file(name, size):
        row = records["/FFXDEMO/" + name]
        if row["size"] != size:
            raise ValueError(f"Unexpected size of {name}")
        return read_block(stream, row["lba"], size)

    archive = records.get("/FFXDEMO/FFXDEMO.BIN")
    if archive:
        fat = file("CDROM.MDG", 131072)
        groups = file("CDROM.FID", 130)
        # The demo's archive starts with its executable. The FAT still
        # refers to the original disc sector of file zero.
        origin = archive["lba"] - (struct.unpack_from("<I", fat)[0] & 0x3fffff)
    else:
        meta = struct.unpack("<12I", read_block(stream, 279, 48))
        if meta[:8] != (1, 2, 279, 48, 280, 131072, 344, 130):
            raise ValueError("Unknown FFX disc table layout")
        fat = read_block(stream, 280, 131072)
        groups = read_block(stream, 344, 130)
        origin = 0
    return struct.unpack("<32768I", fat), struct.unpack("<65h", groups), origin


def effects(stream, fat, groups, origin):
    first = groups[0x11]
    last = min((n for n in groups if n > first), default=-1)
    if not 0 <= first < last < len(fat):
        raise ValueError("Invalid group 0x11 bounds")
    for idx in range(first, last):
        row = fat[idx]
        start = row & 0x3fffff
        size = ((fat[idx+1] & 0x3fffff) - start) * 2048 - (row >> 24) * 8
        if row & 0x800000 or size == 0:
            continue
        data = read_block(stream, origin + start, size)
        if row & 0x400000:
            if len(data) < 5 or struct.unpack_from("<I", data, 1)[0] > MAX_SIZE:
                raise ValueError(f"Invalid compressed size of file {idx}")
            size = struct.unpack_from("<I", data, 1)[0]
            try:
                data = decode(data, size + 1)
            except (AssertionError, IndexError, struct.error, ValueError) as exc:
                raise ValueError(f"Invalid compressed data in file {idx}") from exc
        if not 64 <= size <= MAX_SIZE or len(data) != size:
            raise ValueError(f"Invalid effect size in file {idx}")
        header = struct.unpack_from("<16I", data)
        if sum(BASE + 64 <= v < 0x02000000 and not v % 4 for v in header) < 3:
            raise ValueError(f"Missing overlay vectors in file {idx}")
        yield idx - first, data


def bundle_digest(items):
    result = hashlib.sha256()
    for number, data in items:
        result.update(struct.pack("<II", number, len(data)))
        result.update(data)
    return result.hexdigest()


def read_bundle(path):
    with ZipFile(path) as archive:
        previous = -1
        for item in archive.infolist():
            number = int(Path(item.filename).stem)
            if (not previous < number < 32768 or item.filename != f"{number}.bin"
                    or not 64 <= item.file_size <= MAX_SIZE):
                raise ValueError(f"Invalid group 0x11 entry {item.filename}")
            previous = number
            yield number, archive.read(item)


def extract(key, spec, image, expected):
    records, _ = inspect_disc(spec, image)
    path = reference_path(key, spec)
    path.parent.mkdir(parents=True, exist_ok=True)
    with image.open("rb") as stream, tempfile.TemporaryDirectory(dir=path.parent) as tmp:
        fat, groups, origin = tables(stream, records)
        if groups[0x11] != expected["first"]:
            raise ValueError("Unexpected group 0x11 start")
        output = Path(tmp) / path.name
        with ZipFile(output, "w", ZIP_DEFLATED, compresslevel=1) as archive:
            for number, data in effects(stream, fat, groups, origin):
                archive.writestr(f"{number}.bin", data)
        if bundle_digest(read_bundle(output)) != expected["sha256"]:
            raise ValueError(f"{key}: group 0x11 SHA-256 mismatch")
        if path.exists():
            if bundle_digest(read_bundle(path)) != expected["sha256"]:
                raise ValueError(f"Refusing to overwrite {path}")
        else:
            output.replace(path)
    print(f"{key}: verified {path}", flush=True)
