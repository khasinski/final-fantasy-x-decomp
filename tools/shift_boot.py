"""Opt-in PCSX2 first-scene test on macOS, with a disposable profile per image."""
import argparse
from contextlib import contextmanager
import hashlib
import json
import os
from pathlib import Path
import shutil
import socket
import struct
import subprocess
import tempfile
import time

from tools.shift_pal import OUT, SHIFTS

CONFIG = """[UI]
SettingsVersion = 1
SetupWizardIncomplete = false
StartFullscreen = false
ConfirmShutdown = false
InhibitScreensaver = false
SaveStateOnShutdown = false
[Folders]
Bios = bios
MemoryCards = memcards
Logs = logs
[Filenames]
BIOS = {bios}
[EmuCore]
HostFs = false
EnablePINE = true
PINESlot = {slot}
EnableFastBoot = true
EnableCheats = false
EnablePatches = false
EnableWideScreenPatches = false
EnableNoInterlacingPatches = false
[MemoryCards]
Slot1_Enable = false
Slot2_Enable = false
[Logging]
EnableSystemConsole = false
EnableFileLogging = true
EnableTimestamps = true
EnableVerbose = true
EnableEEConsole = true
EnableIOPConsole = true
[SPU2/Output]
StandardVolume = 0
"""


def sample(client, scene, frame):
    # Two PINE Read32 requests, batched into one little-endian message.
    client.sendall(struct.pack("<IBIBI", 14, 2, scene, 2, frame))
    data = client.recv(13, socket.MSG_WAITALL)
    if len(data) != 13 or data[:5] != struct.pack("<IB", 13, 0):
        raise ValueError("Invalid PCSX2 PINE response")
    return struct.unpack_from("<II", data, 5)


def progressing(samples):
    """Require three consecutive active samples with strictly rising frame counts."""
    run = 0
    for i, (_, active, frame) in enumerate(samples):
        if active != 1:
            run = 0
        elif run and frame > samples[i-1][2]:
            run += 1
        else:
            run = 1
        if run == 3:
            return True
    return False


@contextmanager
def emulator(args, image, root):
    """Run a single override with its own profile, socket and lifetime."""
    sock = Path(os.environ["TMPDIR"]) / f"pcsx2.sock.{args.slot}"
    if sock.exists():
        raise ValueError(f"PINE slot {args.slot} is occupied")
    profile = root / "PCSX2"
    for folder in ("bios", "inis", "logs"):
        (profile / folder).mkdir(parents=True)
    for path in (args.bios, args.bios.with_suffix(".MEC"), args.bios.with_suffix(".NVM")):
        if path.is_file():
            shutil.copyfile(path, profile / "bios" / path.name)
    (profile / "inis/PCSX2.ini").write_text(CONFIG.format(bios=args.bios.name, slot=args.slot))
    log = profile / "run.log"
    command = [args.pcsx2, "-datapath", root, "-logfile", log, "-batch", "-nogui",
               "-nofullscreen", "-fastboot", "-elf", image, "--", args.iso.resolve()]
    start = time.monotonic()
    proc = subprocess.Popen(command, stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)
    try:
        with socket.socket(socket.AF_UNIX) as client:
            client.settimeout(15)
            while not sock.exists() and proc.poll() is None and time.monotonic() - start < 15:
                time.sleep(0.1)
            client.connect(str(sock))
            yield client, start, proc, log
    finally:
        if proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=7)
            except subprocess.TimeoutExpired:
                proc.kill()
                proc.wait()
    marker = f"ELF host:{image.name} with entry point at 0x00100008 is executing."
    messages = log.read_bytes()
    if marker.encode() not in messages:
        detail = [line for line in messages.splitlines() if b"ELF" in line or b"Error" in line]
        raise ValueError(f"{image.name}: PCSX2 did not confirm the requested ELF override {detail[-3:]}")


def boot(args, name, link, root):
    image = (OUT / (name + ".packed.elf")).resolve()
    if hashlib.sha256(image.read_bytes()).hexdigest() != link["sha256"]:
        raise ValueError(f"{name}: stale ELF, run make shift-pal")
    samples = []
    with emulator(args, image, root) as (client, start, proc, _):
        while time.monotonic() - start < args.seconds and proc.poll() is None:
            time.sleep(2)
            active, frame = sample(client, int(link["scene"], 0), int(link["frame"], 0))
            samples.append([round(time.monotonic() - start, 2), active, frame])
    return dict(sha256=link["sha256"], progressing=progressing(samples), samples=samples)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--bios", type=Path, required=True)
    parser.add_argument("--iso", type=Path, required=True)
    parser.add_argument("--seconds", type=int, default=32)
    parser.add_argument("--slot", type=int, default=29462)
    args = parser.parse_args()
    for path in (args.pcsx2, args.bios, args.iso):
        if not path.is_file():
            parser.error(f"Missing file: {path}")
    links = json.loads((OUT / "links.json").read_bytes())
    output = OUT / "boot.json"
    output.unlink(missing_ok=True)
    results = {}
    for name in ("control", *SHIFTS):
        with tempfile.TemporaryDirectory() as folder:
            result = boot(args, name, links[name], Path(folder))
        results[name] = result
        print(name, result["progressing"], result["samples"], flush=True)
        output.write_text(json.dumps(results, indent=2) + "\n")
    if not all(item["progressing"] for item in results.values()):
        raise SystemExit("At least one image did not reach a progressing scene")


if __name__ == "__main__":
    main()
