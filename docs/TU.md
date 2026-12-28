# Translation Units (`config/tu_map.tsv`)

`config/tu_map.tsv` and `config/units.txt` reconstruct the original object boundaries (`.o` translation units) across `.text` (`0x00100108..0x00300500`). Each unit in `config/units.txt` corresponds to a source file under `src/game/` or `src/sdk/` (see [docs/LAYOUT.md](LAYOUT.md)).

The checked-in boundary study groups the catalogued functions into **375 translation units** (median size `0xDE0` bytes).
Run `python3 -P tools/find_tus.py --out /tmp/tu_map.tsv` after the PAL split
to compare a fresh estimate. Current symbol evidence can change the grouping.
The `source:` annotations identify overlapping [renamed build units](SOURCE_NAMES.md)
by address. The analysis adds them after estimating boundaries and confidence.

The build places `sdk/crt0` and `game/main/sg_gs_stub` before the inferred units.
The first five functions of `tu_000` live in `game/chr/chr_model.c`, followed by
the rest of the unit in `game/chr/chr.c`.

The split in `tu_127` lets the linker align `game/yi/yiDebugText.c` to 256 bytes.
Its 8×8 font and path helpers stay together when the preceding debug code
changes size. The Korean International build adds the GIF DMA queue in
`game/op/op_deferred.c` and the color, lighting and overlay filters in
`game/op/op_filter_*.c`. [The extra unit list](../config/extra_units.txt)
records each release, its source path and any additional handwritten
functions to count separately. The color filter has a 528-byte VU0 routine.

## Signals Used for Boundary Detection

- **Section monotonicity**: The linker concatenates `.text`, `.data` (`0x00300500`), `.rodata` (`0x00568F00`), `.lit4` (`0x0057C680`, `$gp = 0x00584670`), `.sbss`, and `.bss` in the same object order. Each translation unit owns a contiguous, monotonically advancing pool in each section.
- **String literal pooling**: `ee-gcc 2.9` pools identical string literals within a single translation unit, while `ee-ld` does not merge literals across `.o` files. Two functions referencing the same string literal address must belong to the same TU (139 no-cut intervals), whereas two copies of the same string literal in `.rodata` must belong to different TUs (103 hard separations).
- **Source diagnostics.** The boundary finder recognizes 41 distinct C filenames in PAL `.rodata`. PAL also contains `moviefunc.ac`, outside the finder’s filename pattern. The [inventory by release](SOURCE_NAMES.md#source-name-inventory) covers all 60 names across the ten discs, including 58 ending in `.c` and two in `.ac`. A filename identifies the source of a call. A matching build unit can contain parts of several such sources.
- **Four-byte function alignment** helps identify runs built with different alignment settings. The boundary finder groups starts at `4 mod 8` that lie less than `0x400` bytes apart and uses the edges as candidate object boundaries. In newlib it marks the assembly objects (`memcpy` at `0x002EEF1C`, `strcat` at `0x002F032C`), which have `.align 2` where the compiler writes `.align 3`.
- **Local data inversions and private callees**: Within a single TU, a later function may reference an earlier local datum (`i < i'` with `data(i) > data(i')`), and static helper calls cluster tightly within the unit.

## Segmentation and Confidence

`tools/find_tus.py` solves a dynamic program maximizing modularity subject to the hard separation and no-cut constraints:

- **`high` (15 TUs)**: Bracketed by hard separations (`__FILE__` transitions, duplicate string literals, or four-byte alignment runs) with zero positional slack.
- **`medium` (97 TUs)**: Bracketed by hard evidence or stable across resolution parameters (`gamma = 5..80`) within `0x100` bytes.
- **`low` (263 TUs)**: Inferred from soft locality edges (data pools, call locality, and symbol prefix runs in `config/names_map.tsv`).

newlib is not an estimate: each of its units is one file of the original source, and the files laid end to end reproduce the
range (docs/LAYOUT.md).

## Build Units (`config/units.txt`)

`config/units.txt` lists the resident build objects in link order. Outside newlib they follow the TUs of `config/tu_map.tsv`, with byte-neutral object splits recorded in `config/unit_splits.tsv`, such as:

- **Library boundary splits (2)**: `0x002D98A8` (`game/platform/ffx_mode` vs `sdk/libgraph/libgraph`) and `0x002E2830` (`sdk/libipu/ipu` vs newlib `e_acos.c`).
- **Compiler flag splits**: Units where a subset of functions requires distinct compiler flags in `config/cflags.txt` (`opu_vector`).
