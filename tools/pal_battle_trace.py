"""Read-only PCSX2 PINE trace for the PAL disc test. No input or memory writes."""
import argparse
import json
import os
from pathlib import Path
import socket
import struct
import time

# First entry point and offset of a JAL into the resident program. See
# docs/BATTLE_EFFECTS.md for the corresponding group 0x11 effect numbers.
SPELLS = {0x1b005b0: (74, 0x5ec), 0x1b01e38: (76, 0x1eb4),
          0x1b01620: (78, 0x169c), 0x1b015e0: (80, 0x165c)}


def words(client, *addresses):
    request = b"".join(struct.pack("<BI", 2, addr) for addr in addresses)
    client.sendall(struct.pack("<I", len(request)+4) + request)
    size = 5 + len(addresses)*4
    response = client.recv(size, socket.MSG_WAITALL)
    if len(response) != size or response[:5] != struct.pack("<IB", size, 0):
        raise ValueError("Invalid PINE Read32 response")
    return struct.unpack_from(f"<{len(addresses)}I", response, 5)


def sample(client, delta):
    frame, base, vector = words(client, 0x307f2c+delta, 0x662570+delta, 0x1b00000)
    state = {"base": hex(base)}
    if base % 4 or not 0x100000 <= base <= 0x2000000 - 31*0xc50:
        return frame, state
    # MsGetChr, MsGetRamChrHP/MP and BtlChr in include/ffx/types_battle.h.
    # Record HP/MP, effect state byte and overlay pointer for occupied slots.
    offsets = (0x254, 0x290, 0x294, 0xab8, 0xc4c)
    data = words(client, *(base + i*0xc50 + off for i in range(31) for off in offsets))
    for i in range(31):
        maximum, hp, mp, status, effect = data[5*i:5*i+5]
        if maximum and maximum <= 9999999:
            state[str(i)] = [hp, mp, status >> 24, hex(effect)]
    if vector in SPELLS:
        number, offset = SPELLS[vector]
        first, call = words(client, 0x1b00000, 0x1b00000 + offset)
        if first == vector:
            state["effect"] = [number, hex(call)]
    return frame, state


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("link", choices=("control", "shift-140"))
    parser.add_argument("--slot", type=int, required=True)
    parser.add_argument("--seconds", type=float, default=120)
    args = parser.parse_args()
    sock = Path(os.environ["TMPDIR"]) / f"pcsx2.sock.{args.slot}"
    with socket.socket(socket.AF_UNIX) as client:
        client.settimeout(5)
        client.connect(str(sock))
        previous = None
        end = time.monotonic() + args.seconds
        while time.monotonic() < end:
            frame, state = sample(client, 0 if args.link == "control" else 0x100)
            if state != previous:
                print(json.dumps(dict(frame=frame, **state)), flush=True)
                previous = state
            time.sleep(0.05)


if __name__ == "__main__":
    main()
