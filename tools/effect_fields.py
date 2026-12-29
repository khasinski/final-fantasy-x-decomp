"""Find PAL particle callbacks by table ownership. Keep numeric hits separate."""
from collections import Counter
import gzip
import struct

from tools import overlay_targets as ov
from tools.shift_pal import OUT, PAL
from tools.status_sections import symbols

# The V6 wrappers in 09192 and 09613 call the table at 0x01B006E8.
# 09754 uses g_particle_prop_ops for the vector rather than its first row.
VECTORS = {9192: 0x6e8, 9613: 0x6e8, 9754: 0x620}
ROW = struct.Struct("<10I")  # T6_PrOps in include/ffx/types_abm.h
END = 0x57cc00 + PAL.bss


def roots(cid, entries, data):
    direct, vectors = set(), set()
    for entry in entries:
        for name, addr in entry.symbols.items():
            pos = addr - ov.BASE
            if name == "g_particle_prop_ops_tbl" or pos == VECTORS.get(cid):
                vectors.add(pos)
            elif name in ("g_particle_prop_ops", "particle_data_header") or name.startswith("g_particle_prop_ops_cfg"):
                direct.add(pos)
    if cid in VECTORS and VECTORS[cid] not in vectors:
        raise ValueError(f"{cid}: lost particle vector")
    for start in vectors:
        # V6 has up to 64 configuration slots. The arrays themselves
        # precede the vector. The addresses in the vector stay local.
        for i in range(64):
            offset = ov.word(data, start + 4*i) - ov.BASE
            if not 0x40 <= offset < start or offset % 4:
                break
            direct.add(offset)
    return direct


def callbacks(cid, entries, data, functions):
    """Walk only declared arrays, including their empty property rows."""
    sites = {}
    for start in roots(cid, entries, data):
        if start < 0x40 or start % 4 or start >= len(data):
            raise ValueError(f"{cid}: invalid particle table")
        # 09088 stores a local property name followed by callbacks and
        # five extra words. Its 25 records end before g_targets at 0x620.
        named = cid == 9088
        stride = 60 if named else ROW.size
        stop = 0x620 if named else len(data)
        for pos in range(start, stop - stride + 1, stride):
            tag, *values = ROW.unpack_from(data, pos)
            if named:
                label = tag - ov.BASE
                if not 0 <= label < len(data) or data[label:label+3] != b"ppp" or any(data[pos+40:pos+60]):
                    raise ValueError(f"{cid}: unexpected named property at {pos:#x}")
            elif tag:
                break
            if any(v and v not in functions for v in values):
                if named:
                    raise ValueError(f"{cid}: unknown named callback")
                break
            for i, addr in enumerate(values, 1):
                if addr:
                    sites[pos + 4*i] = addr
    return sites


def inventory(groups, bundle, folder):
    """Record every aligned in-range value outside compiled instructions."""
    functions = {v: n for n, v, _, info, _ in symbols((OUT / "control.elf").read_bytes())
                 if info >> 4 == 1 and info & 15 == 2}
    # Contiguous game/particle units in config/units.txt.
    particle = {v: n for v, n in functions.items() if 0x266a48 <= v < 0x2931b0}
    records, needed, counts = {}, {}, Counter()
    with gzip.open(folder / "fields.tsv.gz", "wt", compresslevel=1) as out:
        out.write("file\toffset\tregion\tvalue\tfunction\tdecision\n")
        for number, data in ov.read_bundle(bundle):
            cid = ov.FIRST_PAL + number
            sites = callbacks(cid, groups[number], data, particle)
            records[number] = sites
            counts["files_with_callbacks"] += bool(sites)
            for value in sites.values():
                needed[value] = particle[value]
            code = bytearray(len(data))
            for unit in groups[number]:
                size = len(unit.obj.text)
                code[unit.offset:unit.offset+size] = b"\1" * size
            boundary = ov.code_end(data)
            for i, (value,) in enumerate(struct.iter_unpack("<I", data)):
                if not 0x100000 <= value <= END:
                    continue
                pos = i * 4
                if code[pos]:
                    continue
                region = "resource" if pos >= boundary else "prefix"
                action = "callback" if pos in sites else "preserve"
                counts[f"{region}_{action}"] += 1
                fn = functions.get(value, "-")
                out.write(f"{cid}\t{pos:#x}\t{region}\t{value:#x}\t{fn}\t{action}\n")
    counts["targets"] = len(needed)
    return records, needed, counts
