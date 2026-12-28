# Coding Style

Source code targets C89 compiled with `ee-gcc 2.9-991111-01 -O2 -G0`. Functions must compile to byte-identical machine code. Avoid `#if 0` and `NON_MATCHING` alternatives.

## Register allocation and assembly

Prefer ordinary C. If the matching build needs a particular register allocation,
use a local binding such as `register s32 count __asm__("$16")` and explain the
constraint with `DEBT(REG)`. A binding emits no assembly instructions. Keep
the variable's type and purpose clear, and check every affected release when
changing or removing the binding.

An empty `__asm__` can constrain scheduling or keep an operand live. Document
the required ordering with `DEBT(ORDER)`. The [build report](REPORTING.md)
counts an emitted empty block as inline assembly. A register binding alone
leaves the function in the first C category.

Use the [assembly policy](ASM_POLICY.md) for instruction blocks, including
VU0/MMI helpers, system instructions and whole-function assembly. Keep
ordinary control flow in C. Do not paste disassembly into a C function to
force a match.

## Guidelines

- **Types and structs**: Define structs with meaningful member names when usage makes the layout clear. Use `u8 pad[N]` only for unused padding, and avoid raw byte-offset pointer arithmetic (`*(int *)((char *)p + 0x60)`) when a struct member can represent the access.
- **Function and global names**: Use applied symbol names from `config/names_applied.tsv` (see [docs/NAMES.md](NAMES.md)). Do not rename applied symbols manually or via `#define` aliases. Unidentified symbols retain their address-based names (`func_XXXXXXXX`, `D_XXXXXXXX`).
- **Prototypes**: Each function has one, in the header of its subsystem, that agrees with the definition. If the match needs another form, use `EE_PROTO`, `EE_ONLY`, `HOST_ONLY` or `NO_RESULT` (`include/common.h`). `python3 -P tools/portcheck.py --calls --list` reports what is missing.
- **Control flow**: Prefer structured C (`if`/`else`, `for`, `while`, `switch`). Use `goto` only when structured control flow cannot reproduce the target control-flow graph.
- **Headers**: Basic fixed-width and 128-bit types live in `include/common.h`. Subsystem declarations live in `include/ffx/`. Keep a single struct definition per type in `include/`.
- **Comments**: Document only non-obvious hardware, ABI, or codegen constraints.

## Pointer Width

The PS2 build has 32-bit pointers; the code should also stay correct with 64-bit ones. `python3 -P tools/lp64check.py [--list] [PATH ...]`
lists the pointer/integer conversions that would truncate an address (clang syntax pass, about 10 seconds, no effect on the build).

- Give the variable, field or parameter its real pointer type. If one slot holds either a number or an address, use a union with a pointer member.
- Use `uptr`/`sptr` (`include/common.h`) only where the address really is treated as a number: alignment, cached/uncached aliases, DMA tags.
- Not reported by the tool: `* 4` or `<< 2` strides over pointer tables, hard-coded offsets past a pointer field, `int` arrays that
  hold addresses. Use indexing, struct members, `offsetof` and `sizeof`.

## Debt Markers

When a byte match currently relies on a workaround, mark it on the same line or immediately above with `/* DEBT(KIND): reason */` so `python3 -P tools/status.py --debt` can track it:

| Kind | Meaning |
|---|---|
| `CAST` | Raw cast or offset arithmetic where the underlying struct type is not yet modeled |
| `FAKE` | Temporary variable, parameter, or qualifier introduced solely to steer register allocation |
| `REG` | Variable pinned to a hard register (`register T x __asm__("$N")`) to reproduce the original allocation |
| `ORDER` | Statements or declarations ordered specifically to match instruction scheduling or register allocation |
| `PADDING` | Dummy stack locals or struct fields needed only to match frame or struct size |
| `GOTO` | `goto` used where structured control flow is likely the original form |
| `TYPE` | Parameter, local, or return type width/signedness is provisional |
| `NAME` | Symbol or field name is provisional |

### Genuine `volatile` and `goto`

A `volatile` or `goto` that is the natural original form is not debt. Mark it instead with a reason comment, so every
occurrence is either tracked debt or explained:

- `/* volatile: reason */` for hardware registers (`... (HW MMIO)`), data shared with an interrupt handler or DMA, and
  SIF RPC end-callback arguments. A `volatile` that only steers load/store order or keeps a stack slot is `DEBT(FAKE)`.
- `/* goto: reason */` when the structured form would need a flag or duplicated code: leaving nested loops on a search
  hit, a tail shared by several branches, a cleanup or retry path. A `goto` that stands in for a plain `if`/`else`,
  `break`, `continue`, a loop or a `switch` dispatch is `DEBT(GOTO)`.

A state machine that jumps back to its `switch` (`again: switch (state) { ... goto again; }`) is genuine only with evidence
from the compiler for that function. This compiler aligns the top of every real loop to 8 bytes (`.align 3`) and moves
constants out of it, so a loop leaves traces. One of these is enough:

- the address where the jumps land (not the entry in front of it) is not a multiple of 8, so there is no loop;
- the loop forms (`for (;;)` with `continue`, with the common tail inside and outside, and with the switch value in a variable that
  is read in front of the loop and at the end of each pass) were compiled, all differ, and the first difference comes from the
  loop: the alignment, a constant moved in front of it, or the larger frame for such constants.

That excludes a loop, but not a step function that calls itself: `static inline void step(Task *task, int state)` with
`step(task, NEXT); return;` for every jump back. The compiler turns this self call into a jump and leaves no trace of a loop.
So new evidence must also say why this form is excluded: it was compiled and differs, the function keeps an array on its
stack (the self call then stays a real call), or a case ends in a tail call (`j f`; such a function is not inlined).

A tail call in a case can also be the evidence against the loop, when the loop forms were compiled and have `jal f` there.

Mark it `/* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */` and list the function with its evidence there. Without an
entry it stays `DEBT(GOTO)`. The rule is only for state machines: a `goto` for an early return, an `else`, a `break` or a shared
tail follows the points above, and failed attempts alone do not make it genuine.

`__asm__ volatile(...)` statements (VU0/MMI, see ASM_POLICY.md) are neither.

Unmatched functions remain `INCLUDE_ASM` (see [docs/ASM_POLICY.md](ASM_POLICY.md)).

## Verification

- Single function: `tools/m.sh <function_name>`
- Full resident ELF: `tools/m.sh`
- Battle-effect overlays: `python3 overlays/verify_overlays.py`
