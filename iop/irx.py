"""Pack a stripped, relocatable PS2 IOP sound module from the linked driver."""
import hashlib
import struct

from iop import driver_data, driver_messages
from tools.port_units import read_object


# Uninitialized storage reserved by the linker, in .sbss and .bss order.
STORAGE = {
    0x136: (0xA8, 0x125470),
    0x20B: (0xC0, 0x125480),
    0x20D: (0xC0, 0x125480),
    0x212: (0xC4, 0x1254B0),
    0x213: (0xC4, 0x1252B0),
    0x214: (0xC4, 0x1092B0),
}

IOPMOD = 0x70000080
SECTIONS = ("", ".iopmod", ".text", ".rel.text", ".rodata", ".data", ".rel.data",
            ".sbss", ".bss", ".shstrtab", ".symtab", ".strtab")


def relocations(records):
    # The stripped IRX refers to symbol zero. Keep the assembler's order,
    # including HI16/LO16 pairs that straddle a scheduled instruction.
    return b"".join(struct.pack("<II", site, kind) for site, kind in records)


def build(version, text, objects, symbols):
    """Build the whole file. Inputs are compiled text, ordered (start, .o) pairs and data symbols."""
    sbss_size, bss_size = STORAGE[version]
    functions = {}
    records = []
    end = 0
    for start, path in objects:
        obj = read_object(path.read_bytes(), partial=True)
        if start < end or start + len(obj.text) > len(text):
            raise ValueError(f"{path}: invalid IOP object placement")
        end = start + len(obj.text)
        if functions.keys() & obj.definitions.keys():
            raise ValueError(f"{path}: duplicate IOP function")
        functions.update({name: start + off for name, off in obj.definitions.items()})
        records.extend((start + off, kind) for off, kind, _ in obj.relocations)

    entry = functions["func_015C94"]
    rel_text = relocations(records)
    rodata, module_name = driver_messages.messages(version)
    data_addr = len(text) + len(rodata)
    data, pointers = driver_data.initializers(version, data_addr, len(text) + module_name,
                                             sbss_size, functions, symbols)
    rel_data = relocations(pointers)
    sbss_addr = data_addr + len(data)
    bss_addr = (sbss_addr + sbss_size + 15) & -16
    mem_size = bss_addr + bss_size
    module = struct.pack("<6IH", data_addr + driver_data.MODULE_INFO, entry, sbss_addr + 0x7FF0,
                         len(text), len(rodata) + len(data), mem_size - sbss_addr, version)
    module += driver_messages.MODULE.encode("ascii") + b"\0"

    # ELF32 header, module and load segments, followed by the section
    # names, section headers, relocations and two stripped symbol sections.
    names = b"".join(name.encode("ascii") + b"\0" for name in SECTIONS)
    mod_off = 52 + 2 * 32
    load_off = (mod_off + len(module) + 15) & -16
    names_off = load_off + sbss_addr
    sh_off = (names_off + len(names) + 3) & -4
    rt_off = sh_off + len(SECTIONS) * 40
    rd_off = rt_off + len(rel_text)
    sym_off = rd_off + len(rel_data)
    result = bytearray(sym_off + 16 + 1)
    struct.pack_into("<16sHHIIIII6H", result, 0, b"\x7fELF\1\1\1", 0xFF80, 8, 1, entry,
                     52, sh_off, 1, 52, 32, 2, 40, len(SECTIONS), SECTIONS.index(".shstrtab"))
    struct.pack_into("<8I", result, 52, IOPMOD, mod_off, 0, 0, len(module), 0, 4, 4)
    struct.pack_into("<8I", result, 84, 1, load_off, 0, 0, sbss_addr, mem_size, 7, 16)

    def section(name, kind, flags, addr, off, align, payload, link="", info=0, entsize=0):
        name_off = names.index(name.encode("ascii") + b"\0")
        if kind == 8:  # SHT_NOBITS reserves only memory.
            size = payload
        else:
            size = len(payload)
            result[off:off+size] = payload
        struct.pack_into("<10I", result, sh_off + 40 * SECTIONS.index(name), name_off,
                         kind, flags, addr, off, size, SECTIONS.index(link), info, align, entsize)

    section(".iopmod", IOPMOD, 0, 0, mod_off, 4, module)
    section(".text", 1, 6, 0, load_off, 16, text)
    section(".rel.text", 9, 0, 0, rt_off, 4, rel_text, ".symtab", SECTIONS.index(".text"), 8)
    section(".rodata", 1, 2, len(text), load_off + len(text), 16, rodata)
    section(".data", 1, 3, data_addr, load_off + data_addr, 16, data)
    section(".rel.data", 9, 0, 0, rd_off, 4, rel_data, ".symtab", SECTIONS.index(".data"), 8)
    section(".sbss", 8, 0x10000003, sbss_addr, names_off, 8, sbss_size)
    section(".bss", 8, 3, bss_addr, names_off, 16, bss_size)
    section(".shstrtab", 3, 0, 0, names_off, 1, names)
    section(".symtab", 2, 0, 0, sym_off, 4, bytes(16), ".strtab", 1, 16)
    section(".strtab", 3, 0, 0, sym_off + 16, 1, b"\0")
    return bytes(result)


def verify(image, reference):
    if image != reference:
        at = next((i for i, (a, b) in enumerate(zip(image, reference)) if a != b),
                  min(len(image), len(reference)))
        raise ValueError(f"IOPSOUND.IRX file mismatch at {at:#x} "
                         f"({len(image)} bytes built, {len(reference)} expected)")
    print(f"MATCH: complete IOPSOUND.IRX ({len(image):,} B, sha256={hashlib.sha256(image).hexdigest()}).")
