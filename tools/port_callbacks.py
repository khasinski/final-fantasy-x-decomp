"""Transfer PAL callback arrays by matching linked function names across releases."""
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess

CATALOG = Path("config/pal_callbacks.json")


def is_run(names):
    return len(set(names) - {None}) >= 2 and sum(n is not None for n in names) >= 3


def templates(section, functions):
    """Split PAL .data into pointer runs and retain their internal null slots."""
    base, data = section
    names = {address: name for name, address, _ in functions}
    result = {}
    run = []
    for pos in range(0, len(data) + 1, 4):
        value = struct.unpack_from("<I", data, pos)[0] if pos + 4 <= len(data) else None
        if value in names:
            if not run:
                start = base + pos
            run.append(names[value])
        elif value == 0 and run and run[-3:] != [None] * 3:
            # AtelOperation has four optional callbacks in each record.
            run.append(None)
        else:
            while run and run[-1] is None:
                run.pop()
            if is_run(run):
                result[hex(start)] = run
            run = []
    return result


def generate_catalog():
    from tools.ffxsyms import Syms
    from tools.port_units import write_json
    from tools.targets import REGISTRY, inputs
    from tools.verify_target import sections

    spec = REGISTRY["pal"]
    path, _ = inputs("pal", spec)
    blob = path.read_bytes()
    if hashlib.sha256(blob).hexdigest() != spec["elf_sha256"]:
        raise ValueError("PAL executable hash mismatch during callback discovery")
    tables = templates(sections(blob)[".data"], Syms().funcs)
    write_json(CATALOG, tables)
    print(f"Recorded {len(tables)} PAL callback runs in {CATALOG}")


class CallbackTables:
    def __init__(self, source, reference):
        self.source = source
        self.base, self.data = reference[".data"]
        start, text = reference[".text"]
        self.positions = defaultdict(list)
        for pos in range(0, len(self.data) - 3, 4):
            addr, = struct.unpack_from("<I", self.data, pos)
            if start <= addr < start + len(text) and addr % 4 == 0:
                self.positions[addr].append(pos // 4)

    def spans(self, verified):
        """Align two known callbacks. Reject changed slots between them."""
        occupied = set(verified.values())
        for pal, table in self.source.items():
            anchors = defaultdict(list)
            for i, name in enumerate(table):
                if name in verified:
                    for j in self.positions.get(verified[name], ()):
                        anchors[j - i].append(i)
            for delta, indices in anchors.items():
                for left, right in zip(indices, indices[1:]):
                    missing = {}
                    for i in range(left + 1, right):
                        name = table[i]
                        addr, = struct.unpack_from("<I", self.data, (delta + i) * 4)
                        if name is None:
                            if addr:
                                break
                        elif (name in verified or addr in occupied or addr not in self.positions
                              or missing.setdefault(name, addr) != addr):
                            break
                    else:
                        if not missing or table[left] != table[right]:
                            yield pal, self.base + delta * 4, left, right, missing

    def hints(self, verified):
        claims = defaultdict(set)
        owners = defaultdict(set)
        for _, _, _, _, missing in self.spans(verified):
            for name, addr in missing.items():
                claims[name].add(addr)
                owners[addr].add(name)
        return {name: addr for name, addresses in claims.items() if len(addresses) == 1
                for addr in addresses if len(owners[addr]) == 1}

    def resolved(self, verified, previous=None):
        """Join adjacent verified spans from the same PAL run and displacement."""
        runs = []
        for pal, base, left, right, missing in self.spans(verified):
            if missing:
                continue
            if runs and runs[-1][:2] == (pal, base) and runs[-1][3] == left:
                left = runs.pop()[2]
            runs.append((pal, base, left, right))

        # Repeated sequences may have several PAL sources. Keep the longest
        # complete reconstruction at each location, never overlapping bytes.
        occupied = set()
        tables = {}
        for pal, base, left, right in sorted(runs, key=lambda r: r[2] - r[3]):
            names = self.source[pal][left:right+1]
            if not is_run(names):
                continue
            start = base + left * 4
            slots = range(start, start + len(names) * 4, 4)
            if occupied.isdisjoint(slots):
                tables[start] = dict(pal=pal, first=left, count=len(names))
                occupied.update(slots)
        result = {hex(start): tables[start] for start in sorted(tables)}
        if previous:
            def slots(ranges):
                return {(addr + 4*i, name) for addr, names in table_entries(ranges, self.source)
                        for i, name in enumerate(names)}

            if not slots(previous) <= slots(result):
                raise ValueError("Previously verified callback slots changed or disappeared")
        return result


def table_entries(tables, source):
    for address, item in tables.items():
        start = int(address, 0)
        first, count = item["first"], item["count"]
        table = source[item["pal"]]
        if start % 4 or first < 0 or count < 3 or first + count > len(table):
            raise ValueError(f"Invalid callback range at {address}")
        names = table[first:first+count]
        if any(n is not None and (not isinstance(n, str) or not re.fullmatch(r"[A-Za-z_]\w*", n))
               for n in names):
            raise ValueError(f"Invalid callback symbol at {address}")
        if not names[0] or not names[-1] or not is_run(names):
            raise ValueError(f"Invalid callback sequence at {address}")
        yield start, names


def assemble_tables(tables, work, assembler):
    """Rebuild each slot from a symbolic R_MIPS_32 relocation or a null word."""
    obj = work / "callbacks.o"
    lines = []
    placements = []
    callbacks = set()
    for i, (start, names) in enumerate(table_entries(tables, json.loads(CATALOG.read_bytes()))):
        section = f".callbacks{i}"
        lines.append(f'.section {section},"a",@progbits')
        lines.extend(f".word {name or 0}" for name in names)
        callbacks.update(n for n in names if n is not None)
        placements.append((start, len(names)*4, obj, ".data", "callbacks", section, None))
    subprocess.run([assembler, "-EL", "-march=r5900", "-mabi=eabi", "-G0",
                    "-no-pad-sections", "-o", obj, "-"], input="\n".join(lines)+"\n",
                   text=True, check=True)
    return obj, placements, callbacks


if __name__ == "__main__":
    generate_catalog()
