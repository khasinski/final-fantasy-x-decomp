# PAL battle effects on a shifted resident program

**All 584 PAL group 0x11 effects relink at +256, +320 and +8,192
bytes.** The retail link matches all 400,708,128 unpacked bytes. PCSX2
ran two relinked effects at +8,192. An event loaded automatically during
the opening sequence. A separate test started a battle and requested
Fire through the game's event effect loader.

## Reproduce

Use the [PAL build inputs](../README.md), the existing Docker image and
the verified local `baserom/group11.zip`. The first command builds the
resident images, compiles the effects and verifies every placement.

```sh
make shift-effects
make verify-targets
make verify-targets-hasm
make verify-targets-iop
python3 -B -m tools.check_effect_fields
```

The optional last command needs the other eight distinct EE layouts'
`units.elf` files and extracted group 0x11 archives. The matching build
does not consume any experimental output.

For the emulator checks set `BIOS` and `ISO` to an existing PS2 BIOS
and the original PAL disc image. The test machine used macOS, APFS,
PCSX2 2.8.2 and an SCPH-39001 BIOS. The Fire test also uses the build
container to assemble the temporary test code.

```sh
python3 -B -m tools.effect_boot --bios "$BIOS" --iso "$ISO"
python3 -B -m tools.effect_boot --bios "$BIOS" --iso "$ISO" --fire --seconds 55
python3 -B -m tools.shift_boot --bios "$BIOS" --iso "$ISO" --seconds 40
```

[The test](../tools/effect_boot.py) clones the ISO with `cp -c` into
a temporary directory under `/tmp` on the same volume. It checks the
original file against the PAL bundle, compresses one relinked container
using the disc's type 1 encoding and verifies it after writing the copy.
The directory also holds a private PCSX2 profile, BIOS copy and log.
Memory cards, cheats, patches and HostFS are disabled. The run uses no
save or controller input. PINE reads memory through a dedicated socket.
The temporary directory is removed on exit. The original ISO had the same
SHA-256 before and after the tests,
`fc4af9f66dbd14bbbf33d14c29e65eb3da10e85b1e514caccf57ded1d8362864`.

## What the relinker verifies

[The export code](../tools/effect_exports.py) reads the actual symbols
from each unstripped link and checks the loaded sections against the
packed image. It uses the original binding in each placement to identify
the export. Some old object names are ambiguous. For example, the
`dpadd` and `dpsub` imports have opposite spellings in the resident map.
Four interior addresses use explicit offsets from the caster, GS frame
entry and Opus handle pool. No nearest-symbol search is used.

* **852 moving exports** comprise 629 addresses used by object relocations
  and 223 particle callbacks. Three external debug addresses stay fixed.
  At +320, 131 exports move by 320 bytes and 721 by 256 because the
  [font alignment](SHIFTABILITY.md#link-design) absorbs 64 bytes.
* [The linker](../tools/relink_effects.py) builds 3,136 objects and
  applies 58,982 placements, including their literal sections. The
  compiled parts cover 17,488,189 distinct bytes. The rest starts as a
  copy of the unpacked container. All 4,581 repeated relocation sites
  agree. The overlap check also compares bytes without relocations.
* The retail pass reproduces every file. An independent comparison with
  `tools.overlay_disc.effects` decoded the 584 files directly from the ISO
  and matched every byte of the input bundle. The registered digest of
  file numbers, lengths and contents is
  `122275f9ba9ada937a603e264c0b2de89c3d80d85a205a31ddb07fdd48f4f794`.
* Each shifted pass checks 191,002 resident relocation fields.
  140,768 direct jumps, 25,544 low halves and 60 of 24,690 high halves
  change. Reconstructing the address with the signed low half checks
  the carry even when the high field stays equal. The 240,288 local
  fields and 1,179 external fields stay unchanged.
* The 166,372 changed instruction words and 42,355 callback pointers
  give **208,727 changed words per layout**. A separate comparison of
  the unpacked archives confirmed the total for all three layouts.
  All 584 files change in each. The three output digests differ.

## Data ownership

[`T6_PrOps`](../include/ffx/types_abm.h) has a leading word and nine
callback slots. [The particle loader](../src/game/particle/eiProg/ppp_266F10.c)
converts property indices to entries in this array. The
[field scan](../tools/effect_fields.py) starts at the table identified
by the object placement or follows a local vector of tables. It accepts
only function entries in the linked particle units and preserves null
slots, empty rows and local pointers. Three V6 wrappers need explicit
vector positions. File 9088 uses 25 named 60-byte records. Their local
`ppp` names and extra padding are checked separately.

The scan found 42,355 slots in 579 files. Files 9096, 9097, 9108, 9109
and 9753 have no confirmed slots. In Fire, for example, offset `0x58`
names `pppFloat4KeyIntegrateB` at `0x26ad28`, which becomes `0x26cd28`
under +8,192. An [independent check](../tools/check_effect_fields.py)
found the same symbol at a different address in the same slot of at
least one other EE layout for **every** accepted slot.

A numeric sweep of aligned words outside compiled instructions left
215,010 prefix candidates and 1,104,000 resource candidates unchanged.
The boundary uses the eighth header word when usable. An absent boundary
can put resource data in the prefix count. Of these candidates 255,559
matched a named address but none passed the same-offset comparison.
For instance `0x1a0000` occurs repeatedly in resources and happens to
name `rcefObjAnimeStart`. Such matches do not establish pointer use.
The scan can miss unaligned fields, encoded addresses, moved tables and
pointers into the middle of objects.

## Execution evidence

**Fire, file 9120, effect 76, [command 0x3042](BATTLE_EFFECTS.md).**
The compressed replacement uses 195,766 of 195,968 available bytes.
[The temporary probe](../tools/fire_probe.s) runs inside the existing
growth padding. It starts `MsBattleExe(0, 1, 0, 0)` at frame 80, waits
100 ticks with the first character model present, requests
`MsEventEffectRead(76)` and calls `MsEventEffectStart(0)` once loading
finishes. This exercises the real disc loader and callbacks. It skips
menu selection and does not establish combat damage or targeting.

[Fire's initializer](../overlays/group11/09120/ovl_09120_1e38.c) calls
`op_oef2_set2` at site `0x1b01eb4`. Its target moved from `0x2b4980` to
`0x2b6980`. The entry probe recorded the return PC `0x1b01ebc` and
resource argument `0x1b0d0c0` before replaying the original instructions.
The actor array and model pointers were `0xd95640` and `0xb930d0`.
[The burst counter](../overlays/group11/09120/ovl_09120_19f8.c) advanced
from 0 to 1, 2, 3 and 4 at frames 261, 266, 274, 276 and 279. State 6
was sampled at frame 322, the overlay pointer cleared by frame 325, and
the test continued to frame 477. A longer diagnostic run reached 958.

**Automatic event, file 9755, effect 711.** The compressed replacement
uses 220,396 of 220,744 bytes. This run uses the ordinary +8,192 ELF
without instrumentation. The [event update](../overlays/group11/09755/ovl_09755_main.c)
calls `AtelGetEffectFlag` at `0x1b00c60`. PINE observed the JAL target
`0x14ca50` in place of `0x14aa50`. At 179.14 seconds the game was at
frame 3,886 and the effect counter at 2. By 201.81 seconds the counters
were 4,420 and 536. At 203.32 seconds the overlay pointer had cleared,
the game reached 4,457 and the local counter and timeline read 545 and
544. Both final tests passed the EE exception and TLB checks.

**Negative controls.** With only object relocations applied, Fire
reached the resident call and then jumped to `0xdfb70080`. Event 9755
stalled at local frame 2 with a trap at `0x1b044e4`. Correcting the
particle slots let both complete. Forcing Fire before a battle had
loaded also produced missing-character TLB accesses. Waiting for the
character and model in an initialized battle removed those warnings.

## Local results and limits

Ignored `build/shift/effects/` holds the four export maps,
`report.json`, three shifted ZIP bundles, `fields.tsv.gz` with every
candidate and decision, and the two `boot-*.json` sample logs. The
logs give elapsed seconds, resident frame, local counter and either
event timeline or Fire state. Only the two tested replacements have
been checked for compressed fit. Original sector positions, sizes and
FAT entries stay unchanged. No combined replacement disc was built.

All ten standard EE images and six distinct IOPSOUND drivers matched.
The ordinary four-image first-scene test is separate from the two
effect runs. The control and three shifted builds all passed. Across
the host and Docker runs 203 tests passed, with 14 and 20 environment
skips respectively and no shared skips. The audit fixtures came from
the PAL bundle as in [stage 4](SHIFTABILITY.md#stage-4-verification).

```sh
python3 -B tools/status.py --check
python3 -B -m unittest discover -s tests -v
docker run --network none --rm -v "$PWD":/work ffx-decomp python3 -B -m unittest discover -s tests -v
```

No other release was shifted. Remaining work includes the
other 582 effects at runtime, packing the full group, more transitions
and hardware testing. This experiment provides no full-game coverage
percentage.
