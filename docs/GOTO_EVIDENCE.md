# Evidence for genuine state machine gotos

[STYLE.md](STYLE.md) says when a `goto` back to the `switch` of a state machine is genuine. Every function with the marker
`/* goto: state machine, not a loop */` is listed here with its evidence.

- An address with "mod 8 = 4" is the label in the original program. The compiler aligns the top of a real loop to 8 bytes, so no loop starts there.
- A, B and C are the loop forms that were compiled: A is `for (;;)` with `continue`, B has the common tail inside the loop, C has it after the
  loop. The numbers count the assembly lines that differ from the original.

| File in src/game | Function | goto | Evidence | Jumps land | Tail call |
|---|---|---|---|---|---|
| `atel/atel_145938.c` | `Atel_BattleEndMovieStep` | 1 | label at 0x00147A48; A/B/C differ by 95/95/96 lines: constants moved out of the loop, frame 160 instead of 64 | 0x00147A48, 0 | none |
| `menu/tk/tk_22B9F8.c` | `TkMenuCtrlEquip` | 8 | label at 0x0022C4E4 (mod 8 = 4); self call 56 off, a step cannot keep its four tail calls | 0x0022C4E4, 4 | 4 |
| `menu/tk/tk_22CE70.c` | `MenuSummon_GrowWindowCtrl` | 1 | label at 0x0022DB54 (mod 8 = 4); self call 377 off, a step with a tail call is not inlined | 0x0022DB54, 4 | 1 |
| `menu/tk/tk_22CE70.c` | `TkMenuCtrlSummon` | 7 | label at 0x0022E934 (mod 8 = 4); self call 28 off, its two tail calls become `jal` | 0x0022E934, 4 | 2 |
| `menu/tk/tk_22FB30.c` | `TkMenuCtrlLimit` | 5 | label at 0x00230AE0 (aligned); forms A=285 B=285 C=285 instructions off: the six tail calls (TkMn2DrawSelItemsHelp in cases 6 and 9 and others) are `jal` in the loop, `j` in the original; self call 134 off, the same six are `jal` | 0x00230AE0, 0 | 6 |
| `menu/tk/tk_22FB30.c` | `TkMn2CtrlSelItemsWindow` | 5 | label at 0x0022FD24 (mod 8 = 4); self call 48 off, its three tail calls become `jal` | 0x0022FD24, 4 | 3 |
| `menu/tk/tk_23A450.c` | `TkMenuCtrlIShop` | 9 | label at 0x0023BEA0 (aligned); forms A=187 B=193 C=187 instructions off: the tail call of the last case (TkMenuMainSleepMenu) is `jal` in the loop, `j` in the original; self call 17 off (best form), the tail call is `jal`; B also moves the jump table address out of the loop | 0x0023BEA0, 0 | 1 |
| `menu/tk/tk_23CBD0.c` | `MenuSaveLoad_ScanSlots` | 4 | label at 0x0023EDD4 (mod 8 = 4). A step function that calls itself differs by 32 lines with `path` handed in and by 69 with `path` in the step: in the original the address of `path` is always `$sp`, the step keeps it in a register | 0x0023EDD4, 4 | none |
| `menu/tk/tk_23CBD0.c` | `TkMenuCtrlSelFileWindow` | 12 | label at 0x0023DE48 (aligned). Case 2 ends in a tail call, `j SndSepPlaySimple`. Four loop forms (`for`, `while`, `do`) differ by 49 lines each: first difference, the tail call becomes `jal`. A step function that calls itself cannot hold the tail call: it is not inlined and differs by 612 lines. With a constant returned behind the call it is inlined and differs by 35: the tail call becomes `jal` and a branch to the end, and nothing else is left. With the last sound moved to the caller 54 | 0x0023DE48, 0 | 1 |
| `menu/tk/tk_23CBD0.c` | `TkMenuCtrlSaveLoad` | 57 | label at 0x0023F2DC (mod 8 = 4). A step function that calls itself differs by 1613 lines (measured by the text of the compiler, not by bytes): its cases declare `char buf[0x80]` seven times, and with an array on its stack the self call stays a real call | 0x0023F2DC, 4 | none |
| `menu/tk/tk_249928.c` | `TkMenuCtrlAbilityMap2` | 1 | label at 0x0024B688 (aligned); forms A=37 B=45 C=37 instructions off; first difference: larger frame (48 -> 64), the constant 1 moved out of the loop; self call 8 off, the tail call eiAbmCalc becomes `jal`; form D 37 off | 0x0024B688, 0 | 1 |
| `menu/tk/tk_249928.c` | `TkMenuCtrlMain` | 2 | label at 0x00249BD8 (aligned); forms A=204 B=204 C=204 instructions off: the seven tail calls (SndSepPlaySimple, TkMenuSetHelpMessage and others) are `jal` in the loop, `j` in the original; self call 203 off, the same seven are `jal` | 0x00249BD8, 0 | 7 |
| `menu/tk/tk_24B828.c` | `TkMenuCtrlItem` | 12 | forms A=133 B=360 C=133 instructions off: in a loop the branches to the exit count as unlikely and three `bne` lose `ld $31` from their slots; self call 414 off, `labels` and `help` are arrays on its stack; form D 166 off | 0x0024F570, 0 | none |
| `menu/to/to_2362B8.c` | `MenuSubCmd_FlipWindowCtrl` | 1 | label at 0x00236A98 (aligned); forms A=111 B=111 C=111 instructions off: the seven tail calls (TkMenuSetPrevPlayer and others) are `jal` in the loop, `j` in the original; self call 514 off, a step with tail calls is not inlined | 0x00236A98, 0 | 7 |
| `op/op_2B6B50.c` | `op_md_prim_ot` | 8 | All eight branches target the type switch at 0x2b8614 (4 mod 8). A/B/C add .align 3 and differ by 148/111/111 lines. |
| `op/op_2B6B50.c` | `op_md_prim_ot_fog` | 4 | Target 0x2bb3f8. A/B/C differ by 132/161/19 lines. A hoists DMA address 0x1000d000 into $fp. B hoists the high half of g_OpScratchStackIdx (loop dump insn 1025), merging the earlier address loads into $6. C first adds .align 3. |
| `op/op_2B6B50.c` | `op_md_path3` | 12 | Entry 0x2bd344 (4 mod 8). Two empty-group branches reach it directly. Ten load ptype in the delay slot and reach 0x2bd348. A/B/C first add .align 3 before the load, inserting a nop at 0x2bd344. Differences 1/11/1 lines. |
| `op/op_2B6B50.c` | `op_md_path3_fog` | 4 | Target 0x2c04a8. A/B/C differ by 66/53/45 lines. A first adds .align 3. B and C hoist the high half of g_OpScratchStackIdx (loop dump insns 810 and 804) into $6, changing the first address load. |
| `op/op_2B6B50.c` | `op_md_one8` | 4 | Target 0x2c64a0. A/B/C differ by 51/15/15 lines. In A the loop raises global priority of the g_OpDrawStats high half from 225 to 481 (10 to 16 weighted refs). It takes $fp before the switch, displacing g_OpScratchStackIdx from $fp to $2 at the first difference. B and C first add .align 3. |
| `op/op_2B6B50.c` | `op_md_one8_fog` | 4 | Target 0x2c8234 (4 mod 8). A/B/C all first add .align 3 at the type switch and differ by 15/15/15 lines. |
| `op/op_2B6B50.c` | `op_md_chara_path3` | 1 | Target 0x2c9efc (4 mod 8). The two lighting paths implement a single source redispatch. A/B/C add .align 3 and differ by 37/77/75 lines. |
| `op/op_2B6B50.c` | `op_md_ref_nolight` | 3 | Target 0x2cab84 (4 mod 8). A/B/C add .align 3 and differ by 42/64/64 lines. |
| `op/op_2B6B50.c` | `op_md_draw_zbuf` | 4 | Target 0x2cc1a4 (4 mod 8). A/B/C first add .align 3, inserting a nop at 0x2cc1a4. Differences 1/9/1 lines. |

Total: 169 in 23 functions.

## Overlays

"Jumps land" is the address in the original where the jumps back arrive, and its remainder by 8. At 4 no loop starts there: the compiler aligns that
place in a loop. The one exception: the jumps arrive at the load of the state itself, and the next label behind it is a multiple of 8. The load in front of
the loop and the one at its end can then be one instruction, outside the alignment. "Tail call" counts the `j function` behind that place. One is enough to
rule out every loop: the compiler makes no tail call inside a loop. Form D reads the state once in front of the loop and once at the end of each pass.

| File in overlays | Function | goto | Evidence | Jumps land | Tail call |
|---|---|---|---|---|---|
| `group11/09086/ovl_09086_effect_sequence.c` | `anima_summon_event_scene_task` | 2 | label at 0x01b06c9c (mod 8 == 4) | 0x01B06C9C, 4 | none |
| `group11/09114/ovl_09114_d258.c` | `ixion_summon_scene_task` | 2 | label at 0x01b0d2d4 (mod 8 == 4); form D 1518 off | 0x01B0D2D4, 4 | none |
| `group11/09115/ovl_09115_01b05698.c` | `aerospark_orbit_streams_task` | 2 | forms A/B/C all differ (dist 939/1041/1041): hoisted &D_01B00A88, $sp+16 and floats into extra saved regs ($23, $fp, $f21-$f23) | 0x01B056D8, 0 | none |
| `group11/09115/ovl_09115_01b06060.c` | `aerospark_scene_task` | 2 | label at 0x01b0609c (mod 8 == 4) | 0x01B0609C, 4 | none |
| `group11/09150/ovl_09150_1e68.c` | `ultima_scene_task` | 5 | forms A/B/C all differ (dist 781/787/854): frame 272->288 (+sd $20, $f20-$f22) and hoisted &D_01B011B0 before loop; goto nextActor stays DEBT(GOTO) | 0x01B01EA0, 0 | none |
| `group11/09188/ovl_09188_open_20f8.c` | `auto_life_scene_task` | 5 | label at 0x01b02154 (mod 8 == 4) | 0x01B02154, 4 | none |
| `group11/09190/ovl_09190_22f8.c` | `holy_scene_task` | 5 | label at 0x01b0232c (mod 8 == 4); non-redispatch goto next_item stays DEBT(GOTO) | 0x01B0232C, 4 | none |
| `group11/09194/ovl_09194_01b058f0.c` | `energy_ray_camera_task` | 1 | label at 0x01b05954 (mod 8 == 4) | 0x01B05954, 4 | none |
| `group11/09199/ovl_09199_01b0a628.c` | `ixion_thors_hammer_caster_task` | 2 | label at 0x01b0a644 (mod 8 == 4) | 0x01B0A644, 4 | none |
| `group11/09199/ovl_09199_c000.c` | `ixion_thors_hammer_scene_task` | 8 | forms A/B/C all differ (dist 2520/2520/2548): frame 432->448 (+sd $23) and hoisted &D_01B06E30, &D_01B06D30 before loop | 0x01B0C060, 0 | none |
| `group11/09208/ovl_09208_01b0c458.c` | `thors_hammer_caster_task` | 2 | label at 0x01b0c474 (mod 8 == 4) | 0x01B0C474, 4 | none |
| `group11/09208/ovl_09208_dfa0.c` | `thors_hammer_scene_task` | 8 | label at 0x01b0dff4 (mod 8 == 4); non-redispatch goto check3F stays DEBT(GOTO) | 0x01B0DFF4, 4 | none |
| `group11/09230/ovl_09230_27d8.c` | `blast_punch_scene_task` | 2 | forms A/B/C all differ (dist 785/773/779): hoisted &D_01B01780, &D_01B01160 and floats into extra saved regs ($19, $23, $f20-$f21) | 0x01B02810, 0 | none |
| `group11/09245/ovl_09245_2e70.c` | `heave_launch_task` | 1 | label at 0x01b02ea4 (mod 8 == 4) | 0x01B02EA4, 4 | none |
| `group11/09245/ovl_09245_3628.c` | `heave_scene_task` | 2 | forms A/B/C all differ (dist 679/679/691): hoisted &D_01B00A90, &D_01B013E0, &D_01B01120, &D_01B01380+48, $sp+16 and $f21-$f22 before loop | 0x01B03660, 0 | none |
| `group11/09246/ovl_09246_24f8.c` | `tail_scene_task` | 1 | label at 0x01b02534 (mod 8 == 4) | 0x01B02534, 4 | none |
| `group11/09247/ovl_09247_29e8.c` | `meteor_rock_task` | 1 | label at 0x01b02a14 (mod 8 == 4) | 0x01B02A14, 4 | none |
| `group11/09251/ovl_09251_2a78.c` | `electrocute_scene_task` | 3 | label at 0x01b02ab4 (mod 8 == 4) | 0x01B02AB4, 4 | none |
| `group11/09316/ovl_09316_26a0.c` | `leaping_swing_scene_task` | 4 | forms A/B/C all differ (dist 523/523/535): hoisted %hi(D_01B00530) and floats into extra saved regs ($fp, $f21) before loop | 0x01B026E0, 0 | none |
| `group11/09317/ovl_09317_32e0.c` | `double_reaper_slash_task` | 4 | forms A/B/C all differ (dist 322/322/407): frame 304->320 (+s.s $f20) and hoisted &D_01B01270+32 before loop | 0x01B03318, 0 | none |
| `group11/09317/ovl_09317_target_scene.c` | `double_reaper_scene_task` | 3 | forms A/B/C all differ (dist 963/963/1057): frame 288->304 and hoisted &D_01B011E0+144 into $23 before loop | 0x01B03A98, 0 | none |
| `group11/09341/ovl_09341_1b78.c` | `ego_chr_ovr_death_scene_task` | 3 | forms A/B/C all differ (dist 470/470/484): frame 240->288 (+s.s $f21-$f24) and hoisted &D_01B00A00, &D_01B00A60, 1, $sp+16 before loop | 0x01B01BB0, 0 | none |
| `group11/09361/ovl_09361_2908.c` | `cross_cleave_scene_task` | 1 | label at 0x01b02944 (mod 8 == 4) | 0x01B02944, 4 | none |
| `group11/09386/ovl_09386_35d8.c` | `elemental_shift_scene_task` | 1 | label at 0x01b03604 (mod 8 == 4) | 0x01B03604, 4 | none |
| `random_particle_update.inc.c` | `UPDATE_PARTICLE` | 1 | label at 0x01b0b564 (09114), 0x01b0b4e4 (09614), 0x01b0b614 (09641), all mod 8 == 4; self call 10 off with `params` handed in by pointer (two pointers more in registers); inside the step `params` lies on its stack and the call stays (30 off), measured in 09614 | see text | not read |
| `update_ribbon_battle_scene.inc.c` | `UPDATE_SCENE` | 2 | forms A/B/C all differ: frame 320->336 (+f21) and hoisted &D_01B02A20 and 48 before loop (.text 0x1ddc -> 0x1ec0/0x1eb8/0x1e9c) | see text | not read |
| `group11/09423/ovl_09423_1e38.c` | `banish_scene_task` | 2 | label at 0x01B01E6C (mod 8 = 4); self call 57 off and stays a call: at least 48 bytes of data on the stack of the step | 0x01B01E6C, 4 | none |
| `group11/09431/ovl_09431_01b1a340.c` | `total_annihilation_bolt_task` | 1 | label at 0x01B1A36C (mod 8 = 4); self call 121 off and stays a call: inlined helpers keep 128 bytes of data on the stack of the step | 0x01B1A36C, 4 | none |
| `group11/09431/ovl_09431_01b1a910.c` | `total_annihilation_bolt_volley_task` | 2 | forms A=762 B=771 C=771 lines off; first difference: constants moved in front of the loop (li $fp,336; li $23,10; li $22,1); form D 395 off | 0x01B1A948, 0 | none |
| `group11/09431/ovl_09431_01b1ba30.c` | `total_annihilation_missile_task` | 4 | label at 0x01B1BA5C (mod 8 = 4); self call 101 off and stays a call: at least 128 bytes of data on the stack of the step | 0x01B1BA5C, 4 | none |
| `group11/09431/ovl_09431_01b1cd50.c` | `total_annihilation_arc_task` | 4 | forms A=337 B=262 C=272 lines off; first difference: larger frame (224 -> 288) for the constants that the loop moves out; self call 50 off and stays a call: inlined helpers keep 80 bytes of data on the stack of the step; form D 133 off | 0x01B1CD78, 0 | none |
| `group11/09431/ovl_09431_01b1d1f0.c` | `total_annihilation_laser_task` | 3 | forms A=473 B=443 C=443 lines off; first difference: larger frame (208 -> 384) for the constants that the loop moves out; self call 69 off and stays a call: inlined helpers keep 80 bytes of data on the stack of the step; form D 222 off | 0x01B1D218, 0 | none |
| `group11/09431/ovl_09431_01b1dee0.c` | `total_annihilation_scene_task` | 4 | label at 0x01B1DF14 (mod 8 = 4); self call 255 off and stays a call: at least 80 bytes of data on the stack of the step | 0x01B1DF14, 4 | none |
| `group11/09431/ovl_09431_1c2b0.c` | `total_annihilation_barrage_task` | 2 | label at 0x01B1C2E4 (mod 8 = 4); self call 93 off and stays a call: at least 80 bytes of data on the stack of the step | 0x01B1C2E4, 4 | none |
| `group11/09431/ovl_09431_1d718.c` | `total_annihilation_dual_laser_task` | 1 | forms A=489 B=426 C=507 lines off; first difference: larger frame (272 -> 304) for the constants that the loop moves out; form D 262 off | 0x01B1D748, 0 | none |
| `group11/09432/ovl_09432_4f20.c` | `ego_spark_death_scene_task` | 4 | label at 0x01B04F54 (mod 8 = 4); self call 120 off and stays a call: at least 64 bytes of data on the stack of the step | 0x01B04F54, 4 | none |
| `group11/09433/ovl_09433_3458.c` | `spherimorph_spawn_scene_task` | 2 | label at 0x01B0348C (mod 8 = 4); self call 77 off and stays a call: at least 64 bytes of data on the stack of the step | 0x01B0348C, 4 | none |
| `group11/09468/ovl_09468_01b01ca8.c` | `sunburst_scene_task` | 3 | forms A=593 B=552 C=572 lines off; first difference: larger frame (272 -> 304) for the constants that the loop moves out; self call 120 off and stays a call: at least 96 bytes of data on the stack of the step; form D 337 off | 0x01B01CE8, 0 | none |
| `group11/09489/ovl_09489_3370.c` | `ultima_fury_scene_task` | 3 | loop forms 418 off (for with break and do while); first difference: larger frame (288 -> 304) for the addresses that the loop moves out; self call 129 off and stays a call: inlined helpers keep 112 bytes of data on the stack of the step; form D 442 off | 0x01B033B0, 0 | none |
| `group11/09522/ovl_09522_23f0.c` | `jecht_bomber_scene_task` | 2 | label at 0x01B0242C (mod 8 = 4); self call 91 off and stays a call: at least 80 bytes of data on the stack of the step | 0x01B0242C, 4 | none |
| `group11/09526/ovl_09526_21d8.c` | `jecht_beam_scene_task` | 2 | forms A=614 B=618 C=622 lines off; first difference: larger frame (272 -> 304) for the constants that the loop moves out; form D 324 off | 0x01B02210, 0 | none |
| `group11/09556/ovl_09556_01b040d0.c` | `razzia_lance_aura_task` | 1 | forms A=258 B=241 C=241 lines off; first difference: larger frame (208 -> 224) for the constants that the loop moves out; form D 153 off | 0x01B040F8, 0 | none |
| `group11/09556/ovl_09556_01b04470.c` | `razzia_lance_trail_task` | 1 | forms A=565 B=560 C=660 lines off; first difference: larger frame (768 -> 896) for the constants that the loop moves out; form D 385 off | 0x01B044E0, 0 | none |
| `group11/09556/ovl_09556_01b04d68.c` | `razzia_slash_ring_task` | 1 | forms A=126 B=127 C=127 lines off; first difference: larger frame (96 -> 112) for the constants that the loop moves out; form D 95 off | 0x01B04D78, 0 | none |
| `group11/09556/ovl_09556_01b04fb0.c` | `razzia_slash_arc_task` | 1 | label at 0x01B04FD4 (mod 8 = 4); self call 72 off and stays a call: at least 48 bytes of data on the stack of the step; form D 145 off | 0x01B04FD4, 4 | none |
| `group11/09556/ovl_09556_01b05478.c` | `razzia_target_hit_task` | 1 | forms A=308 B=303 C=303 lines off; first difference: larger frame (160 -> 224) for the constants that the loop moves out; form D 176 off | 0x01B05498, 0 | none |
| `group11/09556/ovl_09556_01b05990.c` | `razzia_scene_task` | 4 | forms A=768 B=776 C=786 lines off; first difference: constant moved in front of the loop: lui $2,%hi(D_01B008E8); form D 306 off | 0x01B059C8, 0 | none |
| `group11/09557/ovl_09557_2f60.c` | `camisade_charge_burst_task` | 1 | label at 0x01B02F74 (mod 8 = 4); self call 80 off and stays a call: at least 64 bytes of data on the stack of the step; form D 105 off | 0x01B02F74, 4 | none |
| `group11/09557/ovl_09557_34a0.c` | `camisade_impact_hit_task` | 1 | forms A=91 B=85 C=85 lines off; first difference: larger frame (96 -> 112) for the constants that the loop moves out; form D 74 off | 0x01B034B0, 0 | none |
| `group11/09557/ovl_09557_3760.c` | `camisade_scene_task` | 5 | forms A=1125 B=1131 C=1241 lines off; first difference: larger frame (288 -> 304) for the constants that the loop moves out; form D 822 off | 0x01B03798, 0 | none |
| `group11/09558/ovl_09558_50d8.c` | `passado_scene_task` | 4 | forms A=703 B=682 C=682 lines off; first difference: constant moved in front of the loop: lui $2,%hi(D_01B00B98); form D 338 off | 0x01B05110, 0 | none |
| `group11/09614/ovl_09614_d248.c` | `dark_ixion_summon_scene_task` | 6 | label at 0x01B0D2AC (mod 8 = 4); self call 1326 off and stays a call: at least 128 bytes of data on the stack of the step | 0x01B0D2AC, 4 | none |
| `group11/09617/ovl_09617_3310.c` | `triumphant_grasp_grab_task` | 3 | label at 0x01B03344 (mod 8 = 4); self call 146 off and stays a call: at least 64 bytes of data on the stack of the step | 0x01B03344, 4 | none |
| `group11/09617/ovl_09617_3900.c` | `triumphant_grasp_scene_task` | 4 | label at 0x01B0393C (mod 8 = 4); self call 311 off and stays a call: at least 96 bytes of data on the stack of the step | 0x01B0393C, 4 | none |
| `group11/09621/ovl_09621_5808.c` | `jecht_shot_camera_task` | 8 | forms A=1781 B=1943 C=1873 lines off; first difference: larger frame (336 -> 400) for the constants that the loop moves out; form D 906 off | 0x01B05850, 0 | none |
| `group11/09621/ovl_09621_69d8.c` | `jecht_shot_impact_burst_task` | 1 | label at 0x01B069F4 (mod 8 = 4); self call 61 off and stays a call: at least 64 bytes of data on the stack of the step | 0x01B069F4, 4 | none |
| `group11/09621/ovl_09621_6fb8.c` | `jecht_shot_caster_motion_task` | 3 | forms A=286 B=284 C=284 lines off; first difference: larger frame (96 -> 160) for the constants that the loop moves out; form D 108 off | 0x01B06FD0, 0 | none |
| `group11/09621/ovl_09621_89b8.c` | `jecht_shot_scene_task` | 6 | label at 0x01B089F4 (mod 8 = 4); self call 623 off and stays a call: at least 160 bytes of data on the stack of the step | 0x01B089F4, 4 | none |
| `group11/09621/ovl_09621_scene.c` | `jecht_shot_meteor_task` | 6 | forms A=1415 B=1389 C=1480 lines off; first difference: larger frame (352 -> 416) for the constants that the loop moves out; form D 1009 off | 0x01B078C8, 0 | none |
| `group11/09622/ovl_09622_01b0ae48.c` | `power_wave_caster_motion_task` | 2 | loop forms 23 off (for with break and do while); first difference: other float registers for the constants of case 1; self call 85 off and stays a call, an inlined helper has its arguments on the stack; form D 23 off; form A with the tail and `return` inside the loop 14 off, only float registers in cases 1 and 10, because a loop doubles the reference counts of the local allocator: in case 1 the constants with one use go from 3333 to 13333 and pass those with 4 references, which go from 3636 to 10909; in case 10 a tie of 2500 becomes 10000 against 7500. The original has the order without a loop in both places | 0x01B0AE70, 0 | none |
| `group11/09622/ovl_09622_01b0bda8.c` | `power_wave_chr_glow_task` | 1 | loop forms 12 off (for with break and do while); first difference: `bgtzl` with the load of the target in its slot becomes `bgtz`; self call 48 off and stays a call, an inlined helper has its arguments on the stack; form D 15 off; form A with the tail and `return` inside the loop 5 off, same size: in case 10 the registers of `timer = 2; state++` change places, because a loop doubles the reference counts of the local allocator (constant 40000 against state 30000; without a loop both 10000, and the state comes first as in the original) | 0x01B0BDC0, 0 | none |
| `group11/09622/ovl_09622_01b0c0b8.c` | `power_wave_scene_task` | 2 | forms A=613 B=605 C=827 lines off; first difference: larger frame (416 -> 432) for the constants that the loop moves out; form D 519 off | 0x01B0C0F8, 0 | none |
| `group11/09629/ovl_09629_01b036e0.c` | `draws_sword_light_pulse_task` | 3 | forms A=210 B=210 C=210 lines off; first difference: constant moved in front of the loop: mtc1 $0,$f4; form D 116 off | 0x01B03738, 0 | none |
| `group11/09629/ovl_09629_3bf8.c` | `draws_sword_scene_task` | 3 | forms A=984 B=1015 C=1095 lines off; first difference: larger frame (304 -> 320) for the constants that the loop moves out; form D 596 off | 0x01B03C30, 0 | none |
| `group11/09629/ovl_09629_joint_trail.c` | `draws_sword_blade_trail_task` | 1 | label at 0x01B02B1C (mod 8 = 4); self call 194 off, the step is inlined, with the structs handed in by pointer | 0x01B02B1C, 4 | none |
| `group11/09641/ovl_09641_c300.c` | `aerospark_uw_scene_task` | 1 | label at 0x01B0C354 (mod 8 = 4); self call 499 off and stays a call: at least 112 bytes of data on the stack of the step | 0x01B0C354, 4 | none |
| `group11/09645/ovl_09645_01b07100.c` | `unused_anima_summon_scene_task` | 1 | label at 0x01B0716C (mod 8 = 4); self call 96 off and stays a call: at least 64 bytes of data on the stack of the step | 0x01B0716C, 4 | none |
| `group11/09647/ovl_09647_01b057a0.c` | `energy_ray_short_camera_task` | 1 | label at 0x01B05804 (mod 8 = 4); self call 143 off and stays a call: inlined helpers keep 48 bytes of data on the stack of the step | 0x01B05804, 4 | none |
| `group11/09653/ovl_09653_01b0a638.c` | `thors_hammer_short_caster_task` | 2 | forms A=239 B=231 C=231 lines off; first difference: larger frame (128 -> 208) for the constants that the loop moves out; form D 98 off | 0x01B0A650, 0 | none |
| `group11/09653/ovl_09653_01b0b938.c` | `thors_hammer_short_scene_task` | 7 | label at 0x01B0B98C (mod 8 = 4); self call 1629 off and stays a call: at least 192 bytes of data on the stack of the step; form D 1097 off | 0x01B0B98C, 4 | none |
| `group11/09657/ovl_09657_01b0b4a0.c` | `thors_hammer_uw_scene_task` | 7 | label at 0x01B0B4EC (mod 8 = 4); self call 1601 off and stays a call: at least 176 bytes of data on the stack of the step; form D 1233 off | 0x01B0B4EC, 4 | none |
| `group11/09689/ovl_09689_01b07c60.c` | `ego_death_subpart_task` | 2 | label at 0x01B07D6C (mod 8 = 4); self call 46 off and stays a call: at least 32 bytes of data on the stack of the step | 0x01B07D6C, 4 | none |
| `group11/09689/ovl_09689_01b08050.c` | `ego_death_cluster_task` | 2 | label at 0x01B080CC (mod 8 = 4); self call 45 off and stays a call: at least 32 bytes of data on the stack of the step | 0x01B080CC, 4 | none |
| `group11/09689/ovl_09689_7788.c` | `ego_death_sprite_batch_task` | 2 | forms A=113 B=108 C=108 lines off; first difference: constant moved in front of the loop: addu $3,$sp,288; form D 114 off | 0x01B077F0, 0 | none |
| `group11/09689/ovl_09689_8a20.c` | `ego_death_scene_task` | 3 | forms A=582 B=580 C=558 lines off; first difference: larger frame (336 -> 368) for the constants that the loop moves out; form D 301 off | 0x01B08A58, 0 | none |
| `group11/09693/ovl_09693_bd88.c` | `power_wave_chr_glow_task` | 1 | loop forms 12 off (for with break and do while); first difference: `bgtzl` with the load of the target in its slot becomes `bgtz`; self call 48 off and stays a call, an inlined helper has its arguments on the stack; form D 15 off; the same text as in 09622, see there | 0x01B0BDA0, 0 | none |
| `group11/09693/ovl_09693_c098.c` | `power_wave_parented_scene_task` | 2 | label at 0x01B0C0D4 (mod 8 = 4); self call 319 off and stays a call: at least 176 bytes of data on the stack of the step | 0x01B0C0D4, 4 | none |

Total: 212 in 77 functions.
