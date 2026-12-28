# Regional initialized data

All nine non-PAL images link individual relocation-free sections from
source. The [README](../README.md#initialized-data) counts final bytes
for every disc. The [inventory](pal_c_data.tsv) identifies each object.
Every layout lists the expected object and byte counts and the reasons
for exclusions under `c_data` in its [recipe](../config/ee_data).
Objects with relocations remain with their previous writers. See the
[per-release estimate](REGIONAL_RELOCATIONS.md) for the remaining work.

## Korean International pilot

The `intl` build links **504 individual objects** from 119 owners using
the addresses already in the regional recipe. The 8c estimate of 254
objects and 44,605 bytes was the intersection across all nine non-PAL
images. Korean International has the largest set of eligible objects
with nonzero contents. It adds 67 such objects and 2,318 bytes to that
intersection. Of their 101 owner files, 96 have whole-unit text links.

* 319 hand-written objects contain 14,155 bytes, of which 8,005 are
  nonzero. Two generated sine arrays contain 32,768 bytes, of which
  32,646 are nonzero. Together these 321 objects contain **46,923
  bytes including 40,651 nonzero bytes**.
* Another 183 objects supply **1,090,687 bytes of zero storage**.
  They contribute no nonzero data. The total taken out of PAL copies
  is 1,137,610 bytes.
* Seven owners with only a partial text link supply 34 of the objects.
  These contain 784 bytes, of which 166 are nonzero. The other 112
  owners have whole-unit links. The partial units are `op_2B1E08`,
  `op_2B33F8`, `op_2B4FF8`, `op_2B6B50`, `op_2CEFF0`, `opu_29DC40`
  and `ffx_2DCE38`.

The older 1,296 bytes of whole-unit C and 30,496
bytes of callback tables are separate from this change. PAL still
supplies 829,286 bytes directly and 2,528 bytes through pointer relocation.
The Korean disc supplies the reference for comparison. Its data is never
copied into the output. The [inventory](pal_c_data.tsv) gives the owner,
object name and per-release count. Each release column uses `G` for the
generated tables and `L` for linked sections, including older callbacks.

## Build and verification

```sh
for target in intl jp-intl usa oct26 sep28 eudemo eubeta opm jp; do
    make build TARGET="$target" || exit 1
done
python3 -B -m unittest discover -s tests -p test_regional_data.py
python3 -B -m tests.test_regional_source -v
```

The [altered-PAL test](../tests/test_regional_source.py) reads each link's
`progress.json` and joins its unit and input section names to the PAL
manifest. It verifies the real PAL hash, checks sizes and disjoint extents
and inverts every selected byte in a temporary in-memory copy, including
zero buffers and both sine tables. Only the packer's PAL read and expected
input hash change for that call. The repacked image must match both the
registered regional digest and the original disc ELF. Running the module
as shown requires all nine builds. No baserom file is written.

The ordinary EE compilation still uses `FFX_PARTIAL_EE`. A second
compilation uses the same unit flags, the disc macro (such as
`FFX_TARGET_INTL`) and the release
defines, with `FFX_DATA_ONLY` in place of the partial-text flag. This
exposes the C definitions behind the existing guards.
[asm_include.h](../include/asm_include.h) suppresses
handwritten assembly in this pass too, so no PAL assembly split is
needed for the data inputs. The sine includes are generated from
[the formulas](PAL_C_DATA_8C.md#sine-tables) before compilation.

[The selector](../tools/regional_data.py) reads the PAL section
manifest, the relocation inventory and the [regional map](../config/ee_data/intl.json).
It takes addresses and lengths from the layouts. It never needs a
linked PAL image. The published TSV is an output, outside the build path.
The selector requires exactly one mapped destination for every byte,
with a constant displacement within each object. It checks the count
and total size, known aliases, compiler symbols, section sizes and
absence of relocations. In particular, records containing pointers
cannot enter the selection just because some of their bytes are equal.

Only the selected sections survive `objcopy`. Symbols and all code
from the second pass are stripped to keep them from changing the text
link. The regular linker places each retained section in its own
`.partN` in `units.elf`. It uses the PAL linker's `SUBALIGN(1)` for
explicit byte addresses. For example, the SJIS classification array
starts at `0x309e79` despite its input alignment of eight. Each part
must match the requested address, size and original release bytes.

The [packer](../tools/target_image.py) reconstructs the required set
from the recipe and matches every unit, input section, address and size
against the linked output. It reserves those bytes before copying
retail slices, retaining the address translation for pointers into
those ranges. Missing parts, conflicting writers or a stale report
fail the build. The final ELF must also match the local original and
its registered SHA-256.

The pilot produced a 4,738,968-byte ELF with SHA-256
`af5ab6f39e848b575000f1e9f167def93e23bf222c7ef504ddd8874326d23f1c`.
All 2,106,204 bytes of `.text` match the previous link. Running
`python3 -B -m tools.targets verify intl` in Docker with only the Korean
input files and an empty build tree reproduced the partial `units.elf` and
`progress.json` byte for byte. The full image still requires PAL.

For a negative check, changing byte 17 of the linked SJIS array in a
scratch copy stopped the comparison at file offset `0x20ae8a`. Removing
or renaming the section field failed at `0x309e79`. Each failure
invalidated the image and image report. Restoring the part and its
metadata restored the registered digest.

## Five exclusions for Korean International

These are the only exceptions among the 509 objects free of relocation
sites. The first three have regional values supplied by the existing
recipe. Addresses below are PAL origins.

* `0x326ed0` — `g_MenuSaveProductTestKr`, 13 bytes. The regional
  save identifier is written at `0x328d50`.
* `0x567eb0` and `0x567eb1` — `g_TkLang` and `g_FFXVideoMode`, one
  byte each. The regional settings are at `0x569d70` and `0x569d71`.
* `0x373820` — `g_OpPartHeapBuf`, 524,288 bytes. The target has a
  named heap anchor in a fill region. The recipe gives that region no
  PAL origin. Keeping the fill avoids claiming a reduction in retail
  copies where none exist.
* `0x551f00` — `g_OpuCurrentScriptSub`, four bytes. The map projects
  these zeros to both `0x553da0` and `0x553dc0`. The latter address
  carries the regional name. The selector rejects multiple projections
  even when both contain zeros.

## Relocations in Korean International

92 objects covering 47,824 bytes contain 3,622 relocation sites. The
3,404 function references include 27 references to 12 functions whose
addresses come from the separate assembly link. The other 3,377 resolve
through the EE function report. The 218 data references point into
`.data` (110), `.rodata` (100) and BSS (8). A follow-up would need
regional definitions for those symbols, including section-relative
references and addends, plus a check of every relocated word.

Current writers for those objects include the 30,496 callback bytes,
2,424 bytes of pointer fixups and 14,904 copied bytes. Each existing
writer would have to yield exactly the fields it currently owns. One
example is ATEL command 0x1eb. Its word at PAL `0x30aa7c` still comes
from a copy at `0x30c8fc` because both versions use function address
`0x133a10`. The relocation inventory preserves that reference. This
pilot does not change any relocation-bearing definition.

## Eight additional images

The eight links take **13,115,448 bytes** from the new sections. This
counts shared definitions once per image. Entirely zero objects account
for 12,750,656 bytes. The other objects contribute **364,792 bytes**,
including **317,320 nonzero bytes**, matching the pilot estimate. Of those
nonzero bytes, 56,152 come from hand-written C and 261,168 from generated
arrays. These figures exclude older linked data and callbacks.

The following links give the full exclusion lists by PAL address. The
counts include zero buffers. Each layout starts with 509 eligible objects
before exclusions.

* [Japan International](../config/ee_data/jp-intl.json) links 504.
  The map duplicates four bytes of `toPad`, omits two save IDs and has
  separate language and video settings. Unlike Korea it maps the entire
  524,288-byte particle heap.
* [USA](../config/ee_data/usa.json) links 494 and
  [October 26](../config/ee_data/oct26.json) links 487. A byte match
  would miss two conflicts. `g_AtelCardSlotUsedMask` is 32 bytes before
  its projection. The map splits `toPad` and its symbol is four bytes
  later. Both retain US name conversion, HDD title and grid settings.
  The preview also changes battle settings, grid nodes and module arguments.
* [September 28](../config/ee_data/sep28.json) links 472. Its card
  directory maps 48 bytes twice. It shares the early name entry layout,
  save ID and grid differences with the European previews.
* [European demo and beta](../config/ee_data/eudemo.json) each link 474.
  They share a layout and both keep the PAL language and video bytes.
  Each compiles with its own disc macro and passes an independent comparison.
  [OPM](../config/ee_data/opm.json) links 471. Its menu lacks the PAL
  text item and it uses separate language and video settings.
* [Japan](../config/ee_data/jp.json) links 417. Its 92 exclusions include
  smaller save register fields, extra menu item IDs and a different CDVD
  library layout. These exclusions are independent of the 92 objects with
  relocations filtered out before selection.

The first JP data compile failed in [the movie unit](../src/game/movie/movie_157798.c).
Its 16-entry callback table references `Native_b00f_DebugPrint`, which
the JP build omits. The full table now shares the handler's JP guard.
The existing callback writer still supplies the 15 Japanese entries.
The same selector takes six independent movie sections (143 bytes)
without importing that table or changing the text pass.

## Verification of the eight additional images

The last of the eight links passed about 16 minutes after work began.
The [altered-PAL test](../tests/test_regional_source.py) passed for all
nine regional images, covering 14,253,058 bytes across the nine copies.
The 3,793 newly selected input sections matched their regional originals
individually. All nine regional text images, text placements, function
addresses and the 92 inventory rows for objects with relocations matched
the pilot at `03b621abc`.

All ten packed files matched the registered SHA-256 digests and local
originals after each commit. An independent build from empty target
directories reproduced all ten `units.elf`, `progress.json`, `hasm.json`
and `ee.elf` files. It reused the verified PAL load segment and assembly
split. The entire pass took about 31 minutes including verification.

The PAL control and shifts of 0x100, 0x140 and 0x2000, the pointer review
and 584 uncompressed effects per shift matched the pilot. Independent
checks reproduced the ten overlay reports and verified six distinct
sound drivers. The host and Docker suites covered all 251 tests between
them, with disjoint skip sets of 14 and 20.

## Pilot checks and timing

The pilot took about 30 minutes including parallel checks. The first
complete Korean link was ready after 13 minutes. The regional build
itself took about two minutes while other checks were running. A
second clean EE build reproduced all ten packed files, EE reports
and assembly reports. All ten images matched their original files
and registered hashes. The six distinct sound drivers also matched.

PAL control and growth variants 0x100, 0x140 and 0x2000, the pointer
audit and all 584 effect payloads for each shift matched 8c. Independent
overlay checks passed for all ten releases. The host and Docker runs
covered all 241 tests between them, with disjoint skip sets of 14 and
20. The published object inventory was reproduced from the final links.
