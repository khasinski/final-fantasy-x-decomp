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
