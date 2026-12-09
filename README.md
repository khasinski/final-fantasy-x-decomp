# Final Fantasy X decompilation

[![Discord](https://img.shields.io/badge/Discord-Join%20the%20community-5865F2?logo=discord&logoColor=white)](https://discord.gg/arQfTWVf95)

Recreating Final Fantasy X for PS2 (PAL, `SCES_504.90`) in C,
with compiled code that matches the original game.

## Progress

C coverage excludes proven handwritten assembly from its denominator. For the overlays, each proven placement
matches every byte of a complete rebuilt resident `INCLUDE_HASM` function. Other VU0/MMI candidates remain
in the denominator until individually verified.

| Part | Files | Code in C | Functions in C | Proven handwritten asm (outside the counts) |
|---|---:|---:|---:|---|
| Main ELF | 1 | 100.00% | 11,399 / 11,399 | 213 functions, 112 KB (`INCLUDE_HASM`) |
| Completed overlays | 405 | 100% | 405 / 584 fully matched | none |
| Partially decompiled overlays | 179 | 85.86% | 173 of them have only VU0/MMI code left (proven handwritten parts excluded); 83.05% of distinct decompilable overlay bytes are C | 1.49 MB proven handwritten: copies of resident handwritten functions, plus functions whose own instructions prove asm (see `docs/ASM_POLICY.md`) |
| IOP (`IOPSOUND.IRX`) | 1 (+24 SDK) | 100% | 422 / 422 functions in C. The full 90,240-byte `.text` matches, including 67 SDK import stubs. | 24 Sony SDK modules |
| VU1 (`.vutext`) | 2 | 100% | 1,788 / 1,788 insns (14.0 KB microcode, built from `vu/*.vsm`) | none |

**About 95.17% of known EE code** is C by code size across Main ELF + 584 battle-effect overlays (proven handwritten assembly left out).
Across all 584 overlays, C matches **94.58%** after excluding the proven assembly (86.44% of all overlay code). Another 802,416 bytes flagged by the VU0/MMI heuristic remain open (205,024 distinct bytes).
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
