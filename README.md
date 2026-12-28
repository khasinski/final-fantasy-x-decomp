# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

A C reconstruction of Final Fantasy X for PlayStation 2 (PAL, `SCES_504.90`).
The code compiles to the same bytes as the original game.

**Nine distinct resident EE executables match byte for byte across ten discs.**
These cover PAL, Japan, both International editions, US retail, September 28,
October 26, the OPM demo and the executable shared by the EU demo and beta.

Across the eight distinct [non-PAL programs](docs/TARGETS.md), linking shared
sources with release-specific variants accounts for 99.29% of EE `.text`.
Reassembling 57 functions per program and checking alignment brings that
to 100%. These builds use shared data and assembly from the verified PAL input.
All six distinct `IOPSOUND.IRX` files also match byte for byte.
All 710,130 detected battle-effect function instances match across the
nine distinct sets of overlays. [Coverage and limits](docs/TARGETS.md#battle-effect-overlays)
describe what the check includes.
Run `make targets` to see which releases are available locally.
The progress figures below apply to PAL.

**Status:** every function known to be compiled from C has matching C code. The work now is readability:
naming things, recovering types and removing compiler workarounds.

[Progress](#progress) · [Getting started](#getting-started) · [Documentation](#documentation) ·
[Contributing](#contributing) · [Use of AI](#use-of-ai) · [License](#license)

## Progress

| Part | Matched | Coverage | Not in C |
|---|---:|---:|---|
| Main executable | 11,409 functions | 100% | 213 handwritten assembly functions (18,328 bytes) |
| Battle-effect overlays (584) | 99,548 function instances | 100% | None |
| Sound driver (`IOPSOUND.IRX`) | 422 functions | 100% | 67 SDK import stubs |
| VU1 microcode | 1,788 instructions | 100% | Built from [`vu/*.vsm`](vu) |

Coverage leaves out [proven handwritten assembly](docs/ASM_POLICY.md), which was never C.
The 24 Sony SDK modules for the IOP are [listed](docs/IOP_VU_INVENTORY.md) but not decompiled.

The [code map](docs/codemap.svg) shows every part of the game as tiles. Open it and hover over a tile for details.

<details>
<summary>Coverage in bytes, with handwritten assembly included</summary>

| Scope | Bytes matched in C | Known function bytes | C share |
|---|---:|---:|---:|
| Main executable | 2,054,844 | 2,073,172 | 99.12% |
| Overlays, counting every copy | 17,342,680 | 17,342,680 | 100% |
| Combined | 19,397,524 | 19,415,852 | 99.91% |

The main executable includes six C functions and four assembly entries at the start of `.text`.
The assembly count includes 34 routines (8,240 bytes) with portable C alternatives.
The PS2 build selects their assembly implementations.

Many overlays share code. Counted once each, the overlays have 4,219 distinct function bodies, an estimated
1,576,788 bytes ([report](docs/overlay-progress.json)).

</details>

For current numbers, run `python3 -P tools/status.py`. To redraw the map, run `python3 -P tools/codemap.py`.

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
