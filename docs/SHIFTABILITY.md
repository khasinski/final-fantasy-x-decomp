# PAL shiftability study

Measured on SCES-504.90 from `1dc4b44a2`. Adding 256 bytes after startup links and
boots into EE code. **The first failure is in IOP initialization, before the
first scene.** Correcting one flag gets through six module loads and exposes a
second stale flag in CD initialization. Every PAL group 0x11 effect would need
new resident references, even after fixing startup.

## Reproduce

Use the normal PAL prerequisites and the existing `ffx-decomp` image. The full
study also needs the registered `baserom/group11.zip`. Run from the repo root.

```sh
make build
cmp baserom/SCES_504.90 build/targets/pal/ee.elf
make shift-study
cmp baserom/SCES_504.90 build/shift/control.packed.elf
cmp baserom/SCES_504.90 build/targets/pal/ee.elf
shasum -a 256 baserom/SCES_504.90 build/targets/pal/ee.elf build/shift/*.packed.elf
python3 -B -m unittest discover -s tests -p test_shiftability.py
docker run --network none --rm -v "$PWD":/work ffx-decomp python3 -B -m unittest discover -s tests
```

`make shift-pal` runs the stock PAL build and just the link experiments.
`make shift-study` includes that target and recompiles the overlays in a
temporary directory. Neither command starts an emulator. The stock build
does not depend on either target. All new outputs live under ignored
`build/shift/`. No replacement disc or game assets are distributed.

* `summary.json` contains totals. `absolute.tsv` covers every original global
  ABS name. `relocs.tsv` lists all 84,859 retained resident relocation sites,
  including those outside the address scan. An empty name denotes a section
  symbol.
* `words.tsv`, `text.tsv` and `gp.tsv` give original storage or instruction
  addresses and decoded results. `overlays.tsv` uses the PAL file index and
  byte offset in the decompressed file. It distinguishes the symbol base
  from the encoded jump destination. All addresses are hexadecimal.
* Each link has an inspectable script, map and unstripped ELF. Use the
  **packed** files for PCSX2. The deliberately inconsistent GP control
  stops at the unstripped ELF.

## Experiment and checks

`tools/shift_pal.py` derives a script from the generated PAL script and checks
each edit occurs exactly once. It replaces the fixed restart before libgraph
with the original 12-byte gap after sqrtf, then aligns five output sections to
128 bytes. Existing relative placements inside the sections stay intact.
The new function at `0x1000c8` immediately follows crt0. It returns 1 and
is never called. Its eight bytes plus 248 bytes of padding exceed the 96-byte
gap after linked text and preserve alignment. The entry stays `0x100008`.

The test moves everything from the insertion onward by exactly `0x100`.
The original starts of data, rodata, VU packets, lit4, sbss and bss are
`0x300500`, `0x568f00`, `0x578e00`, `0x57c680`, `0x57cb80` and `0x57cc00`.
The packed BSS end moves from `0x7953e8` to `0x7954e8`. The loader layout
comes from `tools.ee_elf.pack` with the increased text size. This tests one
uniform shift. Arbitrary changes inside units, other alignment boundaries
and independent BSS growth still need separate tests.

The retail, normal and no-insertion control files all contain 4,731,160 bytes.
Both comparisons passed. SHA-256 digests for the packed images follow.

* Retail / normal / control — `ea9e5039403d98aef21fb9158196b84e39a286b45400693014f5e3bceff94089`
* Shifted, 4,731,416 bytes — `3ebdb1d1ecf3f6b4c617811c9cec700bba5362b1766ddbad507761d82fcddebc`
* Shifted with the PC flag rebound, 4,731,416 bytes — `33335d9d257635ce16b2462d28580e236a8d8c325ff53f64415c4355ee7b1d7f`

The five synthetic shift tests passed. The first container suite skipped
27 tests. To include the effect-script fixtures, I expanded the registered
bundle into a previously absent test directory for the two verbose runs.

```sh
python3 -B - <<'PY'
from pathlib import Path
from tools.overlay_disc import read_bundle
out = Path("build/overlay-audit")
out.mkdir()
for number, data in read_bundle(Path("baserom/group11.zip")):
    (out / f"overlay-group11-file{9044 + number:05}.bin").write_bytes(data)
PY
python3 -B -m unittest discover -s tests -v
docker run --network none --rm -v "$PWD":/work ffx-decomp python3 -B -m unittest discover -s tests -v
make build
cmp baserom/SCES_504.90 build/targets/pal/ee.elf
```

The host passed 177 and skipped 14. Docker passed 171 and skipped 20.
Comparing test identifiers confirmed all 191 passed in at least one
environment. The final normal build and comparison also passed.

## Resident references

The scan includes the old interval `0x1000c8..0x7953e8`, including the
one-past address used for the heap. It compares each site with the same
site after movement. A value can stay unchanged because it is a scalar.
Conversely, an automatically generated relocation can change a scalar by
mistake. Counts below describe overlapping views of the same bytes and
should not be added across inventories.

### Symbols, direct jumps and GP

* The normal link has 514 global ABS symbols. The experiment makes `_gp`
  relative to lit4. Of the 513 remaining fixed names, 20 fall in text,
  369 in later storage or at the end and 124 outside the scan. Of the
  389 in range, 273 have direct relocation evidence at 3,680 sites
  (1,503 HI16, 2,174 LO16, two R_MIPS_32 and one R_MIPS_26).
  The remaining 116 names have no such use. Alias names can denote one
  object. Check the backing section before changing any constant.
* Comparing section-defined globals between the two experimental links
  finds 21,899 moved as expected, including the new GP binding, and four
  fixed startup symbols. A fixed ABS name can still shadow a moving label.
  For example, `g_SgFrameCount` stays at `0x307f2c` while `D_00307F2C`
  moves to `0x30802c`.
* Of 34,728 R_MIPS_26 sites, 34,558 direct jumps target the scan range.
  34,557 move. The one stale call at `0x2f19fc` in `_strtod_r` still calls
  ABS `__fixdfdi` at `0x300350`. Its body `func_00300350` is now at
  `0x300450`. The other 170 sites target addresses outside the sweep.
* Startup loads `g_GpValue`. With fixed linker GP `0x584670` and runtime
  GP `0x584770`, all 214 R_MIPS_LITERAL accesses overshoot by 256 bytes.
  At `0x100b64` the old target is `0x57c680`, the negative control reads
  `0x57c880` and the corrected link reads `0x57c780`. Defining GP as
  lit4 start plus `0x7ff0` agrees with startup and packed reginfo. Three
  unrelocated GP uses in the envelope routines already move correctly
  with the register. All 217 effective addresses pass this experiment.

### LUI and low operands

`tools/shift_audit.py` walks 11,625 nonempty resident STT_FUNC ranges.
The 213 functions listed in `config/handwritten.txt` form the assembly
group. The other 11,412 are C functions, including inline assembly.
The scan tracks register writes and multiple uses of one high half,
sign-extends arithmetic and memory displacements and zero-extends ORI.
It compares reconstructed addresses at both links.

* 18,315 pairs move (18,256 C and 59 assembly). 2,028 pairs stay fixed
  with an ABS low relocation (2,024 C and four assembly). The four are
  crt0 references to `g_EeArgs` and `g_EeBssEnd` for thread startup,
  BSS clearing, heap initialization and argument handling.
* 774 further unchanged C pairs have only the high relocation and 113
  have neither. These are review candidates. Two confirmed raw stores
  at `0x10deb0` and `0x10debc` in `Sg_MFIFOInitState` still use
  `0x57eb30` and `0x57eb3c`. The fixed macros in
  [sg_10DE98.c](../src/game/main/sg_10DE98.c) name exactly the two
  variables whose other accesses now use `0x57ec30` and `0x57ec3c`.
  The same file uses `0x1ffff0` as a DMA ring mask. Moving it would
  corrupt arithmetic.
* 993 highs have no matched in-range low use, including 93 raw highs.
  736 LO16 sites do not appear in an in-range pair. The linear scan can
  miss register copies, indexed bases and paths across control flow, or
  associate mutually exclusive uses. The relocation inventory preserves
  those sites independently. A high half alone cannot prove a pointer.

### Data and VU packets

The word inventory checks each aligned 32-bit storage site in the packed
initialized sections, including unaligned target values. These counts exclude
the separate alias sweep.

* **6,327 unchanged in-range words.** Data has 5,883 raw words and two
  R_MIPS_32 relocations to ABS symbols. Rodata has 355 raw words, VU packets
  have 87 and lit4 has none.
* **Nine known stale fields** in that inventory have independent evidence.
  Seven raw pointers at `0x30bdb0..0x30bdc8` refer to seven format strings
  spaced 24 bytes apart, starting at `0x56b260` and descending to
  `0x56b1d0`. The [PAL pointer manifest](../config/ee_data/pal_pointers.tsv)
  and the other releases' data recipes describe the run. The same manifest
  marks `g_SbrkCurrentPtr` at `0x568634`, whose initializer still refers to
  ABS `D_7953E8`, the old heap boundary. The first VIF DMA REF address at
  `0x578e04` still holds `0x578e10`. The packet rule in
  [vu_programs](../tools/verify_target.py) requires the new payload at
  `0x578f10`.
* The other 6,318 hits need classification. The second ABS initializer at
  `0x52683c` names `D_005699AC`, inside a jump table. A symbol alone
  does not explain that use. At `0x568f0c`, the apparent pointer
  `0x786574` is the trailing three letters and NUL of a format string.
  Many VU instruction words are also in range. A separate, deliberately
  permissive sweep found 13,008 possible aliases with prefixes 0x20, 0x30,
  0x80 or 0xa0 in the top byte. Treat these as low-confidence candidates.
* **11,332 moved words** comprise 5,675 in data and 5,657 in rodata.
  Independent structure supports 8,750 of them. There are 5,188 code
  destinations in compiler switch sections (`.rodata.cjt*` in the map),
  2,918 non-null callback slots reused by other target manifests whose
  original values match the named PAL functions, and 644 additional
  manifest fields (388 function and 256 data pointers). Callback templates
  originated in pattern matching, so cross-release reuse strengthens
  the evidence without proving every runtime use.
* The remaining 2,582 moved values need review for accidental relocation.
  For example, the split emits `D_00400010 + 3` at `0x307e98`, changing
  `0x400013` to `0x400113`. The unaligned value in a block of small
  constants warrants checking its consumer before accepting that edit.

### Group 0x11 effects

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

## Boot evidence

Used the installed PCSX2 2.8.2, existing SCPH-39001 BIOS and the original
Europe/Australia ISO. Each trial had a separate data directory with setup
complete, both memory cards disabled, patches, cheats and HostFS disabled,
audio muted and timestamped EE/IOP logs enabled. Nothing was installed.
With `case` set to `control`, `shifted` or `pc-flag`, `profile` pointing
to the isolated data root (containing `PCSX2/`) and `iso` to the PAL disc,
the launch command was equivalent to

```sh
/Applications/PCSX2.app/Contents/MacOS/PCSX2 -datapath "$profile" \
  -logfile "$profile/PCSX2/run.log" -batch -nogui -nofullscreen -fastboot \
  -elf "$PWD/build/shift/$case.packed.elf" -- "$iso"
```

The driver stopped each run after 32 seconds of wall time. Follow-up runs
used read-only PINE Read32 requests on an isolated local slot (29462).
For stack evidence, match candidate saved return addresses in
`0x7ff000..0x7fffff` to the JAL instruction eight bytes earlier in the
corresponding unstripped ELF. Repeated samples and branch inputs support
the checkpoints below. Stack residue alone cannot identify a live PC.

1. **Control.** Entry at 0.91 s, six modules from disc, then the first
   sound bank at 3.59 s. Sound loads continued through 30.06 s. A separate
   run showed scene active, frame count 8 and vertical count 81 at the
   third sample (about 11 s).
2. **Shifted.** Entry at 1.94 s, HDD disabled at 2.02 s, then PCSX2
   reported a timeout loop from `0x2d9748` to `0x2d9764` at 2.045 s.
   No module load appeared in the remaining time. Saved returns include
   `0x11afec` (TkSg_IOPInit), `0x2d97a4` (sceSifLoadModule) and
   `0x2ffb90` (_lf_version). The module mask at `0x5662e8` was zero.
   [TkSg_IOPInit](../src/game/tk/tk_2D9188.c) reads ABS `g_FFXPcFlag`
   at `0x576479` as `0x6f` instead of zero at `0x576579`. This skips
   the disc reboot path and selects host paths. The loader's cached
   version at `0x795368` was zero, unlike the expected version at
   `0x56872c`. With the alternate version also different, the
   [SDK check](../src/sdk/libkernl/libkernl_2FF270.c) predicts a
   `-0x10004` return before copying the filename. The error code is
   inferred from the branch conditions. No actual host open was observed.
3. **PC flag only.** Rebinding that single symbol to `.rodata + 0xd579`
   changes 17 bytes versus the shifted packed ELF. SIO2MAN, PADMAN,
   MCMAN, MCSERV, LIBSD and IOPSOUND loaded from disc by 2.20 s, the
   pad was configured at 2.47 s and the module mask was `0x0c3c`.
   The EE reached TkInit → TkInitStartMap → sa_cd_callback_init →
   [CdEnvInit](../src/game/libmscd.c). Its check of `g_CdSaFileReadInit`
   reads `0x1d` at the old `0x30ddfd` instead of zero at `0x30defd`.
   The JAL at `0x164be4` calls `movie_err` with source line `0x6b5`.
   Repeated reads at EE stack address `0x7ffc00` gave return address
   `0x164bec`, and `0x7ffbf0` held `0x1578c0` from its print call.
   Scene-active and frame count stayed zero at about 5, 8 and 11 s.
   No sound bank load followed in the 32-second log. Neither shifted
   image demonstrated a completed frame, title screen or gameplay.

## Order of work

1. **Keep the zero-growth gate.** Compare against retail on every change.
   Add growth probes before and after libgraph and near section boundaries,
   with deltas that cross low-half carry and alignment boundaries. Check
   linker addresses, packed headers, runtime GP and VU packet targets.
2. **Make startup state section-relative.** Bind the BSS end and arguments,
   heap initializer, PC and CD flags, frame count and SDK aliases to their
   backing objects or explicit boundary symbols. Audit the RPC storage
   together. For example, fixed `D_795340` now overlaps the 512-byte
   `g_LoadFileBuf` at `0x795240..0x79543f`. A successful module load
   does not establish that the buffer is safe. Retest the two failure
   points and require a progressing scene and frame counter.
3. **Fix proven references and protect scalars.** Resolve the libgcc
   alias, the MFIFO stores, the seven string fields and the VU REF.
   Record pointer and non-pointer decisions by owner and offset. Trace
   consumers of the 2,582 suspicious moved words as well as unchanged
   candidates. Use the other releases to test whether a field follows
   the same object. Include negative checks for masks, strings and packets.
4. **Build a resident export map for overlays.** Start with the 578 direct
   destinations and all named HI/LO users. Preserve addends, duplicate
   placements, per-effect local bindings and signed carries. Rebuild each
   effect with both maps and require zero differences for the old map.
   For the new one, verify agreement at every overlapping site, keep local
   targets fixed and investigate uncovered pairs and indirect dispatch.
   Decide how to load rebuilt group 0x11 files before claiming a playable
   result. The ELF override alone leaves the original disc calls intact.
5. **Expand runtime coverage.** Exercise scene transitions, movies, menus,
   battle effects and returns from overlays with multiple layouts. A
   successful first scene cannot validate infrequently used callbacks or
   packed resource references. Other releases and real hardware remain
   outside this PAL study.
