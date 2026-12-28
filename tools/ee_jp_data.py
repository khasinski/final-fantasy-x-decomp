"""Initializers specific to the original Japanese retail game."""
import struct

from tools import ee_demo_data, ee_jp_ppp, ee_jp_rodata, ee_jp_sdk, ee_jp_shapes


def initializers(resolve, functions, source):
    yield from ee_demo_data.japanese_defaults(resolve, functions, resolve("g_ChrEmptyString") - 8)
    yield from ee_jp_rodata.rodata(resolve)
    yield from ee_jp_shapes.initializers(resolve, source)
    yield from ee_jp_ppp.initializers(resolve, source)
    yield from ee_jp_sdk.initializers(resolve)

    # Size limits for the two shorter save registers in the original release.
    for slot, size in ((10, 13), (11, 12)):
        yield ".data", resolve("g_SgRegTable") + slot * 4 + 1, bytes([size]), "register_sizes"

    # The additional name entry records allow eight characters.
    extra = b"".join(struct.pack("<HH", 0x2000 + i, 8) for i in (*range(14, 24), 13))
    yield ".data", resolve("g_TkMenuNameEntryCharInfoJp") + 32, extra, "name_entry"
    yield ".data", resolve("g_MenuSaveFilePath"), b"BISLPS-25050FF0428%02d\0", "save_product"
    yield ".data", resolve("g_MenuSaveIconFileName"), b"010428%02d.ico\0", "save_product"
    yield ".data", resolve("g_MenuSaveTitleFF10Sjis"), "ＦＦ１０".encode("cp932"), "save_product"
    for table, filename in (
        ("Fat", "cdrom.mdg"), ("GroupOffsets", "cdrom.fid"),
        ("SizeTbl", "sizetbl.bin"), ("ModuleSize", "modulesize.bin"),
    ):
        path = f"host:/ffx/proj/prog/cdidx/{filename}\0"
        yield ".data", resolve(f"g_CdIdx{table}FileName"), path.encode("ascii"), "cd_index"

    # The Japanese item order includes eighteen more item IDs before the sentinel.
    suffix = struct.pack("<19H", *range(0x2070, 0x2082), 0xffff)
    yield ".data", resolve("g_TkMenuItemSortOrder") + 0xe0, suffix, "item_order"
