"""Run the original and reconstructed primitive loop in PCSX2 using a local BIOS.

Usage: python3 check.py /path/to/bios.bin [--control] [--pcsx2 /path/to/executable]
Requires the repository's ffx-decomp Docker image and PCSX2 with Unix PINE support.
--control verifies detection of one deliberately flipped packet byte.
"""
import argparse
import os
from pathlib import Path
import random
import shutil
import socket
import struct
import subprocess
import tempfile
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
REPORT = 0xB00000
HOOKS = (0x120108, 0x2B3778, 0x2B73D8, 0x2DBA28, 0x2EA328)


def receive(channel, size):
    data = bytearray()
    while len(data) < size:
        part = channel.recv(size - len(data))
        if not part:
            raise ConnectionError("PCSX2 closed the PINE connection")
        data.extend(part)
    return data


def command(channel, payload):
    channel.sendall(struct.pack("<I", len(payload) + 4) + payload)
    size, = struct.unpack("<I", receive(channel, 4))
    reply = receive(channel, size - 4)
    if not reply or reply[0]:
        raise RuntimeError("PCSX2 rejected a memory command")
    return reply[1:]


def read(channel, address, words):
    return command(channel, b"".join(struct.pack("<BI", 2, address + 4 * i) for i in range(words)))


def write(channel, address, value):
    command(channel, struct.pack("<BII", 6, address, value))


def connect(slot, deadline, process):
    directories = {Path("/tmp"), Path(tempfile.gettempdir()), Path(os.getenv("TMPDIR", "/tmp"))}
    while time.monotonic() < deadline and process.poll() is None:
        for directory in directories:
            address = directory / f"pcsx2.sock.{slot}"
            if address.exists():
                channel = socket.socket(socket.AF_UNIX)
                try:
                    channel.connect(str(address))
                except OSError:
                    channel.close()
                else:
                    channel.settimeout(4)
                    return channel
        time.sleep(0.1)
    raise RuntimeError("PCSX2 did not open its PINE socket")


def check(channel, temp, control, address, hooks, cases, control_offset):
    deadline = time.monotonic() + 40
    while True:
        try:
            if struct.unpack("<I", read(channel, REPORT + 12, 1))[0] == 0x1111:
                break
        except RuntimeError:
            # PINE starts accepting connections before the EE is powered on.
            pass
        if time.monotonic() > deadline:
            raise RuntimeError("the EE fixture did not reach its entry gate")
        time.sleep(0.1)
    original = (temp / "original.bin").read_bytes()
    if read(channel, address, len(original) // 4) != original:
        for i, (word,) in enumerate(struct.iter_unpack("<I", original)):
            write(channel, address + i * 4, word)
        if read(channel, address, len(original) // 4) != original:
            raise ValueError("the original routine differs in EE memory")
    # Some BIOS revisions skip small ELF sections. Install and verify the
    # external-call stubs before releasing either implementation.
    elf = (temp / "test.elf").read_bytes()
    phoff, = struct.unpack_from("<I", elf, 28)
    count, = struct.unpack_from("<H", elf, 44)
    for address in hooks:
        for offset in range(phoff, phoff + count * 32, 32):
            kind, filepos, vma, _, size, _, _, _ = struct.unpack_from("<8I", elf, offset)
            if kind == 1 and vma <= address and address + 8 <= vma + size:
                expected = elf[filepos + address - vma:filepos + address - vma + 8]
                for i, word in enumerate(struct.unpack("<2I", expected)):
                    write(channel, address + i * 4, word)
                if read(channel, address, 2) != expected:
                    raise RuntimeError(f"stub write failed at {address:#x}")
                break
        else:
            raise RuntimeError(f"no loadable stub at {address:#x}")
    write(channel, REPORT + 2001 * 4, int(control))
    write(channel, REPORT + 2000 * 4, 1)
    while struct.unpack("<I", read(channel, REPORT, 1))[0] != 0x600D:
        if time.monotonic() > deadline:
            case, impl, stage = struct.unpack("<3I", read(channel, REPORT + 4, 3))
            raise RuntimeError(f"case {case}, implementation {impl}, stage {stage:#x} did not finish")
        time.sleep(0.1)
    differences = [(i, offset, n) for i, (offset, n) in enumerate(
        struct.iter_unpack("<II", read(channel, REPORT + 32, cases * 2))) if n]
    expected = [(cases - 1, control_offset, 1)] if control else []
    if differences != expected:
        raise ValueError(f"unexpected fixture differences: {differences}")
    print(f"Detected the injected byte in case {cases - 1}." if control else f"{cases} paired EE executions matched.")


def run(temp, args):
    for name in ("driver.c", "entry.s", "layout.ld", "build.sh"):
        shutil.copyfile(HERE / name, temp / name)
    shutil.copyfile(HERE.parent / "func_002CBCC0_dispatch.c", temp / "trial.c")
    rom = (ROOT / "baserom/SCES_504.90").read_bytes()
    for name, addr, size in (("original", 0x2CBCC0, 0x18CC), ("table", 0x575F20, 32)):
        offset = addr - 0xFF000
        (temp / f"{name}.bin").write_bytes(rom[offset:offset + size])
    compile_and_run(temp, args, 0x2CBCC0, HOOKS, 576, 0x4AB)


def compile_and_run(temp, args, address, hooks, cases, control_offset):
    subprocess.run(["docker", "run", "--rm", "-v", f"{ROOT}:/work:ro", "-v", f"{temp}:/tmp/job",
                    "ffx-decomp", "bash", "/tmp/job/build.sh"], check=True)
    data = temp / "emudata"
    config = data / "PCSX2"
    (config / "inis").mkdir(parents=True)
    (config / "bios").mkdir()
    shutil.copyfile(args.bios, config / "bios/bios.bin")
    slot = random.SystemRandom().randrange(30000, 64000)
    (config / "inis/PCSX2.ini").write_text(
        "[UI]\nSettingsVersion = 1\nSetupWizardIncomplete = false\nConfirmShutdown = false\n"
        "[Filenames]\nBIOS = bios.bin\n[EmuCore]\nEnablePINE = true\n"
        f"PINESlot = {slot}\n[EmuCore/GS]\nRenderer = 11\n")
    with (temp / "pcsx2.log").open("w") as log:
        process = subprocess.Popen([str(args.pcsx2), "-datapath", str(data), "-nogui", "-unlimited",
                                    str(temp / "test.elf")], stdout=log, stderr=log)
        try:
            with connect(slot, time.monotonic() + 40, process) as channel:
                check(channel, temp, args.control, address, hooks, cases, control_offset)
        finally:
            if process.poll() is None:
                process.terminate()
                try:
                    process.wait(timeout=5)
                except subprocess.TimeoutExpired:
                    process.kill()
                    process.wait()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--pcsx2", type=Path, default=Path("/Applications/PCSX2.app/Contents/MacOS/PCSX2"))
    parser.add_argument("--control", action="store_true")
    with tempfile.TemporaryDirectory(prefix="ffx-geometry-") as directory:
        run(Path(directory).resolve(), parser.parse_args())
