# Portability notes

This repository builds the original PS2 executable. The code also stays readable for other compilers, so that a port to a
64-bit little-endian host can start from it. This page lists what already works, and what a port still has to replace.

## Checks

| Tool | What it shows |
|---|---|
| `tools/portcheck.py [--list] [--target T] [PATH]` | whether clang accepts each file for macOS arm64, Linux arm64 and x86-64, and Windows x86-64; `asm` counts files with EE assembly, inline or handwritten, `other` those with other errors; `--list` shows each place |
| `tools/lp64check.py [--list] [PATH]` | conversions between pointers and 32-bit integers |
| `tests/test_vu0_helpers.py` | the C versions of the VU0 helpers against the assembly |

Both tools check syntax and types only. The sections below are about code that passes and still fails on a host.

## Conventions

- `uptr` and `sptr` (`include/common.h`) are integers as wide as a pointer: 32 bits on the EE. Use them for a value that can be an address.
- `long` is 64 bits on the EE and on Linux and macOS, but 32 bits on Windows. Use `s64` and `u64`.
- A 32-bit word in a file or in a hardware packet that holds an address stays `u32`. Access it with `DISC_PTR`, `DISC_ADDR` and
  the other macros of `include/ffx/disc_ptr.h`.
- Variadic functions use `include/ffx/varargs.h`.
- VU0 and MMI code belongs in named helpers with a C version, see [VU0.md](VU0.md).
- `#if defined(_R5900) || defined(__R5900__)` selects the EE version.

## Data that is relocated in place

These structures come from the disc. The game adds the load address to their offsets and stores the result in the same 32-bit
word. A host must load them below 4 GB, keep the offsets and add the base on access, or convert them while loading.

| Area | Structures |
|---|---|
| Characters | `RelTop`, `ChrHdr`, `ChrVmRes`, `ChrVmHdr`, `ChrVmRec`, `MotionTblOld1`, `MotionTblOld2`, `ChrBoneRemap`, `ParamTbl`, `ChrNormEntry`, `ChrSlotData`, `ChrModelPart`, `ChrParamSub`, `ChrPaletteSource`, `ChrTextureImage`, `TexAnimHeader`, `CbArcHdr` |
| Effects | `Oef2Hdr` and its tables, `Oef2Texture`, `Oef2Clut`, `Oef2SoundCue`, `W10PackedResource`, `OpResHdr` |
| Particles | `PppPdt`, `FpPdtTbl`, `HeapCfg`, `T6_PrDef`, `T6_PrEnt`, `T6_LtRes`, `T6_LtGrp`, the callback, class, part and animation tables |
| Maps and menus | `GuideSrc`, `GuideGrp`, the macro dictionary (`MacroDic_Load`) |

Offsets only, never relocated: `OmdH`, `ShapeAnimation`, `OppAnmBlk`, `RcModelHdr`, `MenuSceneBank`, the `g_SaMenuData` file, the CD file tables.

## Code that depends on the EE

**Fixed memory.** Work buffers at literal addresses between `0x01D00000` and `0x01FFFFFF`, mostly in `menu/tk`, `menu/to`, `abm` and
`op/opu`, for example `SYS_TBL` at `0x01D57300`. The scratchpad at `0x70000000`. DMA, GS, GIF and timer registers from `0x10000000`.

**Address tests.** Comparisons with `0x100000`, `0x1AFFFFF`, `0x1B00000`, `0x1EFFFFF`, `0x1FFFFFF` or `0x2000000` ask whether a pointer is in
the executable, in an overlay or in main memory. The texture animation code has similar range checks.

**Packets.** DMA tags hold addresses: `OpChain10`, `OpBucket10`, `OpClutTransfer`, and `SqsStraightStreamingDataSend`, which writes one into its
buffer. A host renderer replaces these packets.

**Layouts with 4-byte pointers.**
- `mem.c` places a 16-byte header before each block, and `op_heap_init` writes block pointers at 4-byte steps.
- The `ScriptWork` event table has 4-byte entries.
- The movie work area is seen through several partial structures and raw offsets, for example `D_0030DDF0 + 0x503CC`.
- Raw offsets into structures with pointers: `t + 0x54` in `yi_180B70.c`, `p + 0x110` in `rcbgScene.c`, `+0x410` and `+0x470` into `Chr`.
- `opu_mdc_break` reads a pointer from `a8.w`.
- `op_oef2_a_set` stores native pointers in tables that came from the disc.
- VU0 assembly in the model drawers uses fixed offsets into `ModelRenderScratch`.

**Values that lose the upper half.** ATEL variables and registers (`intRegs`) are 32-bit, so a script that saves an address there cuts it.
`Ch_ModelGet*Ptr` stores 32-bit distances in `OmdH.va` and `OmdH.na`.

**Calls that only work with the EE calling convention.** `movie_157798.c` calls `MsSetCameraMatrix` with six integers, but the first parameter is a `float`.

**Handwritten assembly.** `INCLUDE_HASM` functions were assembly in the original. `portcheck.py --list` shows them as `asm function`; each needs a C version.

**GNU nested functions**, which clang does not support: five in `ke_2803C0.c`, one each in `particle_28FDD8.c` and `ppp_289808.c`.

## Suspected bugs in the original

The code keeps this behaviour because it matches the binary. A port can fix it.

| Function | Problem |
|---|---|
| `op_spr_rev_alloc` | saves the old cursor, so the next call returns the same memory; no caller found |
| `yiAssert` | uses `ap` before `va_start` |
| `read_err_disp_check` | returns no value when `g_CdReadErrDisp` is 0 |
| `SqsMusicDataSend` | its debug message reads from the wrong magic number as if it were an address |
| `Sg_IdFixupAndSet` | stores the distance instead of the new address in `base`, so a second call would relocate the data wrongly |
| `rcbgModelGetNormalsEnd` | returns the offset of the normals plus their size, without the address of the model |
| record list in `to_1691C8.c` | `g_SaMenuCurRecordOffset` receives a list index minus an address in one path, and an address in another |
