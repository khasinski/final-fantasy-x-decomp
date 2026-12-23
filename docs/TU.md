# Translation Units (`config/tu_map.tsv`)

`config/tu_map.tsv` and `config/units.txt` reconstruct the original object boundaries (`.o` translation units) across `.text` (`0x001008D8..0x00300500`). Each unit in `config/units.txt` corresponds to a source file under `src/game/` or `src/sdk/` (see [docs/LAYOUT.md](LAYOUT.md)).

The boundary analysis is implemented in `tools/find_tus.py` (`python3 -P tools/find_tus.py`), which partitions the 11,610 catalogued resident functions into **375 translation units** (median size `0xDE0` bytes).

## Signals Used for Boundary Detection

- **Section monotonicity**: The linker concatenates `.text`, `.data` (`0x00300500`), `.rodata` (`0x00568F00`), `.lit4` (`0x0057C680`, `$gp = 0x00584670`), `.sbss`, and `.bss` in the same object order. Each translation unit owns a contiguous, monotonically advancing pool in each section.
- **String literal pooling**: `ee-gcc 2.9` pools identical string literals within a single translation unit, while `ee-ld` does not merge literals across `.o` files. Two functions referencing the same string literal address must belong to the same TU (139 no-cut intervals), whereas two copies of the same string literal in `.rodata` must belong to different TUs (103 hard separations).
- **`__FILE__` assertions**: 41 distinct source filenames (`src/chr/chr.c`, `tklib.c`, `rcbg*.c`, `meswin.c`, `eiProg/pppYanagi.c`, etc.) appear in `.rodata` and anchor exact TU names and boundaries.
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

- **Library boundary splits (2)**: `0x002D98A8` (`game/platform/ffx_2D9730` vs `sdk/libgraph/libgraph`) and `0x002E2830` (`sdk/libipu/libipu_2E2220` vs newlib `e_acos.c`).
- **Compiler flag splits**: Units where a subset of functions requires distinct compiler flags in `config/cflags.txt` (`particle_266A48`, `opu_29DC40`).
