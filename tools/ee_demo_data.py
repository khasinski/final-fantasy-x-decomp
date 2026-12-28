"""Initializers for the Japanese release, the demos and the September preview."""
import struct

from tools import ee_demo_rodata, ee_us_data


def tag_shapes():
    """Build the four sets of fixed Sphere Grid backgrounds in 12.4 coordinates."""
    # Left and right variants of the two anchor points. The wide versions
    # have a slightly larger height and independently rounded endpoints.
    normal = [(-16, 1376), (0, -1392), (14, -1390), (-14, 1390)]
    wide = [(-44, 2044), (-3, -2092), (-2, -2109), (-45, 2061)]
    for large in (False, True):
        for other in (False, True):
            # GS TEX0. A 512x512 PSMT8 page with two 256-entry palettes.
            cbp = 0x38f0 + 4 * other
            tex0 = (0x3200 | 8 << 14 | 19 << 20 | 9 << 26 | 9 << 30 |
                    1 << 34 | cbp << 37 | 2 << 61)
            for i, (x0, x1) in enumerate(wide if large else normal):
                if large and other and i == 1:
                    x0, x1 = -4, -2091
                bottom = i >= 2
                y0 = (-1 if bottom else -273) if large else (0 if bottom else -224)
                y1 = y0 + (290 if large else 224)
                v = 8 + 128 * bottom + 256 * other
                shape = bytearray(0x70)
                struct.pack_into("<II8xI", shape, 0, 0x346, 0x10001, 0x2000020)
                struct.pack_into("<H", shape, 14, 0x60)
                struct.pack_into("<II", shape, 32, 0x10008, 0x38)
                struct.pack_into("<Q", shape, 48, tex0)
                struct.pack_into("<8h4H", shape, 64, x0, y0, x1, y0, x0, y1, x1, y1,
                                 3080, v, 880 if bottom else 872, 112)
                struct.pack_into("<II", shape, 88, 0x80808080, 0x438044)
                struct.pack_into("<I", shape, 108, 0x50000006)
                yield bytes(shape)


def initializers(resolve, functions, variant="europe"):
    # The viewer starts at the "prot" string. OPM puts additional character
    # diagnostics between the string and the empty name used in Europe.
    if variant == "europe":
        viewer = resolve("g_ChrEmptyString") - 8
        yield from ee_demo_rodata.rodata(resolve)
    elif variant == "sep28":
        from tools import ee_sep28_rodata
        viewer = resolve("g_ChrEmptyString") - 8
        yield from ee_sep28_rodata.rodata(resolve)
    elif variant == "opm":
        from tools import ee_opm_lit4, ee_opm_rodata
        viewer = resolve("g_ChrModelVersionExpr") - 8
        yield from ee_opm_rodata.rodata(resolve)
        yield from ee_opm_lit4.initializers()
    else:
        raise ValueError(f"Unknown demo initializer set {variant}")
    yield from japanese_defaults(resolve, functions, viewer)
    yield ".data", resolve("g_MenuSaveProductSlps25050"), b"BISLPS-25050\0", "save_product"

    shapes = list(tag_shapes())
    start = resolve("g_AbmapNodeHighlightShapeSmall") + 0x70
    offsets = [start + i * len(shape) for i, shape in enumerate(shapes)]
    yield ".data", resolve("g_AbmapActiveTags"), struct.pack("<16I", *offsets), "grid_tags"
    yield ".data", start, b"".join(shapes), "grid_tags"

    # Grid type 2 reuses the same seven starting lists as type 0.
    nodes = bytearray()
    for group in ((), (335, 336), (541,), (636,), (57,), (220, 221, 222, 223), (449, 450)):
        nodes.extend(struct.pack(f"<{len(group)+1}H", *group, 0xffff))
        nodes.extend(bytes(-len(nodes) % 8))
    yield ".data", resolve("g_AbmapStartNodeListsType2") - len(nodes), nodes, "grid_nodes"


def japanese_defaults(resolve, functions, viewer):
    yield from ee_us_data.hdd_title(resolve)
    yield from ee_us_data.vibration_handler(resolve, functions)
    yield from ee_us_data.battle_environment(resolve)
    yield from ee_us_data.module_options(resolve)
    yield ".data", resolve("g_ChrViewerRoot"), struct.pack("<I", viewer), "viewer"
    yield ".data", resolve("g_HddSubPartitionSize"), b"256M\0", "hdd"
    yield ".data", resolve("g_HddProductCodeSlps25050"), b"PP.SLPS-25050.0.FF10\0", "hdd"
    handler = "Native_9000_DebugPrint"
    if handler not in functions:
        raise ValueError(f"Unlinked script handler {handler}")
    yield ".data", resolve("g_AtelNativeTableId9") + 12, struct.pack("<I", int(functions[handler], 0)), "func_pointers"
    # All eight Japanese defaults permit six characters. Page switches
    # precede the other four cursor commands in the Japanese layout.
    yield ".data", resolve("g_TkMenuNameEntryCharInfoJp"), struct.pack("<HH", 0x200d, 6) * 8, "name_entry"
    cursor = b"".join(struct.pack("<HH", 0x2000 + i, i) for i in range(6))
    yield ".data", resolve("g_TkMenuNameEntryCursorTableJp"), cursor, "name_entry"
