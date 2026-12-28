#!/usr/bin/env python3
"""List which battle commands use each effect overlay (group 11 container).

Usage: python3 -P tools/battle_effects.py <disc.iso> [--write docs/BATTLE_EFFECTS.md]

The command tables of the PAL disc give the name and two effect numbers of every command
(BattleActionData.name and .magicEffect). MsEffectFileNumber turns an effect number into a
container: number 0 is container 9044. MsGetMagicEffNum chooses between the two numbers and
replaces them for some overdrives in other languages. Only the standard library is used.
"""
import argparse
import collections
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from audit_overlays import decode  # noqa: E402

FIRST_CONTAINER = 9044
AUDIT = ROOT / "build/overlay-audit"
NOTES = ROOT / "config/battle_effect_notes.tsv"
# container of the English table -> first command ID
TABLES = ((10070, 0x3000), (10081, 0x2000), (10087, 0x4000), (10088, 0x6000))
# MsGetMagicEffNum: these overdrive kinds use other effects in these languages (FFXGetLang values)
LOCALIZED_KINDS = (0x24, 0x34, 0x44, 0x54)
LOCALIZED = {"language 2": (0x2B3, 0x2B4), "languages 0 and 3": (0x2B9, 0x2BA),
             "language 4": (0x2B7, 0x2B8), "language 5": (0x2B5, 0x2B6)}
CHARS = {0x30 + i: c for i, c in enumerate(
    "0123456789 !\"#$%&'()*+,-./:;<=>?ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_'abcdefghijklmnopqrstuvwxyz")}

Command = collections.namedtuple("Command", "id name effects owner kind")


class Disc:
    """File table of the PAL disc (see tools/audit_overlays.py)."""

    def __init__(self, path):
        self.file = path.open("rb")
        self.file.seek(280 * 2048)
        self.fat = struct.unpack("<32768I", self.file.read(0x20000))

    def read(self, index):
        entry, following = self.fat[index:index + 2]
        lba = entry & 0x3FFFFF
        size = ((following & 0x3FFFFF) - lba) * 2048 - (entry >> 24) * 8
        if entry & 0x800000 or size <= 0:
            raise ValueError(f"file {index} is absent")
        self.file.seek(lba * 2048)
        raw = self.file.read(size)
        return decode(raw) if entry & 0x400000 else raw


def text(data, offset):
    out = ""
    while data[offset]:
        out += CHARS.get(data[offset], "?")
        offset += 1
    return out.strip()


def commands(data, first_id):
    low, high, length, total, start = struct.unpack_from("<HHHHI", data, 8)
    count = high - low + 1
    if length not in (0x5C, 0x60) or total != (count * length) & 0xFFFF:
        raise ValueError("not a command table")
    for i in range(count):
        at = start + i * length
        name = text(data, start + count * length + struct.unpack_from("<H", data, at)[0])
        yield Command(first_id + low + i, name, struct.unpack_from("<HH", data, at + 0x10),
                      data[at + 0x19], data[at + 0x58])


def users(table):
    """container -> list of (command, variant)"""
    out = collections.defaultdict(list)
    for c in table:
        if not c.name or c.name == "-":
            continue
        aeon = 0 <= c.owner - 8 < 10
        second = "short" if aeon else "underwater"
        pairs = [("", c.effects)]
        if c.kind in LOCALIZED_KINDS:
            pairs += list(LOCALIZED.items())
        for where, (a, b) in pairs:
            for number, variant in ((a, ""), (b, second)):
                if number and not (variant and a == b):
                    label = ", ".join(x for x in (variant, where) if x)
                    out[FIRST_CONTAINER + number].append((c, label))
    return out


def describe(entries):
    """Group equal names: 'Fire (underwater) [0x3042]'."""
    groups = collections.OrderedDict()
    for c, label in entries:
        groups.setdefault((c.name, label), []).append(c.id)
    parts = []
    for (name, label), ids in groups.items():
        shown = " ".join(f"{i:04X}" for i in ids[:4]) + (" ..." if len(ids) > 4 else "")
        parts.append(name + (f" ({label})" if label else "") + f" `{shown}`")
    if len(parts) > 6:
        parts = parts[:6] + [f"and {len(parts) - 6} more"]
    return ", ".join(parts).replace("|", "\\|")


def notes():
    rows = (line.split("\t") for line in NOTES.read_text().splitlines() if line[:1].isdigit())
    return {int(a): b for a, b in rows}


def containers():
    found = (re.search(r"file(\d+)\.bin$", p.name) for p in AUDIT.glob("overlay-group11-file*.bin"))
    return sorted(int(m[1]) for m in found)


def report(use, extra, images):
    named = [i for i in images if i in use]
    noted = [i for i in images if i not in use and i in extra]
    out = [HEADER.format(total=len(images), named=len(named), noted=len(noted),
                         rest=len(images) - len(named) - len(noted))]
    for i in images:
        what = describe(use[i]) if i in use else f"*{extra[i]}*" if i in extra else ""
        out.append(f"| {i:05d} | {i - FIRST_CONTAINER:03X} | {what} |")
    return "\n".join(out) + "\n"


HEADER = """# Which effect is which overlay

Written by [tools/battle_effects.py](../tools/battle_effects.py); do not edit by hand.

A command record holds a name and two effect numbers (`BattleActionData.name`,
`.magicEffect`). Effect number `n` is container `9044 + n`. `MsGetMagicEffNum`
(`src/game/battle/ms_command.c`) picks the first or the second number:

- commands of aeons: the second one is a short version. It plays after the first
  use, unless a menu option turns it off
- all other commands: the second one is used under water
- four overdrive kinds have their own effects per language (`FFXGetLang` values)

Of {total} containers, {named} are used by a command. For {noted} others the text
in italics describes what the effect looks like. It comes from
[noclip.website](https://github.com/magcius/noclip.website) (MIT licence) and is
not game data. {rest} have no description. A script can also start an effect by
its number, so an empty row does not mean that the effect is unused.

The numbers after a name are command IDs. The English texts of the PAL disc are
used. Commands without a name are left out.

| Container | Effect | Used by |
|---|---|---|"""


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("iso", type=Path)
    parser.add_argument("--write", type=Path, help="write the Markdown table to this file")
    args = parser.parse_args()
    images = containers()
    if not images:
        parser.error("run tools/audit_overlays.py first")
    disc = Disc(args.iso)
    table = [c for index, first in TABLES for c in commands(disc.read(index), first)]
    result = report(users(table), notes(), images)
    if args.write:
        args.write.write_text(result)
    else:
        print(result, end="")


if __name__ == "__main__":
    main()
