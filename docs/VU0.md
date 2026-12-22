# VU0 and MMI Helpers

The game's C code uses the PS2 vector unit (VU0) and the 128-bit integer instructions (MMI) through inline assembly. The aim is
that every such statement sits in a named helper in a header, next to a comment that gives its meaning as plain math and
a C version for other compilers. A port then replaces a few headers instead of editing hundreds of functions.

## Where the helpers live

| File | Contents |
|---|---|
| `include/vu0.h` | The shared helpers. `VU0_ASM` is 1 for ee-gcc and 0 for every other compiler |
| `include/vu0_math.h` | The C versions (`vu0m_*`) and `vu0_regs`, the registers that carry values between helpers. Not used by the PS2 build |
| `include/common.h` | `SYNC`, `SYNC_P`, `SYNC_DMA`, `EI`, `DI`, `BREAK`, `VU0_STORE_VF0` |
| `include/ffx/vu0_sg.h` | Loops of the Sg model library over indexed vertices |
| `include/ffx/rc_vu0.h` | rc library: more 3- and 4-vector operations on `$vf31`/`$vf30`, one clip step |
| `include/ffx/yi_vu0.h` | yi map code: palette colour conversion, vertex list transforms |
| `include/ffx/vu0_lib.h` | The bodies of the libvu0 functions (`sceVu0MulMatrix`, `sceVu0Normalize`, ...) |
| `include/ffx/vu0_dev.h` | Control registers and data memory of the vector units, for `sceDevVu0*`, `sceDevVu1*` and `sceVu0Mem*` |
| `src/game/particle/eiProg/ppp_bmp_vu0.h`, `ppp_refract_vu0.h` | Packet builders of two particle drawers |
| `src/game/particle/ke_vu0.h` | The ribbon and the haze sprite of `ke_2803C0.c`, and the bodies of the `KeVu0*` functions |
| `src/game/op/opp_vu0.h`, `opu/opu_vu0.h`, `src/game/abm/abm_vu0.h` | Trails, lights and script animations; script commands; sphere grid |
| `src/game/op/opu/opu_mdc_break_vu0.h` | The breaking model |
| `src/game/op/op_vu0.h`, `op_light_vu0.h` | Helpers of the effect runtime: colours, random numbers, GS words, character lighting |
| `src/game/op/op_md_vu0.h`, `op_shape_vu0.h` | Model and shape drawers. The C versions of the model drawers are in `op_md_c.h`, one routine per way of sending the packets |
| `src/game/op/op_md_scratch.h` | The scratchpad block of the drawers: the EE layout, and the same members with wide pointers |
| `src/game/main/sg_c.h`, `op/op_rot_c.h`, `op/op_vector_c.h`, `sa/sa_movie_c.h`, `sa/sa_task_c.h`, `sqs/sa_lz_c.h` | C versions of functions that are handwritten assembly in the PS2 build |

A port defines `Vu0Regs vu0_regs = VU0_REGS_INIT;` and `Vu0Vec vu0_data_mem[256];` in one source file. SIMD code belongs in `vu0_math.h`.

`python3 -P tests/test_vu0_helpers.py` checks the C versions: it takes the assembly from the headers, runs it in a small
interpreter on random data and compares the result with the compiled C. Add a line to `CASES` for each new helper.
`tests/test_op_draw_vu0.py` does the same for the model and shape drawers, with loops, pointers and the DMA channels. The number
of random models per drawer is 8, `SEEDS=60` runs more. Both tests ignore lanes that the assembly fills from left-over registers.
The C drawers differ from the assembly in cases that the test does not cover: a `ONE8` packet of more than 0xF0000 bytes (the original
continues without a GIF tag), and a shape packet with no shapes (the original draws one).
A third case has not come up in the random data: a clipped polygon with no corner left, where the original goes on with stale data.

## Rules for a helper

- Prefer a `static inline` function. Use a macro if an argument is a variable tied to a hard register (an inline function copies it
  to another one), if the result has to land in the caller's own variable, or if a scratch variable is shared.
- Keep operands, their order and the clobbers of the original statement. Operand order and even the number of operands (`dst` named
  twice) change register allocation. That is why there are variants such as `_SRC_FIRST` and `_INPLACE`.
- The compiler counts statements when it pads short loops, so `vu0_normalize_step` keeps one statement per instruction.
- A sequence that only matches as one block becomes one helper.
- The register family is part of the name (`_vf4`, `_VF10`, `_VF31`), because it is the only difference between many helpers.
- `v???.xyz` followed by `sqc2` stores all four lanes. State where `w` comes from: a source, zero, or a left-over register.
- Flags come out of a pipeline: the original code reads the MAC flags five coprocessor instructions after the one that sets them, the status flags six after
  it. The test interpreter assumes these delays; they are not measured on hardware.
- `$vf0` is (0, 0, 0, 1), so `vaddw.w $vf, $vf0, $vf0w` is 2, not 1.

## Inventory

Statements with real instructions, before the pilot. Statements that only rename a symbol or pin a register are not counted.

| Meaning | src/game | overlays |
|---|---:|---:|
| Scale / multiply | 117 | 53 |
| Add, subtract | 92 | 85 |
| Multiply-add (parts of matrix products) | 48 | 14 |
| Matrix x vector, matrix x matrix | 29 | 36 |
| Length, square root, divide, normalise | 48 | 29 |
| Dot, cross | 5 | 16 |
| int <-> float | 49 | 43 |
| Load or store of vector registers only | 199 | 147 |
| Copy through a vector register | 4 | 8 |
| Move between general and vector registers | 103 | 40 |
| Min, max, abs, clip, move, rotate | 11 | 4 |
| Random numbers | 16 | 2 |
| 128-bit copy or clear (`lq`/`sq`) | 35 | 32 |
| MMI colour multiply, pack, unpack, other | 46 | 1 |
| Blocks with a loop or a branch | 43 | 22 |
| Built from instruction macros (`op_md_vu0.h` and similar) | 100 | 44 |
| COP0, sync | 6 | 1 |
| Plain MIPS (return address, constants, trapping add) | 133 | 32 |
| **Total** | **1084** | **609** |

634 of the 1084 are single instructions. Most of these are pieces of a longer operation that was converted one instruction at a time,
so the number of helpers needed is much smaller than the number of statements.

Of the 977 statements left in `src/game` after the pilot, 164 are in macros, 46 in inline functions and 767 directly in function
bodies (862 before). The last group is the remaining work. `overlays/` has 177, 81 and 351 of them.

### Helpers that do the same thing

They differ only in registers, operand order or clobbers, and share one C version:

- `a + b`, xyz: `VU0_ADD_XYZ` (`_SRC_FIRST`, `_INPLACE`, `_VF31_INPLACE`), `RC_VEC3_ADD`, `vu0_add_xyz_vf4`
- `a + b`, xyzw: `VU0_KE_ADD_XYZW`, `VU0_ADD_XYZW_VF10` (`_INPLACE`)
- `v * s`, xyz: `VU0_SCALE_XYZ` (`_VF1`, `_VF9`, `_VF31`, `_BITS_INPLACE`), `RC_VEC3_SCALE`, `VU0_KE_SCALE_XYZ`, `vu0_scale_xyz_vf4`, `vu0_scale_xyz_vf31`
- matrix product: `VU0_MUL_MATRIX`, `VU0_ABM_MUL_MATRIX` (`_SRC_FIRST`)
- copy: `MMI_COPY_VEC_A3` (`_SRC_FIRST`), `MMI_COPY_VEC_T0`, `VU0_COPY_VEC_VF31`, `VU0_KE_COPY_XYZW`, `RC_VEC4_COPY`
- square root: `VU0_SQRT`, `VU0_ABM_SQRT`, `vu0_sqrt_vf2`; length: `VU0_KE_LENGTH_XYZ`, `VU0_LENGTH_XYZ_A3`, `vu0_length_xyz_to`

The wrappers for one instruction (`VU0_OP`, `VU0_CFC2_NI`, `MMI_OP3`, ...) have no C version on purpose: a file that uses them still fails
to compile for a port, which marks it as not converted. `VU0_LQC2` and `VU0_SQC2` have one, on `vu0_regs`.

## Order for the remaining files

Pilot, done: `src/game/chr` and `src/game/main`, except `ch_1074A8.c` (two loads relative to `$gp`).
Also done: `src/game/particle`, `src/game/abm`, `src/game/op/opu` and `src/game/op/opp_*.c`.

The resident effect code `src/game/op/op_*.c` and `opus_*.c` is done, with the model drawers.
Also done: `rc`, `yi`, `sa`, `platform`, with helpers in `ffx/rc_vu0.h`, `ffx/yi_vu0.h`, `ffx/vu0_lib.h` and `ffx/vu0_dev.h`.

1. `battle/`, `tk/`, `atel/`, `menu/`: short blocks, few per function.
2. `op/opf_*.c`: `opf_2B0FC0` already has local inline functions, move them to a header.
3. `overlays/`: mostly the same operations as in `src/game`. Use the shared helpers, starting with the headers that several overlays include.
