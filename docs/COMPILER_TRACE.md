# Why did the compiler do that?

[tools/ctrace.py](../tools/ctrace.py) compares one function in the working tree with the
committed (matching) version and prints the reasons for each register and for
the instruction order. It takes seconds, so it suits experiments. Verify the
unit as usual afterwards.

```sh
python3 -P tools/ctrace.py src/game/battle/ms_1A56F8.c MsNearRag
python3 -P tools/ctrace.py overlays/group11/09206/ovl_09206_a930.c effect_script_op_loop --all
```

`--all` also prints the trace of the matching version. It shows what a pin or a
barrier forces, so it is the place to look for the difference. Both versions use the
headers of the working tree, so do not change a header in the same experiment.

`--try variants.c` compiles many versions of the function inside its unit and ranks
them by their distance from the matching code. The file holds complete
definitions, each after a line `//// title`, with helper functions if needed.
With `--show TITLE` it also prints the whole diff of the variants with that text in
the title; `--context N` sets the lines around each difference.

## Setup

The tool needs `build/ctrace/cc1`, a build of the game's compiler that writes the
trace when the environment variable `EE_TRACE` names a file. The compiler is not
in this repository. It was built from the GCC source on Sony's DTL-S13010 disc:

1. Apply the disc's own patch (2.9-ee-991111 to 2.9-ee-991111-01).
2. Run [trace_patch.py](../tools/cc/trace/trace_patch.py) in its `gcc` directory.
3. Configure `libiberty` and `gcc` as 32-bit programs (`gcc -m32 -fcommon -std=gnu89
   -fno-strict-aliasing -fwrapv`) with `--target=ee --enable-languages=c
   --enable-c-cpplib --with-gnu-as --with-gnu-ld`, and `make LANGUAGES=c cc1`.

For all 408 units of the main program that the original compiler builds, this
`cc1` with tracing switched on writes the same assembly as the original.

## Reading it

```
local b1 p95 'sum' line 12 -> $3  priority 10000 (refs 2, life 8..10, calls 0)
    not $2: p99, life 6..14
```

Variable `sum` (pseudo-register 95, first set on line 12) got `$3`, because
pseudo-register 99 occupied `$2` during instructions 6..14. Names and lines
appear only where the compiler still has them.

- **local** variables live within one basic block and get their registers first.
  **global** ones live across blocks and take what is left, in the order printed.
- Higher **priority** chooses first. It grows with the number of uses (`refs`) and
  falls with the length of the lifetime (`life`).
- **preferred / suggested**: the value is copied to or from that hard register, or
  is computed from it. This beats the usual order.
- **only next to it**: the lifetimes do not overlap, but the allocator avoids a
  register freed a moment ago, to leave the scheduler more freedom.
- **sched1** runs before register allocation, **sched2** after it. Each line names the
  first rule that decided between the two best instructions. *order in the
  source* means that swapping the statements swaps the instructions.

## From a reason to the source

A pin says which register. The trace says why the compiler wanted another one,
and that usually names the missing piece of source.

- `MsNearRag` needed its angle in `$f12`, but the trace showed `$f13` *preferred:
  used together with it*, from `b - a`. A value that arrives as the argument of an
  inline function is a separate variable. Two small inline functions
  (wrap an angle, add a delta) gave the original code.
- `PadShoulderHeld` needed its result in `$2`. The trace showed that `$2` was taken by
  a local value in the first block. `if (a && b) return 1; return 0;` sets the
  result later than a variable initialised with 0, and matched.

Do not swap one device for another: a new pin, barrier, `volatile` or dummy use is
not a result. If no natural form is found, leave the function as it was.
