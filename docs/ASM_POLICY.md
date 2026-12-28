# Assembly Policy

The resident ELF (`SCES_504.90`) contains C code compiled with `ee-gcc 2.9-991111-01` alongside handwritten assembly routines (kernel stubs, VU0 macro-mode routines, R5900 MMI routines, and Sony SDK assembly).

The rule is simple: **write C where `ee-gcc` produces the exact bytes from C, and keep assembly as `INCLUDE_ASM` where it cannot.** Never wrap assembly bodies inside C functions via `__asm__`; the only exceptions are the narrow, evidence-bound cases in §4–§6.

## 1. Function Classification

| Kind | Description | Representation | Progress Accounting |
|---|---|---|---|
| **C** | Matches from C89 source | Function body in `src/<unit>.c` | Counted as matched C |
| **Switch** | Uses a `.rodata` jump table | `INCLUDE_ASM` + `INCLUDE_RODATA` until decompiled | Counted as remaining convertible code |
| **Handwritten** | Uses instructions `ee-gcc` never emits, or handwritten SDK/kernel asm | `INCLUDE_ASM`, listed in `config/handwritten.txt` | Reported separately as policy assembly |

Functions that simply have not been matched yet remain plain `INCLUDE_ASM` and are **not** listed in `config/handwritten.txt`.

For functions with both an `INCLUDE_HASM` branch and a portable C fallback,
progress counts only the assembly selected for the PS2 build.

## 2. Switch Statements and Jump Tables

`ee-gcc 2.9` emits `switch` jump tables into the `.rodata` section of the translation unit. `tools/split_rodata.py` (invoked by `make split` after `splat split`) separates jump tables from the `.rodata` blob:

- Jump tables are written to `asm/nonmatchings/<unit>/rodata/jtbl_XXXXXXXX.s`.
- Intervening `.rodata` slices are written to `asm/data/rodata/piece_XXXXXXXX.s`.
- Section ordering and VMA addresses are recorded in `config/rodata_layout.txt`.
- Each assembly switch function is followed by `INCLUDE_RODATA("build/ee_asm/<unit>/rodata", jtbl_XXXXXXXX);`.

When compiling a C unit, `tools/ccwrap.py` renames the `k`-th compiler-emitted jump table in the object to `.rodata.cjt<k>`, and `configure.py` places either `.rodata.jtbl_XXXXXXXX` (when still in assembly) or `.rodata.cjt<k>` (when decompiled to C) at its exact address in the linker script.

### Decompiling a Switch Function

1. Inspect `asm/nonmatchings/<unit>/rodata/jtbl_XXXXXXXX.s` to determine the `case` targets and `default` bounds check.
2. Replace both `INCLUDE_ASM` and `INCLUDE_RODATA` with the C function in `src/<unit>.c`.
3. Keep C functions within a unit in address order so `.rodata.cjt<k>` matches `config/rodata_layout.txt` (`python3 -P tools/switch_status.py` checks ordering).
4. Declare string literals and `.rodata` constants referenced in that unit as `extern` symbols (`D_XXXXXXXX`) rather than inline literals so no extra `.rodata` sections are emitted before the jump tables.

## 3. Handwritten Assembly (`config/handwritten.txt`)

`tools/classify_asm.py` identifies functions containing instructions that `ee-gcc 2.9` does not generate from C:

| Category | Instructions / Criteria |
|---|---|
| `syscall` | `syscall` (EE kernel stubs) |
| `cop0` | `mfc0`, `mtc0`, `ei`, `di`, `eret`, `cache`, `tlb*` |
| `cop2` | `lqc2`, `sqc2`, `qmfc2`, `qmtc2`, `cfc2`, `ctc2`, `v*` (VU0 macro mode) |
| `mmi` | R5900 multimedia instructions (`p*`, `qfsrv`, `mfsa`/`mtsa`) |
| `sq-zero` | `sq $zero, ...` (`movti_internal` in `ee-gcc 2.9` requires a general-purpose register `d` for TI-mode stores and emits `por` + `sq` for zero stores) |
| `nop-loop` | Explicit `nop` delay loops |
| `sdk` | Handwritten Sony library routines |

`mult1` can also be emitted by `ee-gcc` for ordinary integer multiplication, as in
`AtelGetActorBufferSize`. Overlay 09397 at `0x01B02C30` also compiles to `div1` and `mflo1` for signed C division. The overlay classifier accepts these instructions as compiler output.

Note that ordinary `lq`/`sq` instructions are **not** handwritten markers: `ee-gcc 2.9` emits them for 128-bit `u_long128` (`__attribute__((mode(TI)))`) copies and struct moves.

### Including handwritten functions: `INCLUDE_HASM`

A function that stays assembly by this policy is included with `INCLUDE_HASM("<unit>", name)`, not `INCLUDE_ASM`.
This is the counterpart of a splat `hasm` segment (as used by e.g. Paper Mario and the Zelda decompilations): the
assembly is the final form of that function, not unfinished decompilation. `tools/eeasm.py` writes these functions to
`build/ee_hasm/<unit>/` at build time; like every other `.s` file derived from the ROM they are never committed.
`INCLUDE_ASM` in `src/` therefore always means work that is still to be done, and `tools/status.py` reports both
counts and warns when a function in `config/handwritten.txt` still uses `INCLUDE_ASM` (or the other way round).

In the battle-effect overlays `tools/overlay_map.py` marks an OPEN function as proven handwritten
(`HANDWRITTEN`, outside every denominator) in two cases: it is a byte-identical placement of a resident function from
`config/handwritten.txt` (listed in an optional `overlays/handwritten_aliases.json`), or its own bytes show it is assembly as a whole, i.e.
at least 3 trapping `add`/`addi`/`sub` instructions (which `ee-gcc` never emits; one alone may be a line of inline asm)
and at least 25% VU0/MMI/trapping instructions. A branch into another branch's delay slot is not enough: it shows a
`.set noreorder` asm block inside a C function, which the project reconstructs as C (resident `func_002ACD20`).
Everything else flagged by instruction class stays in the denominator.

Evidence that a function is handwritten, beyond the instruction classes above: instructions `ee-gcc` never emits
(`add`/`addi`/`sub` with overflow traps, which spimdisasm marks as `handwritten instruction`), the kernel registers
`$k0`/`$k1`, `$ra` kept in a VU0 register or a GPR across a call, assembler macros expanded through `$at` in units that
do not use the assembler `li.s` path (check this per unit: with `-Btools/cc/ee-as-delay/` gcc itself emits `li.s`, which
expands through `$at`), VU0/MMI instructions in branch delay slots, and code that jumps into the middle of another
function.

### Assembly with its original source: newlib

Twelve string routines of newlib are assembly in the original: `memchr`, `memcmp`, `memcpy`, `memmove`, `memset`, `strcat`,
`strchr`, `strcmp`, `strcpy`, `strlen`, `strncmp` and `strncpy`. They are in `src/sdk/newlib/libc/machine/r5900/*.S`, as written by
Cygnus in 1999 (their notice allows copying). The evidence:

- Each file assembled with the game's own toolchain gives the bytes of the program, with no change and no special flag.
- They start on 4-byte boundaries (`.align 2`), while every compiled function around them starts on 8.
- C for them only matched with register pins, empty barriers, another compiler version and different alignment
  flags for each file.

Assembly with a free original source is committed as a `.S` unit in this way. `INCLUDE_HASM` stays for the assembly without one.
newlib's portable C versions are in `src/sdk/newlib/libc/string/` for other platforms; `configure.py` leaves them out of the program.

## 4. Hardware Intrinsics

Single-instruction hardware primitives that appear inside ordinary C functions are provided as macros in `include/common.h`:

- `SYNC()` (`sync.l`) and `SYNC_P()` (`sync.p`)
- `EI()` and `DI()`
- `BREAK()` (`break 0`)
- `VU0_STORE_VF0(p)` (`sqc2 $vf0, 0(reg)`: store the constant vector 0,0,0,1)
- `u_long128` (`typedef unsigned int u_long128 __attribute__((mode(TI)))`)

### Tier 1: VU0/MMI code inside C functions is written as the original asm blocks

The game's C wrote its VU0 macro-mode and MMI code as GCC inline asm: one `__asm__ volatile` statement per contiguous
sequence of instructions, with the C values it reads and writes as operands (the style of Sony's `libvu0` and of the
game's own helpers). Write it the same way:

```c
__asm__ volatile("lqc2     $vf10, 0(%1)\n"
                 "vmul.xyz $vf10, $vf10, $vf10\n"
                 "vaddx.y  $vf10, $vf10, $vf10x\n"
                 "vaddy.z  $vf10, $vf10, $vf10y\n"
                 "vsqrt    Q, $vf10z\n"
                 "vwaitq\n"
                 "vaddq.x  $vf10, $vf0, Q\n"
                 "qmfc2.ni %0, $vf10"
                 : "=r"(dist) : "r"(v));
```

1. **One block per original sequence.** Instructions that are adjacent in the original and that no C between them
   produced go into one block. Split a sequence into several statements only where the bytes require it, i.e. where the
   compiler scheduled C code between the original's asm statements; a single instruction between C statements is a
   one-line `__asm__ volatile("vsub.xyz $vf26, $vf30, $vf31");`.
2. **Operands, not pins.** Pointers, counters and results enter and leave as operands (`"r"`, `"=r"`, `"+r"`,
   `"=&r"` for an output written before the last input is read; a `float` can be an `"r"` operand directly, the
   compiler adds the `mfc1`/`mtc1`). VU0 registers, `ACC`, `Q` and `$vf0` are named in the text. Hard GPRs appear only as
   clobbers of instructions that name them.
3. **Straight-line.** No branches or labels inside a block (see §6 for the exception); control flow, calls and integer
   work stay C.
4. Instructions `ee-gcc` never emits but the original wrote inside its asm (trapping `addi`/`add`, explicit `nop`,
   `sq $zero`, `cache`, `syscall`, `mfc0`) belong in the block like any other instruction; they are not debt there.
5. A fixed operation the game repeats (a 4x4 matrix product, a vector transform) may be a named macro or `static inline`
   with one block inside (`VU0_MUL_MATRIX(dst, a, b)` in `include/vu0.h`), with a comment saying what it computes.

Do not write new code as one wrapper macro per instruction (`VU0_LQC2(...)`, `VU0_OP("...")`): the original had no
such layer, and splitting a block into single statements changes scheduling and register allocation, which then needs
register pins and ordering barriers to undo. Older code was converted mechanically (each run of single-instruction
wrappers became one block wherever every function still matched; the remaining runs are plain one-line statements).
A function written this way counts as C.

## 5. Tier 2: whole-function inline asm (library code only)

Some functions are a single asm block by construction: the Sony `libvu0` leaf routines (`sceVu0ApplyMatrix`,
`sceVu0OuterProduct`, `sceVu0TransposeMatrix`, ...) were written in C files as one `__asm__ volatile(...)` each, and the
game's own tiny VU0 helpers follow the same pattern. For such a function (a straight-line or looping **leaf** routine
whose whole body is VU0/MMI code, no calls, no stack) the project may keep the body as one inline-asm block, generated
by `tools/vu0lift.py`.

Rules:

1. Only whole functions that are leaves and contain at least one VU0/MMI instruction. Nothing that C can express.
2. The function stays in `config/handwritten.txt`; `tools/status.py` reports it as an **inline-asm wrapper**
   (byte-exact, listed separately, never counted as C coverage).
3. Verification is bytes, as for everything else: `tools/vu0lift.py --check` compares each wrapper with the original
   encoding and exact size before `--apply` touches `src/`.
4. Translation units whose wrappers need the period assembler (it fills the `jr $ra` delay slot with the last asm
   instruction) get `-Btools/cc/ee-as-delay/` in `config/cflags.txt`; this is only kept when the whole TU still matches.
5. `lq`/`sq` alone is not a reason for asm (see §3); functions that contain nothing else are C candidates.

## 6. Hand-scheduled blocks inside compiled functions

Some large game functions were evidently C with hand-scheduled inline-asm loops: the prologue, epilogue, calls, flag
tests that pick a variant and packet assembly are plain `ee-gcc` output, while the VU0 transform loops inside show
hand-scheduling no compiler emits. Representing such a function as `INCLUDE_HASM` hides real C; representing the loops
as straight-line tier-1 blocks is impossible. The original structure, C around asm blocks, is kept, but only under all of these
conditions:

1. **The C part is really compiled code.** Prologue, epilogue, every call, and the control flow between and around
   the blocks are C, and that C reproduces the original bytes. A block may not contain a `jal`, the frame setup or
   teardown, or the branches that choose which block runs. A function that is one block, or whose C part is only glue
   around blocks, stays `INCLUDE_HASM` (or tier 2 for leaf library routines).
2. **Each block is backed by evidence in its own bytes.** It covers one contiguous region of the original showing
   hand-scheduling: VU pipeline-hazard `vnop`/`nop` padding, `.set noreorder` delay-slot use, trapping `add`/`dadd`
   arithmetic, or fixed scratch registers carried through a loop. Instructions at a block's edges that C can produce
   belong in C, not in the block.
3. **One block, one operation.** Each block is a named macro (or `static inline`) for one loop or operation, with a
   comment saying what it consumes and produces. Pointers and counters enter as operands; hard-wired registers are only
   scratch registers listed as clobbers. Prefer one shared macro over per-function copies when the same loop recurs.
4. **Marked.** The macro's comment starts with `INLINE_ASM:` and names the evidence from rule 2, so every such block can
   be found with `git grep INLINE_ASM:`. Reviewers reject blocks without it.

A function written this way counts as C. Deviations from the likely original around the blocks (register pins standing
in for operand constraints, ordering barriers, padding locals) are still marked with the usual `DEBT(...)` comments; the
blocks themselves are not debt.

Assembler caveat: `ee-as` 2.9 occasionally emits one stray `nop` inside a `.set noreorder` block, at a position that
depends only on how much text precedes it in the unit (it moves when unrelated code is added earlier, and disappears
when the listing option `-aln` changes the assembler's internal fragment layout). If a byte-exact unit with large asm
blocks breaks after an unrelated edit with a single extra `nop` and every later branch offset shifted by one, this is
the cause, not the block. Write branches as mnemonics; do not hard-code them as `.word`.
