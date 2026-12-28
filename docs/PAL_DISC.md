# A local PAL disc with all relinked effects

**The +320 PAL disc completed a random battle on Mi’ihen Highroad.**
It loaded all game code from the disc, with 584 repacked effects.
The [paired battle](#paired-battle-from-a-synthetic-save) used a
synthetic save to reach Lulu. A separate [ordinary playthrough](#travel-on-the-corrected-disc)
started at New Game, exposed one stale callback and reached Besaid.
The [follow-up audit](PAL_POINTER_AUDIT.md) reproduces the callback
failure statically and checks the remaining unchanged words.

## Rebuild and compare

Use the PAL inputs and the Docker build from [the effect relink](EFFECT_RELINK.md).
The packer needs Python 3.10 or later, a host C99 compiler, the Europe /
Australia ISO and space for one copy. Keep the output in a private temporary
directory outside the checkout. The command refuses existing files.

```sh
make shift-effects
work=$(mktemp -d)
python3 -B -m tools.pal_disc "$iso" "$work/test.iso"
```

The test uses the +320 link. The alignment before the font absorbs 64 bytes.
Everything after the font, including the globals sampled below, moves by
256 bytes. The packer checks the linked ELF against `build/shift/links.json`
and replaces the eight-byte return stub and its padding with 320 zero bytes
at file offset 0x10c8. There is no test routine, hook or battle trigger.
The packed file grows from 4,731,160 to 4,731,416 bytes. It still fits
between sectors 345 and 2656, where SYSTEM.CNF starts. Its ISO9660 record
gets the new length in both byte orders at offset 534634.

[The encoder](../tools/encode_effect.c) keeps the compression type of each
original file. Type 1 has a 2,048-byte history and matches up to 18 bytes.
Type 2 has a 4,096-byte history and matches up to 10 bytes. At each position
it considers the cost of the remaining suffix for every literal length and
dictionary match length, plus long and short runs of one byte. A three-byte
hash limits the search to potential matches. This is a fit check, with no
claim of globally optimal compression.

* All 323 type 1 and 261 type 2 members fit their original declared byte
  lengths. Effect 64 has the tightest margin at 324 bytes. Any overflow
  aborts publication. The loader stops at the zero command, leaving the
  original tail after it, including any sector padding.
* [The packer](../tools/pal_disc.py) writes 182,105,900 compressed bytes,
  the resident ELF and the eight length bytes. It rejects overlapping
  writes and compares every other byte against the original. All
  4,411,332,276 bytes outside those intervals match, including both file
  tables. Both images contain 4,598,169,600 bytes.
* A fresh directory walk and readback check the new length and the full
  ELF. The existing group reader reopens the disc tables, decompresses
  all 584 members and compares each ID and all 400,708,128 bytes against
  the verified `shift-140.zip` in order. Missing and extra entries fail.
* SHA-256 of the retail image before and after the build was
  `fc4af9f66dbd14bbbf33d14c29e65eb3da10e85b1e514caccf57ded1d8362864`.
  The zero-padded ELF gave
  `c61c39629aa2dd68126c9326ad9a21720d67f6fd1e071e876f99ef3b1882c279`.
  The test image gave
  `7cbc172ea42feea78f9b0c71c7faf7c022e4436ad51aad963228f744176dc6d3`.

## Emulator setup

PCSX2 2.8.2 on macOS booted directly from the ISO. PCSX2 reported
`cdrom0:\SCES_504.90;1`, entry 0x00100008 and game CRC A39517AB on
retail, A3913326 on the test disc. Use two new directories under
`$work` for `profile`. Copy the local BIOS to each profile's
`PCSX2/bios`. Use the settings in [shift_boot.py](../tools/shift_boot.py)
with slot 1 enabled on a fresh card, slot 2 disabled, the software
renderer, a separate PINE socket per emulator, audio muted and a
DualShock 2 pad. There is no host ELF override. Leave cheats, patches
and host file access off. Turbo speeds up long scenes.

```sh
/Applications/PCSX2.app/Contents/MacOS/PCSX2 -datapath "$profile" \
  -logfile "$profile/PCSX2/run.log" -batch -nogui -nofullscreen -fastboot -- "$image"
```

[The observer](../tools/pal_battle_trace.py) sends only PINE Read32 requests
and prints changes. Use one client at a time. In an early retail run after
the first boss, a second client timed out while the trace held the socket.
PCSX2 exited with SIGPIPE just as the first client disconnected and the
queued connection was serviced.

```sh
python3 -B -m tools.pal_battle_trace control --slot 29547 --seconds 120
python3 -B -m tools.pal_battle_trace shift-140 --slot 29548 --seconds 120
```

Read each numeric key as a character slot. Values are HP, MP, effect state
and overlay address. The trace includes reserve characters and can include
stale values while the arena is being reused. Compare stable turns against
the game display. `MsGetChr` indexes `g_MsBtlChrMemBase` (0x662570 on retail,
0x662670 shifted) with a 0xc50 stride. `MsGetRamChrHP` and `MsGetRamChrMP`
read +0x290 and +0x294. `MsEffectRead` sets the effect state (+0xabb)
and overlay pointer (+0xc4c). The overlay stays at 0x1b00000. A matching
first vector identifies a candidate spell, and a sampled JAL checks the
resident destination. Bytes can remain after a spell ends, so the vector
alone does not demonstrate execution.

## The bridge crash and its owner

The first shifted disc (CRC A3913266) reached the Zanarkand title, the
stadium movie, the two initial battles, a save at Zanarkand Overpass,
the tanker fight and the next movie. At the submerged ruins, the bridge
collapsed and PCSX2 paused with `Jump to unaligned address (PC: 0x000001eb)`
at resident frame 88,137. The event loader was in state 3 with overlay
0x1b00000. Its vector 0x1b045a0 identified effect 374 (file 9418). The
first difference from the relinked container was at +0xc1e75, well past
the resource boundary at +0xf530. The code at the front still matched.

* The EE stack at 0x7ff9c0 held 0x141b60, the return after
  `Script_Run` calls `AtelCallNativeWithResult`. The word at 0x7ff9b0
  was 0x1eb. The [dispatcher](../src/game/atel/atel_native.c) selects the
  integer callback for that operation.
* The slot at retail 0x30aa7c moved to 0x30ab7c. A PINE read found
  0x133a10 there, the old address of
  [Native_01eb_VibrateSetStreamCommon](../src/game/atel/atel_cmd_field.c).
  With 0x140 inserted, that address runs the epilogue of
  `Native_01de_VibrateWait3` (retail 0x1338d0), including a load of
  the return address from sp+0x30 and a tail jump to
  `Native_01dd_VibrateWait3Arg`. The stack also contained 0x133990,
  a return inside that wrapper. This explains the malformed return.
* The function list treated the preceding endless `Native_01ed_DebugHang`
  and the vibration handler as one 0x98-byte routine. Splitting it at the
  handler's prologue into 0x58 and 0x40 bytes restores the missing
  symbol and the R_MIPS_32 relocation in the data split. Regenerating
  the callback catalogue joins two runs. The eight target manifests keep
  the same 20-slot slice starting at 0x30aa8c, now index 52 from 0x30a9bc.
  A regression test checks the boundary and pointer classification.
* The four links now contain 0x133a10, 0x133b10, 0x133b50 and
  0x135a10 for growth of 0, 256, 320 and 8,192 bytes. Comparing the
  old and new +320 packed ELFs gives exactly two changed bytes in this
  one word. No overlay code was edited.
* For the replay, retail loaded the first disc's Zanarkand Overpass
  save. It reached Ruins – Underwater Hall and saved in slot 02.
  After shutting down PCSX2 I copied this test card to the other test
  profile. Both discs passed the bridge. The new disc had 0x133b50 at
  0x30ab7c in RAM. The event observer saw states 1, 3 and 5, followed
  by state 0 and a null pointer at frame 2,400. Tidus swam in the pool,
  fought the fish, escaped Geosgaeno and opened the main menu in
  Ruins – Corridor with 124/520 HP, 12/12 MP and 300 gil.

## Build checks

The relinker produced the same full report on both runs, including
`b1a06d5fb21ef622373ee310095372f6a9e4f35752c02d63ea5e7ed643425a75`
for +320. The corrected link and resident audit used the constituent
commands of `make shift-effects` after updating the callback slices.
All ten local EE ELFs compared equal to the respective original files.
The driver check verified six distinct IOPSOUND images across ten discs.
The eight releases without identified local inputs remain unverified.

```sh
make verify-targets
make verify-targets-hasm
make verify-targets-iop
python3 -B -m unittest discover -s tests -v
docker run --network none --rm -v "$PWD":/work ffx-decomp python3 -B -m unittest discover -s tests -v
```

With the PAL group extracted in the ignored audit directory, both
test runs discovered 210 tests. The host skipped 14 and Docker skipped
20. The skip sets were disjoint and there were no failures.

## Travel on the corrected disc

From slot 02 I saved in slot 03 at Ruins – Hall, collected the flint
and bouquet, lit the fire and beat Klikk. On the salvage ship I talked
to Rikku, went through the Sphere Grid tutorial and dived to the ruins.
During an underwater encounter, Special → Use → Grenade showed an
explosion and two overkills. At frame 74,731, Rikku (slot 6) was in
effect state 5 with 0x1b00000 and monsters 20 and 21 had 0/50 and
0/100 HP. This action uses an item. I powered up the machinery, defeated
Tros, saw the results screen and returned to the deck.

The corrected image saved successfully on Salvage Ship – Deck (slot 04)
and Unknown Sea (slot 05). On entering Besaid the emulator logged
`FMV started` at 1534.8408 s and `FMV ended` at 1537.2318 s. The beach
movie showed the Aurochs, then the game resumed the scene with Wakka.
These are PCSX2 log times with turbo enabled. I continued to the swim
with Wakka in Besaid and fought fish there. This route used only saves
created in the game and did not reach Lulu's first battle.

## Paired battle from a synthetic save

This was a separate **synthetic** starting state supplied for the test.
With both emulators closed, I set the ordinary cards aside and installed
two byte-verified copies of the supplied card in the isolated profiles.
The supplied card's SHA-256 stayed
`8a5895f85b6fbfd3e7929f02d642db6cba7b3e89bcaa34286464544b83414001`.
Slot 03 placed Tidus, Lulu and Wakka at Highroad – South End (event 95,
map 210, entrance 2, progress 734). HP and MP were artificially raised
to 1,500 and 100. The Auron/Raldo tutorial flag was already set.
These changes were confined to the starting save. Neither executable
contains code to start a fight, select an action or deal damage.

I sent the same keyboard events to both PCSX2 DualShock 2 mappings at
3× turbo. At the sphere I held Up+Right for 0.30 s, Up for 2.55 s,
then Right for 0.36 s and Up for 3.85 s. Both encountered a single
Dual Horn with 1,875 HP. These are wall-clock holds with pauses between
groups, not a frame-locked replay. For the battle I used Cross to confirm
Attack and target twice, then Down, Cross, Cross, Cross for Lulu's
Blk Magic → Fire and target. I repeated Attack for five more turns,
cast Fire again, then used Cross to finish the fight and advance results.

* **Retail.** Tidus and Wakka reduced the enemy to 1,740 and 1,634 HP.
  Fire showed 232 damage and left 1,402 HP at frame 4,573. The second
  cast took it from 842 to 617. Tidus was knocked out. The monster
  reached zero at frame 10,658 and the character base cleared at 10,822.
* **Shifted.** The opening attacks left 1,597 and 1,369 HP. Fire showed
  220 damage and left 1,149 HP at frame 4,604. The second cast took it
  from 512 to 291. Tidus survived. The monster reached zero at frame
  9,226 and the base cleared at 9,392.
* **Both.** Lulu's MP went from 100 to 96 to 92. The flame animation,
  damage numbers, victory, AP screen and return to the field were visible.
  Different enemy targeting and damage rolls changed who acted later.
  The two runs establish the same gameplay milestones, with no claim of
  identical random state, turns or frame timing.

In the first cast, character slot 5 held 0x1b00000 in states 2, 4 and 5.
At 0x1b00000 the first vector was 0x1b01e38, identifying Fire (file 9120,
effect 76). The JAL at 0x1b01eb4 was 0x0c0ad260 on retail and
0x0c0ad2a0 on the test disc. Its target moved from 0x2b4980 to 0x2b4a80.
State and pointer returned to zero at frames 4,621 and 4,650 respectively.
The second cast repeated the load and release (frames 7,715 and 7,750
for release). Frame numbers refer to the first observed sample of each
change. The trace used the commands above with `--seconds 310`.

On the way back both met a second group including a 390 HP White Element.
The turns diverged, so this was an additional functional check. Retail
Fire took it from 390 to 63. On the shifted disc earlier hits left 308
HP and Fire displayed 333 damage, defeating it. Both parties returned
to the field. The first, paired fight is the input comparison.

At the save sphere I wrote each profile's results to empty slot 04
(Highroad – South End, 1:14). PCSX2 logged card storage on both runs.
After fully exiting and restarting both emulators, I loaded 04 from
each card. The main menus showed 5,230 gil and the post-battle Sphere
Levels (Tidus 0 on retail, 3 shifted, Lulu and Wakka 4 on both).
Walking south changed the menu location to Luca – City Limits on both
discs. The earlier beach movie was part of the ordinary route.

No ISO, card or emulator state is part of the repository. The test
does not establish that all 584 effects run, that all scripts or areas
work, or that hardware or other regional versions can run shifted.
