#!/usr/bin/env python3
"""Identify a PS2 release and verify its registered source ranges."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
REGISTRY = json.loads((ROOT / "config/targets.json").read_text())


def resolve(name):
    key = REGISTRY[name].get("alias", name)
    return key, REGISTRY[key]


def inputs(key, spec):
    folder = Path("baserom") if key == "pal" else Path("baserom") / key
    return folder / Path(spec["elf"]).name, folder / "IOPSOUND.IRX"


def digest(path):
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def validate(spec, elf, sound):
    for kind, blob in (("elf", elf), ("sound", sound)):
        actual = hashlib.sha256(blob).hexdigest()
        if actual != spec[kind + "_sha256"]:
            raise ValueError(f"{kind} SHA-256 mismatch for {spec['title']}: {actual}")


def inspect_disc(spec, image):
    from tools.inventory_iop_vu import parse_iso9660_files

    # SCED_506.42 and the driver are identical on two different discs.
    if "iso_sha256" in spec and digest(image) != spec["iso_sha256"]:
        raise ValueError(f"Different disc image, expected {spec['title']}")
    try:
        _, entries = parse_iso9660_files(image)
    except (IndexError, struct.error, RecursionError) as error:
        raise ValueError(f"Invalid ISO9660 directory in {image}") from error
    records = {row["path"]: row for row in entries}
    blobs = []
    with image.open("rb") as f:
        for name in (spec["elf"], spec.get("sound", "IOPSOUND.IRX")):
            row = records.get("/" + name)
            if row is None:
                raise ValueError(f"{name} missing from {image}")
            if not 0 < row["size"] <= 16 * 1024 * 1024:
                raise ValueError(f"Unexpected size for {name}")
            f.seek(row["lba"] * 2048)
            blobs.append(f.read(row["size"]))
            if len(blobs[-1]) != row["size"]:
                raise ValueError(f"Truncated {name} in {image}")
            print(name, hashlib.sha256(blobs[-1]).hexdigest())
    if "elf_sha256" not in spec:
        raise ValueError("Unpinned release. Check the printed hashes before adding it to the registry.")
    validate(spec, *blobs)
    return records, blobs


def extract(key, spec, image):
    _, blobs = inspect_disc(spec, image)
    files = list(zip(inputs(key, spec), blobs))
    for path, data in files:
        if path.exists() and path.read_bytes() != data:
            raise ValueError(f"Refusing to overwrite {path}")
    for path, data in files:
        if not path.exists():
            path.parent.mkdir(parents=True, exist_ok=True)
            with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
                f.write(data)
            Path(f.name).replace(path)
        print(f"OK {path}")


def load_reference(key, spec):
    if "elf_sha256" not in spec:
        raise ValueError(f"{key} has no verified reference. Inspect its ISO with make extract-target.")
    elf, irx = inputs(key, spec)
    if not elf.is_file() or not irx.is_file():
        raise ValueError(f"Run make extract-target TARGET={key} ISO=/path/to/disc.iso first")
    data = elf.read_bytes()
    validate(spec, data, irx.read_bytes())
    return data, irx


def verify_release(key, spec, sound=False):
    data, irx = load_reference(key, spec)
    if sound:
        subprocess.run([sys.executable, "-B", "iop/verify_iopsound.py", "--reference", str(irx)], check=True)
    else:
        from tools.verify_target import verify
        layout = spec.get("layout", key)
        verify(key, data, json.loads(Path(f"config/targets/{layout}.json").read_text()))


def verify_sound_all():
    """Validate every local pair, compiling each distinct IRX only once."""
    drivers = {}
    checked = 0
    for key, spec in REGISTRY.items():
        if "elf_sha256" not in spec or not any(p.exists() for p in inputs(key, spec)):
            continue
        digest = spec["sound_sha256"]
        if digest in drivers:
            load_reference(key, spec)
            print(f"{key}: identical to the verified {drivers[digest]} driver", flush=True)
        else:
            print(f"{key}: checking IOPSOUND.IRX", flush=True)
            verify_release(key, spec, sound=True)
            drivers[digest] = key
        checked += 1
    if not checked:
        raise ValueError("No reference files found. Run make extract-target first.")
    print(f"Checked {len(drivers)} distinct sound drivers across {checked} local targets.")


def diff_release(key, spec):
    from tools.target_diff import report
    if key == "pal":
        raise ValueError("Select a non-PAL TARGET for comparison")
    data, _ = load_reference(key, spec)
    layout = spec.get("layout", key)
    return report(key, data, json.loads(Path(f"config/targets/{layout}.json").read_text()))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("list")
    sub.add_parser("verify-all")
    sub.add_parser("sound-all")
    sub.add_parser("diff-all")
    for action in ("extract", "verify", "sound", "port", "diff"):
        cmd = sub.add_parser(action)
        cmd.add_argument("target", choices=REGISTRY)
        if action == "extract":
            cmd.add_argument("image", type=Path)
        if action == "port":
            cmd.add_argument("--apply", action="store_true", help="Update the layout after a successful link check")
            cmd.add_argument("--functions", action="store_true", help="Also search inside unmatched C units")
    args = parser.parse_args()
    os.chdir(ROOT)
    if args.action == "list":
        for name in REGISTRY:
            key, spec = resolve(name)
            state = "unverified"
            if "elf_sha256" in spec:
                state = "present" if all(p.is_file() for p in inputs(key, spec)) else "missing"
            if key != name:
                state = "alias: " + key
            print(f"{name:15} {spec['elf']:17} {state:15} {spec['title']}")
        return
    if args.action == "sound-all":
        verify_sound_all()
        return
    if args.action in ("verify-all", "diff-all"):
        checked = 0
        reports = []
        for key, spec in REGISTRY.items():
            if "elf_sha256" not in spec or not any(p.exists() for p in inputs(key, spec)):
                continue
            if args.action == "diff-all":
                if key != "pal":
                    reports.append(diff_release(key, spec))
                continue
            verify_release(key, spec)
            checked += 1
        if args.action == "diff-all":
            from tools.target_diff import write_summary
            write_summary(reports)
            return
        if not checked:
            raise ValueError("No reference files found. Run make extract-target first.")
        print(f"Verified the registered EE ranges and VU1 for {checked} local targets.")
        return
    key, spec = resolve(args.target)
    if args.action == "diff":
        diff_release(key, spec)
        return
    if args.action == "port":
        from tools.port_units import port
        if key == "pal":
            raise ValueError("Select a non-PAL TARGET for porting")
        if spec.get("layout", key) != key:
            raise ValueError(f"Port the shared layout with TARGET={spec['layout']}")
        data, _ = load_reference(key, spec)
        port(key, data, Path(f"config/targets/{key}.json"), args.apply, args.functions)
        return
    if args.action == "extract":
        extract(key, spec, args.image)
        return
    verify_release(key, spec, sound=args.action == "sound")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
