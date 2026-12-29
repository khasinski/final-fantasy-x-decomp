# Regional estimate for PAL objects with relocations

The [PAL inventory](pal_c_data.tsv) contains **92 objects with 3,622
relocations in 47,824 bytes**. Both International releases have a single
matching destination for every object after translating the pointers.
The intersection across all nine releases is **65 objects, 24,728 bytes
and 1,708 relocations**. The first release to try would be `intl`, where
all 92 pass and the [data pilot](REGIONAL_DATA.md) already established
the placement checks.

This is a static estimate. The regional links still use their existing
callbacks, retail data and recipe writes for these objects. The comparison
used the existing PAL objects and regional symbol reports. It did not
compile or link a new set of initializers.

## Complete objects by release

Byte counts include internal padding. Zero and nonzero counts come from
the regional originals at the matched addresses. Function and data
columns count relocation sites within the accepted objects. The final
column counts distinct PAL function names absent from the combined regional
reports across **all 92** objects, including rejected ones.

| Release | Objects | Bytes | Nonzero | Zero | Function | Data | Missing |
|---|---:|---:|---:|---:|---:|---:|---:|
| intl | 92 | 47,824 | 10,951 | 36,873 | 3,404 | 218 | 0 |
| jp-intl | 92 | 47,824 | 10,945 | 36,879 | 3,404 | 218 | 0 |
| usa | 90 | 35,968 | 8,575 | 27,393 | 2,612 | 218 | 3 |
| oct26 | 89 | 35,776 | 8,523 | 27,253 | 2,612 | 204 | 3 |
| sep28 | 80 | 29,032 | 7,131 | 21,901 | 2,212 | 150 | 8 |
| eudemo | 82 | 29,104 | 7,182 | 21,922 | 2,212 | 168 | 10 |
| eubeta | 82 | 29,104 | 7,182 | 21,922 | 2,212 | 168 | 10 |
| opm | 82 | 29,104 | 7,154 | 21,950 | 2,212 | 168 | 10 |
| jp | 67 | 24,800 | 5,198 | 19,602 | 1,578 | 148 | 30 |

Counting each image separately gives 308,536 bytes, including 72,841
nonzero bytes. The current callback linker already supplies 171,164 of
those bytes. Replacing the complete objects would eliminate **117,896
bytes copied directly from PAL**, of which only 1,356 are nonzero.
A further 19,456 bytes come from PAL pointer fixups and 20 from an
explicit recipe write for ATEL table 9.

| Release | Existing callback bytes | Direct PAL bytes | PAL fixup bytes | Recipe bytes |
|---|---:|---:|---:|---:|
| intl, jp-intl | 30,496 | 14,904 | 2,424 | 0 |
| usa | 19,472 | 14,096 | 2,400 | 0 |
| oct26 | 19,472 | 13,960 | 2,344 | 0 |
| sep28 | 15,004 | 12,092 | 1,932 | 4 |
| eudemo, eubeta, opm | 15,004 | 12,092 | 2,004 | 4 |
| jp | 11,212 | 11,664 | 1,920 | 4 |

Grouped rows give counts per image. A future link must split existing
writers at the selected boundaries. For instance, the USA callback run
at `0x309954..0x309d50` crosses from ATEL table 5 into table 6 at
`0x309ba8`. Only table 5 passes. Dropping the entire run would remove
callbacks still required by table 6.

## How the estimate was measured

1. Check each original ELF against the SHA-256 in
   [targets.json](../config/targets.json). Use PAL objects and verified
   `progress.json` and `hasm.json` reports from the pilot at `03b621abc`.
   Match each report's digest to its release. The beta and demo share
   the same map but were checked against their own originals.
2. Read the input sections in [c_data.tsv](../config/c_data.tsv) and the
   corresponding PAL object relocation records. All 3,622 sites are
   `R_MIPS_32` and agree with [fields()](../tools/pal_fields.py).
   All 33,336 remaining bytes match the original PAL section contents.
   There are 91 input sections. The OPUS command table and
   `jtbl_00373518` share one section and both pass in all nine images.
3. Require a whole or partial text owner, one constant displacement over
   the entire object using [destination()](../tools/regional_data.py),
   agreement with known regional symbols and aliases, and no overlap
   between accepted objects. Compare every byte outside relocation words
   directly with the corresponding regional bytes.
4. Identify each PAL function in [funcs.txt](../config/funcs.txt).
   Check named references and local text offsets against the PAL object,
   then compare the resolved regional function address with the actual
   little-endian word. For data, translate the pointer through the
   [regional section and BSS maps](../config/ee_data) and check the
   regional word and any known symbol. For section references also
   require the translated base plus the original addend to agree.
   Reject the entire object on any failure.
5. Intersect the passing ranges with the callback placements in the
   regional report and the relocated pointer sites. Check the remaining
   writers against the inventory. The four-byte exception is
   `Native_9000_DebugPrint` at offset 12 in `g_AtelNativeTableId9`,
   supplied by [the early initializer](../tools/ee_demo_data.py).

## Which records need variants or better maps

* **USA and October 26.** The two last handlers in `g_AtelNativeTableId0`,
  `Native_0259_SetMessageSpeed` and `Native_025a_GetAsiaMode`, have zero slots
  at the projections of PAL `0x30b158` and `0x30b16c`. Table 6 maps only
  2,192 of 2,208 bytes and lacks `Native_6089_ScreenShakeKind9`.
  October 26 also reorders the primary IOP module list, moving the
  sound pair ahead of the memory card and HDD entries.
* **September 28, both European previews, OPM and Japan.** All five
  exclude ATEL tables 0, 6 and 7, the primary IOP list,
  `g_AbmapPppProps`, the menu configuration items and all four row
  lists. The English option is absent. Removing its 48-byte entry
  changes the last two offsets in `g_TkMenuConfigRowListOtherLangHdd`
  from 432 and 480 to 384 and 432. The nine individual addresses
  translate correctly, but the [C indices](../src/game/menu/tk/tk_config.c)
  would still point one row too far. September 28 also has no PAL
  projection for `g_AtelErrorNames` or `g_AtelPartyNameFormats`.
* **Japan alone** excludes another 15 objects. ATEL tables 11 and 12
  lose handlers including `Native_b00f_DebugPrint` and
  `Native_c05d_SetLang`. The two extra Sphere Grid start lists, the
  secondary IOP list and the kernel patch table have no complete
  mapping. The kernel patch owner and `kCopy` are absent. The other
  nine exclusions have matching contents at named addresses, as
  detailed below.

### Matches outside the estimate

The following direct symbol checks found possible map corrections.
They are excluded above because the current projections fail.

* September 28, both European previews and OPM duplicate the first
  eight bytes of the 1,280-byte `g_AbmapPppProps`. The entire table
  matches at the named base in each. Japan instead drops a 40-byte
  property record. September 28 also matches all 44 bytes of
  `g_AtelErrorNames` at `0x30d928`.
* Japan's six SA tables match at their named addresses starting with
  `g_SaMenuCondFuncTable` at `0x3028e0`. The map splits the condition
  table, starts the next four tables eight bytes too late, and covers
  only 24 of 32 bytes of `g_SaGroupLeaveHooks`. For example,
  `g_SaMenuSetFuncTable` is at `0x303058` and projects to `0x303060`.
  Three other direct matches are `g_AtelOperationsEmpty` at `0x2fef78`,
  `g_HddMenuEnterFunc` at `0x302868` and `g_TkMenuHddProcTable` at
  `0x3005b8`. These nine objects total 2,328 bytes.

## Link requirements

The current [selector](../tools/regional_data.py) strips symbols and
rejects relocation sections. A future implementation needs to retain
the required relocations and bind each reference to the regional
definition without importing a second copy of the owner's code.

* In PAL, 2,733 function references use externally named symbols and
  671 use local `.text` offsets. The latter need the identity of the
  function in the regional object because its code may have moved.
  In every release, 27 references to 12 functions require the separate
  assembly report. The EE function report alone is insufficient.
* Of 218 PAL data references, 156 use named externals and 62 refer to
  local data sections, including 32 nonzero addends. Both International
  releases need 110 destinations in `.data`, 100 in `.rodata` and eight
  in BSS, counting references. In each, 144 distinct external data
  names are absent from the target symbol dictionary. Section translation
  locates their bytes, but a linker still needs explicit bindings.
* Recompile with each release's defines, check the resulting symbol
  extents and relocations, transfer ownership only of verified ranges,
  and compare the linked sections and final image with the originals.
  The estimates above do not establish that the conditional C sources
  already emit the required layouts.
