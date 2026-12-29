# PAL resident pointer audit

The [bridge failure](PAL_DISC.md#the-bridge-crash-and-its-owner) was
reproducible at link time. The same search found two more missing function
boundaries. Both references already moved correctly. **No further pointer
fix was needed in the 8,132 unchanged words** of the PAL +256 experiment.

| Storage | Proven pointers left behind | Scalars or encoded data | Undecided |
| --- | ---: | ---: | ---: |
| `.data` | 0 | 7,656 | 0 |
| `.rodata` | 0 | 390 | 0 |
| `.vutext` | 0 | 86 | 0 |
| Total | 0 | 8,132 | 0 |

The undecided list is empty for this inventory. The unit is a storage
site. There are 1,712 distinct values. The separate 9,527 words already
moving in the growth link are outside these counts. This pass covers
aligned, unchanged words in the moving address interval. It excludes
high-bit address aliases, pointers built by instructions, runtime writes
and unaligned encodings. It cannot certify every path in the game.

## Reproduce

Use the usual extracted local inputs and the build container. The second
and third commands supply the function maps for the comparisons.

```sh
make shift-effects
make verify-targets
make verify-targets-hasm
make verify-targets-iop
python3 -B -m tools.pointer_audit
python3 -B -m unittest discover -s tests -p 'test_pointer_audit.py'
python3 -B -m tools.disc_addresses "$iso"
```

[The audit](../tools/pointer_audit.py) writes
`build/shift/pointer_review.tsv` locally. Each row gives the PAL section,
site, value, target class, possible record stride, peer sites, actual peer
words, projected targets, disposition and reason. A dash means no unique
projection. The [field review](../config/pal_scalar_ranges.txt) uses
inclusive storage bounds. In read-only data it takes precedence over the
printable string test. The complete ordered set of little-endian
(site, value) pairs is fingerprinted so a new collision inside a reviewed
range still fails the build check.

### Positive control first

In a disposable copy of 4c5bc8710 I reversed only the configuration delta
of 84643281e, including all eight consumer slices, and rebuilt with
`make shift-pal`. The unshifted ELF still matched retail. The broken
growth link had 7,657 unchanged data words. The only mixed-table hit was
`0x30aa7c -> 0x133a10, stride 16, backedge`. Repeating the check with the
final guard in [shift_audit.py](../tools/shift_audit.py) failed on that
same row. The evidence was independent of the missing function name.

* The ATEL result fields at 0x30aa6c and 0x30aa8c relocated. The middle
  field retained 0x133a10, inside the old 0x98-byte debug loop entry.
* A backwards unconditional branch at 0x133a04 has a live delay slot,
  then one alignment word. The next instruction allocates a 32-byte
  stack frame. The handler saves registers and makes its own calls.
* The corrected +256 word is 0x133b10. In both Intl layouts the retail
  callback itself is still at 0x133a10. Comparing only the two peer
  values would have missed the bug.

The guard looks at aligned strides from 4 to 64 bytes with a relocated
sibling on either side or two on one side, within one section and target
class. The [normal tests](../tests/test_pointer_audit.py) cover missing
entries, interior data, the end of a table, delay slots and a real
halfword array. With just the PAL input, the pre-link test checks the
owner masks directly. It also failed on exactly 0x30aa7c in the scratch
build. With the growth link present the tests also remove the original
bridge entry and its relocation in memory.

## Function boundaries

The pass compares the catalogue with sized function symbols from the
control ELF, checks stack allocation after a terminating transfer and
its delay slot, and checks J and JAL destinations. The two embedded
ASCII font ranges are data. I inspected the extra entries against their
compiled sizes, disassembly and users, and split both catalogues by hand.

| Entry | Former owner | Evidence |
| --- | --- | --- |
| [TkPowerOffCallback](../src/game/tk/tk_thread.c) at 0x2d1e68 | TkPowerOffThread, 0xb8 bytes | Eight-byte tail jump to iSignalSema after the worker loop. TkInitPowerOffThread forms the address at 0x2d1ef4 and 0x2d1efc for sceCdPOffCallback. |
| [InitThread](../src/sdk/libkernl/tty_thread.c) at 0x2f9240 | KernelThreadRequestLoop, 0xd8 bytes | A new frame after the request loop, a separate 0xd4-byte body, and a tail jump from [_InitSys](../src/sdk/libkernl/iopreset.c) at 0x300344. |

Both are already C definitions. The catalogue gains two functions with
no added code bytes. After the split no sized entry, immediate new frame
or JAL to an uncatalogued interior entry remained. There were 38 J sites
at 18 interior destinations. 37 stay inside one owner, including 24 loop
transfers in the four stream decoders. The one cross-owner jump at
0x1710cc reaches the scheduler continuation at 0x17142c. The task runner
also branches there. It reloads the scheduler and can branch back into
the runner before restoring context. It remains a label in task_wait.
The zero-size symbol at 0x17a540 is the alignment gap before the font.
A wider search allowing four instructions before a frame found 0x2d4298,
the square-root operation after two leading NOPs in the compiler's
0x34-byte TkMtSquareRoot at 0x2d4290.

## Field evidence

I used the [regional recipes](../config/ee_data) to locate corresponding
storage and read the actual hash-checked Korean Intl and JP Intl ELFs.
All 8,132 values stayed the same in both. For 7,237 sites at least one
peer would have a different target under the address hypothesis. For
text interiors this projects the original addend from the containing
function's entry. Different code generation can change that addend.
For data the translation follows the containing region. The remaining
895 rows received the same field review. A control at 0x373700 tracks
opp_md_point4 from 0x2b0050 to 0x2b0340 and 0x2afce0 respectively.

The review ranks a moving cross-release match above a table stride, then
a function start, named object or printable string target. No frozen word
followed a moving target. 27 had a possible stride, 16 hit exact function
starts, five hit named objects, and two hit printable runs. The remaining
8,082 had none of these signals. Splat's generated address labels are
excluded from the named object test because guesses create such labels.

* The [AeonStat](../include/ffx/menu_aeon.h) rows at 0x325900 are 28
  bytes each. Three suspicious words starting at 0x3259d0 combine
  currentOffset and baseOffset at +12. The callback at +24 relocates.
  In [MenuConfigItem](../include/ffx/types_menu.h), 0x325d84 sits at
  +36 outside the callbacks at +16 and +20. Its precise UI meaning
  remains unknown. The value 0x4a0003 stays fixed when the corresponding
  byte inside the effect packet buffer moves to 0x4a1e03 and 0x49fc03.
* 0x373714 and 0x373718 follow the draw handlers. The disassembly of
  opp_anmm_v forms 0x373710 at 0x2ae324 and reads signed halfwords at
  0x2ae34c. The pairs are (32, 32) and (48, 48). Other stride hits
  include the BMP header, the ends of the character conversion tables,
  shape coordinates, icon rectangles and printable string tails.
* The [specular texture](../src/game/chr/ch_texture.c) has its relocated
  base at 0x307ea8. Its relative offsets 0x4500 and 0x4518 from
  0x303980 reach the descriptors at 0x307e80 and 0x307e98. Format and
  size fields belong to the texture.
* The two [Sphere Grid board models](../src/game/abm/abmap_draw.c)
  contribute 1,907 hits each. The embedded particle resource adds 861.
  The [encounter OEF2](../src/game/op/op_main.c) contributes 1,644,
  including all five named object hits. Three words equal 0x570000
  while the icon array moves to 0x571e80 and 0x56fc00. The other two
  equal 0x320020 while the sound table moves to 0x321ea0 and 0x31fca0.
* Of 390 read-only words, 330 are printable suffixes ending in NUL,
  34 are base-2^24 digits of 2/pi in newlib, 22 are icon rectangle
  fields and four are palette colours. The apparent string pointer
  0x570e2b at 0x570dd8 is consumed as four individual colour bytes by
  [TOBtlDrawGradientBarTwoPart](../src/game/menu/to/to_btl_message.c).
  The other printable target, 0x37003c, is a collision in the particle
  resource. All 86 VU words are in the assembled program packets.
  The separate DMA REF at 0x578e04 already moves.

## Files loaded from the disc

[The read-only survey](../tools/disc_addresses.py) reads the PAL file
and group tables, skips absent and empty entries and decompresses
flagged members. It excludes the main ELF (group 1) and the [584 known
effects](EFFECT_RELINK.md) (group 0x11). It scanned 6,753 files in 36
groups, 5,085,480,892 bytes after decoding. No other resident reference
was confirmed. The strength of that result depends on the format.

**Event scripts.** Of 816 group 0x0c members, 320 had the EV signature.
Their script blobs totalled 20,346,128 bytes. The [event loader](../src/game/atel/atel_event.c)
adds the script offset to the file base. The [actor header](../include/ffx/types_atel.h)
locates the entry and jump tables inside that blob. Across 9,758 actors,
all 482,604 destinations were below the corresponding bytecode lengths.
The [interpreter](../src/game/atel/atel_script.c) adds each offset to
the blob's code base. These fields cannot require resident relocation.
[Native dispatch](../src/game/atel/atel_native.c) selects a resident
handler by ID, which explains how a resident table error broke a script.

Of 4,541 aligned function-address coincidences in the script blobs,
431 lie in those destination tables. All 15 adjacent pairs were there,
in file 1601. For example, at script offset 0x4b7a58 the two words
0x135720 and 0x135760 are valid offsets within 0x46e53d bytes of code.
The check does not assign types to all bytecode operands or constants.

**Other evidence.** Across the entire survey 14,006,111 aligned words
fell in the moving range. 73,607 matched a catalogued function address,
including 324 adjacent pairs. All 15 overlapping triples were in map
group 0x13 and each repeated at least one value. Of 8,439 words matching
a JAL to a moving function, 77 followed another within 32 words. None
had a negative, 16-byte-aligned ADDIU stack allocation in the preceding
64 words of the same file. These are pattern counts. This screen can
miss isolated pointers, other calling conventions, split addresses and
nested formats. It does not prove that the remaining files are free of
resident references. The survey wrote no game files.

## Runtime and verification

The stock PAL link and the other nine local EE images compared byte for
byte with their originals. The IOP check matched six distinct drivers
across those ten discs. Eight releases still lack verified inputs.
The host and container each discovered 218 tests, with 14 and 20 skips
respectively and no shared skip. The two catalogue changes left the
growth link's word inventory and packed +320 ELF byte-identical to
stage 6. The effect relink report also matched. I rebuilt the
[local disc](PAL_DISC.md) from the verified inputs and read back all
584 effects. Its SHA-256 remained
`7cbc172ea42feea78f9b0c71c7faf7c022e4436ad51aad963228f744176dc6d3`.

PCSX2 2.8.2 booted that disc directly with CRC A3913326, a fresh data
directory, a copy of the supplied **synthetic** card and no ELF override.
The following observations are from this run only. I loaded slot 03 at
Mi’ihen Highroad South End. Controller input triggered a battle with a
Floating Eye, Mi’ihen Fang and Raldo. Physical attacks reduced the Eye
from 140 HP to 28. I selected Blk Magic → Fire twice from Lulu's menu.

| Opponent | HP before and after Fire | Lulu MP | First observed load and release frames |
| --- | --- | --- | --- |
| Mi’ihen Fang | 160 → 37 | 100 → 96 | 4,520 → 4,658 |
| Raldo | 240 → 166 | 96 → 92 | 5,492 → 5,623 |

The [read-only trace](../tools/pal_battle_trace.py) saw states 2, 4 and
5 at 0x1b00000, effect 76 with call word 0x0c0ad2a0, then state 0 and
a cleared pointer each time. The last enemy reached zero at frame 7,169.
The battle base cleared at 7,379. The AP screen and return to the field
were visible. The test did not require a new starting save.

PINE also read the pair at 0x2d1ff4 and 0x2d1ffc forming 0x2d1f68
(TkPowerOffCallback), the jump there to 0x2f8510 (iSignalSema), and
the jump at 0x300444 to 0x2f9340 (InitThread). The observations confirm
the relocated instructions in RAM. They do not trace individual PCs.
I did not trigger a console power-off. There was no newly repaired
pointer to exercise. No other region was run shifted. All emulator
copies and the temporary test image were discarded.
