# PAL shiftability and first-scene test

**The control and all three shifted SCES-504.90 images reached an active
first scene with advancing frames in PCSX2.** The matching PAL ELF remains
byte-identical. This tests early resident execution with the original PAL
disc. The disc still contains battle effects with fixed resident calls.
The [next experiment](EFFECT_RELINK.md) relinks all 584 group 0x11
effects and runs two of them from temporary disc copies on PAL +8,192.

The measurements below describe the first-scene experiment. The later
[full-disc test](PAL_DISC.md) identified one missing ATEL result callback
at 0x30aa7c. The updated +256 audit has 9,527 moving data words including
98 PAL-only callbacks. The unchanged in-range inventory drops to 8,132
(7,656 in data). The [PAL pointer audit](PAL_POINTER_AUDIT.md) reviews
all 8,132 sites and checks the callback tables for regressions.
The shifted hashes below predate the bridge fix.

## Reproduce

Use the usual PAL build inputs and the existing `ffx-decomp` image. The
first command also runs the stock build and the resident address audit.
The emulator command is optional and separate. It requires an installed
macOS PCSX2, a local BIOS and the original PAL ISO.

```sh
make shift-pal
cmp baserom/SCES_504.90 build/targets/pal/ee.elf
cmp baserom/SCES_504.90 build/shift/control.packed.elf
python3 -B -m tools.shift_boot --bios "$BIOS" --iso "$ISO" --seconds 40
```

The measured emulator was PCSX2 2.8.2 with an SCPH-39001 BIOS. The test
creates one temporary `-datapath` per image and copies the BIOS and matching
NVM/MEC files there. Cards, cheats, patches, HostFS and audio output are
disabled. It runs `-batch -nogui -nofullscreen -fastboot -elf` with the
packed executable and original ISO. It checks the SHA-256 recorded at link
time and requires the log to confirm execution of that exact override at
`0x100008`. Only the test's own process is stopped. No install or ISO
modification is needed.

[The test](../tools/shift_boot.py) reads two 32-bit game variables
through read-only PINE requests every two seconds (local slot 29462 by
default). Each run must have three consecutive samples with
`g_TkSceneActive == 1` and strictly increasing `g_SgFrameCount`. The
addresses come from each link. [TkSetupScene](../src/game/tk/tklib.c)
sets the flag after event setup. [Sg_MainLoop](../src/game/main/sg_11A538.c)
increments the counter after VSync and before swapping buffers. Audio or
a running VSync interrupt alone cannot pass the test.

## Measured runs

Selected consecutive samples from the 40-second runs follow. Times are
seconds since process launch. Each listed frame had the active flag set.
Addresses are the scene flag followed by the frame counter.

* **Control** (`0x580e4c`, `0x307f2c`) reached frames
  17, 67, 117, 167 at 22.48, 24.48, 26.49, 28.49 s.
* **+256 bytes** (`0x580f4c`, `0x30802c`) reached frames
  18, 68, 118, 168 at 18.47, 20.47, 22.47, 24.47 s.
* **+320 bytes** (`0x580f4c`, `0x30802c`) reached frames
  43, 93, 143, 193 at 22.47, 24.48, 26.48, 28.49 s.
* **+8,192 bytes** (`0x582e4c`, `0x309f2c`) reached frames
  5, 53, 103, 153 at 18.57, 20.58, 22.58, 24.59 s.

All four reached frame 361 and showed an inactive flag there.
The +8,192 run later sampled active at frame 411 at 40.62 s. The test
does not identify the content of that later interval.

The first diagnostic series also passed with a 32-second observation
window. Boot latency varied during concurrent builds. Use these samples only
as execution checkpoints. No input, save/load, subsequent
scene or battle was required. No claim is made about rendered pixel
accuracy, a playable full game or real hardware.

## Link design

The normal build still places the PAL output sections at retail addresses.
The alias, initializer and MFIFO changes are part of that build. The separate
[link experiment](../tools/shift_pal.py) changes section placement, keeps the
12-byte gap after sqrtf, and inserts an uncalled eight-byte return function
plus padding at `0x1000c8`, after crt0. The entry and four startup globals
stay fixed. The zero-growth link must match both the registered retail
digest and the normal packed ELF.

* **256 bytes.** Text after startup and all later loaded sections move by
  `0x100`. The data base moves from `0x300500` to `0x300600`.
* **320 bytes.** The early text moves by `0x140`. The
  [256-aligned font](../src/game/yi/yi_17A600.c) after yiPrintf moves
  from `0x17a600` to `0x17a700`. Its gap shrinks from 192 to 128 bytes.
  The rest of the text and data move by `0x100`. A uniform-delta model
  failed the section-size check here.
* **8,192 bytes.** All post-startup addresses move by `0x2000`. The
  frame count moves from `0x307f2c` to `0x309f2c`. At original sites
  `0x1038b8` and `0x1038bc`, the high and low fields change from
  `0x30 / 0x7f2c` to `0x31 / 0x9f2c`. The signed low half requires a
  carry. Actual changed HI16 fields number 243, 243 and 2,115 respectively.

Each shifted link checks all global symbol movements, 34,728 R_MIPS_26
fields, 10,719 R_MIPS_32 fields, the GP and BSS boundaries, load section
sizes and padding. It also checks **all 16,313 HI16 fields** against
their LO16 in relocation order, including cases with several highs for
one low. It rejects any other change to initialized non-text sections.
It does not assume all data belongs to source or that any arbitrary growth
inside an object is safe.

## Fixes and evidence

The stage 3 baseline at `2a4c8fefc` had 514 global ABS symbols. Excluding
GP, 389 fell in the moving interval through the one-past BSS boundary.
The new normal link has **124 ABS names among 22,417 globals**. All 124
are outside this interval. In the 256-byte link, 22,289 globals moved.
The address catalogues remain available to the other release linkers.

1. **Startup and IOP.** In stage 3 the shifted image retried module loads
   in TkSg_IOPInit at `0x2d9748`. The old PC flag address `0x576479`
   yielded `0x6f` instead of zero at `0x576579`. Correcting only that flag
   loaded six modules, then CdEnvInit read `0x1d` at `0x30ddfd` instead of
   zero at `0x30defd`. The stack held return `0x164bec` from movie_err
   (assertion line `0x6b5`). The normal link now uses the split CD and
   IOP byte fields and places the PC flag immediately after its adjacent
   video mode format. No emulator-specific flag override remains.
2. **SDK and memory.** [The linker template](../config/SCES_504.90.link.ld.in)
   uses `D_0057CC00` for the argument buffer. The RPC client follows
   the 512-byte `g_LoadFileBuf`. Its version word and trailing SDK storage
   move together. The NOLOAD section now extends to the actual packed
   end, which supplies both `g_EeBssEnd` and the initializer of
   `g_SbrkCurrentPtr` at `0x568634`. Under +256 that initializer moves
   from `0x7953e8` to `0x7954e8`. Link GP equals lit4 start plus
   `0x7ff0`, matching crt0 and reginfo. All 217 GP uses move correctly.
   Deliberately pinning linker GP breaks all 214 literal relocations.
3. **Owners.** An intermediate build got past CdEnvInit and stalled with
   disc read errors during TkInitSoundData. Replacing the 76 used numeric
   name fallbacks with the original split labels allowed the first scene
   to progress. This group test does not isolate a single failing alias.
   The frame counter uses `D_00307F2C`. Menu subfields, projection work,
   compiler literals and interior function labels now use their owning
   objects. The previously stale call at `0x2f19fc` in _strtod_r follows
   `__fixdfdi = func_00300350`.
4. **MFIFO.** [Sg_MFIFOInitState](../src/game/main/sg_10DE98.c) writes
   `g_SgMfifoSide` and `g_SgMfifoFullWaits` directly. Two empty compiler
   barriers with memory operands keep the original schedule. The compiler
   emits HI16/LO16 for both stores, including the delay slot. No register
   pins, per-release address defines or instruction rewriting are needed.
  Under +256 the stores at original sites `0x10deb0` and `0x10debc` move
  from `0x57eb30` and `0x57eb3c` to `0x57ec30` and `0x57ec3c`.
   The DMA ring mask `0x1ffff0` remains a scalar.
5. **Explicit fields.** A separate split label after the Atel name conversion
   array exposes seven word pointers at `0x30bdb0..0x30bdc8`. They follow
   the seven individual format strings, 24 bytes apart, starting at
   `0x56b260` and descending to `0x56b1d0`. The
   [manifest](../config/ee_data/pal_pointers.tsv) and the other editions'
   recipes confirm the run. The first VU DMA REF points 16 bytes past
   the packet start at `0x578e00`, per [vu_programs](../tools/verify_target.py). Its
   address moves from `0x578e10` to `0x578f10` under +256. The remaining
   packet bytes come from the VU assembler.

## Data decisions and unresolved sites

A generated `.word` with a symbol can be an address guess made by the
disassembler. [PAL field selection](../tools/pal_fields.py) only accepts
such references in raw split data at documented pointer or non-null callback
sites. For other guesses into the moving range, it retains the original
scalar bytes from the split. It acts before assembly on generated inputs.
Compiler-owned sections and assembly source are unaffected. The PAL match
and the shifted data comparisons check both paths.

* **9,526 words follow their destinations** under +256. The evidence
  consists of 5,188 compiler switch entries, 670 newlib relocations
  (256 data and 414 rodata), 2,918 callbacks shared with other target
  manifests, 97 further PAL callback slots, 652 additional manifest
  fields (388 function and 264 data pointers) and the VU REF. Overlaps
  between manifests are counted once. All callback targets are checked
  against the linked PAL function names. The templates originated in
  pattern matching. Actual runtime use still needs testing.
* **1,816 guessed relocations were removed.** This includes 1,815 that
  previously changed under +256 and one formerly bound to an absolute
  address. The latter, `0x52683c`, contains `0x5699ac`. Its surrounding
  68-byte sequence is identical across all ten discs, including USA at
  `0x50a93c` and JP at `0x4faa3c`, even where the apparent destination
  is outside the character jump table. Preserve the word as data.
  At `0x570dd8` a packed palette entry in `g_TOBtlBarPal` had become an
  unaligned reference inside another object. At `0x568f0c` the bytes spell
  the end of a format string. At `0x307e98` the split guessed
  `D_00400010 + 3`. The unaligned value `0x400013` sits among small
  constants. Keep it unchanged until a consumer establishes its use.
* **8,133 unchanged in-range words** remain in the review inventory,
  including the examples above. There are 7,657 in data, 390 in rodata
  and 86 in VU packets. Another 13,008 possible aliases have high bytes
  0x20, 0x30, 0x80 or 0xa0. These are deliberately broad numeric filters.
  Neither total estimates the number of missing pointers.
* The instruction scan covers 11,412 C functions and 213 assembly
  functions. It tracks multiple uses of one high half, sign-extends
  memory offsets and arithmetic immediates and zero-extends ORI.
  34,558 direct jumps into the moving range and 20,345
  reconstructed high/low pairs move. 774 pairs have only a high relocation
  and 111 have neither half relocated. Their values stay fixed. There are
  also 993 unpaired highs and 736 LO16 fields outside reconstructed pairs.
  The linear scan can miss register copies, indexed bases and branches.
  Preserve these candidates for review by consumer. A numeric match alone
  cannot establish that an address is used.

### Why the two instruction counts differ

The linker checks each HI16 once. The linear instruction scan counts
uses and can pair instructions on different branches. Of its 20,345
relocated pairs, 20,297 name the same symbol at both sites. Those pairs
reconstruct the expected address at all three shifts. Of the 48 with
different symbols, four appear to fail only at +8,192. Inspecting the
branches and delay slots explains all four. Addresses below are original.

* In `Sg_DrawSetEnvironmentInit`, the branch at `0x119160` skips
  `0x1191dc`. The store at `0x119228` uses the high half from
  `0x119158` for `g_SgClearIgnoreCount`.
* In `MsGetSaveWindow`, the jump table entries at `0x56e568` and
  `0x56e588` lead to loads at `0x1bdcec` and `0x1bdd08`. Both use
  `btl_ply_win` from `0x1bd584`. The `btl` high at `0x1bdc8c`
  belongs to a different case.
* In `MenuWShop_SubWindow4Draw`, the branch at `0x239750` takes
  `g_MenuWShopSubWindow1` from its delay slot at `0x239754` to
  `0x239768`. The high at `0x239764` is on the other path.

These are static checks. The boot test does not exercise each branch.

### Local inventories

`make shift-pal` writes these files under ignored `build/shift/`. The
detailed site inventories compare the control with the 256-byte link.
They use original virtual addresses. In the TSV results `stale` means
numerically unchanged, including expected scalar values.

* `links.json` records hashes, displacements, carry counts and runtime
  addresses for all four images. `boot.json` is written only by the boot
  test, with samples in elapsed seconds, scene flag, frame count order.
* `resident.json` holds the audit totals. `words.tsv` lists individual
  fields with old and new values and evidence. Select `candidate` and
  `alias_candidate` in the last column for the unresolved inventory.
* `text.tsv` includes the function and both instruction sites for each
  pair. `gp.tsv` compares the original, deliberately broken and corrected
  GP addressing. `relocs.tsv` lists every retained relocation independently
  of the instruction scan. `absolute.tsv` contains all remaining ABS names.
* Linker scripts, maps and unstripped ELFs support inspection. PCSX2 uses
  only the packed images. The deliberately fixed-GP link has no packed
  image. `make shift-study` additionally runs the existing effect audit.

## Group 0x11 effects from the stage 3 audit

The following measurements come from the +256 experiment at `2a4c8fefc`.
This stage left effects and their loading paths untouched.

The resident linker cannot update calls already encoded on disc.
`tools.shift_audit` first uses the existing PAL placement verifier and checks
the registered bundle digest, interval digest and totals. All 584 files,
58,982 unit placements, 99,548 functions and 17,342,680 classified code
bytes match. The experiment then relocates the compiled units in memory
again, holding overlay-local addresses at their original placements based
at `0x01b00000` and shifting resident symbols. It counts differences
against verified bytes, rejecting conflicting rewrites of a shared site.

* **All 584 files change.** 124,713 JAL and 16,055 J instructions encode
  578 distinct resident destinations. The 140,768 occurrences reduce to
  16,973 distinct object/offset pairs. The busiest target is `op_random`
  at `0x2b3db0` with 4,664 references. File 9044 offset `0x458` is one
  concrete JAL to `op_vram_clear`, from `0x2b22f8` to `0x2b23f8`.
* 25,544 LO16 fields change. Only 60 of 24,690 HI16 fields change under
  this delta because of signed low-half carries. Recompute both halves
  from relocations on every build. The total is **166,372 changed words**.
  1,337 repeated relocation observations agree and are counted once by
  file and offset. 22,647 distinct file/start pairs and 2,164 of 3,136
  compiled objects contribute changed sites.
* The independent instruction pass found zero uncovered direct jumps into
  the moving interval in the inferred function ranges. It found 1,086
  additional candidate LUI pairs whose low site lacks a resident relocation.
  Of these, 786 yield `0x28514a` and 131 yield `0x412412`. File 9044 at
  offset `0x2bcc` illustrates the latter, a packet field assignment in
  [ovl_09044_01b02978.c](../overlays/group11/09044/ovl_09044_01b02978.c).
  Candidate rows show the hypothetical new value and zero changed words.
  Indirect jumps, pointers in arbitrary resources,
  compressed payloads and overlays outside group 0x11 still require
  separate discovery. No overlay was installed into the boot image.

## Stage 4 verification

The stock PAL build, control link and nine other resident images matched
their disc inputs. The PAL SHA-256 is
`ea9e5039403d98aef21fb9158196b84e39a286b45400693014f5e3bceff94089`.
All six distinct sound drivers matched across the ten discs. The
[progress report](progress.json) tracks source and build provenance
separately from these runtime tests.

```sh
make build
make verify-targets
make verify-targets-hasm
make verify-targets-iop
python3 -B tools/status.py --publish
python3 -B tools/status.py --check
python3 -B -m unittest discover -s tests -v
docker run --network none --rm -v "$PWD":/work ffx-decomp python3 -B -m unittest discover -s tests -v
```

The final shared C change was also checked in a fresh container build
with `python3 -B -m tools.targets verify-all` followed by
`python3 -B -m tools.target_hasm verify-all`. After adding the HI16 check
I repeated `python3 -B -m tools.shift_pal` in the build container and
`python3 -B -m tools.shift_audit --resident-only` on the host. All four
packed hashes still match the measured PCSX2 runs.

The two test runs together passed all 196 tests. The host skipped 14
and Docker skipped 20, with no shared skips. The audit tests used
the local PAL `group11.zip` unpacked into `build/overlay-audit/` in
disc order, starting at `overlay-group11-file09044.bin`.

The [reporting guide](REPORTING.md) documents `make progress` for the
combined rebuild. The separate PAL experiment never supplies inputs to the
matching pipeline.

## Remaining work after the effect tests

1. Keep the four-image check and add probes within other units. Resolve
   ambiguous data by tracing actual reads, particularly indirect calls
   and packed resources. Test new alignment boundaries and independent
   data growth.
2. Review the 1,086 high/low candidates separately. Check resources
   and other overlay groups for callbacks with independent evidence.
3. Test deployment of all relinked effects together, including files
   that might exceed their compressed slots. Exercise more transitions,
   movies, menus, battles and return paths.
