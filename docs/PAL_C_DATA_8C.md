# PAL initialized data after 8b

Of the **95,228 nonzero bytes** in the unclassified split at
[`be34a92b0`](PAL_C_DATA_8B.md), hand-written definitions now supply
**6,979** and two sine formulas supply **32,646**. That leaves **55,603**.
The zero-storage pass accounts for **1,614,958 zero bytes** separately.
It contributes nothing to the nonzero total.

## Survey before conversion

The [350 original ranges](pal_data_8c.tsv) cover 167,668 bytes. Start
with packed PAL `.data` at 8b, select the unclassified split inputs,
cut at catalogue symbols and changes of input origin, then keep every
range containing a nonzero byte. The label is `-` at an unnamed start.
Owners are relative to `src/`. A dash means no proven owner. The last
column explains mixed ranges and additional consumers. Each range has
one main category even when it contains several objects.

* 37 embedded resources and library identifiers contain 55,339 nonzero bytes.
* Two mathematical table ranges contain 32,649, including three in a
  separate packet header.
* 230 table ranges contain 6,945, and 77 scalar ranges contain 188.
* Four unresolved ranges contain 107.

`candidate_bytes` estimates whole object sizes, including any zeros
inside them. The original estimate was 12,066 bytes of ordinary objects
and 32,768 bytes conditional on exact sine generation. The 12,066
includes a 182-byte character mapping inside a font range.

## What moved

The [object inventory](pal_c_data.tsv) lists all 601 objects with file,
address, extent, pointer count, nonzero count and regional provenance.
Compared with 8b it adds 516 objects in 127 distinct owner files. The
counts below exclude aliases and assign each new definition to one group.

* 19 addresses and address arrays occupy 264 bytes, 175 nonzero, with 53
  relocations. These include the fixed packet base and ten hardware DMA
  addresses, which need no relocation.
* Five records or record arrays containing addresses occupy 520 bytes,
  185 nonzero, with 39 relocations. They are the Sa menu setup, Yi pixel
  format names, two IOP module lists and kernel patch entries.
* 241 other records, tables, vectors and strings occupy 11,050 bytes,
  6,487 nonzero. Examples include terminated grid lists, menu character
  maps, movie quantization matrices and battle sound tables.
* 70 scalars occupy 249 bytes, 132 nonzero. Six initially zero fields
  account for 21 of the zero bytes in this group.
* Two generated arrays occupy 32,768 bytes, 32,646 nonzero.
* The last pass adds 179 entirely zero objects in 36 files. These include
  the pointers and counters used alongside the large buffers.

The first four groups total 12,083 bytes in 106 files. Compared with
the estimate, the CD mode needs one preceding zero byte, the Sa setup
has another 16 bytes, and `hddArgs` and `pfsArgs` account for 20 bytes
after the DECI2 packet and a directory. The seven-letter comparison
stops four bytes earlier. ATEL natives 0x221 and 0x222 return individual
words by unchecked index. Their arrays extend through the last nonzero
word (1,852 and 4 bytes). Leaving the zero tails in the split removes
16 bytes from the estimate. The full script index domains remain unknown.

The 44,851 bytes of manual and generated initializers contain 5,226
zeros. Including the zero pass, source inputs grow by 1,659,809 bytes
to 1,711,637, including 1,896 bytes from newlib outside the manifest.
Linker fill grows by 73 bytes to 81. The remaining split has 215,267
zero and 55,603 nonzero bytes. The separately measured 543,008 bytes
of extracted assets stay unchanged.

### Boundaries and compiler behavior

An unaligned fragment after a byte or halfword can make MIPS gas insert
padding relative to the wrong origin. The split writer disables implicit
alignment there and uses the original address for the leading gap.
Each C input still has an end assertion. For example, a pointer alias
inside `btl` keeps its field address without reserving another word.

On the early four-link sphere grid, using the new RGBA union member
changed the instruction order at `0x263878` in `sep28`. The regional
compilation retains the direct quadword access. PAL uses the union and
its typed initializer. Regional links kept their previous writers at this stage.

### Sine tables

[The generator](../tools/pal_sine.py) uses no disc input. Ninja creates
the two includes under `build/`. The compiler measurement runs the same
generator in its isolated source tree. [The tests](../tests/test_pal_sine.py)
compare each packed array directly with the original PAL ELF.

* At `0x561f28`, for `0 <= i < 8192`, evaluate
  `trunc(32768 * float32(sin(i * pi / 16384)))`. Nearest binary32
  before truncation changes seven entries compared with truncating
  the binary64 result directly. The last halfword is 32,768.
* At `0x4f4610`, for `0 <= i < 4096`, take the binary64 angle
  `i * pi / 2048` and the nearest half-turn `k = (i + 1024) // 2048`.
  Subtract `k * floor(pi * 2^64)` from the angle scaled by `2^64`
  using integers. Divide by `2^64`, take the sine, negate for odd
  `k` and round to binary32. Direct binary64 sine differs at index
  2,048. The reduction gives the required `2259 / 2^64` there.

Both formulas reproduce the bytes. The original generator is unknown.

## Zero storage and limits

The three largest catalogue spans total 1,639,824 bytes. Their proven
objects occupy 1,507,332. Two gaps account for the remaining 132,492.

* [op_effect_init](../src/game/op/op_effect_run.c) gives `pppInitEnv`
  a 524,288-byte particle heap at `0x373820`. Three passes set the
  shared packet end to the base plus `0xf0000`, proving 983,040 bytes
  at `0x3f3a00`. The 66,944 bytes from `0x4e3a00` to `0x4f3f80`
  stay in the split. No resident relocation or effect export identifies
  another allocation there.
* [The script interpreter](../src/game/op/op_effect.c) stores a single
  `ScriptSub *` at `0x551f00`. The stores in `opu_init` and `opu_et_unit`
  are at `0x296e54` and `0x296f68`. The load in
  `op_et_astatus_effect_change` is at `0x29a614`. In the 8b audit these
  are the three HI16/LO16 pairs for the entire 65,552-byte range.
  The new object can use section-relative relocations. The same three
  pairs still reconstruct the same address in `build/shift/text.tsv`.

The [original ELF check](../tests/test_pal_data_8c.py) finds exactly
65,552 zero bytes up to `g_TkPadButtonBitTable` in all ten images,
including the European demo and beta sharing one layout. After the pointer
there are 12 bytes to a 16-byte boundary and another 65,536 bytes.
No observed access proves that split or a purpose for the space.
The 65,548 bytes at `[0x551f04, 0x561f10)` stay untyped. The startup
stack and the thread stacks have separate addresses.

To check the gap, filter the old values in `build/shift/text.tsv` and
`words.tsv` to that half-open interval. Fifteen upper halves alone
give `0x560000`. The other instruction materializes the literal
`0x55eeee` in `AbmapDrawGridTexture`. Join the 17 word sites to
`pointer_review.tsv` by site. All are scalar fields in graphics or
effect resources, except one digit of 2/pi in newlib. For example,
`0x322df4` contains `0x55f088` in the TO shape bank. The corresponding
words in both International releases keep that value as the address
moves. The effect export list has no target in this gap. Indirect
arithmetic from an unrelated base could escape these checks.

Other bounds come from the code that initializes or indexes the objects.

* `MsSetSaveStartGame` clears the 25,784-byte save body covered by
  the checksum. `MsBattleMemInit` clears 8,520 bytes starting at the
  map center, 16 bytes before the status alias. The 136 aliases in
  battle state do not duplicate any storage. `MsCameraInit` clears
  three 0xda0-byte camera states and three 0x1c0-byte screens.
* `Ch_BlkAllocate` searches forty 300-byte records. The VIF interpreter
  uses a 16,528-byte context including its quadwords and registers.
  The status loops cover 240 character and 512 effect records of 32
  bytes each. The active thread and two pool pointers are separate
  objects between the arrays.
* The menu pad clear covers 64 bytes. Layout helpers write pairs
  of shorts for points and four shorts for rectangles. For the shop
  panel and row, the origin and width names refer into a rectangle.
  The menu and related SQS and particle changes cover 3,100 bytes.
* CD reads need a 24-byte request and a 144-byte completion record.
  The next symbol is 4,096 bytes after the request begins. Only the
  typed request is claimed. Similarly, two N-command reply words, six
  S-command reply words and one mode word are the observed payloads.

The 416-byte SJIS file and 16-byte macro file do not bound their
destination buffers. The Japanese code also uses a page stride.
Likewise the save path uses 23 bytes and the diagnostic string work
area has unbounded writes. Their capacities are unknown. The exponential
ease loop also stores at index -1, overlapping another catalogue name.

## Remaining nonzero content

Using the original survey categories, 55,196 of 55,603 nonzero bytes
are in asset ranges. Examples include the specular texture inside
`g_SgIgnoreID`, the AC-3 block, Sphere Grid particle resources, models
and shapes, plus SDK library signatures. These bytes remain disc-backed.
The reporting tool reserves its extracted-asset count for the four
previously measured payloads. A mixed catalogue span is insufficient
evidence for the end of an asset.

The other **407 bytes** comprise 299 in table ranges, 89 in unknown
ranges, 16 in a scalar range and three after the effect sine array.
These include unreferenced vectors, packet tails, more SDK signatures
and a directory between the 268-byte DECI2 packet and the two IOP
argument strings. For example, 160 nonzero bytes remain in the
`g_OpClipBounds` range. The packet's 464-byte tail has no proven
field layout. Future investigation should start with the VIF consumer
and the 20 directory entries at `0x566060`.

## Regional reuse estimate at stage 8c

The [regional builds](REGIONAL_DATA.md) now link these sections. To reproduce
the original estimate, use `git show 54c5beb76:docs/pal_c_data.tsv`. Filter
that snapshot for objects with at least one
nonzero byte, zero relocations and a single `P` count equal to the full
length in each applicable column. Check the mapped ranges from
`tools.target_image.regions` for one constant destination offset and
compare the entire byte slice with the regional original. Exclude
partial, multiply mapped or overwritten records and zero storage.

For the 15 pointer-free records added in 8b, nine pass in every other
release. That gives **2,624 bytes per release**, including 1,228 nonzero
bytes. These are capture groups (1,112), the two RCBG lists (576 and
192), status (52), effect tables (288), number frames (96), message
window frames (96), menu status entries (72) and link palettes (140).
The six name entry records vary in coverage. Including applicable
subsets gives 2,848 bytes each in intl, USA, oct26 and jp-intl, 2,740
each in sep28, eudemo, eubeta and OPM, and 2,624 in JP. The sum is
24,976 bytes across the nine images.

Including the 8c definitions, the same conservative byte test passes
for 254 objects occupying 44,605 bytes per release, including 38,830
nonzero bytes. The two generated tables account for 32,768 bytes of
that estimate. This measures byte reuse. Regional compilation still
needs separate verification of types, alignment and conditional code.

The linker would need to select individual data sections even when
the owner's text is partial. For example, the message frame owner is
absent from seven whole-unit lists. The status and effect owner is
absent in eudemo, eubeta and OPM. Each selected definition would need
a translated placement, alias and extent checks, and exclusive ownership
of its destination after recipe overrides. Rebuild and compare each
image before counting the bytes as linked. No regional data writer
changed in this pass.

## Verification and pace

Each owner commit had a quick PAL comparison. For the manual and sine
checkpoints (`c88942688` and `aa404b1cf`) the regional checks found the
instruction scheduling difference described above. Both snapshots
were rebuilt with the fix from `22771e498`. The uncorrected checkpoints
fail on sep28. The corrected snapshots and the final zero-storage build
all passed the following checks.

* The ten complete EE ELFs matched the original files byte for byte
  and by registered SHA-256. All six distinct IOPSOUND drivers matched.
* The PAL control and growth variants 0x100, 0x140 and 0x2000 matched
  their 8b counterparts. All 584 uncompressed effects matched 8b for
  each shift. The effect relink report also matched.
* The pointer review was identical across all 8,132 rows. Of these,
  7,237 have cross-release evidence and 895 lack that specific evidence.
  The new definitions add 92 verified `R_MIPS_32` sites.

The final link preserves every previously catalogued global and every
common global address. Of the 1,022 old globals absent from the new
link, 875 were `.NON_MATCHING` markers and 147 were uncatalogued split
labels. Ten new global names account for the net change of 1,012.

Run the [8b checks](PAL_C_DATA_8B.md) and regenerate the inventory with
`python3 -B -m tools.pal_data_report`. The final inventory reproduced
all 601 rows. The compiler report covers nine distinct EE layouts and
3,441 effect objects. Across host and Docker runs all 233 tests passed.
Their 14 and 20 skips were disjoint. The four host syntax checks on
the 116 changed game units produced the same diagnostics as 8b. Clang
still rejects the nested functions in `keTrail.c`.

Elapsed time was about 64 minutes with parallel manual work. The initial
survey took six minutes. Manual initializers were in place after 17
minutes, the generators after 18 and the zero objects after 32. The rest
included overlapping rebuilds, compiler measurements and both test runs.
Most remaining nonzero bytes are embedded resources. Recovering a file
boundary or proving the use of an unreferenced range requires different
evidence from an indexed table.
