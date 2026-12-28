"""Reproduce the stripped PS2 EE linker output from the resident sections."""
from dataclasses import dataclass
import struct

BASE = 0x100000
PAGE = 0x1000
VU_SIZE = 0x3850


@dataclass(frozen=True)
class Layout:
    text: int
    data: int
    rodata: int
    bss: int
    dvp: int
    split_load: bool = False
    sdata: bool = False
    lit4: int = 0x48c
    external_vu_offset: int = -0x88e68

    def sections(self):
        # The linker reserves .reginfo in memory but emits it after the loads.
        data = align(BASE + self.text + 24)
        rodata = align(data + self.data)
        vu = align(rodata + self.rodata)
        return {".text": (BASE, self.text), ".data": (data, self.data),
                ".rodata": (rodata, self.rodata), ".vutext": (vu, VU_SIZE),
                ".lit4": (align(vu + VU_SIZE), self.lit4)}


def align(addr, size=128):
    return (addr + size - 1) & -size


# Lengths of the game sections and the link address of the DVP overlay table.
LAYOUTS = {
    "pal":     Layout(0x20049c, 0x26899c, 0xfe99, 0x2187e8, 0x2137210),
    "jp-intl": Layout(0x20015c, 0x26891c, 0xfe49, 0x218768, 0x21370f0),
    "intl":    Layout(0x20235c, 0x2689dc, 0xfe99, 0x2189a8, 0x2137250),
    "usa":     Layout(0x1fd55c, 0x24fa1c, 0xfba9, 0x2186a8, 0x2135870),
    "jp":      Layout(0x1f3b1c, 0x2472c8, 0xddf2, 0x20a840, 0x21349a0, external_vu_offset=-0x88da8),
    "oct26":   Layout(0x1fcedc, 0x24fa9c, 0xfbb9, 0x218668, 0x2135870, split_load=True),
    "sep28":   Layout(0x20246c, 0x24d294, 0x16cf9, 0x2095a8, 0x2135c30, split_load=True, sdata=True),
    "eudemo":  Layout(0x1fa46c, 0x24d194, 0x102c9, 0x2095a8, 0x21353b0, split_load=True, sdata=True),
    "opm":     Layout(0x2047ec, 0x24d214, 0x11ca9, 0x209528, 0x21367f0,
                      split_load=True, sdata=True, lit4=0x664),
}

# The first eight overlays describe the two VIF packets in .vutext. The last
# two refer to the external VU programs, relative to the overlay table.
# Each object starts its own group of strings with a null byte.
OVERLAYS = (
    ("0x0.28179459.8.0",         0x800, 0x0018, 0x0000, 1),
    ("unknvma.225449915.447.1",  0x4e0, 0x0820, 0x0800, 0),
    ("0x0.112749495.15.0",       0x800, 0x0d18, 0x0000, 1),
    ("unknvma.129250975.343.1",  0x800, 0x1520, 0x0800, 0),
    ("unknvma.258804895.95.2",   0x800, 0x1d28, 0x1000, 0),
    ("unknvma.16164255.146.3",   0x800, 0x2530, 0x1800, 0),
    ("unknvma.64687263.165.4",   0x800, 0x2d38, 0x2000, 0),
    ("unknvma.64687263.619.5",   0x300, 0x3540, 0x2800, 0),
    ("0x0.224275.922.0",         0x260, None, 0, 3),
    ("0x0.27203.11.0",          0x390, -0x4be0, 0, 1),
)


def file_offset(addr):
    return addr - BASE + PAGE


def pack(layout, parts):
    """Emit ELF32 headers, load segments, alignment, GP and DVP metadata."""
    spans = layout.sections()
    if parts.keys() != spans.keys() or any(len(parts[n]) != size for n, (_, size) in spans.items()):
        raise ValueError("EE sections do not match the release layout")
    lit, size = spans[".lit4"]
    vu = spans[".vutext"][0]
    end = lit + size
    small = align(end)
    sdata = b"1.1\0" + struct.pack("<I", small) + b"%d\0" if layout.sdata else b""
    sbss = align(small + len(sdata))
    sbss_size = 0x4c if layout.sdata else 0x44
    bss = align(sbss + sbss_size)
    # The original linker counts .vubss as an extra file page and starts
    # another page at .sdata. The empty BSS carries no file payload.
    small_off = file_offset(small) + (2 if sdata else 1) * PAGE
    sbss_off = small_off + sbss - small
    reg_off = sbss_off + 0x80 - sbss_size
    out = bytearray(reg_off)
    for name, (addr, size) in spans.items():
        off = file_offset(addr)
        out[off:off+size] = parts[name]
    out[small_off:small_off+len(sdata)] = sdata
    out.extend(struct.pack("<I16xI", 0xb00001fe, lit + 0x7ff0))
    strings = bytearray(b"\0.symtab\0.strtab\0.shstrtab\0")
    headers = [bytes(40)]

    def section(name, kind, flags, addr, off, size, alignment=1, link=0, stride=0):
        index = len(strings)
        if name == ".shstrtab":
            index = strings.index(b".shstrtab")
        else:
            strings.extend(name.encode("ascii") + b"\0")
        headers.append(struct.pack("<10I", index, kind, flags, addr, off, size, link, 0, alignment, stride))

    def loaded(name, flags, alignment):
        addr, size = spans[name]
        section(name, 1, flags, addr, file_offset(addr), size, alignment)

    loaded(".text", 6, 256)
    section(".reginfo", 0x70000006, 0, BASE + layout.text, reg_off, 24, 4, stride=1)
    loaded(".data", 3, 256)
    loaded(".rodata", 2, 16)
    loaded(".vutext", 6, 16)
    section(".vudata", 1, 3, lit, file_offset(lit), 0)
    section(".vubss", 8, 3, lit, file_offset(lit) + PAGE, 0)
    loaded(".lit4", 0x10000003, 4)
    if sdata:
        section(".sdata", 1, 0x10000003, small, small_off, len(sdata), 8)
    section(".sbss", 8, 0x10000003, sbss, sbss_off, sbss_size, 8)
    section(".bss", 8, 3, bss, reg_off, layout.bss, 256)

    names = bytearray()
    section(".DVP.ovlytab", 0x7ffff420, 1, layout.dvp, len(out), 12 * len(OVERLAYS), 4, len(headers)+1, 12)
    for suffix, _, src, dst, pad in OVERLAYS:
        names.extend(bytes(pad))
        if src is None:
            src = layout.external_vu_offset
        base = vu if src >= 0 else layout.dvp
        out.extend(struct.pack("<III", layout.dvp + len(names), base + src, dst))
        names.extend((".DVP.overlay.." + suffix).encode("ascii") + b"\0")
    section(".DVP.ovlystrtab", 3, 1, layout.dvp, len(out), len(names))
    out.extend(names)
    for suffix, size, src, _, _ in OVERLAYS:
        section(".DVP.overlay.." + suffix, 0x7ffff421, 5, 0, len(out), size)
        # Non-loaded placeholders. Only the final overlay has nonzero fill.
        out.extend((b"n" if suffix == OVERLAYS[-1][0] else b"\0") * size)
    section(".shstrtab", 3, 0, 0, len(out), len(strings))
    out.extend(strings)
    out.extend(bytes(-len(out) % 4))
    shoff = len(out)
    out.extend(b"".join(headers))

    # Preview builds have a second writable load. Their first load includes
    # the small data size and extends in memory through the small BSS.
    top = bss + layout.bss
    limit = (sbss + sbss_size if layout.split_load else top) + PAGE
    loads = [(PAGE, BASE, BASE, end - BASE + len(sdata), limit - BASE, 7)]
    if layout.split_load:
        loads.append((small_off, small, small, len(sdata), top - small, 6))
    loads.append((reg_off, 0, 0x2000000, 0, 0, 7))
    struct.pack_into("<16sHH5I6H", out, 0, b"\x7fELF\1\1\1", 2, 8, 1, BASE + 8, 52, shoff,
                     0x20924001, 52, 32, len(loads), 40, len(headers), len(headers)-1)
    for i, load in enumerate(loads):
        struct.pack_into("<8I", out, 52 + i * 32, 1, *load, PAGE)
    return bytes(out)


def check_layout(layout, blob):
    """Compare only the envelope. No resident code or data is credited here."""
    spans = layout.sections()
    empty = pack(layout, {name: bytes(size) for name, (_, size) in spans.items()})
    pos = 0
    for addr, size in spans.values():
        offset = file_offset(addr)
        if blob[pos:offset] != empty[pos:offset]:
            raise ValueError(f"EE headers or section padding differ before {addr:#x}")
        pos = offset + size
    if blob[pos:] != empty[pos:]:
        raise ValueError("EE small data, DVP or section metadata differ")
