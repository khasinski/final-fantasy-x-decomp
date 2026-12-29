# The effect script VM

80 of the 584 PAL battle effects run their scenes from small scripts: wait,
start a motion, move the camera, play a sound, call a C function. "Effect
script" is our name (older commits say "P9"). The original name is unknown, and
so are the original names of the instructions. The mnemonics below describe the
called functions. Several names and operand types come from the independent
decompilation of the same VM by Sham Hatwitch (MIT), each checked against the
function that uses it. The ATEL script that comes with most effects
(`BattleEffectScript`) is a different format.

[tools/effect_script.py](../tools/effect_script.py) disassembles the scripts, assembles them back
and shows when each instruction runs. The C types are in
[effect_script.h](../overlays/shared/script/effect_script.h), the operands of each instruction in
[effect_script_commands.h](../overlays/shared/script/effect_script_commands.h).

## Use

The commands need the [extracted containers](../overlays/README.md).

```sh
python3 -P tools/effect_script.py dis 9209 > build/9209.s      # all scripts of an image
python3 -P tools/effect_script.py asm build/9209.s --compare 9209   # MATCH, or the blocks that differ
python3 -P tools/effect_script.py asm build/9209.s --out-dir build/effect_script   # one binary per block
python3 -P tools/effect_script.py trace 9209 --entry 0x01B00740     # instructions with their tick
python3 -P tools/effect_script.py check                        # round trip of all 80 images
python3 -m unittest tests.test_effect_script
```

`dis` follows the scripts from the calls that start them, so it never decodes
data as code. A script is passed as a constant, or read from a pointer table.
Pass `--entry` for a script that is started in another way.

## Text format

```
.org 0x01b00100
start:
    CAMERA_SHAKE           0, 1.5, 0.25, 4:8   ; comment
    LOOP                   3
    WAIT                   10
    LOOP_END
    GOTO_IF_NATIVE         0x01b02000, start
    STOP
```

- `.org` sets the address. Scripts contain absolute addresses, so an edited
  script must keep its size, or be placed elsewhere with its callers updated.
- The header argument comes first, then one operand for each following word.
- An operand is an address, a number, a fixed-point number (a multiple of
  1/4096) or a pair of halfwords `low:high`. A label can replace an address.
- `unused=n` keeps a nonzero header argument that the instruction ignores.

## Instructions

A word is 32 bits, little endian. The first one holds the opcode in its low
half and the argument in its high half. "Uses" counts the instructions in the
233 scripts found, with every image counted separately.

Targets are indices into the effect's target list, and -1 is the caster.
Camera -1 is the active one. "Vector" selects what a track animates: 0 is `position`,
anything else `target`.

| Op | Name | Words | Argument | Operands and effect | Uses |
|---:|---|---:|---|---|---:|
| 0 | `WAIT` | 1 | frames | Wait. 0 and FOREVER never end by themselves | 1114 |
| 1 | `GOTO` | 2 | - | Jump | 99 |
| 2 | `GOTO_REG` | 1 | register | Jump to the address in a register | 0 |
| 3 | `LOOP` | 1 | count | Start a loop, up to four deep. The body runs at least once, FOREVER repeats without end | 0 |
| 4 | `LOOP_END` | 1 | - | Repeat, or leave the loop | 0 |
| 5 | `CALL` | 2 | - | Call a subroutine, up to four deep | 0 |
| 6 | `RETURN` | 1 | - | Return from it | 0 |
| 7 | `CALL_NATIVE` | 2 | - | Call `fn()` | 953 |
| 8 | `WAIT_NATIVE` | 2 | - | Call `fn(vm)` every tick until it changes `vm->state` | 152 |
| 9 | `ON_TICK` | 2 | - | Set the callback made after each waiting tick. 0 clears it | 124 |
| 10 | `SET_REG` | 2 | register | Store a word, 8 registers | 208 |
| 11 | `SET_REG_HERE` | 1 | register | Store the address of the next instruction | 0 |
| 12 | `STOP` | 1 | - | End | 190 |
| 13 | `MOTION_START` | 3 | target | `P8Motion *`, commands. Start a motion list for a target | 230 |
| 14 | `MOTION_START_MODEL` | 3 | target | As 13, but bound to the model (motion kind 2) | 25 |
| 15 | `TEX_CUE` | 3 | - | OEF2, first:last. `op_oef2_tex_clut_cue_multi` | 29 |
| 16 | `TEX_POLL` | 1 | - | `op_oef2_tex_clut_cue_check`, then `_trans` | 24 |
| 17 | `PARTICLE_FREE` | 3 | - | `P8PppMgr *`, object. Unlink and free a particle object | 1 |
| 18 | `PARTICLE_PAUSE` | 2 | on | Object. Pause it on 1, else continue | 2 |
| 19 | `TARGET_VISIBLE` | 2 | target | Visible. `MsSetChrVisible` | 135 |
| 20 | `TARGET_HIDE_MODEL` | 2 | target | Hidden. `func_00110718` on the model | 17 |
| 21 | `TARGETS_VISIBLE` | 2 | - | Visible, for every effect target | 18 |
| 22 | `OPPONENTS_VISIBLE` | 2 | - | Visible, for the side opposite the caster (battle list 11 or 9) | 25 |
| 23 | `CAMERA_SELECT` | 1 | camera | Make it the active camera | 23 |
| 24 | `CAMERA_DEPTH` | 2 | camera | `float *`. Screen depth | 51 |
| 25 | `CAMERA_POSITION` | 2 | camera | `float[3]`. Where the camera is | 23 |
| 26 | `CAMERA_TARGET` | 2 | camera | `float[3]`. What it looks at | 23 |
| 27 | `CAMERA_ROLL` | 2 | camera | `float *`. Roll | 34 |
| 28 | `CAMERA_TRACK` | 5 | camera | Vector, `float[3]` keys, count, frames per key. Smooth path. Track type 3 | 264 |
| 29 | `CAMERA_ORBIT` | 5 | camera | As 28, but the keys are pitch, yaw and distance from the other vector. Track type 5 | 54 |
| 30 | `CAMERA_ROLL_KEYS` | 4 | camera | Keys, count, frames per key. Animate the roll | 38 |
| 31 | `CAMERA_DEPTH_KEYS` | 4 | camera | Keys, count, frames per key. Animate the screen depth | 17 |
| 32 | `TARGET_SHADE` | 5 | target | Red, green, blue, frames of the fade | 7 |
| 33 | `TARGET_ALPHA` | 3 | target | Alpha, frames of the fade | 0 |
| 34 | `TARGET_EN_EFFECT` | 2 | target | On. `Ch_DrawEnEffect` and its attached effect | 26 |
| 35 | `SE_ON` | 3 | sound | OEF2, pan:volume, 256 is full volume | 244 |
| 36 | `SE_STREAM_CUE` | 3 | sound | OEF2, stream 0 or 1 | 11 |
| 37 | `SE_POLL` | 1 | - | `op_oef2_sound_cue_check`, then `_trans` | 22 |
| 38 | `SCREEN_BLUR` | 1 | value | `Sg_Blur` | 41 |
| 39 | `TARGET_SHADOW` | 2 | target | On. `MsSetChrShadow` | 6 |
| 40 | `CAMERA_SHAKE` | 4 | camera | Amplitude of the position and of the target, their samples per tick. Start shaking | 4 |
| 41 | `CAMERA_SHAKE_STOP` | 1 | camera | Stop shaking | 4 |
| 42 | `SCREEN_FOCUS` | 2 | value | `Sg_SetFocus` | 51 |
| 43 | `TARGET_BIND_EFFECT` | 1 | target | `op_et_bindeff` | 8 |
| 44 | `TARGET_UNBIND_EFFECT` | 1 | target | `op_et_bindeff_off_signal` | 3 |
| 45 | `OTHER_ALLIES_VISIBLE` | 2 | - | Visible, for the enemies except the caster. If the caster is on the party's side: only for character 1 | 9 |
| 46 | `CAMERA_TRACK_EASED` | 6 | camera | Vector, keys, weights, count, frames per key. Track type 4 | 6 |
| 47 | `CAMERA_ORBIT_EASED` | 6 | camera | As 46, but around the other vector like 29. Track type 6 | 2 |
| 48 | `RENDER_ENABLE` | 2 | - | `yiRenderEnable` on 1, else `yiRenderDisable` | 14 |
| 49 | `GOTO_IF_NATIVE` | 3 | - | Function, address. Jump if it returns 1 | 8 |
| 50 | `VIBRATE` | 3 | entry of table 9 | OEF2, vibration passed to `TkSetVibrateStream` | 107 |
| 51 | `PARTY_VISIBLE` | 2 | - | Visible, for the party (battle list 9) | 2 |
| 52 | `HIDE_OPPONENTS_IF_ALLOWED` | 1 | - | Hide the opposite side unless the current battle scene is in the overlay's list | 1 |

The scripts found here never use loops, calls, registers as jump targets or
`TARGET_ALPHA`. Those are tested with a separate script.

## The two loops

The 53 handlers have the same code in all 80 images, apart from addresses.
Only the loop around them differs.

- **Plain**, 70 images: [script_interpreter.c](../overlays/shared/script/script_interpreter.c).
- **Gated**, 10 images (09490, 09587 to 09590, 09599 to 09603):
  [shot_script.c](../overlays/families/wakka_shots/shot_script.c). It returns at
  once while `Sg_GetCurExecFrames()` is 0. Then the script, its waits and its
  `ON_TICK` callback all stand still.

One call of the loop is one tick. It runs instructions until one waits, then
counts the wait down in the same call. `WAIT 1` therefore continues on the next
tick. `ON_TICK` runs on every waiting tick, including the last one. A frame
count above 1 does not speed the gated loop up.

The gated images select their script through a
[table](../overlays/families/wakka_shots/shot_scene.c) of four lists. The scene
uses only the first list, and the images order the table differently.

## Example: 09209

[The initializer](../overlays/group11/09209_diamond_dust/start_scene.c) starts two
scripts, and [the scene task](../overlays/group11/09209_diamond_dust/script_task.c)
runs both on every tick. The first (`0x01B00740`, 37 instructions) drives the
scene, the second (`0x01B00A90`, 73) the camera and sound. Both stop on tick
741, and the first decides when the scene ends. It sets register 1 to 60 and
installs a callback on tick 397, then clears the callback on tick 562.

## What is verified

- All 233 scripts assemble back to the original bytes.
- The instruction lengths agree with the machine code of all 53 handlers in
  all 80 images.
- The tests run the original machine code of the loop and the control-flow
  handlers in a small MIPS interpreter. Order and tick of every instruction
  agree with `trace`, for each script on its own image and for a control-flow
  test on both loops. Other handlers are skipped there, and C callbacks are
  replaced by stubs.
- `trace` cannot know what C code does. It stops at `WAIT_NATIVE` and at a wait
  without an end, and assumes that `GOTO_IF_NATIVE` does not jump.
