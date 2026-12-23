# Portability notes

This repository builds the original PS2 executable. The code also stays readable for other compilers, so that a port to a
64-bit little-endian host can start from it. This page lists what already works, and what a port still has to replace.

## Checks

| Tool | What it shows |
|---|---|
| `tools/portcheck.py [--list] [--target T] [PATH]` | whether clang accepts each file for macOS arm64, Linux arm64 and x86-64, and Windows x86-64; `asm` counts files with EE assembly, inline or handwritten, `other` those with other errors; `--list` shows each place |
| `tools/lp64check.py [--list] [PATH]` | conversions between pointers and 32-bit integers |
| `tests/test_vu0_helpers.py` | the C versions of the VU0 helpers against the assembly |
| `tests/test_handwritten.py` | the C versions of the handwritten functions against the original; needs `asm/` from `make split` |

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
- `P1MdSpr`, `P1MdSprTex`, `P1MdSprExt` (`overlays/p1_md_vu0.h`) and `ModelRenderScratch` describe the same scratchpad block. Their
  layouts differ once pointers have 8 bytes, so the p1 model renderers need one common type.
- Overlay code that steps through structures by a constant, such as `idx * 0x30`, `<< 8` or `* 0x150`, is wrong if the structure has pointers.

**Overlay addresses.** `ovl_09246_24f8.c` and `ovl_09317_32e0.c` build addresses from `0x01B00000` plus an offset. A host needs symbols.
All battle overlays load at that address, and many define functions with the same name, so each one needs its own scope.

**Values that lose the upper half.** ATEL variables and registers (`intRegs`) are 32-bit, so a script that saves an address there cuts it.
`Ch_ModelGet*Ptr` stores 32-bit distances in `OmdH.va` and `OmdH.na`.

**Calls that only work with the EE calling convention.** `movie_157798.c` calls `MsSetCameraMatrix` with six integers, but the first parameter is a `float`.

**Handwritten assembly.** `INCLUDE_HASM` functions were assembly in the original. Those of `src/game` have a C version in the `#else` branch
next to the include, or in a header `*_c.h` beside the file. `portcheck.py --list` shows a function without one as `asm function`.
The task switch and the printf hook need the host, see below.

**GNU nested functions**, which clang does not support: five in `ke_2803C0.c`, one each in `particle_28FDD8.c` and `ppp_289808.c`.

## Host hooks

`include/ffx/host_hooks.h` declares what a port has to supply for assembly that has no portable C version.

**Tasks.** Loader and movie code runs in cooperative tasks: `task_create_asm` fills a slot, `task_run_asm` runs each task whose delay is over
until it calls `task_wait(n)` or returns. The original saves all callee-saved and FPU registers with `$sp`, `$gp` and `$ra` in the slot,
loads those of the other side, and jumps. `func_00171090` is the return address of a new task and frees its slot.
In C the slots, delays and priorities work as before (`src/game/sa/sa_task_c.h`), and the host only switches:

| Hook | Must do |
|---|---|
| `saHostTaskStart(task)` | create a suspended coroutine with the body `saTaskBody(task)`; replace one that the slot still has |
| `saHostTaskResume(task)` | run it until it yields or its body returns |
| `saHostTaskYield(task)` | called inside the task: go back to `saHostTaskResume`, return at the next resume |

Fibers, `ucontext`, or threads that hand over to each other are enough. Only one task may run at a time. The 0x1000 bytes of stack
in `SaTask` are for the EE; give a coroutine 256 KB or more, because `func_00171530`, which ran its callback on a larger stack
(up to 0x10000 bytes), is a plain call in C.

**printf.** `printf_hook_set` overwrites the first two instructions of the SDK's `printf` (`func_002EF240`) with a jump to the hook and
moves the originals to `func_001715C0`. In C it sets `g_SaPrintfHook`. The port's `func_002EF240` has to forward to that function if it
is set, and `saHostPrint(text)` prints without the hook.

**VU1.** `func_00123C40` waits for VU1 and then writes FBRST. In C both registers are dummies (`ffx/vu0_dev.h`), so it does nothing.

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
| `opu_vran` | with flag 0x800 it never returns if y or z is not selected: two branches go back to themselves. The C version skips the component |
| `opu_vran` | seeds the random generator from z instead of w, so the next command starts with the number that w got |
| `opu_v_256` | the factors of vectors 0 and 1 are 0x100000, but the multiplication reads only the low halfword, which is 0 |
| `SaMovPackDecodedToU8` | packs twice the size of a macroblock; the rest overwrites the first reference block |
| `task_create_asm` | stops in an endless loop if no slot is free. The C version traps |
| overlay 09235 | passes the character number `g_RcefMainCaster` to `rcefBindEffDrawOff` and `rcefBindEffDrawOn`, which take a `Chr *` |
| `MsScaleAboutPoint` | without a centre it uses a left-over VU register; the only caller passes a centre |
