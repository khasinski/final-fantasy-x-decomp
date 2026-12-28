"""Initializers shared by the October 26 preview and North American retail builds."""
import struct


def name_tables():
    """Encode the sparse wide-character ranges and their 256-entry inverse."""
    wide = []
    inverse = [0x44] * 256
    inverse[0] = 0
    for start, codes in (
        (0x30, range(0x30, 0x3c)),
        (0x3f, range(0x3f, 0x41)),
        (0x42, range(0x42, 0x4b)),
        (0x4d, [0x4d]),
        (0x4f, [0x4f]),
        (0x2c30, [*range(0x50, 0x6a), *range(0x70, 0x8a)]),
    ):
        wide.extend([start, len(codes), *codes])
        for offset, code in enumerate(codes):
            inverse[code] = start + offset
    wide.extend([0, 0])
    return struct.pack(f"<{len(wide)}H", *wide), struct.pack("<256H", *inverse)


MESSAGES = {
    "g_TexAnimErrorFmt": "tex anim err %d !!!",
    "g_CdShellOpenMsg": "SCECdStatShellOpen",
    "g_CdReadErrorFmt": "sceCdRead err %d",
    "g_CdEnvInitInMsg": "CdEnvInit in",
    "g_CdAssertSaFileReadInitClear": "sa_file_read_init==0",
    "g_CdStandbyStartMsg": "sceCdStandby_0",
    "g_CdStandbyInMsg": "sceCdStandby_in",
    "g_CdStandbyOutMsg": "sceCdStandby_out",
    "g_CdSyncInMsg": "sceCdSync(1) in",
    "g_CdSyncOutMsg": "sceCdSync(1) out",
    "g_CdDiskTypeCdMsg": "sceCdGetDiskType cd",
    "g_CdIndexReadInMsg": "cd idx read in",
    "g_CdIndexReadOutMsg": "cd idx read out",
    "g_CdInstallCheckInMsg": "hdd_install_check_in",
    "g_CdInstallCheckOutMsg": "hdd_install_check_out",
    "g_CdEnvInitOutMsg": "CdEnvInit out",
    "g_SaveProductCodeSlps25088": "PP.SLPS-25050.0.FF10",
}


def initializers(resolve, functions):
    wide, inverse = name_tables()
    yield ".data", resolve("g_AtelNameConvTableWide"), wide, "name_tables"
    yield ".data", resolve("g_AtelNameConvTable"), inverse, "name_tables"
    yield from hdd_title(resolve)
    for label, message in MESSAGES.items():
        yield ".rodata", resolve(label), message.encode("ascii") + b"\0", "messages"
    yield from vibration_handler(resolve, functions)


def hdd_title(resolve):
    # The twenty-byte HDD label includes the UTF-8 byte order mark before the numeral.
    title = "FINAL FANTASY \ufeffⅩ".encode("utf-8")
    yield ".data", resolve("g_HddResourcePatch20"), title + b"\0", "hdd_title"


def vibration_handler(resolve, functions):
    # The final field of ATEL native 0x1eb points to the common vibration handler.
    name = "Native_01eb_VibrateSetStreamCommon"
    if name not in functions:
        raise ValueError(f"Unlinked vibration handler {name}")
    handler = int(functions[name], 0)
    yield ".data", resolve("g_AtelNativeTableId0") + 16 * 0x1eb + 12, struct.pack("<I", handler), "func_pointers"


def battle_environment(resolve):
    yield ".data", resolve("g_MsBtlEnvFileName"), b"host0:btlenv.txt\0", "battle_settings"


def module_options(resolve):
    modules = resolve("g_TkIopModListPrimary")
    yield ".data", modules - 32, b"-o\n4".ljust(8, b"\0"), "module_options"
    yield ".data", modules - 24, b"-m\n4\n-o\n10\n-n\n10".ljust(24, b"\0"), "module_options"


def preview_initializers(resolve):
    """The preview loads its battle environment from the host and preloads an extra menu."""
    yield from battle_environment(resolve)
    menus = bytes([0, 1, 3, 4, 5, 6, 8, 10, 11, 12, 0xff])
    yield ".data", resolve("g_MsMenuTextPreloadIds"), menus, "battle_settings"
    # The last pair of start nodes directly precedes the type 2 list of pointers.
    nodes = struct.pack("<HH", 449, 450)
    yield ".data", resolve("g_AbmapStartNodeListsType2") - 8, nodes, "grid_nodes"
    yield from module_options(resolve)
    cancel = b"(op)\tdamage set (damage motion canecel)\tid(%x),en(%d)\n\0"
    yield ".rodata", resolve("g_OpuDamageSetMotionCancelFmt"), cancel, "messages"
    yield ".rodata", resolve("g_OpuDamageSetFmt"), b"(op)\tdamage set\tid(%x),en(%d)\n\0", "messages"
