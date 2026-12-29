# Reading and reproducing the build report

[progress.json](progress.json) records **where the matching bytes come from**.
Matching a disc says nothing about whether the same program will work at
different addresses. The report gives no whole-game percentage.

## Reproduce the report

Start at the repository root. Follow [BUILD](BUILD.md), [TARGETS](TARGETS.md)
and the [IOP guide](../iop/README.md) to install the period compilers, build
the Docker image and extract the inputs. Publication requires the resident
ELF, IOPSOUND.IRX and group11.zip for every registered disc with a known ELF
digest. Missing inputs or a mismatch stop publication. No disc bytes go into
the report.

```sh
make progress
python3 -B tools/status.py --check
```

The Make target builds PAL, verifies the per-release links, assembles the
PAL-derived functions, packs and checks the images, and verifies all the
sound drivers. It then runs `tools/status.py --publish`. This last step
examines compiler output, rebuilds and checks battle effects, checks the
resident hashes again, and writes the JSON and the marked README section.
Run the whole target after source changes. Calling the last step alone assumes
that the link artifacts and driver checks are current.

The default command shows the checked-in summary. `--json` prints the snapshot.
`--check` and the reporting unit tests compare the README with the result of
rendering that snapshot. Neither requires disc files or certifies that a
rebuild would produce the snapshot. Old partial source trees without a target
registry support a source-only estimate for compatibility.

## Scope and code origin

Each key in `targets` identifies an input disc. The European demo and beta
share a layout. Counts across layouts include it once. Registry aliases
never count as additional discs. `unverified` lists editions that have no
verified reference. The report covers the resident EE program, battle effects,
IOPSOUND and the VU1 packets in the resident executable. Other SDK modules
and external vector programs are outside the measurement.

For the EE, the generator reads nonempty, defined ELF `STT_FUNC` symbols,
including locals, within the packed `.text` range. The PAL link supplies its
symbol sizes. Other releases use the linked units and the separate placements
of the reassembled PAL functions. The generator rejects ambiguous names,
overlaps and unexplained nonzero bytes. The two embedded font bitmaps and
remaining zero-filled gaps have separate fields.

* `retail_assembly` comes from the PAL split, including variants reassembled
  for other releases. PAL kernel service wrappers also come from this split.
* `source_assembly` covers repository assembly, including startup, R5900
  newlib routines, whole-function assembly wrappers in the assembly policy,
  and the kernel services emitted by the non-PAL service macros.
* For remaining functions the period compiler emits assembly with the
  release defines and unit flags. A `#APP` inside `.ent` and `.end` assigns the
  **entire function** to `c_with_asm`. This includes emitted empty barriers
  and instructions introduced by a macro or inlined helper from
  `include/vu0.h` or `overlays/shared/draw/vu0_overlay.h`. A register binding, symbol
  alias, inactive conditional branch or unused helper alone does not emit
  such a block.
* `c` covers the other compiler functions. This designation allows intrinsics
  and compiler-specific C. It makes no portability claim.

The IOP split uses compiler markers and function sizes from the driver
objects. Where the period assembler omits a symbol size, the next function
start or the end of the unit bounds the interval.
The generator checks that the functions exactly partition each unit.
Alignment between units and the SDK import tables (including stubs) are separate. The driver packer constructs the initialized
sections from the repository's messages and initializers. VU1 has its own
instruction count from assembly sources.

### Why the old C counts disagreed

The snapshot at `ae2e35e24` reported 11,416 C entries. Its address cutoff
excluded the start of the executable. Including the current startup range
adds six C entries and four assembly entries. Eleven more R5900 newlib
routines and the two `SaExpandFields` routines moved into the assembly policy.
That gives 11,416 + 6 − 13 = 11,409 C catalogue entries. The old source
pattern also missed `Native_5010_ChrLoadSystemMgrp` in the later tree because
its conditional declarations precede a shared body.

The catalogue uses `config/funcs.txt` minus the embedded fonts and separates
`config/handwritten.txt`. The earlier PAL catalogue grouped three functions
with their preceding loops. The [bridge fix](PAL_DISC.md#the-bridge-crash-and-its-owner)
separated `Native_01eb_VibrateSetStreamCommon`. The [pointer audit](PAL_POINTER_AUDIT.md)
separated `InitThread` and `TkPowerOffCallback`. The catalogue and linker
now both count 11,412 C functions. These splits added no code bytes.
The README uses the report generator and labels both bases explicitly.

## Initialized data and fixed addresses

For PAL, the linker map gives the input sections from compiled objects and
from the split ELF. Unclaimed bytes must be zero. Each section reports the
packed extent plus its full `link_span`. In particular the linker includes
100 more bytes at the end of `.data` than the stripped file's section header.
Use `link_span` to reproduce measurements taken from the link map.

Packed PAL `.data` further divides `retail_elf` into `extracted_assets`
and `unclassified_blob`. The `assets` dictionary gives the measured length
of each identified resource. These spans must be disjoint and come
entirely from the disc split. See the [pilot](PAL_C_DATA.md) for the
header fields and limits of this count.

The `content` breakdown measures two different properties of packed PAL
`.data`. For each origin, `zero_bytes` and `nonzero_bytes` count byte values.
`zero_spans` and `mixed_spans` count bytes in ranges that are all zero
or have at least one nonzero byte. Split ranges at catalogue symbols,
changes of origin and the bounds of typed objects in C inputs. This keeps
zero buffers separate even when they share an input with other data.
Linker fill stays a separate origin.

For comparison, using only the 1,202 starts in `config/symbol_addrs.txt`
gives 769 zero spans (1,762,868 bytes) and 433 other spans (762,528 bytes).
That estimate omits 200 bytes before the first symbol, includes padding
in the preceding span and cannot establish individual object sizes.
The packed section has 2,057,785 zero bytes and 467,811 nonzero bytes.

After building the ten EE images, run `python3 -B -m tools.pal_data_report`
to reproduce [the object inventory](pal_c_data.tsv) for `config/c_data.tsv`.
It checks section sizes and pointer sites, then traces writes in each
regional recipe. [The PAL data report](PAL_C_DATA_8B.md) explains the
columns, the linker fill and the differences from the pilot. The
[next survey](PAL_C_DATA_8C.md) separates generated tables, manually
initialized objects and zero storage. Its [span list](pal_data_8c.tsv)
uses the original 8b input boundaries so the estimates remain comparable.

For other targets, `target_image` records each write in packing order. A later
initializer replaces the provenance of the underlying copied range.
`source` includes linked data and explicit initializers from code or release
recipes. `retail_elf` is the sum of direct PAL copies, translated pointers
read from PAL, and converted PAL records. The mixed particle and menu shape
conversions are charged in full to PAL. Untouched zero fill stays separate.

For all nine non-PAL images, `ee.data[".data"].content` counts zero and
nonzero bytes for each final owner. `c_data` covers hand-written sections
in the [regional link](REGIONAL_DATA.md), `generated` the two sine tables
and `linked` the older whole-unit C inputs. The [README](../README.md#initialized-data)
combines `c_data` and `linked`, groups `callbacks` with `recipe` and groups
`pal_relocated` with `pal_converted`. The PAL row splits the two generated
sections out of linked C using the map. Its `generated_in_source` field
is a subset of `content.source`. Each regional disc supplies the comparison
reference. Its `regional_disc` count is zero. In [the inventory](pal_c_data.tsv)
`G` identifies generated arrays and `L` includes the other linked sections.
A copied zero still belongs to the input ELF.

`fixed.text_total` adds whole unit placements, individual functions and the
separately placed PAL assembly routines. `linked_data_ranges` counts fixed
data ranges in the partial link. `data_writes_by_origin` counts operations,
including the initial PAL mappings and writes that override them. These
operations can overlap and should never be summed as unique ranges.

PAL `link` counts `STB_GLOBAL` symbols and the subset with `SHN_ABS`. It
reports literal assignments, fixed section starts and section-relative
placements in the main script separately from assignments in included files
and literal addresses in conditional `PROVIDE` definitions. A definition
through a split label has no literal address. The location counter `.`
contributes to section placement counts only. The space after linked
`.text` ends at the fixed `.data` start.
It measures a gap and does not establish that growing the program is safe.

## Battle effects

Each unit or selected function is compiled and checked individually after
relocation at the registered placement, including imports from other effects.
The verifier checks the bundle hash and exact covered intervals. It does
not link whole containers or establish that all their data is reconstructed.

The denominator is heuristic. The detector follows entry vectors, calls,
branches, prologues and apparent pointers, and splits spans at inferred
returns and tail calls. It can miss code, merge adjacent functions or split a
single function. A detected span touching an assembly-bearing compiler
function counts in full as C with inline assembly.

`detected_bytes` includes every copy. `distinct_bytes` sums each distinct
normalized instruction sequence once **within that disc**. The stricter
normalization in `overlay_map.normalize` masks inferred overlay-local jump
targets and address pairs while retaining resident addresses. It may treat a
constant as an address. This is an estimate of repeated code, independent of
the byte comparisons, which use the actual relocated instructions.

## Source quality

The [readability pilot](READABILITY.md) shows how the counts changed in
nine resident files and which compiler constraints still affect matching.

`quality.directories` groups tracked C, header and .inc files in `src`,
`include`, `overlays` and `iop/iopsound` by immediate parent directory.
Each occurrence counts, including declarations, unused headers and inactive
branches. Omitted keys in a directory mean zero. The scanner joins continued
lines before removing comments. It masks quoted strings and characters for
the simple counts and joins physical lines inside each file. Only the separate
`debt_markers` inventory intentionally reads comments.

To reproduce the simple counts in a temporary directory, run the following
from the repository root with grep supporting `\b`, `\w` and `\s`.
The cast patterns cover simple named pointer types and numeric literals.
They omit nested expressions and symbolic offsets.

```sh
d=$(mktemp -d)
python3 -B tools/status.py --grep-input > "$d/plain"
(
cd "$d" || exit 1
export LC_ALL=C
grep -Eo '\bfunc_[[:xdigit:]]{8}\b' plain | wc -l
grep -Eo '\bD_[[:xdigit:]]{8}\b' plain | wc -l
grep -Eo '\btemp_[[:alnum:]_]*' plain | wc -l
grep -Eo '\bvar_[[:alnum:]_]*' plain | wc -l
grep -Eo '\bphi_[[:alnum:]_]*' plain | wc -l
grep -Eo '\bgoto\b' plain | wc -l
type_re='\(\s*[a-zA-Z_]\w*(\s+\w+)*\s*(\*\s*)+\)'
num_re='(0[xX][[:xdigit:]]+|[0-9]+)[uUlL]*'
grep -Eo "\*\s*$type_re\s*\([^;{}()]+\+\s*$num_re\s*\)" plain | wc -l
grep -Eo "$type_re\s*$num_re\b" plain | wc -l
grep -Eo "$type_re\s*$num_re\b" plain | grep -Eo "$num_re$" > literals
mmio='^0x(1000[[:xdigit:]]{4}|1200[01][[:xdigit:]]{3}|1f80[1-f][[:xdigit:]]{3}|1f90[[:xdigit:]]{4})[uUlL]*$'
grep -Eic "$mmio" literals
grep -Eic '^(0x)?0+[uUlL]*$' literals
grep -Eiv "$mmio" literals | grep -Eivc '^(0x)?0+[uUlL]*$'
)
rm "$d/plain" "$d/literals"
rmdir "$d"
git grep -hEo '(asm|__asm__?)[[:space:]]*\([[:space:]]*"\$[a-zA-Z0-9_]+"[[:space:]]*\)' -- \
  'src/*.[ch]' 'include/*.[ch]' 'overlays/*.[ch]' 'iop/iopsound/*.[ch]' | wc -l
```

The pointer counts above give all casts, probable hardware registers, nulls
and remaining literals, in that order. The grep covers spellings currently
in the tree. The generator also maps cached and uncached MIPS aliases to
physical addresses before checking the EE register windows 0x10000000–0x1000ffff
and 0x12000000–0x12001fff and IOP windows 0x1f801000–0x1f80ffff and
0x1f900000–0x1f90ffff. These ranges are a heuristic.

The last grep is a cross-check for the current single-line register bindings.
For assembly in general, the scanner counts each statement or binding once at
its definition. It reads through nested macro parentheses, concatenates
literal fragments and follows named instruction macros. It separates
register pins, empty templates and symbol aliases, then looks for VU0/MMI
instructions, system operations and finally ordinary MIPS, in that order.
Ordinary quadword loads and stores alone stay in the last category. These
are lexical categories. They cannot establish which variant was emitted,
which is why the code-byte calculation uses actual compiler output.
