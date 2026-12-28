"""Opt-in PCSX2 smoke test for a relinked effect on a disposable PAL disc copy."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile
import time
from zipfile import ZipFile

from tools.audit_overlays import decode
from tools.overlay_disc import bundle_digest, read_bundle, tables
from tools.relink_effects import BUNDLE, FOLDER
from tools.shift_boot import emulator, sample
from tools.shift_pal import OUT
from tools.targets import REGISTRY, inspect_disc

IMAGE = "shift-2000"
EVENT = 9755
FIRE = 9120


def encode(data):
    out = bytearray(b'\x01' + struct.pack('<I', len(data)))
    at = start = 0
    while at < len(data):
        # Type 1 permits overlapping copies with an 11-bit distance.
        run = 1
        while run < 65535 and at + run < len(data) and data[at + run] == data[at]:
            run += 1
        best, distance = 2, 0
        if run < 19:
            low = max(0, at - 2048)
            while best < 18 and at + best < len(data):
                match = data.rfind(data[at:at + best + 1], low, at + best)
                if match < 0:
                    break
                distance = at - match
                best += 1
        if best == 2 and run < 5:
            at += 1
            if at - start < 125 and at < len(data):
                continue
        if at != start:
            out.append(at - start)
            out.extend(data[start:at])
        if run > best + 1 and run >= 5:
            out.extend((126, run - 4, data[at]) if run < 260 else struct.pack('<BHB', 127, run, data[at]))
            at += run
        elif distance:
            out.extend(struct.pack('>H', 0x8000 | (best - 3) << 11 | (distance - 1)))
            at += best
        start = at
    out.append(0)
    return bytes(out)


def disc_copy(original, destination, cid):
    """Replace one compressed PAL stream, keeping even the FAT untouched."""
    records, _ = inspect_disc(REGISTRY["pal"], original)
    with original.open("rb") as stream:
        fat, groups, origin = tables(stream, records)
        if groups[17] != 9044 or origin or (fat[cid] >> 22) & 3 != 1:
            raise ValueError("Unexpected PAL sector layout")
        offset = (fat[cid] & 0x3fffff) * 2048
        size = ((fat[cid+1] - fat[cid]) & 0x3fffff) * 2048 - (fat[cid] >> 24) * 8
        stream.seek(offset)
        entry = f"{cid - groups[17]}.bin"
        with ZipFile(BUNDLE) as retail:
            if decode(stream.read(size)) != retail.read(entry):
                raise ValueError(f"{cid}: original disc differs from build input")
    archive = FOLDER / f"{IMAGE}.zip"
    report = json.loads((FOLDER / "report.json").read_bytes())
    if bundle_digest(read_bundle(archive)) != report[IMAGE]["sha256"]:
        raise ValueError("Unexpected effect archive digest")
    with ZipFile(archive) as rebuilt:
        effect = rebuilt.read(entry)
    packed = encode(effect)
    if len(packed) > size or decode(packed) != effect:
        raise ValueError(f"{cid}: cannot fit verified effect into the original slot")
    if destination.exists() or destination.is_symlink():
        raise ValueError("Expected a fresh temporary path")
    subprocess.run(["cp", "-c", original, destination], check=True)
    if destination.samefile(original):
        raise ValueError("Expected an independent copy")
    with destination.open("r+b") as stream:
        stream.seek(offset)
        stream.write(packed.ljust(size, b"\0"))
        stream.seek(offset)
        if decode(stream.read(size)) != effect:
            raise ValueError("Failed to verify temporary disc")
    return effect


def observe(args, root, image, effect):
    # billboard_event_update calls AtelGetEffectFlag. Both the local
    # effect counter and the resident frame counter must advance.
    frames = []
    released = None
    jal = struct.unpack_from("<I", effect, 0xc60)[0]
    if jal != (0x0c000000 | (0x14ca50 >> 2)):
        raise ValueError("Missing relocated AtelGetEffectFlag call")
    with emulator(args, image, root) as (client, start, proc, log):
        time.sleep(4)
        while time.monotonic() - start < args.seconds and proc.poll() is None:
            time.sleep(0.5)
            frame, ptr = sample(client, 0x309f2c, 0x664614)
            if ptr == 0x1b00000:
                ins, state = sample(client, 0x1b00c60, 0x664618)
                if ins == jal and state & 255 == 5:
                    local, timeline = sample(client, 0x1b004c0, 0x1b00518)
                    frames.append([round(time.monotonic() - start, 2), frame, local, timeline])
            elif frames and ptr == 0 and frame > frames[-1][1] + 25:
                local, timeline = sample(client, 0x1b004c0, 0x1b00518)
                released = [round(time.monotonic() - start, 2), frame, local, timeline]
                break
    messages = log.read_bytes()
    if any(s in messages for s in (b"TLB Miss", b"Trap exception", b"R5900 Exception")):
        raise ValueError("EE exception during automatic event")
    if not released or len(frames) < 3 or any(frames[-1][i] <= frames[0][i] for i in (1, 2, 3)):
        raise ValueError(f"Missing event progress or release, last sample {frames[-1:]}")
    return dict(active=frames, released=released)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--bios", type=Path, required=True)
    parser.add_argument("--iso", type=Path, required=True)
    parser.add_argument("--seconds", type=int, default=300)
    parser.add_argument("--slot", type=int, default=29463)
    args = parser.parse_args()
    for path in (args.pcsx2, args.bios, args.iso):
        if not path.is_file():
            parser.error(f"Missing file: {path}")
    image = (OUT / f"{IMAGE}.packed.elf").resolve()
    linked = json.loads((FOLDER / f"{IMAGE}.exports.json").read_bytes())
    if hashlib.sha256(image.read_bytes()).hexdigest() != linked["sha256"]:
        raise ValueError("Rebuild effects for this resident image")
    cid = EVENT
    result = FOLDER / f"boot-{cid}.json"
    result.unlink(missing_ok=True)
    with tempfile.TemporaryDirectory(dir="/tmp") as work:
        root = Path(work)
        copy = root / "pal.iso"
        effect = disc_copy(args.iso, copy, cid)
        args.iso = copy
        report = observe(args, root, image, effect)
        report.update(file=cid, effect_sha256=hashlib.sha256(effect).hexdigest(),
                      elf_sha256=hashlib.sha256(image.read_bytes()).hexdigest())
    result.write_text(json.dumps(report, indent=2) + "\n")
    print(cid, report["active"][0], report["active"][-1], report["released"])


if __name__ == "__main__":
    main()
