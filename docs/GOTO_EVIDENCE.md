# Evidence for genuine state machine gotos

[STYLE.md](STYLE.md) says when a `goto` back to the `switch` of a state machine is genuine. Every function with the marker
`/* goto: state machine, not a loop */` is listed here with its evidence.

- An address with "mod 8 = 4" is the label in the original program. The compiler aligns the top of a real loop to 8 bytes, so no loop starts there.
- A, B and C are the loop forms that were compiled: A is `for (;;)` with `continue`, B has the common tail inside the loop, C has it after the
  loop. The numbers count the assembly lines that differ from the original.

| File in src/game | Function | goto | Evidence |
|---|---|---|---|
| `atel/atel_145938.c` | `Atel_ChrRegCallback` | 18 | label at 0x001472D4 (mod 8 = 4); form C has the same instructions but .align 3 adds a nop |
| `atel/atel_145938.c` | `Atel_BattleEndMovieStep` | 1 | label at 0x00147A48; A/B/C differ by 95/95/96 lines: constants moved out of the loop, frame 160 instead of 64 |
| `chr/ch_120CF8.c` | `Sg_IdMatchChr` | 1 | label at 0x00121354 (mod 8 = 4); two loop forms differ by 76 lines: constants moved out of the loop |
| `menu/menu_235C38.c` | `TkMenuCtrlAskYesNoWindow` | 4 | label at 0x00235C74 (mod 8 = 4) |
| `menu/menu_235C38.c` | `TOMenuCtrlYesNoWindow` | 4 | label at 0x002360CC (mod 8 = 4) |
| `menu/tk/tk_220F30.c` | `TkBtlEndCtrl` | 21 | label at 0x00221934 (mod 8 = 4) |
| `menu/tk/tk_22B9F8.c` | `TkMenuCtrlEquip` | 8 | label at 0x0022C4E4 (mod 8 = 4) |
| `menu/tk/tk_22CE70.c` | `MenuSummon_GrowWindowCtrl` | 1 | label at 0x0022DB54 (mod 8 = 4) |
| `menu/tk/tk_22CE70.c` | `TkMenuCtrlSummon` | 8 | label at 0x0022E934 (mod 8 = 4) |
| `menu/tk/tk_22FB30.c` | `TkMn2CtrlSelItemsWindow` | 8 | label at 0x0022FD24 (mod 8 = 4) |
| `menu/tk/tk_237888.c` | `MenuWShop_BuyConfirmCtrl` | 3 | label at 0x00238F0C (mod 8 = 4) |
| `menu/tk/tk_23CBD0.c` | `MenuSaveLoad_ScanSlots` | 4 | label at 0x0023EDD4 (mod 8 = 4) |
| `menu/tk/tk_23CBD0.c` | `TkMenuCtrlSaveLoad` | 65 | label at 0x0023F2DC (mod 8 = 4) |
| `op/op_2B6B50.c` | `op_md_prim_ot` | 8 | All eight branches target the type switch at 0x2b8614 (4 mod 8). A/B/C add .align 3 and differ by 148/111/111 lines. |
| `op/op_2B6B50.c` | `op_md_prim_ot_fog` | 4 | Target 0x2bb3f8. A/B/C differ by 132/161/19 lines. A hoists DMA address 0x1000d000 into $fp. B hoists the high half of g_OpScratchStackIdx (loop dump insn 1025), merging the earlier address loads into $6. C first adds .align 3. |
| `op/op_2B6B50.c` | `op_md_path3` | 12 | Entry 0x2bd344 (4 mod 8). Two empty-group branches reach it directly. Ten load ptype in the delay slot and reach 0x2bd348. A/B/C first add .align 3 before the load, inserting a nop at 0x2bd344. Differences 1/11/1 lines. |
| `op/op_2B6B50.c` | `op_md_path3_fog` | 4 | Target 0x2c04a8. A/B/C differ by 66/53/45 lines. A first adds .align 3. B and C hoist the high half of g_OpScratchStackIdx (loop dump insns 810 and 804) into $6, changing the first address load. |
| `op/op_2B6B50.c` | `op_md_one8` | 4 | Target 0x2c64a0. A/B/C differ by 51/15/15 lines. In A the loop raises global priority of the g_OpDrawStats high half from 225 to 481 (10 to 16 weighted refs). It takes $fp before the switch, displacing g_OpScratchStackIdx from $fp to $2 at the first difference. B and C first add .align 3. |
| `op/op_2B6B50.c` | `op_md_one8_fog` | 4 | Target 0x2c8234 (4 mod 8). A/B/C all first add .align 3 at the type switch and differ by 15/15/15 lines. |
| `op/op_2B6B50.c` | `op_md_chara_path3` | 1 | Target 0x2c9efc (4 mod 8). The two lighting paths implement a single source redispatch. A/B/C add .align 3 and differ by 37/77/75 lines. |
| `op/op_2B6B50.c` | `op_md_ref_nolight` | 3 | Target 0x2cab84 (4 mod 8). A/B/C add .align 3 and differ by 42/64/64 lines. |
| `op/op_2B6B50.c` | `op_md_draw_zbuf` | 4 | Target 0x2cc1a4 (4 mod 8). A/B/C first add .align 3, inserting a nop at 0x2cc1a4. Differences 1/9/1 lines. |

Total: 190 in 22 functions.

## Overlays

| File in overlays | Function | goto | Evidence |
|---|---|---|---|
| `group11/09086/ovl_09086_effect_sequence.c` | `anima_summon_event_scene_task` | 2 | label at 0x01b06c9c (mod 8 == 4) |
| `group11/09114/ovl_09114_d258.c` | `ixion_summon_scene_task` | 2 | label at 0x01b0d2d4 (mod 8 == 4) |
| `group11/09115/ovl_09115_01b05698.c` | `aerospark_orbit_streams_task` | 2 | forms A/B/C all differ (dist 939/1041/1041): hoisted &D_01B00A88, $sp+16 and floats into extra saved regs ($23, $fp, $f21-$f23) |
| `group11/09115/ovl_09115_01b06060.c` | `aerospark_scene_task` | 2 | label at 0x01b0609c (mod 8 == 4) |
| `group11/09150/ovl_09150_1e68.c` | `ultima_scene_task` | 5 | forms A/B/C all differ (dist 781/787/854): frame 272->288 (+sd $20, $f20-$f22) and hoisted &D_01B011B0 before loop; goto nextActor stays DEBT(GOTO) |
| `group11/09188/ovl_09188_open_20f8.c` | `auto_life_scene_task` | 5 | label at 0x01b02154 (mod 8 == 4) |
| `group11/09190/ovl_09190_22f8.c` | `holy_scene_task` | 5 | label at 0x01b0232c (mod 8 == 4); non-redispatch goto next_item stays DEBT(GOTO) |
| `group11/09194/ovl_09194_01b058f0.c` | `energy_ray_camera_task` | 1 | label at 0x01b05954 (mod 8 == 4) |
| `group11/09196/ovl_09196_01b064e8.c` | `anima_summon_viewport_task` | 1 | forms A/B/C all differ (dist 52/52/52): frame 64->80 (+sd $18) and hoisted constants 1 and 10001 before loop |
| `group11/09199/ovl_09199_01b0a628.c` | `ixion_thors_hammer_caster_task` | 2 | label at 0x01b0a644 (mod 8 == 4) |
| `group11/09199/ovl_09199_01b0ae08.c` | `thors_hammer_arcs_task` | 1 | label at 0x01b0ae2c (mod 8 == 4) |
| `group11/09199/ovl_09199_c000.c` | `ixion_thors_hammer_scene_task` | 8 | forms A/B/C all differ (dist 2520/2520/2548): frame 432->448 (+sd $23) and hoisted &D_01B06E30, &D_01B06D30 before loop |
| `group11/09208/ovl_09208_01b0c458.c` | `thors_hammer_caster_task` | 2 | label at 0x01b0c474 (mod 8 == 4) |
| `group11/09208/ovl_09208_dfa0.c` | `thors_hammer_scene_task` | 8 | label at 0x01b0dff4 (mod 8 == 4); non-redispatch goto check3F stays DEBT(GOTO) |
| `group11/09230/ovl_09230_27d8.c` | `blast_punch_scene_task` | 2 | forms A/B/C all differ (dist 785/773/779): hoisted &D_01B01780, &D_01B01160 and floats into extra saved regs ($19, $23, $f20-$f21) |
| `group11/09245/ovl_09245_2c08.c` | `heave_delay_task` | 1 | forms A/B/C all differ (dist 36/36/36): hoisted constants 1, 10000, 90 into $7/$5/$6 before loop |
| `group11/09245/ovl_09245_2e70.c` | `heave_launch_task` | 1 | label at 0x01b02ea4 (mod 8 == 4) |
| `group11/09245/ovl_09245_3628.c` | `heave_scene_task` | 2 | forms A/B/C all differ (dist 679/679/691): hoisted &D_01B00A90, &D_01B013E0, &D_01B01120, &D_01B01380+48, $sp+16 and $f21-$f22 before loop |
| `group11/09246/ovl_09246_24f8.c` | `tail_scene_task` | 1 | label at 0x01b02534 (mod 8 == 4) |
| `group11/09247/ovl_09247_2698.c` | `meteor_decal_wait_task` | 1 | forms A/B/C all differ (dist 36/36/36): hoisted constants 1, 10000, 90 into $7/$5/$6 before loop |
| `group11/09247/ovl_09247_29e8.c` | `meteor_rock_task` | 1 | label at 0x01b02a14 (mod 8 == 4) |
| `group11/09251/ovl_09251_2a78.c` | `electrocute_scene_task` | 3 | label at 0x01b02ab4 (mod 8 == 4) |
| `group11/09316/ovl_09316_2438.c` | `leaping_swing_delay_task` | 1 | forms A/B/C all differ (dist 36/36/36): hoisted constants 1, 10000, 90 into $7/$5/$6 before loop |
| `group11/09316/ovl_09316_26a0.c` | `leaping_swing_scene_task` | 4 | forms A/B/C all differ (dist 523/523/535): hoisted %hi(D_01B00530) and floats into extra saved regs ($fp, $f21) before loop |
| `group11/09317/ovl_09317_2ee8.c` | `double_reaper_delay_unlink_task` | 1 | forms A/B/C all differ (dist 36/36/36): hoisted constants 1, 10000, 90 into $7/$5/$6 before loop |
| `group11/09317/ovl_09317_32e0.c` | `double_reaper_slash_task` | 4 | forms A/B/C all differ (dist 322/322/407): frame 304->320 (+s.s $f20) and hoisted &D_01B01270+32 before loop |
| `group11/09317/ovl_09317_target_scene.c` | `double_reaper_scene_task` | 3 | forms A/B/C all differ (dist 963/963/1057): frame 288->304 and hoisted &D_01B011E0+144 into $23 before loop |
| `group11/09341/ovl_09341_1b78.c` | `ego_chr_ovr_death_scene_task` | 3 | forms A/B/C all differ (dist 470/470/484): frame 240->288 (+s.s $f21-$f24) and hoisted &D_01B00A00, &D_01B00A60, 1, $sp+16 before loop |
| `group11/09361/ovl_09361_2908.c` | `cross_cleave_scene_task` | 1 | label at 0x01b02944 (mod 8 == 4) |
| `group11/09386/ovl_09386_35d8.c` | `elemental_shift_scene_task` | 1 | label at 0x01b03604 (mod 8 == 4) |
| `random_particle_update.inc.c` | `UPDATE_PARTICLE` | 1 | label at 0x01b0b564 (09114), 0x01b0b4e4 (09614), 0x01b0b614 (09641), all mod 8 == 4 |
| `update_ribbon_battle_scene.inc.c` | `UPDATE_SCENE` | 2 | forms A/B/C all differ: frame 320->336 (+f21) and hoisted &D_01B02A20 and 48 before loop (.text 0x1ddc -> 0x1ec0/0x1eb8/0x1e9c) |

Total: 79 in 32 functions.
