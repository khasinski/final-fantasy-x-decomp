# PAL initialized data pilot

This page records the pilot at `73e82f2c4`. See [the next 83 objects](PAL_C_DATA_8B.md),
[the remaining data survey and 516 more objects](PAL_C_DATA_8C.md) and
[the inventory](pal_c_data.tsv) for current placements.

The Opus interpreter in [opus_294CD8.c](../src/game/op/opus_294CD8.c)
indexes two adjacent tables. Both now come from this translation unit
in the normal and shifted PAL links. The pilot moves **1,072 bytes**.

| Symbol | PAL start | Type | Slots | Functions | Nulls | Bytes |
|---|---|---|---:|---:|---:|---:|
| `g_OpusCommandHandlerTable` | `0x373118` | `OpusCommandHandler` | 256 | 137 | 119 | 1,024 |
| `jtbl_00373518` | `0x373518` | `OpusUpdateHandler` | 12 | 10 | 2 | 48 |

## What the linker consumes

[config/c_data.tsv](../config/c_data.tsv) gives the unit one contiguous
`.data` input. The existing split logic in `configure.py` stops the first
retail fragment at `0x373118` and resumes at `0x373548`. Those eight bytes
before `g_OpuEtInitBusy` at `0x373550` stay in the second fragment.
The source ELF and the initial split remain intact. The linked split has
no second copy of the tables.
The only two globals removed from the link are the old tables'
`.NON_MATCHING` markers. Both table symbols retain their addresses.

The EE compiler kept declaration order and eight-byte alignment. Both
starts are eight bytes off a 16-byte boundary. The object has exactly
`0x430` bytes in `.data`, no extra padding and no small-data input
with `-G0`. The 147 non-null words each have an `R_MIPS_32` relocation.
Ten local targets appear as section-relative relocations with addends.
The nulls are implicit zero initializers. No undecided words were used.

The compiler rejected range designators for repeated callback addresses.
Individual indexed initializers work. Two existing EE calling conventions
need explicit casts. The empty command stub at index `0xe1` leaves the
return register untouched. Nine movement handlers return a script PC
which the update dispatcher ignores. Calls through these mismatched
prototypes rely on the EE ABI and are not portable ISO C.

## Other releases

`FFX_PARTIAL_EE` keeps these definitions out of the regional objects.
Tracing the final writes in `tools.target_image.rebuild` gives the same
breakdown for **each** of the nine other discs. The partial link supplies
632 bytes of the command table (113 functions and 45 nulls). Another
96 bytes are 24 PAL callback words resolved to regional functions.
The last category is 296 bytes copied unchanged from PAL, all 74 nulls.
The partial link supplies the entire 48-byte update table. Every release
has the same populated indices. The regional packer still reads the
original PAL ELF for its shared input.

| Target | Command table | Update table |
|---|---|---|
| intl | `0x374f98` | `0x375398` |
| usa | `0x3572e8` | `0x3576e8` |
| oct26 | `0x356c58` | `0x357058` |
| sep28 | `0x359a08` | `0x359e08` |
| eudemo, eubeta | `0x3519c8` | `0x351dc8` |
| opm | `0x35bd28` | `0x35c128` |
| jp | `0x347388` | `0x347788` |
| jp-intl | `0x372d78` | `0x373178` |

## Packed PAL accounting

The [report](progress.json) measures 2,525,596 bytes. The map extends
another 100 bytes beyond the packed section. The three counts below
exclude that tail.

| Origin | Before | Pilot |
|---|---:|---:|
| Typed C, including 1,896 bytes from newlib | 1,896 | 2,968 |
| Identified assets in the retail split | 543,008 | 543,008 |
| Unclassified retail bytes | 1,980,692 | 1,979,620 |

The asset figure is a lower bound applied to both builds. These bytes
stay in the disc-derived split. No asset contents are committed.
The remaining blob can contain other resources, scalars and padding.

* The two board models at `0x33ca20` and `0x355630` each cover
  `0x18bf8` bytes. Each `OmdH` gives a vertex offset of `0x13840`,
  `0xdf4` six-byte vertices and zero normals. The vertex end agrees with
  the normal offset.
* The encounter and effect texture packages at `0x4f8620` and `0x518d40`
  cover at least `0x20710` and `0x32a20` bytes. Following `op_oef2_set`,
  add the relocation header offset to each table 2 payload offset and
  add the corresponding `Oef2Texture.size`. Count through the furthest
  end. Neither calculation claims alignment space up to the next symbol.

## Checks

The first matching PAL build took about four minutes from the start
of the pilot. With the regional builds, effect relink, pointer audit
and full compiler evidence for the published report running in parallel,
the refreshed report was ready after about 25 minutes on this machine.
These are elapsed times for this pilot, including setup.

Run with the registered local inputs and the project's toolchain.

```sh
make shift-pal
make verify-targets
make verify-targets-hasm
make verify-targets-iop
python3 -B -m tools.pointer_audit
python3 -B -m unittest discover -s tests -p test_pal_c_data.py -v
```

The test checks object sizes, placement, relocation sites and values
against the local original. It checks all 268 slots again in each shifted
ELF. Compared with `335b14def`, the control and growth variants
(`0x100`, `0x140`, `0x2000`) have identical packed bytes for each build
pair. The extra 64 bytes in the middle experiment fit in alignment
space before the font. The tables move by `0x100`, `0x100` and
`0x2000` respectively.

The effect relink produced the same `report.json` as the baseline.
All 584 extracted effect files matched the corresponding baseline
in each of the three variants. ZIP timestamps differ.

## Suggested follow-ups

Estimates cover only the named objects. No other unit was converted.

1. `src/game/op/op_2B1720.c` — 128 bytes for `g_OpusCallbacks` at
   `0x3737a0`. The EE header asserts the size. Check the shared uses and
   interior labels at offsets 12 and 16.
2. `src/game/menu/tk/tk_summon.c` — 280 bytes for the ten `AeonStat`
   records at `0x325900`. Each has a material cost callback at offset 24.
3. `src/game/op/opp_2AC750.c` — about 180 bytes for the draw and animation
   tables (19 and 26 slots). Confirm the ends and handle the intervening
   data separately. The current whole-section placement needs a single
   contiguous range.
