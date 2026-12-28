"""Read-only initializers for the European previews and their shared OPM resources."""
import struct


def shop_messages():
    for shop, padding in (("IShop", ""), ("WShop", " ")):
        prefix = "g_TkMenu" + shop
        yield prefix + "PricesAddrFmt", f"TK:Ratio {padding}Data adrs:%p"
        yield prefix + "StockAddrFmt", f"TK:Shop  {padding}Data adrs:%p"
        reads = {"Prices": "ratio data", "Stock": "shop data"}
        if shop == "WShop":
            yield prefix + "WeaponsAddrFmt", "TK:Weapon List adrs:%p"
            reads["Weapons"] = "weapon list data"
        for key, title in reads.items():
            for state in ("Start", "Done"):
                yield prefix + key + state, f"TK:Read {title} {state}"
    yield "g_TkMenuWShopWeaponNameFmt", "NAME = 0x%x"
    yield "g_TkMenuWShopWeaponClearFmt", "TK:MsGetSaveWeaponClear( %d/0x%x )"
    yield "g_TkMenuWShopWeaponClearResultFmt", "TK:Result = %d"
    yield "g_TkMenuIShopIdFmt", "TK:SHOP :%d"
    yield "g_TkMenuIShopPriceFmt", "TK:PRICE:%d"
    yield "g_TkMenuIShopTerm", "TERM"
    yield "g_TkMenuIShopActivateFmt", "TK:Item shop:%d"


def save_messages():
    """Memory-card diagnostics, keyed by the suffix of each trace symbol."""
    for name, operation in (("Dir", "GetDir"), ("Open", "Open"), ("Read", "Read"), ("Close", "Close")):
        yield "Scan" + name, f"MCERR:{operation}Regist:%d"
        tag = "(CHECK)" if name == "Open" else ""
        yield "Scan" + name + "Result", f"MCERR:{operation}Result{tag}:%d"
    yield "FileSize", "SAVE FILESIZE:no = %d / orgsize = %d/ save size = %d"
    yield "BadVersion", "MCERR:ReadFileBroken:status %d"
    yield "BadSize", "MCERR:ReadFileBroken:size %d"
    yield "FileKB", "TK:FILE = %d / size = %d"
    yield "CapacityRetry", "TK:MC:GetCapacity Retry"
    yield "GetInfo", "MCERR:GetInfoRegist:%d"
    yield "CapacityDone", "TK:MC:CapacityCheckDone"
    yield "InfoResult", "MCERR:InfoResult:%d"
    yield "ScanSyncError", "MCERR:McSync not Regist"
    yield "LastResult", "TK:MC:LastCheckResult:%d"
    yield "Capacity", "CAPACITY:%d"
    yield "FileRequired", "FILESIZE:%d"
    yield "WaitOpen", "WAIT WINDOW Open"
    yield "WaitClose", "WAIT WINDOW Close"
    yield "DirName", "TK:MC:dirname = %s"
    yield "GetDir", "TK:MC:GetDir Result = %d"
    for name, step in (("Start", "START1"), ("Next", "START2"), ("Sync", "LOOP0(0)"), ("Result", "LOOP0(1)")):
        yield "Dir" + name, "TK:MC:ERR:TK_MN_SAVE_SEL_FILE_WAIT_LOOP2_" + step
    yield "CacheEntry", "TK:CACHE:Entry:%d"
    yield "WaitError", "FILE WAIT LOOP3 ERROR"
    yield "Status", "Status:%d"
    for index in range(1, 7):
        yield f"FormatCheck{index}", "FORMAT CHECK ERROR" + (str(index) if index > 1 else "")
    for name, tag in (("CheckDir", "WRITE/DIR"), ("MakeDir", "MKDIR"), ("CheckIcon", "ICON0")):
        yield name, f"MCERR:GetDirResult({tag}):%d"
    for name in ("Icon", "IconSys", "Data"):
        for action in ("Open", "Write"):
            yield action + name, f"MCERR:{action}Result({name.upper()}):%d"
    yield "ReadData", "MCERR:READResult(DATA):%d"
    yield "ReadDone", "ReadDone"
    yield "Crc", "TK:CRC:0x%x"
    yield "CrcHeader", "TK:CRC(HEAD) = 0x%x"
    yield "CrcEnd", "TK:CRC(END)  = 0x%x"
    yield "CrcCalculated", "TK:CRC(CALC) = 0x%x"
    yield "CrcError", "TK:CRCEND:ERROR"
    for name, text in (("Write", "WRITE ERROR"), ("Read", "READ ERROR"), ("ReadCrc", "READ ERROR CRC ")):
        yield name + "Error", text + "!" * 28
    yield "MemoryInfo", "TK:Save Memory Info"
    for name, field in (("List", "FileList"), ("File", "FileData"), ("Icon", "IconData"), ("IconSys", "IconSys ")):
        yield name + "Address", f"TK:\tSave{field}StartAdrs:0x%x"
    yield "InitLoadFilePos", "TK:TkInitLoadFilePos"


def startup_messages():
    yield "g_TkMsgMemset", "MEMSET"
    yield "g_TkMsgMemsetDone", "MEMSET Done"
    yield "g_TkVideoModeFmt", "TK:Now Video:%d"


def menu_messages():
    yield from startup_messages()
    yield "g_TkMenuDebugFullDaiji", "Debug:FullDaiji"
    yield "g_TkMenuDebugAddItem", "Debug:AddItem(9)"
    yield from shop_messages()
    for name, text in save_messages():
        yield "g_MenuSaveTrace" + name, text
    for name, text in {
        "SummonGrowMax": "TkMn2SummonGrowMaxCounter:%p",
        "SetSaveParamAll": "TK:Call MsSetSaveParamAll",
        "SamePlayer": "TK:Same:%d",
        "PlayerSeparator": "TK:-----------",
        "PlayerMask": "TK:\tMask  0x%x",
        "JoinedMask": "TK:\tMask2 0x%x",
        "PlayerMax": "TK:\tMAX     %d",
        "PlayerCount": "TK:\tMAX2    %d",
        "PlayerSlot": "TK:\t%d:%d",
        "MemberListError": "TK:FATAL:MemberList Error",
        "NoWindow": "TK:%s:%d:No Window",
        "DrawUsedMax": "SIZE  0x%x",
        "TutorialMode": "TO:Tutorial Mode",
        "AtelBinAddress": "TO:Atel Bin Adrs ( %p )",
        "AtelBinDone": "TO:Atel Bin Read ... OK",
        "AtelMsbAddress": "TO:Atel Msb Adrs ( %p )",
        "AtelMsbDone": "TO:Atel Msb Read ... OK",
        "ReadIcon": "TK:READ ICON",
        "MenuSeparator": "TK:----------------------------------",
        "MenuType": "TK:\tMENU TYPE:%x",
        "MenuValue": "TK:\tMENU VALUE:%x",
        "MenuRegistDone": "TK:Regist Done",
        "HelpJump": "HelpJump",
        "KeepFrameBuffer": "TK:BTLEND:KeepFrameBuffer",
        "BrushInit": "INIT Brush",
        "BrushDone": "INIT Brush Done",
        "RecoverFrameBuffer": "TK:BTLEND:RecoverFrameBuffer",
        "PauseTerm": "TK:PAUSE TERM",
    }.items():
        yield "g_TkTrace" + name, text


def common_resources(resolve, *, extra_messages=()):
    """Paths and menu message IDs shared by Japan and the previews."""
    paths = {
        "g_ChrPathFmtProt": "/ffx/proj2/chr/%s/%s/%s",
        "g_HddFormatPartitionFmt": "hdd0:%s,%s,%s,256M,PFS",
        "g_TOAlbhedSrcFileName": "albhed.c",
        "g_TOMesSrcFileName": "mes.c",
    }
    for label, value in paths.items():
        yield ".rodata", resolve(label), value.encode("ascii") + b"\0", "messages"
    yield from extra_messages
    ids = struct.pack("<4H", 0x601f, 0x6021, 0x6023, 0)
    yield ".rodata", resolve("g_TOMenuOpenTextIds"), ids, "menu_text"


def preview_resources(resolve, *, european=False):
    """Common preview paths, diagnostics and message IDs."""
    yield from common_resources(resolve, extra_messages=_preview_messages(resolve, european))


def _preview_messages(resolve, european):
    if european:
        yield ".rodata", resolve("g_TkTraceMenuCtrlFile"), b"tkmenuctrl.c\0", "messages"
    launcher = r"cdrom0:\SCE_DD\SCE_DD.ELF;1"
    yield ".rodata", resolve("g_TkDemoLauncher"), launcher.encode("ascii") + b"\0", "messages"
    messages = menu_messages() if european else startup_messages()
    for label, text in messages:
        yield ".rodata", resolve(label), text.encode("ascii") + b"\n\0", "messages"


def rodata(resolve):
    """Emit demo-specific data not provided by the PAL regions or the linker."""
    # The character viewer's root string immediately precedes the empty string.
    yield ".rodata", resolve("g_ChrEmptyString") - 8, b"prot\0", "viewer_root"
    yield from preview_resources(resolve, european=True)
