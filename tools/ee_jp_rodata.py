"""Read-only resources of the original Japanese release."""
from tools import ee_demo_rodata


def rodata(resolve):
    yield from ee_demo_rodata.common_resources(resolve)
    # The character viewer stores its root next to the empty string.
    yield ".rodata", resolve("g_ChrEmptyString") - 8, b"prot\0", "viewer_root"
    strings = {
        "g_SgVifResetFmt": "\x1b[7mSG:%d:VU1_RESET\x1b[m\n",
        "g_SqsBuildDateStr": "2001/06/02 (Sat)  18:15:30",
        "g_TkIopImageFileName": r"cdrom0:\IOPRP205.IMG;1",
        "g_TkIopIrxCdPathFmt": r"cdrom0:\%s.irx;1",
    }
    for kind in ("cd", "lc"):
        label = "g_MsCdrom" + kind.title() + "FndPathFmt"
        strings[label] = f"host0:/ffx/proj/battle/jp/cddata/cdrom_{kind}.fnd"
    for label, value in strings.items():
        yield ".rodata", resolve(label), value.encode("ascii") + b"\0", "messages"

    # Unreferenced strings retained adjacent to the corresponding live messages.
    for label, offset, message in (
        ("g_AtelBrokenTextFmt", 24, "TK:BROKEN:%d\n"),
        ("g_MsBtlWeaponMemLabel", 8, "notbtl"),
        ("g_ScePadVersionMismatchMsg", -40, "libpad : tPadDma Structure Invalid\n"),
    ):
        yield ".rodata", resolve(label) + offset, message.encode("ascii") + b"\0", "messages"

    # The SDK's blocking read diagnostics are aligned to eight bytes.
    addr = resolve("g_CdApplyNCmdEndMsg") + 16
    for message in (
        "sceCdStRead call read size= %d mode= %d\n",
        "sceCdStRead BLK Read cur_size= %d read_size= %d req_size= %d err 0x%x\n",
        "sceCdStRead BLK Read Ended\n",
    ):
        raw = message.encode("ascii") + b"\0"
        yield ".rodata", addr, raw, "messages"
        addr += (len(raw) + 7) & ~7
