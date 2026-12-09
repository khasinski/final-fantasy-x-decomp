# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

| Part | Files | Code in C | Decompilable C | Functions in C |
|---|---:|---:|---:|---:|
| Main ELF | 1 | 94.52% | 100.00% | 11,380 / 11,612 (98.00%, 232 in assembly) |
| Completed overlays | 403 | 100% | 100% | 403 / 584 full (+173 with only policy assembly remaining = 576 / 584) |
| Partially decompiled overlays | 181 | 69.19% | 98.88% | 81.35% distinct bytes across all overlays (95.65% decompilable distinct) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 99.02% | 100% | 422 / 422 functions in C. The full 90,240-byte `.text` matches, including 67 SDK import stubs. |
| VU1 (`.vutext`) | 2 | 100% | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) |

**About 87.29% of known EE code** (**99.65%** excluding handwritten policy assembly) by code size across Main ELF + 584 battle-effect overlays.
All 584 overlays combined are **86.42%** matched in C (**99.60%** of decompilable overlay code, excluding 2.29 MB of handwritten VU0/MMI policy assembly). **576 / 584 = 98.6%** of containers have zero open C bytes.
Overlay sizes and function counts are estimates; shared code counts in each overlay. See the [IOP & VU1 inventory](docs/IOP_VU_INVENTORY.md) and visual [code map](docs/codemap.svg).

Resident C-body coverage includes routines with handwritten sequences explicitly marked `DEBT(FAKE)` in source.

Every one of the 584 known overlays now has matching C code.
Run `python3 -P tools/status.py` for current numbers.

## Getting started

You'll need Python 3, Docker and your own PAL game ISO.
See the [build instructions](docs/BUILD.md).

For contributors: [source layout](docs/LAYOUT.md), [coding style](docs/STYLE.md)
and [overlay guide](overlays/README.md). Join the project [Discord](https://discord.gg/arQfTWVf95) to coordinate work and chat.

## License

Project-authored source is released under the [MIT License](LICENSE).

This repository contains no game data, proprietary SDK files or compiler binaries.
Final Fantasy X and related trademarks and copyrights belong to Square Enix.
