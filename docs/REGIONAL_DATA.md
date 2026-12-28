# Korean International data pilot

The `intl` build links **504 individual objects** from 119 owners using
the addresses already in the regional recipe. The 8c estimate of 254
objects and 44,605 bytes was the intersection across all nine non-PAL
images. Korean International has the largest set of eligible objects
with nonzero contents. It adds 67 such objects and 2,318 bytes to that
intersection. Of their 101 owner files, 96 have whole-unit text links.

## What changed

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

The [README breakdown](../README.md#international-korea-initialized-data)
counts final writers. The older 1,296 bytes of whole-unit C and 30,496
bytes of callback tables are separate from this change. PAL still
supplies 829,286 bytes directly and 2,528 bytes through pointer relocation.
The Korean disc supplies the reference for comparison. Its data is never
copied into the output. The [inventory](pal_c_data.tsv) gives the owner,
object name and per-release count. The `intl` column uses `G` for the
generated tables and `L` for linked sections, including older callbacks.

## Build and verification

```sh
make build TARGET=intl
python3 -B -m unittest discover -s tests -p test_regional_data.py
```

The ordinary EE compilation still uses `FFX_PARTIAL_EE`. A second
compilation uses the same unit flags, `FFX_TARGET_INTL` and the release
defines, with `FFX_DATA_ONLY` in place of the partial-text flag. This
exposes the C definitions behind the existing guards. The only guard
change is in [asm_include.h](../include/asm_include.h). It suppresses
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
cannot enter the pilot just because some of their bytes are equal.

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

## Five exclusions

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

## What the relocation-bearing objects need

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

## Other releases

These are estimates from the pre-pilot inventory, the address maps,
known symbols and direct byte comparisons. The counts exclude zero-only
storage, which is listed separately. They include both sine arrays.
Together the eight images have 364,792 candidate bytes, including
317,320 nonzero bytes. The sum counts shared definitions once per
image. No other release has opted into the new linker path.

* USA has 314 candidates, 45,754 bytes and 39,804 nonzero bytes.
  Another 1,594,571 bytes are zero storage.
* October 26 has 309 candidates, 45,707 bytes and 39,763 nonzero bytes.
  Another 1,594,563 bytes are zero storage.
* September 28 and OPM each have 293 candidates, 45,453 bytes and
  39,570 nonzero bytes. Zero storage is 1,594,551 and 1,594,531
  bytes respectively.
* The European demo and beta each have 295 candidates, 45,455 bytes
  and 39,572 nonzero bytes, plus 1,594,551 bytes of zero storage.
* Japan has 254 candidates, 44,605 bytes and 38,830 nonzero bytes,
  plus 1,568,423 bytes of zero storage.
* Japan International has 320 candidates, 46,910 bytes and 40,639
  nonzero bytes, plus 1,614,915 bytes of zero storage.

The USA and October 26 estimates already exclude two misleading
byte matches. The regional address for `g_AtelCardSlotUsedMask` is
32 bytes before the projection. The mapping splits `toPad` and its
regional symbol is four bytes later. Japan International is the closest
next candidate. Each estimate still requires compilation under the
actual release flags, symbol checks and a complete relink.

## Checks and timing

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

Allow roughly one to two hours for the other eight images if the
release-specific defines preserve the candidate layouts. This estimate
allows several minutes per recipe to check exclusions and symbol
conflicts, then a shared verification pass. It excludes any work to
recover differing initializers or relocate address-bearing objects.
