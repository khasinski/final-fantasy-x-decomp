# PAL overlay subject probes

The input was the 63 unchanged PAL numbers in `config/effect_names.tsv` at f6d69bcbda. The separate JP-only entry 08860 was outside the experiment. Two independent PAL boots reached the requested start callback for every one of the 63 numbers. This measures entry only. Some test scenes never completed.

The [probe records](overlay-probes.tsv) give eight high-confidence names, 36 medium-confidence descriptions and 19 numbers retained. Of the 44 visual guesses the split is 5, 31 and 8. The names describe visible motifs, actors explicitly requested or behaviors borne out by callback traces. They make no claim of original source spelling. An actor request proves that the code asks for that slot. It does not show which character model a particular story script supplies. A battle harness cannot reproduce the field script, map or its camera.

## Unmodified opening

Four no-input boots of the original PAL ELF reached the same opening animation. In the first pair the active vector appeared at resident frame 3885 and cleared by 4431. Save-state previews at frames 3930–3931, 4130–4131 and 4390–4391 show lettering appearing over Tidus at sunset, the full FINAL FANTASY X logo and its fade. In the second pair the same scene began at 3885 and cleared at 4431 and 4432. Compare the first eight words at 0x1b00000 and the JAL at 0x1b00c60 with member 711 of the PAL effect archive. They all matched twice. The first pointer alone, 0x1b00a08, is ambiguous with 476. ATEL flag 0 went high and the counters at +0x4c0 and +0x518 advanced past 500. No trap or TLB miss was logged on these opening runs. This identifies **09755_title_logo**.

## Controlled runs

Use PCSX2 2.8.2 with a temporary copy of the Europe/Australia disc, a fresh data profile per boot, a copied SCPH-39001 BIOS, disabled memory cards, a distinct PINE slot and muted output. Use the settings from `tools/shift_boot.py` with the software renderer and nominal speed 4. Capture only emulator save-state previews inside the profile. No global screenshots or user saves are needed.

1. For a test-only ELF follow `tools/fire_probe.s` on unshifted PAL. Preserve the call to MsBattleProcess at 0x11b338. The test trampoline used the unvisited sphere grid code at 0x258400, with a scratch mailbox at 0x257000. This ELF must never be used to enter that menu. Start MsBattleExe(0,1,0,0) at frame 80, wait at least 100 ticks with the first character and model available, then save an initial state before submitting a request. The fixture shows Tidus fighting three fish. A Fire control gave a visible flame and an overlay return PC of 0x1b01ebc.
2. Restore the initial state before each effect. Submit the decimal effect number via the mailbox, call MsEventEffectRead(number) once, wait for byte 0x662618 to reach 3, then call MsEventEffectStart(0). Compare the first word of the loaded overlay against that member of the PAL archive and check that the start call returned. Two profiles passed this check for all 63 entries. Capture around +23 and +89 resident frames where active. Timing is relative to the first sample in or after the start call.
3. For scripted effects use PINE to set bit 0 of 0x58e420 about five frames after starting. In a separate pair of 39 trials, hold it through the +27 and +67 previews and set bit 1 around +86. Later tests held bit 0 past +200 or used the flag specified in the [probe records](overlay-probes.tsv). For effect 641 set bits 0 through 9 together. Each flag test used two separate emulator boots. Some particles are off-camera or wait for bound field models.
4. For actor and particle traces, use entry trampolines on the two AtelGetCharHandleFromBindPC variants at 0x13b0f8 and 0x13b150, Ch_ElemGetPos at 0x107428, _pppStartPart at 0x267658 and _pppRunPart at 0x267fa0. Record the overlay caller return PC, first two arguments and call count, replay displaced instructions and resume. The final field in the [probe records](overlay-probes.tsv) is decimal slot at hexadecimal return offset relative to 0x1b00000. Each of the 30 rows with listed slots reproduced the same slot and return offsets across two independent boots. The short trace rerun skipped 44 after its traps and timed out during the load of 0. Both had already been attempted in the two full sweeps.

## Distinguishing variants and limitations

Two extended runs with flag 0 held show FINAL FANTASY X INTERNATIONAL at +525 for 662. Both extended runs show GAME OVER on white for 671 and FIN on white for 713 around +352 and +525. The paired controls 670 and 712 instead darken the battle background. FIN alone is ambiguous between languages. The Spanish suffix follows MsSetCountryName mapping language 5 to Spain, the game-over selection of 712 for that language, and the same lettering and banner in the white variant.

The unpacked PAL data also pair 713 with 712. Compare 212,998 bytes at
offset `0x2508a` in 713 with the same length at `0x25efa` in 712.
They match exactly (SHA-256 `0fa5e3dadb4042ab7d46f18951172603e41bfd14088f25c8f9c6886a69a35ee9`).
Neither 670 nor 671 contains this block. Only 712 has a confirmed direct
selection by language 5. The label for 713 describes the corresponding
white variant. Its ordinary caller remains unidentified.

The synthetic setup produced missing-character accesses, including TLB warnings on 42, 45, 484, 505 and 540. The emulator limits repeated warnings. Treat bindings in those cases as requested IDs only. Both attempts at 44 trapped at 0x1b02c54. Similar art in named spells or a plausible location in a visual note did not establish a command or story event. The field-specific names avoid those unproven associations.
