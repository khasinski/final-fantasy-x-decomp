"""Link selected EE translation units at fixed target addresses and compare them."""
import hashlib
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import shlex
import struct
import subprocess
import sys
import tempfile

from tools.vu1asm import assemble_vsm
from tools.ffxsyms import load_applied

CC = "tools/cc/ee-gcc2.9-991111-01/bin/ee-gcc"
CROSS = "mipsel-linux-gnu-"


def elf_sections(blob):
    """ELF32 little-endian MIPS section names, virtual addresses and file bytes."""
    if len(blob) < 52 or blob[:6] != b"\x7fELF\x01\x01" or struct.unpack_from("<H", blob, 18)[0] != 8:
        raise ValueError("Expected a little-endian MIPS ELF32 image")
    offset, = struct.unpack_from("<I", blob, 32)
    stride, count, strings = struct.unpack_from("<HHH", blob, 46)
    if stride < 40 or strings >= count or offset + stride * count > len(blob):
        raise ValueError("Invalid ELF section table")
    headers = [struct.unpack_from("<10I", blob, offset + i * stride) for i in range(count)]

    def data(header):
        start, size = header[4:6]
        if start + size > len(blob):
            raise ValueError("Truncated ELF section")
        return blob[start:start + size]

    names = data(headers[strings])
    for index, h in enumerate(headers):
        if h[1] != 8:  # SHT_NOBITS has no file contents
            yield index, names[h[0]:].split(b"\0", 1)[0].decode(), h[3], data(h)


def sections(blob):
    return {name: (address, data) for _, name, address, data in elf_sections(blob)}


def elf_symbols(elf):
    parts = sections(elf)
    strings = parts[".strtab"][1]
    for off, addr, size, info, _, index in struct.iter_unpack("<IIIBBH", parts[".symtab"][1]):
        name = strings[off:strings.index(b"\0", off)].decode()
        yield name, addr, size, info, index


def compare(label, reference, address, actual, size):
    base, data = reference
    offset = address - base
    if len(actual) != size or size <= 0 or offset < 0 or offset + size > len(data):
        raise ValueError(f"{label}: invalid range at {address:#x}, expected {size} B, got {len(actual)} B")
    expected = data[offset:offset + size]
    if expected != actual:
        pos = next(i for i in range(size) if expected[i] != actual[i])
        raise ValueError(f"{label}: mismatch at {address+pos:#x}, expected {expected[pos]:02x}, got {actual[pos]:02x}")


def vu_programs(address):
    packets = [assemble_vsm(f"vu/vu1_prog{i}.vsm") for i in (1, 2)]
    result = bytearray(b"".join(packet for packet, _ in packets))
    # The first REF tag addresses the following payload. The last 48 bytes of
    # the PAL asset are alignment outside the ELF section.
    struct.pack_into("<I", result, 4, address + 16)
    return bytes(result[:-48]), sum(count for _, count in packets)


def check_vu(reference):
    address, data = reference
    result, count = vu_programs(address)
    compare(".vutext", reference, address, result, len(data))
    return count


def unit_source(unit):
    source = Path(f"src/{unit}.c")
    if unit.startswith("sdk/") and not source.is_file():
        return source.with_suffix(".S")
    return source


def unit_flags(key, unit):
    flags = ["-O2", "-G0"]
    for line in Path("config/cflags.txt").read_text().splitlines():
        words = shlex.split(line, comments=True)
        if not words:
            continue
        release, _, path = words[0].rpartition(":")
        if release and release != key:
            continue
        if path == unit or path.endswith("/") and unit.startswith(path):
            flags.extend(words[1:])
    return flags


def compile_unit(unit, obj, defines, key=None, *, data_only=False):
    flags = unit_flags(key, unit)
    if unit.startswith("sdk/newlib/") or unit == "sdk/crt0":
        command = [CC, "-c", unit_source(unit), "-o", obj]
    else:
        command = [sys.executable, "tools/ccwrap.py", CC, f"src/{unit}.c", obj,
                   "--target-literals", "-g0", "-Iinclude", "-DINCLUDE_ASM_USE_MACRO_INC=0",
                   "-DFFX_DATA_ONLY" if data_only else "-DFFX_PARTIAL_EE"]
    result = subprocess.run([*command, *flags, *["-D" + d for d in defines]], stderr=subprocess.PIPE, text=True)
    if result.returncode:
        raise ValueError(f"{unit}: compiler failed\n{result.stderr}")
    subprocess.run([CROSS + "objcopy", obj, obj], check=True)


def unit_defines(key, layout, unit):
    return ["FFX_TARGET_" + key.upper().replace("-", "_"), *layout.get("defines", [])]


def compile_units(key, layout, work, units):
    objects = {unit: work / f"u{i}.o" for i, unit in enumerate(units)}

    def compile_one(item):
        unit, obj = item
        compile_unit(unit, obj, unit_defines(key, layout, unit), key)

    with ThreadPoolExecutor(max_workers=10) as pool:
        list(pool.map(compile_one, objects.items()))
    return objects


def symbols(key, layout):
    values = {}
    if key == "pal":
        values.update({row["new"]: hex(row["addr"]) for row in load_applied() if row["kind"] == "data"})
        for path in ("symbol_addrs.txt", "undefined_funcs_auto.txt", "undefined_syms_auto.txt"):
            text = (Path("config") / path).read_text()
            values.update(re.findall(r"^(\w+)\s*=\s*(0x\w+);", text, re.M))
    values.update(layout["symbols"])
    return values


def assemble_strings(messages, addresses, work, tables=None):
    """Keep release-specific C strings at the addresses used by their callers."""
    lines = []
    placements = []
    obj = work / "strings.o"
    for i, (name, message) in enumerate(messages.items()):
        if not re.fullmatch(r"[a-zA-Z_]\w*", name, re.ASCII) or name not in addresses:
            raise ValueError(f"Invalid or unmapped string symbol {name}")
        if not isinstance(message, str) or "\0" in message:
            raise ValueError(f"Invalid C string for {name}")
        raw = message.encode("cp932") + b"\0"
        section = f".ffx_string{i}"
        lines.extend([f'.section {section},"a"', f".globl {name}", f"{name}:",
                      ".byte " + ",".join(map(str, raw))])
        placements.append((int(addresses[name], 0), len(raw), obj, ".rodata", name, section, None))
    for i, (name, labels) in enumerate((tables or {}).items()):
        if (not re.fullmatch(r"[a-zA-Z_]\w*", name, re.ASCII) or name not in addresses
                or name in messages or not labels or any(label not in messages for label in labels)):
            raise ValueError(f"Invalid string pointer table {name}")
        section = f".ffx_string_table{i}"
        lines.extend([f'.section {section},"aw"', f".globl {name}", f"{name}:",
                      ".word " + ",".join(labels)])
        placements.append((int(addresses[name], 0), 4 * len(labels), obj, ".data", name, section, None))
    subprocess.run([CROSS + "as", "-EL", "-march=r5900", "-mabi=eabi", "-G0", "-o", obj], input="\n".join(lines) + "\n",
                   text=True, check=True)
    return obj, placements


def build(key, layout, work, reference, compiled=None):
    objects = []
    placements = []
    singles = layout.get("functions", {})
    partial = {item["unit"] for item in singles.values()}
    if partial & layout["units"].keys():
        raise ValueError("A function is already covered by its whole unit")
    if compiled is None:
        compiled = compile_units(key, layout, work, [*layout["units"], *sorted(partial)])
    for unit, entry in layout["units"].items():
        obj = compiled[unit]
        parts = sections(obj.read_bytes())
        if ".ffx_omitted" in parts:
            raise ValueError(f"{unit}: incomplete object contains only the C functions")
        tables = entry.get("jump_tables", [])
        emitted = {s for s in parts if s.startswith(".rodata.cjt")}
        if emitted != {f".rodata.cjt{j}" for j in range(len(tables))}:
            raise ValueError(f"{unit}: jump tables differ from the target layout")
        objects.append(obj)
        placements.append((int(entry["start"], 0), int(entry["size"], 0), obj, ".text", unit, ".text", None))
        for j, address in enumerate(tables):
            section = f".rodata.cjt{j}"
            placements.append((int(address, 0), None, obj, section, unit, section, None))
        for field in ("rodata", "lit4", "data"):
            section = "." + field
            if bool(parts.get(section, (0, b""))[1]) != (field in entry):
                raise ValueError(f"{unit}: {section} differs from the target layout")
            if field in entry:
                placements.append((int(entry[field], 0), None, obj, section, unit, section, None))
    if singles:
        from tools.port_functions import assemble_functions
        obj, extra = assemble_functions(singles, compiled, work)
        objects.append(obj)
        placements.extend(extra)
    if not objects:
        raise ValueError("No EE units registered")
    if layout.get("rodata_strings") or layout.get("string_tables"):
        obj, extra = assemble_strings(layout.get("rodata_strings", {}), layout["symbols"], work,
                                      layout.get("string_tables"))
        objects.append(obj)
        placements.extend(extra)
    callbacks = set()
    if layout.get("callback_tables"):
        from tools.port_callbacks import assemble_tables
        obj, extra, callbacks = assemble_tables(layout["callback_tables"], work, CROSS + "as")
        objects.append(obj)
        placements.extend(extra)
    from tools.regional_data import compile_data
    data_objects, extra = compile_data(key, layout, work)
    objects.extend(data_objects)
    placements.extend(extra)
    # Use the definitions in other compiled units first. Only unresolved
    # externals are supplied by the release-specific address map.
    defs = symbols(key, layout)
    # newlib declares errno as COMMON. As in the PAL link script it needs
    # an explicit address or ld allocates storage after the last section.
    lines = [f"{name} = {addr};" if name == "errno" else f"PROVIDE({name} = {addr});"
             for name, addr in defs.items()]
    if ".reginfo" in reference:
        gp, = struct.unpack_from("<I", reference[".reginfo"][1], 20)
        lines.append(f"_gp = {gp:#x};")
    placements.sort(key=lambda item: item[0])
    lines.append("SECTIONS {")
    for i, (addr, _, obj, _, _, input_section, _) in enumerate(placements):
        # Match the explicit byte placements in the PAL link, including the
        # unaligned SJIS byte array. Never let ld shift a regional input.
        align = " SUBALIGN(1)" if input_section.startswith(".data.") else ""
        lines.append(f"  .part{i} {addr:#x} :{align} {{ {obj}({input_section}) }}")
    # Keep linker metadata outside adjacent pools with different section flags.
    lines.extend(["  .reginfo : { *(.reginfo) }",
                  "  .MIPS.abiflags : { *(.MIPS.abiflags) }", "}"])
    script = work / "units.ld"
    script.write_text("\n".join(lines) + "\n")
    elf = work / "units.elf"
    subprocess.run([CROSS + "ld", "-EL", "-T", script, "-o", elf, *objects], check=True)
    linked = sections(elf.read_bytes())
    checked = []
    end = 0
    for i, (addr, size, _, section, unit, input_section, function) in enumerate(placements):
        name = f".part{i}"
        if name not in linked or linked[name][0] != addr or addr < end:
            raise ValueError(f"{unit}: missing, shifted or overlapping {section} at {addr:#x}")
        code = linked[name][1]
        region = ".rodata" if section.startswith(".rodata.cjt") else section
        compare((function or unit) + section, reference[region], addr, code, size if size is not None else len(code))
        checked.append(dict(unit=unit, section=section, start=hex(addr), bytes=len(code)))
        if section == ".data" and input_section.startswith(".data."):
            checked[-1]["input_section"] = input_section
        if function:
            checked[-1]["function"] = function
        end = addr + len(code)
    names = subprocess.check_output([CROSS + "nm", "--defined-only", "-n", elf], text=True)
    functions = {name: "0x" + addr for addr, name in re.findall(r"^([0-9a-f]+) T (\S+)$", names, re.M)}
    if callbacks - functions.keys():
        raise ValueError(f"Uncompiled callbacks: {sorted(callbacks - functions.keys())}")
    for name, entry in singles.items():
        if int(functions.get(name, "-1"), 0) != int(entry["start"], 0):
            raise ValueError(f"{name}: missing or shifted function symbol")
    return checked, functions


def assembly_sizes(elf, functions):
    """Measure linked handwritten code separately from the other EE code."""
    names = {line.split()[0] for line in Path("config/handwritten.txt").read_text().splitlines()
             if line.strip() and not line.startswith("#")}
    for line in Path("config/extra_units.txt").read_text().splitlines():
        names.update(line.partition("#")[0].split()[2:])
    names.intersection_update(functions)
    parts = sections(elf)
    strings = parts[".strtab"][1]
    sizes = {}
    for offset, addr, size, info, _, _ in struct.iter_unpack("<IIIBBH", parts[".symtab"][1]):
        if info == 0x12:  # STB_GLOBAL, STT_FUNC
            name = strings[offset:strings.index(b"\0", offset)].decode()
            if name in names and addr == int(functions[name], 0):
                sizes[name] = size
    if names != sizes.keys() or not all(sizes.values()):
        raise ValueError("Missing linked assembly function sizes")
    return sizes


def text_objects(elf, names):
    """nm labels embedded fonts T just like functions. Retain their true ELF type."""
    parts = sections(elf)
    strings = parts[".strtab"][1]
    objects = {}
    for offset, addr, size, info, _, _ in struct.iter_unpack("<IIIBBH", parts[".symtab"][1]):
        if info == 0x11:  # STB_GLOBAL, STT_OBJECT
            name = strings[offset:strings.index(b"\0", offset)].decode()
            if name in names and addr == int(names[name], 0):
                objects[name] = names[name]
    return objects


def verify(key, blob, layout, compiled=None):
    folder = Path("build/targets") / key
    folder.mkdir(parents=True, exist_ok=True)
    report = folder / "progress.json"
    assembly_outputs = (folder / "hasm.json", folder / "ee.text.bin")
    if key != "pal":
        assembly_outputs += (folder / "image.json", folder / "ee.elf")
    if compiled is None:
        # A failed check invalidates the current build. A failed proposal
        # leaves the previously registered build intact.
        for stale in (report, folder / "units.elf", *assembly_outputs):
            stale.unlink(missing_ok=True)
    reference = sections(blob)
    from tools.ee_elf import LAYOUTS, check_layout
    from tools.targets import REGISTRY
    layout_key = REGISTRY[key].get("layout", key)
    if layout_key in LAYOUTS:
        check_layout(LAYOUTS[layout_key], blob)
    vu = check_vu(reference[".vutext"])
    with tempfile.TemporaryDirectory(dir=folder) as temp:
        checked, functions = build(key, layout, Path(temp), reference, compiled)
        elf = (Path(temp) / "units.elf").read_bytes()
        embedded = text_objects(elf, functions)
        functions = {name: addr for name, addr in functions.items() if name not in embedded}
        assembly = assembly_sizes(elf, functions)
        if compiled is not None:
            for stale in assembly_outputs:
                stale.unlink(missing_ok=True)
        (Path(temp) / "units.elf").replace(folder / "units.elf")
    units = [item for item in checked if item["section"] == ".text"]
    size = sum(item["bytes"] for item in units)
    total = len(reference[".text"][1])
    callback_bytes = sum(item["bytes"] for item in checked if item["unit"] == "callbacks")
    data_bytes = sum(item["bytes"] for item in checked
                     if item["section"] == ".data" and item["unit"] != "callbacks")
    result = dict(target=key, sha256=hashlib.sha256(blob).hexdigest(), text_bytes=total,
                  checked_callback_bytes=callback_bytes, checked_data_bytes=data_bytes,
                  checked_assembly_bytes=sum(assembly.values()), assembly_functions=sorted(assembly),
                  text_objects=embedded,
                  checked_text_bytes=size, vu1_instructions=vu, ranges=checked, functions=functions)
    report.write_text(json.dumps(result, indent=2) + "\n")
    tables = sum(item["section"].startswith(".rodata.cjt") for item in checked)
    print(f"{key}: MATCH {len(layout['units'])} EE units + {len(layout.get('functions', {}))} individual "
          f"functions ({len(functions)} global functions, {size:,}/{total:,} B .text), "
          f"{tables} jump tables, {callback_bytes:,} B callback tables, {vu:,} VU1 instructions. Partial check.", flush=True)
