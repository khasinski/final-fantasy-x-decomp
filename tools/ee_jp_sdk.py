"""Library versions and CDVD initial state shipped with the original Japanese release."""
import struct


# Library, first symbol following the record, revision.
LIBRARIES = (
    ("graph", "g_SceGsGParam", 2000),
    ("dma", "g_SceDmaChannelEnableTable", 2000),
    ("pad", "g_ScePadInitFlag", 2050),
    ("mc", "g_SceMcCurrentCmd", 2020),
    ("cdvd", "g_SceCdDebugLevel", 2132),
    ("ipu", "g_IpuIntraQuantMatrix", 2000),
    ("kernl", "g_SceTtyInitFlag", 2132),
)


def initializers(resolve):
    for name, anchor, revision in LIBRARIES:
        version = f"PsIIlib{name:<5}{revision:04d}".encode("ascii")
        yield ".data", resolve(anchor) - len(version), version, "sdk_versions"

    # JP groups the command semaphores before the busy flags, and has
    # one more RPC binding than PAL. Unbound and uncreated IDs are -1.
    for name in ("NCmdSema", "SCmdSema", "CallbackSema", "PowerOffHandlerState",
                 "SearchBindState", "NCmdBindState", "BindState53A570", "SCmdBindState",
                 "DiskReadyBindState", "InitBindState"):
        yield ".data", resolve("g_SceCd" + name), struct.pack("<i", -1), "cdvd"
