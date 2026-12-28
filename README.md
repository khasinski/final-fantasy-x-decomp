# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

A C reconstruction of Final Fantasy X for PlayStation 2 (PAL, `SCES_504.90`).
<!-- status.py intro -->
The rebuilt main ELF matches the original byte for byte on all 10 identified discs.
<!-- status.py /intro -->

The matching build requires a retail ELF extracted from your disc. Most of
the initialized data still comes from that file. Three [experimental PAL
layouts](docs/SHIFTABILITY.md) reach the first scene in PCSX2. All 584
[PAL effects](docs/EFFECT_RELINK.md) relink for those layouts. Two ran with
the 8,192-byte shift. A [local +320 PAL disc](docs/PAL_DISC.md) with all
584 effects completed a menu-driven battle from a synthetic save.
Full-game shiftability remains unverified.

Some units use an assembler rebuilt from Sony's GPL sources with
[one fix](tools/cc/ee-as-delay/README.md) or
[two fixes](tools/cc/ee-as-delay-r5900/README.md).
[Non-PAL builds](docs/TARGETS.md) take both data and assembly from PAL.

[Progress](#progress) · [Code map](docs/codemap.svg) · [Getting started](#getting-started) · [Documentation](#documentation) ·
[Contributing](#contributing) · [Use of AI](#use-of-ai) · [License](#license)

<!-- status.py begin -->
## Progress

The discs use 9 distinct EE layouts and 6 distinct `IOPSOUND.IRX` drivers.
All of the rebuilt sound drivers match byte for byte.
The [release report](docs/progress.json) lists 8 unverified editions separately.
Run `make targets` to see which releases are available locally.

### PAL resident code

| Origin | Linked functions | Function bytes |
|---|---:|---:|
| C without emitted inline assembly | 10,746 | 1,651,000 |
| C containing inline assembly | 666 | 403,824 |
| Assembly from repository sources | 16 | 3,688 |
| Assembly generated from the retail ELF | 197 | 14,640 |

The [PAL catalogue](config/funcs.txt) counts 11,412 C entries.
The table counts 11,412 linked C functions, including local functions.
An inline assembly instruction from a macro or inlined helper puts the entire
function in the second row. Pinning a variable to a register emits no inline
assembly, so functions that only use register pins stay in the first row.
The [source report](docs/progress.json) counts 201 register pins across the tree.
See [how the counts work](docs/REPORTING.md).

### PAL initialized data

Packed PAL `.data` contains 2,525,596 bytes. The first split separates
entirely zero spans from spans containing any nonzero value. The last two
columns count individual bytes, including zeros inside pointers and records.

| Origin | Bytes | In zero spans | In other spans | Zero bytes | Nonzero bytes |
|---|---:|---:|---:|---:|---:|
| Typed C | 1,711,637 | 1,615,116 | 96,521 | 1,659,241 | 52,396 |
| Identified assets | 543,008 | 0 | 543,008 | 183,196 | 359,812 |
| Unclassified split | 270,870 | 149,046 | 121,824 | 215,267 | 55,603 |
| Linker fill | 81 | 81 | 0 | 81 | 0 |

[Identified assets](docs/PAL_C_DATA.md) remain in the disc split.
The [PAL data survey](docs/PAL_C_DATA_8C.md) separates generated tables
from manual definitions and describes the assets still counted in the
[unclassified remainder](docs/REPORTING.md#initialized-data-and-fixed-addresses).
The linker map covers 2,525,696 bytes, including
100 trailing bytes outside the packed section.
The link has 124 absolute symbols among 21,273 globals and
96 bytes between linked `.text` and the fixed start of `.data`.

### International (Korea) initialized data

The [regional pilot](docs/REGIONAL_DATA.md) links individual objects from
source compiled for `intl`. Its packed `.data` still uses the retail PAL
executable for the copied bytes and the original values of relocated pointers.
The Korean executable provides the comparison reference.

| Origin | Bytes | Zero bytes | Nonzero bytes |
|---|---:|---:|---:|
| Shared C definitions | 1,104,842 | 1,096,837 | 8,005 |
| Other linked C | 1,296 | 462 | 834 |
| Generated sine tables | 32,768 | 122 | 32,646 |
| Linked callbacks | 30,496 | 21,552 | 8,944 |
| Regional initializers | 56 | 37 | 19 |
| Copied from PAL | 829,286 | 413,717 | 415,569 |
| Relocated from PAL | 2,528 | 655 | 1,873 |
| Copied from Korean disc | 0 | 0 | 0 |
| Fill | 524,388 | 524,388 | 0 |

### Battle effects

Each unit or selected function is checked separately after relocation.
All 710,130 detected function instances match across the distinct layouts.
The denominator is heuristic. PAL has 17,342,680 detected function
bytes including repeated code and 1,576,788 bytes after
[relocation-aware deduplication](docs/REPORTING.md#battle-effects).

PAL VU1 microcode builds from [assembly sources](vu) (1,788 instructions).
The [Sony SDK modules](docs/IOP_VU_INVENTORY.md) are outside this scope.

Run `make progress` to regenerate the report and this section.
<!-- status.py end -->

## Getting started

You need Python 3.11 or later, Docker, the original compiler and your own PAL game ISO.
The [build instructions](docs/BUILD.md) cover the setup, including where to download the compiler. After that:

```sh
make image    # build the Docker image, once
make build    # compile and compare with the original game
```

The overlays and the sound driver have their own checks: see the [overlay guide](overlays/README.md)
and the [IOP guide](iop/README.md).

## Repository layout

| Path | Contents |
|---|---|
| [`src/game/`](src/game) | Game code: battle, menus, characters, event scripts, rendering, sound |
| [`src/sdk/`](src/sdk) | Libraries linked into the game: Sony SDK, newlib, libgcc |
| [`include/`](include) | Shared types and declarations |
| [`overlays/`](overlays) | Battle effects, loaded from disc when needed |
| [`iop/`](iop) | Sound driver for the I/O processor |
| [`vu/`](vu) | VU1 microcode |
| [`config/`](config) | Symbol names, addresses and link order |
| [`tools/`](tools) | Build, comparison and analysis scripts |

[Source layout](docs/LAYOUT.md) describes each subsystem and its address range.

## Documentation

**Reading the code**
- [Code tour](docs/CODE_TOUR.md): good places to start, and how the shared effect types fit together
- [Battle effects](docs/BATTLE_EFFECTS.md) and [overlay architecture](docs/OVERLAY_ARCHITECTURE.md)
- [Effect scripts](docs/EFFECT_SCRIPT.md)
- [IOP and VU1 inventory](docs/IOP_VU_INVENTORY.md)

**Working on the code**
- [Coding style](docs/STYLE.md), including how compiler workarounds are marked
- [Function names](docs/NAMES.md) and [translation units](docs/TU.md)
- [Assembly policy](docs/ASM_POLICY.md) and [VU0 code](docs/VU0.md)
- [Compiler tracing](docs/COMPILER_TRACE.md) and [`goto` evidence](docs/GOTO_EVIDENCE.md)
- [Portability](docs/PORTABILITY.md)

## Contributing

Pull requests are welcome. Clearer names, better types and fewer `DEBT(...)` markers help the most.
To list the markers, run `python3 -P tools/status.py --debt`. Every change must still build to the original bytes.

Join the [Discord](https://discord.gg/arQfTWVf95) to coordinate work and chat.

## Use of AI

AI tools took part in this decompilation. They helped with matching functions, cleaning up the code,
naming, tooling and documentation.

Matching code is checked by comparing the compiled bytes with the original game, whoever or whatever wrote it.
That check does not cover names, types and comments. They are our interpretation and can be wrong,
so please report mistakes.

## License

The code written for this project is under the [MIT License](LICENSE).
[src/sdk/newlib](src/sdk/newlib/README.md) is the original newlib source, under the permissive licences in
[COPYING.NEWLIB](src/sdk/newlib/COPYING.NEWLIB) and in the files.

This repository contains no game data, proprietary SDK files or compiler binaries.
Final Fantasy X and related trademarks and copyrights belong to Square Enix.
