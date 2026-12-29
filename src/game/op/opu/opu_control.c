/* tu_317 0x29a8a8-0x29dc40: low; ~opu (config/tu_map.tsv) */
/* Commands of the effect scripts that opu_main_host in opus.c runs: jumps on many battle and field conditions,
 * calls and loops, choice of the target character, visibility, camera, damage, and signals to battle and event code.
 * Before them comes the debug mode for effects: it loads test files and lets the pad restart, pause and move effects
 * and steer a camera. Between the two are a few helpers called by the battle code and the effect overlays. */
#include "common.h"
#include "ffx/op_debug.h"
#include "ffx/gs_regs.h"
#include "ffx/opus_operand.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "opu_vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/op_trail.h"
#include "ffx/op_pad.h"

int op_file_read(const char *path, void *buffer);

void opu_test_data_read(int unusedMode)
{
    OpDebugControls *hw = &g_OpDebugControls;

    if (g_OpDebugMode != 0) {
        if (hw->resourceMask & OP_TEST_ENCOUNTER) {
            op_et_encount_effect_free(hw->encounter.header);
            op_file_read(hw->paths.encounter.header, hw->encounter.header);
            op_oef2_set2(hw->encounter.header);
            op_file_read(hw->paths.encounter.data, hw->encounter.data);
            op_oef2_set(hw->encounter.header, hw->encounter.data);
        }
        if (hw->resourceMask & OP_TEST_BATTLE) {
            op_file_read(hw->paths.battle.header, hw->battle.header);
            op_oef2_set2(hw->battle.header);
            op_file_read(hw->paths.battle.data, hw->battle.data);
            op_oef2_set(hw->battle.header, hw->battle.data);
        }
        if (hw->resourceMask & OP_TEST_MONSTER) {
            op_et_monster_free((Chr *)hw->monster.header); /* DEBT(CAST): the test loader uses the resource as a character lookup key. */
            op_file_read(hw->paths.monster.header, hw->monster.header);
            op_oef2_set2(hw->monster.header);
            if (hw->monster.data != 0) {
                op_file_read(hw->paths.monster.data, hw->monster.data);
                op_oef2_set(hw->monster.header, hw->monster.data);
            }
        }
        if (hw->resourceMask & OP_TEST_WEAPON) {
            op_et_weapon_free(hw->monster.header);
            op_file_read(hw->paths.weapon.header, hw->weapon.header);
            op_oef2_set2(hw->weapon.header);
            if (hw->weapon.data != 0) {
                op_file_read(hw->paths.weapon.data, hw->weapon.data);
                op_oef2_set(hw->weapon.header, hw->weapon.data);
            }
        }
        if (hw->resourceMask & OP_TEST_EXTRA) {
            op_file_read(hw->paths.extra.header, hw->extra.header);
            op_oef2_set2(hw->extra.header);
            op_file_read(hw->paths.extra.data, hw->extra.data);
            op_oef2_set(hw->extra.header, hw->extra.data);
        }
    }
}

void func_206A6B0(void);
void func_2069D88(void);
void op_oef2_tex_clut_ovl_clear(u32 mask);
void op_vram_clear(s32, s32);
int opus_chr_handle_count(void);
void opd_camera_change(int on);
double sqrt(double a);
double fptodp(float a);
extern u32 g_OpPad1State;
extern float g_OpuDebugCamDist;
extern float g_OpuDebugCamHeight;
extern s32 g_OpuDebugCamAngle;
extern Vec4 g_OpuDebugCamPos;
extern Vec4 g_OpuDebugCamDir;

/* g_OpRuntimeState as opu_debug_check uses it (OpRuntimeState names only a part, some members with another type).
   The names are guessed from the use in this function. */
typedef struct {
    u8 paused;           /* OpRuntimeState.pauseMasks: switched by a button, */
    s8 pauseHeld;        /* 0 while the button for single frames is pressed; the pause needs both */
    u8 pad2[4];
    s16 slotRow;         /* slot chosen in the list below */
    u16 slotList;        /* 0 or 1, index of slots.lists */
    u16 runFrames16;     /* frames without pause since the restart */
    u8 bC;               /* switched by a button; OpRuntimeState.b0C, read in op_loop_end_ffx */
    u8 padD;
    s8 debugCamera;
    u8 padF;
    s8 mirror;
    u8 pad11[4];
    s8 fileReadEnabled;
    u8 pad16[2];
    s32 cameraHandle;
    u8 pad1C[0x18];
    s32 startArg;        /* passed to effect.start */
    u8 pad38[6];
    s8 targetIndex;      /* character the debug camera looks at */
    s8 debugControls;    /* the pad controls the effects, the debug menu is off */
    s32 runFrames;
    u8 pad44;
    s8 targetDrawIndex;
} OpDbg;
#define DBG (*(OpDbg *)&g_OpRuntimeState)

static inline u32 opuPadRepeated(u32 *pad, u32 mask)
{
    return pad[OP_PAD_REPEATED] & mask;
}

/* Runs the pad controls of the debug mode for effects: restart, pause and single frames, the list of units and their
 * parameters, the debug camera. At the end it counts the frames without pause and sets the motion speed of all characters. */
void opu_debug_check(void)
{
    OpDebugControls *hw = &g_OpDebugControls;
    u32 *pad;
    s32 setSpeed;
    s32 reload;
    s32 readMode;
    OpusPool *pool;
    OpusPool *overlayPool;
    u32 pressed;
    u32 repeated;
    sptr i;
    s16 speed;
    s32 paused;

    if (DBG.mirror == 0) {
        return;
    }

    setSpeed = 0;
    pad = &g_OpPad1State;
    if ((pad[OP_PAD_HELD] & OP_PAD_R1) && (pad[OP_PAD_PRESSED] & OP_PAD_R2) && hw->padEnabled != 0) {
        if (DBG.debugControls != 0) {
            DBG.debugControls = 0;
            TkSetDebugMenuStatus(1);
        } else {
            DBG.debugControls = 1;
            TkSetDebugMenuStatus(0);
        }
    }

    if (DBG.debugControls == 0) {
        return;
    }

    if (pad[OP_PAD_HELD] & OP_PAD_CIRCLE && pad[OP_PAD_PRESSED] & OP_PAD_CROSS) {
        func_206A6B0();
    } else {
        readMode = 0;
        reload = 0;
        if (hw->resourceMask & OP_TEST_EXTRA) {
            readMode = 1;
        }
        pool = g_OpusPools[0];
        overlayPool = g_OpusPools[1];
        if (pool == 0) {
            return;
        }

        if (!(pad[OP_PAD_HELD] & (OP_PAD_TRIANGLE | OP_PAD_CIRCLE))) {
            if (pad[OP_PAD_HELD] & OP_PAD_START) {
                if (pad[OP_PAD_PRESSED] & OP_PAD_SELECT) {
                    pool->callbacks->pool.releaseParticles(0);
                    if (overlayPool != 0) {
                        overlayPool->callbacks->pool.releaseParticles(0);
                    }
                    opu_test_data_read(readMode);
                    if (hw->startAfterReload != 0) {
                        reload = 1;
                    }
                    goto do_reload; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            } else if (pad[OP_PAD_PRESSED] & OP_PAD_SELECT) {
                reload = 1;
do_reload:
                opd_heap_display_init();
                setSpeed = 1;
                opus_ffxfocus_free_thunk(pool);
                func_2069D88();
                op_oef2_tex_clut_ovl_clear(0xFFFFFFFFU);
                if (hw->resourceMask & OP_TEST_EXTRA) {
                    op_vram_clear(0x3400, 0x800);
                }
                DBG.paused = 0;
                DBG.pauseHeld = 0;
                DBG.runFrames16 = 0;
                DBG.runFrames = 0;
                {
                    OpCharacterStatus *status = owu_chr_status;
                    for (i = 0; i < OP_CHARACTER_COUNT; i++, status++) {
                        status->mdcSlot[0] = 0xFF;
                        status->mdcSlot[1] = 0xFF;
                    }
                }
                {
                    struct Oef2Hdr *effect = g_OpusHandlePool.cur;
                    opu_et_init();
                    pool = g_OpusPools[0];
                    pool->callbacks = &g_OpusCallbacks;
                    op_et_battle_init(effect);
                    op_et_ffx_init(g_OpusHandlePool.encounter);
                }
                if (!(hw->resourceMask & 0xFE) && (hw->resourceMask & OP_TEST_BATTLE) && reload != 0) {
                    opu_et_unit(g_OpusHandlePool.cur, 0, hw->battleIndex, -2);
                }
                if ((hw->resourceMask & OP_TEST_ENCOUNTER) && reload != 0 && hw->encounterIndex != 0) {
                    opu_et_unit(hw->encounter.header, 0, hw->encounterIndex, -3);
                }
                if (hw->resourceMask & OP_TEST_MONSTER) {
                    op_et_monster_init(0, -1);
                    if (reload != 0 && hw->monsterIndex != 0) {
                        opu_et_unit(hw->monster.header, 0, hw->monsterIndex, -3);
                    }
                }
                if (hw->resourceMask & OP_TEST_WEAPON) {
                    op_et_weapon_init(hw->weapon.header, 0);
                    if (reload != 0 && hw->weaponIndex != 0) {
                        opu_et_unit(hw->weapon.header, 0, hw->weaponIndex, -3);
                    }
                }
                if (overlayPool != 0) {
                    OpusCallbacks *callbacks = overlayPool->callbacks;
                    OpusPoolCallbacks *poolCallbacks = &callbacks->pool;
                    s8 saved = DBG.fileReadEnabled;
                    DBG.fileReadEnabled = 0;
                    poolCallbacks->saveParticleData(0);
                    callbacks->effect.start(DBG.startArg);
                    poolCallbacks->restoreParticleData(0);
                    DBG.fileReadEnabled = saved;
                }
                goto tail; /* DEBT(GOTO): preserve ee-gcc CFG */
            }

            if (overlayPool != 0) {
                pool = overlayPool;
            }
            if (pad[OP_PAD_PRESSED] & OP_PAD_START) {
                setSpeed = 1;
                DBG.paused = ~DBG.paused;
            }
            if ((s8)DBG.paused == 0) {
                DBG.pauseHeld = 0;
                repeated = pad[OP_PAD_REPEATED];
            } else {
                repeated = pad[OP_PAD_REPEATED];
                DBG.pauseHeld = -1;
                if (repeated & OP_PAD_SQUARE) {
                    DBG.pauseHeld = 0;
                }
            }
            {
                s16 row = DBG.slotRow;
                if (repeated & OP_PAD_L2) {
                    row--;
                    if (row < 0) {
                        row = pool->cur_used - 1;
                    }
                }
                if (repeated & OP_PAD_R2) {
                    row++;
                    if (row >= pool->cur_used) {
                        row = 0;
                    }
                }
                DBG.slotRow = row;
            }
        }

        if (overlayPool != 0) {
            pool = overlayPool;
        }
        if (pad[OP_PAD_HELD] & OP_PAD_TRIANGLE) {
            pressed = pad[OP_PAD_PRESSED];
            if (pressed & OP_PAD_SQUARE) {
                DBG.bC = ~DBG.bC;
            }
            if (pressed & OP_PAD_CIRCLE) {
                DBG.slotList = (DBG.slotList + 1) & 1;
            }
            if (pressed & OP_PAD_CROSS) {
                DBG.debugCamera = ~(u8)DBG.debugCamera;
                opd_camera_change(DBG.debugCamera);
            }
        }

        {
            s16 listIndex = (s16)DBG.slotList;
            s16 row = DBG.slotRow;
            s16 *list = pool->slots.lists[listIndex];
            s16 slot = list[row];
            if (slot >= 0) {
                ScriptSub *sub = &pool->slots.subs[slot];
                if (pad[OP_PAD_HELD] & OP_PAD_CIRCLE) {
                    repeated = pad[OP_PAD_REPEATED];
                    if (repeated & OP_PAD_LEFT) sub->params[1].xyz[0] -= 8.0f;
                    if (repeated & OP_PAD_RIGHT) sub->params[1].xyz[0] += 8.0f;
                    if (repeated & OP_PAD_UP) sub->params[1].xyz[1] -= 8.0f;
                    if (repeated & OP_PAD_DOWN) sub->params[1].xyz[1] += 8.0f;
                    if (repeated & OP_PAD_L1) sub->params[1].xyz[2] -= 8.0f;
                    if (repeated & OP_PAD_R1) sub->params[1].xyz[2] += 8.0f;
                    if (repeated & OP_PAD_L2) sub->params[1].w -= 8.0f;
                    if (repeated & OP_PAD_R2) sub->params[1].w += 8.0f;
                }
                if (pad[OP_PAD_HELD] & OP_PAD_TRIANGLE) {
                    if (pad[OP_PAD_REPEATED] & OP_PAD_LEFT) sub->params[0].xyz[0] -= 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_RIGHT) sub->params[0].xyz[0] += 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_UP) sub->params[0].xyz[1] -= 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_DOWN) sub->params[0].xyz[1] += 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_L1) sub->params[0].xyz[2] -= 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_R1) sub->params[0].xyz[2] += 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_L2) sub->params[0].w -= 16.0f;
                    if (pad[OP_PAD_REPEATED] & OP_PAD_R2) sub->params[0].w += 16.0f;
                }
            }
        }

        if (DBG.cameraHandle != 0) {
            if (!(pad[OP_PAD_HELD] & OP_PAD_TRIANGLE)) {
                if (!(pad[OP_PAD_HELD] & OP_PAD_CIRCLE)) {
                    float step = 1.0f;
                    s32 angleStep = 0x10;
                    float angle;

                    if (pad[OP_PAD_HELD] & OP_PAD_CROSS) {
                        step = 8.0f;
                        angleStep = 0x80;
                    }
                    if (pad[OP_PAD_HELD] & OP_PAD_SQUARE) {
                        if (pad[OP_PAD_HELD] & OP_PAD_LEFT) g_OpuDebugCamTarget.x -= step;
                        if (pad[OP_PAD_HELD] & OP_PAD_RIGHT) g_OpuDebugCamTarget.x += step;
                        if (pad[OP_PAD_HELD] & OP_PAD_UP) g_OpuDebugCamTarget.y -= step;
                        if (pad[OP_PAD_HELD] & OP_PAD_DOWN) g_OpuDebugCamTarget.y += step;
                        if (pad[OP_PAD_HELD] & OP_PAD_L1) g_OpuDebugCamTarget.z -= step;
                        if (pad[OP_PAD_HELD] & OP_PAD_R1) g_OpuDebugCamTarget.z += step;
                    } else {
                        if (pad[OP_PAD_HELD] & OP_PAD_LEFT) g_OpuDebugCamDist -= step;
                        if (pad[OP_PAD_HELD] & OP_PAD_RIGHT) g_OpuDebugCamDist += step;
                        if (pad[OP_PAD_HELD] & OP_PAD_UP) g_OpuDebugCamHeight -= step;
                        if (pad[OP_PAD_HELD] & OP_PAD_DOWN) g_OpuDebugCamHeight += step;
                        if (pad[OP_PAD_HELD] & OP_PAD_L1) g_OpuDebugCamAngle -= angleStep;
                        if (pad[OP_PAD_HELD] & OP_PAD_R1) g_OpuDebugCamAngle += angleStep;
                    }
                    if (pad[OP_PAD_HELD] & OP_PAD_SQUARE) {
                        if (opuPadRepeated(pad, OP_PAD_R2) || opuPadRepeated(pad, OP_PAD_L2)) {
                            float dx, dz;

                            /* both buttons select the next target, in the original too */
                            if (opuPadRepeated(pad, OP_PAD_R2)) {
                                DBG.targetIndex += 1;
                            } else {
                                DBG.targetIndex += 1;
                            }
                            i = opus_chr_handle_count();
                            if (DBG.targetIndex < 0) {
                                DBG.targetIndex = i - 1;
                            }
                            if (DBG.targetIndex >= i) {
                                DBG.targetIndex = 0;
                            }
                            i = (sptr)opd_target_handle_by_index(DBG.targetIndex);
                            if (i != 0) {
                                float pos[4];
                                Ch_OptposGet((Chr *)i, 0, pos);
                                op_xyz_scale(&g_OpuDebugCamTarget.x, pos, 1.0f);
                                DBG.targetDrawIndex = opus_chr_draw_index_nth(DBG.targetIndex);
                            }
                            angle = g_OpuDebugCamTarget.y;
                            angle -= g_OpuDebugCamPos.y;
                            {
                                float cameraX = g_OpuDebugCamPos.x;
                                dx = g_OpuDebugCamTarget.x;
                                dx -= cameraX;
                            }
                            dz = g_OpuDebugCamTarget.z - g_OpuDebugCamPos.z;
                            angle = angle * angle;
                            dx = dx * dx;
                            {
                                float sum = dx + angle;
                                angle = sum;
                            }
                            angle += dz * dz;
                            dx = (float)sqrt((double)angle);
                            if (dx >= (float)hw->maxCameraDistance) {
                                dx = (float)hw->maxCameraDistance;
                            }
                            g_OpuDebugCamDist = dx;
                        }
                    }
                    angle = 3.141592f;
                    angle = (float)g_OpuDebugCamAngle * angle;
                    angle /= 2048.0f;
                    g_OpuDebugCamPos.z = (float)(sin((double)angle) * (double)g_OpuDebugCamDist + (double)g_OpuDebugCamTarget.z);
                    g_OpuDebugCamPos.y = g_OpuDebugCamHeight;
                    g_OpuDebugCamPos.x = (float)(cos((double)angle) * (double)g_OpuDebugCamDist + (double)g_OpuDebugCamTarget.x);
                    g_OpuDebugCamDir.x = g_OpuDebugCamTarget.x - g_OpuDebugCamPos.x;
                    g_OpuDebugCamDir.y = g_OpuDebugCamTarget.y - g_OpuDebugCamPos.y;
                    g_OpuDebugCamDir.z = g_OpuDebugCamTarget.z - g_OpuDebugCamPos.z;
                    MsCameraSetRect(DBG.cameraHandle, 1, (void *)&g_OpuDebugCamPos);
                    MsCameraSetRect(DBG.cameraHandle, 0, (void *)&g_OpuDebugCamTarget);
                }
            }
        }
    }

tail:
    paused = (s8)(DBG.paused & (u8)DBG.pauseHeld);
    if (paused == 0) {
        DBG.runFrames16 += 1;
        DBG.runFrames += 1;
    }
    speed = 0x100;
    if (paused != 0) {
        speed = 0;
    }
    if ((s8)DBG.paused != 0 || setSpeed != 0) {
        for (i = 0; i < OP_CHARACTER_COUNT; i++) {
            if (owu_chr_hd[i] != 0) {
                Ch_SetMotionSpeed(owu_chr_hd[i], (s16)speed);
            }
        }
    }
}
#undef DBG

/* Number of characters that exist, in the field without the handles of the battle */
int opus_chr_handle_count(void) {
    int first = MsBattleGetStatus() ? 0 : OP_BATTLE_HANDLES;
    Chr **handles = owu_chr_hd + first;
    int count = 0;
    int i;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (handles[i] != 0) {
            count++;
        }
    }
    return count;
}

/* The character with that number among those that exist, else the first one */
Chr *opd_target_handle_by_index(int index)
{
    int first;
    int i;
    int seen;

    if (MsBattleGetStatus() != 0) {
        first = 0;
    } else {
        first = OP_BATTLE_HANDLES;
    }
    seen = 0;

    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_hd[first + i] != 0) {
            if (seen == index) {
                goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            seen++;
        }
    }
    for (i = 0; i < OP_EXTRA_HANDLES; i++) {
        if (owu_chr_hd[first + i] != 0) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return 0;
found:
    return owu_chr_hd[first + i];
}

u16 opus_chr_draw_index_nth(int index) {
    Chr *chr = opd_target_handle_by_index(index);
    int status;

    if (chr == 0) {
        return 0;
    }
    status = opus_get_chr_status_index(chr, 0, 0);
    if (status < 0) {
        return 0;
    }
    return owu_chr_status[status].characterIndex;
}

void func_0029B6D8(void) {
}

extern int g_OpRuntimeCameraHandle;
s32 MsCameraGet(s32 a, s32 b, s32 c);
int MsCameraFree(int h);

/* Takes a camera for the debug mode and pauses that of the battle, or gives it back */
void opd_camera_change(int on) {
    OpDebugControls *hw = &g_OpDebugControls;

    if (on != 0) {
        g_OpRuntimeState.cameraHandle = MsCameraGet(3, 0, 7);
        MsCameraSetRoll(g_OpRuntimeState.cameraHandle, 0.0f);
        MsCameraSetScrDpt(g_OpRuntimeState.cameraHandle, 1024.0f);
        MsBattleSpecialCameraPause(1);
        MsSetMouseCamera(0);
        if (hw->hideMenu != 0) {
            Sg_EnableDrawMenu(0);
        } else {
            Sg_EnableDrawMenu(1);
        }
        if (hw->hideGui != 0) {
            Sg_EnableDrawGui(0);
        } else {
            Sg_EnableDrawGui(1);
        }
    } else {
        MsCameraFree(g_OpRuntimeCameraHandle);
        MsSetMouseCamera(1);
        Sg_EnableDrawMenu(1);
        Sg_EnableDrawGui(1);
        MsBattleSpecialCameraPause(0);
    }
}

void opu_et_release_particles(void) {
    g_OpusPools[0]->callbacks->pool.releaseParticles(0);
}

void opus_ffxfocus_free_thunk(OpusPool *unusedPool) {
    opus_ffxfocus_free();
}

void func_0029B810(int unused0, int unused1, int unused2) {
}

void func_0029B818(void) {
}

int op_et_battle_genko_counter_get(void) {
    return g_OpusPools[0]->genkoCounter;
}

/* -1 while a load of the cue is not finished (or the pray effect is waited for, see opu_ffx), else 0 */
int op_et_cue_busy_check(int cue) {
    int busy;
    if (g_OpSysFlags.b[1] != 0) {
        busy = -1;
    } else if (op_oef2_sound_cue_check(cue) != 0) {
        busy = -1;
    } else {
        busy = op_oef2_tex_clut_cue_check(cue) != 0 ? -1 : 0;
    }
    return busy;
}

void op_et_prayeff_send_read_through(int key) {
    OpDebugPrintf(g_OpEtPrayEffSendReadThroughMsg);
    op_et_eff_send_signal(key, 0x1000);
}

/* The original calls opu_et_unit here as a void function: with its real result type the calls become jumps. */
#define OPU_ET_UNIT_VOID EE_PROTO(void (*)(struct Oef2Hdr *, int, int, int), opu_et_unit)

void op_et_encount_effect_on(int index, int effectKey)
{
    OpDebugControls *hw = &g_OpDebugControls;

    if (g_OpDebugMode == 0) {
        if (g_OpEtEncountOef2Hdr != 0) {
            OPU_ET_UNIT_VOID(g_OpEtEncountOef2Hdr, 0, index + 8, effectKey);
        }
    } else if (hw->resourceMask & OP_TEST_ENCOUNTER) {
        OPU_ET_UNIT_VOID(hw->encounter.header, 0, hw->encounterIndex, effectKey);
    } else {
        if (g_OpEtEncountOef2Hdr != 0) {
            OPU_ET_UNIT_VOID(g_OpEtEncountOef2Hdr, 0, index + 8, effectKey);
        }
    }
}

/* Sets the number of units. New ones have no tasks. */
u16 *opu_unit_max(ScriptThread *th, u16 *pc) {
    s16 count = pc[1];
    s16 added = count - th->pool.slots.count;
    ScriptSub *unit = th->pool.slots.subs + th->pool.slots.count;

    for (; added > 0; added--, unit++) {
        opusClearTasks(unit);
    }
    pc += 2;
    th->pool.slots.count = count;
    return pc;
}

u16 *opu_jump(ScriptThread *th, u16 *pc) {
    return opusJumpAt(pc, 1);
}

extern u8 g_OpOvlEffect;
int MsEffectGetLastMagicNum(void);
int MsCheckChrDisableMove(int id);
int yiGetLoadedMapIndex(void);
int MsBattleGetNum(void);
float Sg_GetSuimen(void);

/* Jumps if a condition holds. 0: op_irandom_p(0x100) is below the operand. 0x1000 / 0x2000: the last magic is / is not
 * the operand. 0x3000 / 0x4000: the character cannot move / jump. 0x5000 / 0x6000: number of the map / battle is the operand
 * (0x800: is not). 0x7000 / 0x8000: key of the character is / is not the operand. 0x9000: MsGetChrAdjustPos gives 0 (0x800:
 * does not). 0xB000: speed of the character is below 0.4, up to 1.2, or from 1.2 on. 0xC000: its point 1 has reached the
 * y of the water. 0xD000: it is hidden by the mask of this unit (0x800: it is not). 0xE000: it is the source of the effect.
 * 0xF000: debug mode is on (0x800: off). 0xA000 does not jump, it waits for two buttons in a test of the debug mode. */
u16 *opu_jump_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int value;
    int target;
    float measured;

    switch (th->flags & 0xF000) {
    case 0x0000:
        if ((s16)pc[1] <= op_irandom_p(0x100)) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        value = MsEffectGetLastMagicNum();
        if (g_OpDebugMode != 0 && (s16)th->pool.debugMagicNum != 0) {
            value = (s16)th->pool.debugMagicNum;
        }
        if (value != (s16)pc[1]) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        value = MsEffectGetLastMagicNum();
        if (g_OpDebugMode != 0 && (s16)th->pool.debugMagicNum != 0) {
            value = (s16)th->pool.debugMagicNum;
        }
        if (value == (s16)pc[1]) {
            pc += 3;
        } else {
            pc = opusJumpAt(pc, 2);
        }
        break;
    case 0x3000:
        if (th->inBattle != 0 && MsCheckChrDisableMove(sub->characterId) != 0) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    case 0x4000:
        if (th->inBattle != 0 && MsCheckChrDisableJump(sub->characterId) != 0) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    case 0x5000:
        value = yiGetLoadedMapIndex();
    cmp_u32:
        target = pc[1] + ((u32)pc[2] << 16);
        if (!(th->flags & 0x800)) {
            if (value != target) {
                pc += 4;
            } else {
                pc = opusJumpAt(pc, 3);
            }
        } else {
            if (value == target) {
                pc += 4;
            } else {
                pc = opusJumpAt(pc, 3);
            }
        }
        break;
    case 0x6000:
        value = 0;
        if (th->inBattle != 0) {
            value = MsBattleGetNum();
        }
        goto cmp_u32; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x7000:
    case 0x8000: {
        int status = opus_get_chr_status_index(owu_chr_hd[sub->characterId], 0, 0);
#ifdef FFX_TARGET_JP
        value = owu_chr_status[status].key;
#else
        OpCharacterStatus *record = &owu_chr_status[status];
        value = record->key;
#endif
        target = (s16)pc[1];
        if (th->flags & 0x1000) {
            if (value != target) {
                pc += 3;
            } else {
                pc = opusJumpAt(pc, 2);
            }
        } else {
            if (value == target) {
                pc += 3;
            } else {
                pc = opusJumpAt(pc, 2);
            }
        }
        break;
    }
    case 0x9000:
        value = MsGetChrAdjustPos(sub->characterId);
        if (th->flags & 0x800) {
            if (value == 0) {
                pc += 2;
            } else {
                pc = opusJumpAt(pc, 1);
            }
        } else {
            if (value == 0) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
        }
        break;
    case 0xA000:
        if (g_OpDebugMode != 0) {
            OpDebugControls *hw = &g_OpDebugControls;
            u32 *pad = &g_OpPad1State;
            if (g_OpOvlEffect != 0 ? (hw->resourceMask & OP_TEST_EXTRA) : (hw->resourceMask & OP_TEST_BATTLE)) {
                if ((*pad & (OP_PAD_CIRCLE | OP_PAD_SQUARE)) == (OP_PAD_CIRCLE | OP_PAD_SQUARE)) {
                    pc += 1;
                } else {
                    th->yieldTicks = 1;
                }
                break;
            }
        }
        pc += 1;
        break;
    case 0xB000:
        Ch_GetVel(owu_chr_hd[sub->characterId], th->result.values[0]);
        OPU_LENGTH_XYZ(th);
        measured = th->result.vectors[1].x;
        switch (th->flags & 0xF00) {
        case 0x000:
            if (measured < 0.4f) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
            break;
        case 0x200:
            if (measured >= 0.4f && measured < 1.2f) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
            break;
        case 0x400:
            if (measured >= 1.2f) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
            break;
        }
        break;
    case 0xC000:
        measured = Sg_GetSuimen();
        Ch_OptposGet((Chr *)owu_chr_hd[sub->characterId], 1, th);
        if (measured <= th->result.vectors[0].y) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    case 0xD000:
        if (th->flags & 0x800) {
            if ((owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) != 0) {
                pc += 2;
            } else {
                pc = opusJumpAt(pc, 1);
            }
        } else {
            if ((owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) != 0) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
        }
        break;
    case 0xE000: {
        OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];
        if (effect->sources[0] == sub->characterId) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    }
    case 0xF000:
        value = (s16)(th->flags & 0x800);
        if (g_OpDebugMode != 0) {
            if (value == 0) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
        } else {
            if (value == 0) {
                pc += 2;
            } else {
                pc = opusJumpAt(pc, 1);
            }
        }
        break;
    }
    return pc;
}

s32 Sg_MemGetMaxFree(s32 mode);

/* More conditions. 0: the character flies (0x800: does not). 0x1000: MsGetDamageResult gives 1. 0x2000: character id below 8.
 * 0x3000: its field mode changed from 0 to 2 (first jump target) or from 2 to 0 (second). 0x4000: a target of the effect has
 * one of six keys. 0x5000: in no mode of Sg_MemGetMaxFree 0x1E0000 bytes are free. 0x6000: the character is stone. */
u16 *opu_jump_etc2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];
    s16 inverted = th->flags & 0x800;
    OpCharacterStatus *record;
    int i;
    int status;

    switch (th->flags & 0xF000) {
    case 0x0000:
        opu_code_name_print(th, pc);
        if (MsGetChrFly(sub->characterId) != 0) {
            if (inverted == 0) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
        } else {
            if (inverted == 0) {
                pc += 2;
            } else {
                pc = opusJumpAt(pc, 1);
            }
        }
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        if (MsGetDamageResult(effect->key, sub->characterId, 0, 0, th->result.words) == 1) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        if (sub->characterId < 8) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    case 0x3000: {
        Chr *chr = owu_chr_hd[sub->characterId];
        if (Ch_GetHide(chr) == 0) {
            i = EE_PROTO(int (*)(Chr *), opus_get_chr_status_index)(chr HOST_ONLY(, 0, 0));
            if (i >= 0) {
                u8 previous;
                record = &owu_chr_status[i];
                i = Ch_GetFieldMode(chr);
                previous = record->previousFieldMode;
                if (i != previous) {
                    if (i == 2) {
                        if (previous == 0) {
                            pc = opusJumpAt(pc, 1);
                        }
                        record->previousFieldMode = i;
                        break;
                    } else if (i == 0) {
                        if (previous == 2) {
                            pc = opusJumpAt(pc, 2);
                        }
                        record->previousFieldMode = 0;
                        break;
                    } else {
                        record->previousFieldMode = 0;
                    }
                }
            }
        }
        pc += 3;
        break;
    }
    case 0x4000:
        opu_code_name_print(th, pc);
        for (i = 0; i < effect->targetCount; i++) {
            status = opus_get_chr_status_index(owu_chr_hd[effect->targets[i]], 0, 0);
            if (status >= 0) {
                record = &owu_chr_status[status];
                /* one test per key: the compiler folds a condition with || into range tests */
                if (record->key == 0x10B2) {
                } else if (record->key == 0x10B3) {
                } else if (record->key == 0x10B4) {
                } else if (record->key == 0x1121) {
                } else if (record->key == 0x1122) {
                } else if (record->key == 0x1123) {
                } else {
                    continue;
                }
                pc = opusJumpAt(pc, 1);
                goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        pc += 2;
        break;
    case 0x5000:
        if (Sg_MemGetMaxFree(0) >= 0x1E0000 || Sg_MemGetMaxFree(1) >= 0x1E0000 || Sg_MemGetMaxFree(2) >= 0x1E0000) {
            pc += 2;
        } else {
            pc = opusJumpAt(pc, 1);
        }
        break;
#ifndef FFX_OP_PRE_US
    case 0x6000:
        opu_code_name_print(th, pc);
        status = opus_get_chr_status_index(owu_chr_hd[sub->characterId], 0, 0);
        record = &owu_chr_status[status];
        if (record->statusFlags & OP_STATUS_STONE) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
#endif
    }
done:
    return pc;
}

/* Each task has one return address, so calls do not nest */
u16 *opu_call(ScriptThread *th, u16 *pc) {
    th->sub->returnPc[th->taskIndex] = pc + 2;
    return opusJumpAt(pc, 1);
}

u16 *opu_ret(ScriptThread *th, u16 *pc) {
    return th->sub->returnPc[th->taskIndex];
}

u16 *opu_no(ScriptThread *th, u16 *pc) {
    th->sub->serial = pc[1];
    return pc + 2;
}

/* Serial relative to that of the first unit of the effect */
u16 *opu_et_no(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];

    sub->serial = pc[1] + (effect->sub->serial & 0x7FF0);
    return pc + 2;
}

u16 *opu_nop(ScriptThread *th, u16 *pc) {
    return pc + 1;
}

int MsGetDamageInfo(int a, int b, int *outA, int *outB, int *outC);

/* Sets one of the loop counters. 0: operand. 0x200: number from MsGetDamageInfo, jump if it is 0. 0x400: operand plus a random
 * number. 0x600: from a field of the unit. 0x800: operand times the scale of the character, from 1 to the second operand. */
u16 *opu_sloop(ScriptThread *th, u16 *pc) {
    u16 flags = th->flags;
    ScriptSub *sub = th->sub;
    int count = pc[1];
    u32 loop = flags >> 12;
    OpEffectStatus *effect;
    int result;
    s16 max;
    float value;

    switch (flags & 0xE00) {
    case 0x000:
        sub->control.loopcnt[loop] = count;
        pc += 2;
        break;
    case 0x200:
        opu_code_name_print(th, pc);
        effect = &owu_eff_status[sub->effectIndex];
        result = MsGetDamageInfo(effect->key, sub->characterId, 0, 0, 0);
        sub->control.loopcnt[loop] = result;
        if (result != 0) {
            pc += 2;
        } else {
            pc = opusJumpAt(pc, 1);
        }
        break;
    case 0x400:
        result = op_irandom_p((s16)pc[2]);
        pc += 3;
        sub->control.loopcnt[loop] = count + result;
        break;
    case 0x600:
        value = *OPUS_FLOAT_AT(sub, count);
        pc += 2;
        sub->control.loopcnt[loop] = value;
        break;
    case 0x800:
        max = pc[2];
        value = opus_cscale_get(sub->characterId, th->inBattle);
        pc += 3;
        count = value * count;
        if (count > max) {
            count = max;
        }
        if (count <= 0) {
            count = 1;
        }
        sub->control.loopcnt[loop] = count;
        break;
    }
    return pc;
}

/* Counts down and jumps until the counter is 0 */
u16 *opu_jloop(ScriptThread *th, u16 *pc) {
    u8 *loops = th->sub->control.loopcnt;

    loops += th->flags >> 12;
    if (--*loops != 0) {
        return opusJumpAt(pc, 1);
    }
    return pc + 2;
}

Chr *AtelGetCharHandleFromBindPC2(int id);

/* Chooses the character of the unit. 0: first target, or the source if there is none. 1: character id (battle only). 2: the unit
 * keeps its character, the handle of an id is looked up for the field. 3: character id (debug mode only). 5: by character number.
 * 6: the summoner, jump if there is none. 8: the source. 9, 10: weapon 0 or 1 of the character, jump if there is none. */
u16 *opu_en_lock(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];
    OpCharacterStatus *record;
    Chr *weapon;
    u8 character;
    s16 number;

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0:
        character = effect->targets[0];
        if (character == 0xFF) {
            character = effect->sources[0];
        }
        sub->characterId = character;
        pc += 1;
        break;
    case 1:
        if (th->inBattle != 0) {
            character = (u8)pc[1];
            sub->characterId = character;
        } else {
            OpDebugPrintf(g_OpuEnLockFieldErrMsg);
        }
        pc += 2;
        break;
    case 3:
        if (g_OpDebugMode != 0) {
            character = (u8)pc[1];
            if (owu_chr_hd[character] == 0) {
                int status = opus_get_chr_status_index(opd_target_handle_by_index(0), 0, 0);
                character = owu_chr_status[status].characterIndex;
            }
            sub->characterId = character;
        }
        pc += 2;
        break;
    case 2:
        if (th->inBattle == 0) {
            u16 character = pc[1];
            owu_chr_hd[character] = AtelGetCharHandleFromBindPC2(character);
        }
        pc += 2;
        break;
    case 5: {
        int status;
        number = pc[1];
        status = opus_get_chr_status_index_by_chrno(number);
        if (status >= 0) {
            record = &owu_chr_status[status];
            sub->characterId = record->characterIndex;
        } else {
            OpDebugPrintf(g_OpuEnLockNoChrNoFmt, number);
        }
        pc += 2;
        break;
    }
    case 6: {
        int summoner = MsGetSummonerNum(sub->characterId);
        sub->characterId = summoner;
        if ((u8)summoner < OP_BATTLE_HANDLES) {
            pc += 2;
        } else {
            pc = opusJumpAt(pc, 1);
        }
        break;
    }
    case 8:
        sub->characterId = effect->sources[0];
        pc += 1;
        break;
    case 9:
        weapon = MsGetWeaponHandle(sub->characterId, 0);
    weapon_common:
        if (weapon == 0) {
            pc = opusJumpAt(pc, 1);
        } else {
            int status = opus_get_chr_status_index(weapon, 0, 0);
            if (status >= 0) {
                record = &owu_chr_status[status];
                sub->characterId = record->characterIndex;
            } else {
                OpDebugPrintf(g_OpuEnLockNoWeaponHandleMsg);
            }
            pc += 2;
        }
        break;
    case 10:
        weapon = MsGetWeaponHandle(sub->characterId, 1);
        goto weapon_common; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    return pc;
}

void Ch_DrawEnEffect(Chr *chr, s32 v);
s32 Ch_SetHideEvent(Chr *a, s32 b);

/* Visibility. 0 / 0x1000: show / hide the character, 0xC000 / 0xD000 also for its appearance. 0x2000 / 0x3000: the source.
 * 0x4000 / 0x5000: all. 0x6000 / 0x7000: Ch_DrawEnEffect off / on. 0x8000: Ch_SetHideEvent with the operand, the old state goes
 * to a field (operand from 2 on: back from the field). 0x9000 / 0xA000: battle visibility on / off. 0xB000: hide everyone but
 * the character and the targets. */
u16 *opu_en_on(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *effect = &owu_eff_status[sub->effectIndex];
    Chr *chr = owu_chr_hd[sub->characterId];
    int on;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
    case 0x1000:
    case 0xC000:
    case 0xD000:
        on = (th->flags & 0x1000);
        on = (on != 0);
        if (th->inBattle != 0 && sub->characterId < OP_BATTLE_HANDLES) {
            if (on != 0) {
                on = 0;
            } else {
                on = 1;
            }
            MsSetChrVisible(sub->characterId, on);
            if (((s16)th->flags & 0xF000) == 0xC000 || ((s16)th->flags & 0xF000) == 0xD000) {
                MsSetChrVisibleAppear(sub->characterId, on);
            }
        } else {
            Ch_SetHideEffect(owu_chr_hd[sub->characterId], on);
        }
        pc += 1;
        break;
    case 0x2000:
        Ch_SetHideEffect(owu_chr_hd[effect->sources[0]], 0);
        pc += 1;
        break;
    case 0x3000:
        Ch_SetHideEffect(owu_chr_hd[effect->sources[0]], 1);
        pc += 1;
        break;
    case 0x4000:
    case 0x5000:
        if (th->inBattle != 0) {
            if (th->flags & 0x1000) {
                MsSetAllVisible(0);
            } else {
                MsSetAllVisible(1);
            }
        } else {
            int on = (th->flags & 0x1000);
            int i;
            on = (on != 0);
            for (i = 0; i < OP_BATTLE_HANDLES; i++) {
                if (owu_chr_hd[i] != 0) {
                    Ch_SetHideEffect(owu_chr_hd[i], on);
                }
            }
        }
        pc += 1;
        break;
    case 0x6000:
        Ch_DrawEnEffect(chr, 0);
        pc += 1;
        break;
    case 0x7000:
        Ch_DrawEnEffect(chr, 1);
        pc += 1;
        break;
    case 0x8000: {
        int mode = (s16)pc[1];
        u8 offset = ((u8 *)pc)[4];
        float *field = OPUS_FLOAT_AT(sub, offset);
        if (mode < 2) {
            on = Ch_SetHideEvent(chr, mode);
            if (offset != 0) {
                *field = (float)on;
            }
        } else {
            Ch_SetHideEvent(chr, (int)*field);
        }
        pc += 3;
        break;
    }
    case 0x9000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsSetChrVisible(sub->characterId, 1);
        break;
    case 0xA000:
        opu_code_name_print(th, pc);
        pc += 1;
        MsSetChrVisible(sub->characterId, 0);
        break;
    case 0xB000: {
        int i;
        opu_code_name_print(th, pc);
        MMI_SQ_ZERO(0, th);
        MMI_SQ_ZERO(0x10, th);
        for (i = 0; i < effect->targetCount; i++) {
            th->result.targeted[effect->targets[i]] = 1;
        }
        for (i = 0; i < OPUS_VISIBILITY_COUNT; i++) {
            if (owu_chr_hd[i] != 0 && th->result.targeted[i] == 0 && sub->characterId != i) {
                MsSetChrVisible(i, 0);
            }
        }
        pc += 1;
        break;
    }
    }
    return pc;
}

/* 0: camera at the unit, looking at params[0] or another unit. 1: take the camera of the effect, 2 and 11: give it back.
 * 3: shift the screen. 4 / 5: unit goes to the eye / the point looked at. 6: depth and roll from the operands. 7: as 0, for
 * the effect camera, 8: end that. 9 / 10: limit of opus_camera_limit on / off. 12: jump if the camera is the current one. */
u16 *opu_camera(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int command = th->flags >> 12;
    int camera = th->pool.camera;
    s16 target;

    target = (s16)pc[1];
    switch (command) {
    case 0:
        op_xyz_scale(th->result.values[0], sub->pos, 1.0f);
        if (target == 0) {
            op_xyz_scale(th->result.values[1], sub->params[0].xyz, 1.0f / 16.0f);
        } else {
            op_xyz_scale(th->result.values[1], opus_no_get(&th->pool, sub, target)->pos, 1.0f);
        }
        MsCameraSetRect(camera, 1, th->result.values[0]);
        MsCameraSetRect(camera, 0, th->result.values[1]);
        MsCameraSetRoll(camera, sub->params[1].w * 3.141592f * (1.0f / 2048.0f));
        MsCameraSetScrDpt(camera, sub->params[0].w + 1024.0f);
        break;
    case 1:
        MsSetMouseCamera(0);
        MsBattleSpecialCameraPause(1);
        th->pool.camera = MsEffectCameraGet(3, 0, 7);
        MsCameraResetMove(th->pool.camera, 0);
        MsCameraResetMove(th->pool.camera, 1);
        break;
    case 2:
        if (g_OpDebugMode != 0) {
            MsSetMouseCamera(1);
        }
        if (camera != 0) {
            MsBattleSpecialCameraPause(0);
            if (MsBattleGetStatus() == 0) {
                MsEffectCameraEnd(0);
            }
        }
        th->pool.camera = 0;
        break;
    case 3:
        MsScreenOffset(*sub->pos, sub->pos[1]);
        break;
    case 4:
        MsCameraGetPosNow(1, sub->pos);
        op_xyz_scale(sub->params[1].xyz, sub->pos, 16.0f);
        break;
    case 5:
        MsCameraGetPosNow(0, sub->pos);
        op_xyz_scale(sub->params[1].xyz, sub->pos, 16.0f);
        break;
    case 6: {
        float value = (s16)pc[1];
        float angle;
        MsCameraSetScrDpt(camera, value + 1024.0f);
        angle = 3.141592f;
        value = (s16)pc[2];
        pc += 1;
        angle = value * angle;
        MsCameraSetRoll(camera, angle * (1.0f / 2048.0f));
        break;
    }
    case 7:
        op_xyz_scale(th->result.values[0], sub->pos, 1.0f);
        if (target == 0) {
            op_xyz_scale(th->result.values[1], sub->params[0].xyz, 1.0f / 16.0f);
        } else {
            op_xyz_scale(th->result.values[1], opus_no_get(&th->pool, sub, target)->pos, 1.0f);
        }
        MsEffectCameraSet(th->result.values[1], th->result.values[0], sub->params[0].w + 1024.0f,
                          sub->params[1].w * 3.141592f * (1.0f / 2048.0f));
        break;
    case 8:
        MsEffectCameraReset();
        break;
    case 9:
        g_OpCameraLimit = pc[1] + 0x1000;
        opus_camera_limit(&th->pool);
        break;
    case 10:
        g_OpCameraLimit = 0;
        break;
#ifndef FFX_TARGET_JP
    case 11:
        MsBattleSpecialCameraPause(0);
        MsEffectCameraEnd(0);
        th->pool.camera = 0;
        break;
#endif
#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_SEP28) && !defined(FFX_TARGET_OCT26) && \
    !defined(FFX_TARGET_OPM) && !defined(FFX_TARGET_EUDEMO) && !defined(FFX_TARGET_EUBETA)
    case 12:
        if (camera != 0 && MsCameraIsCurrentID(camera) != 0) {
#ifdef FFX_TARGET_USA
            /* The US release adds the instruction length after applying the displacement. */
            pc = opusJumpAt(pc, 1);
#else
            return opusJumpAt(pc, 1);
#endif
        }
        break;
#endif
    }
    return pc + 2;
}

/* The displacement is relative to the scratch word and may reach other slot fields. */
u16 *opu_etc(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    s16 offset = pc[1];
    s16 value = pc[2];

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0:
        OPUS_BYTES_AT(sub, offset)[offsetof(ScriptSub, scratch)] = value;
        pc += 3;
        break;
    case 1:
        OPUS_HALFWORDS_AT(OPUS_SCRATCH(sub), offset)[0] = value;
        pc += 3;
        break;
    case 2:
        OPUS_HALFWORDS_AT(OPUS_SCRATCH(sub), offset)[0] = value;
        OPUS_HALFWORDS_AT(OPUS_SCRATCH(sub), offset)[1] = pc[3];
        pc += 4;
        break;
    }
    return pc;
}

u8 *op_heap_init(u8 *buf, int size);

/* 0: free the work memory of the unit. 0x1000: divide the memory of the pool into heap, buffer and packets, sizes in 256 bytes. */
u16 *opu_mem(ScriptThread *th, u16 *pc) {
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    int heapSize, bufferSize, packetSize;
    u8 *buffer, *packets;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (sub->work.ptr != 0) {
            op_free(th->pool.heap, sub->work.ptr);
            sub->work.ptr = 0;
        }
        pc += 1;
        break;
    case 0x1000:
        heapSize = pc[1] << 8;
        bufferSize = pc[2] << 8;
        packetSize = pc[3] << 8;
        pool->heap = op_heap_init(pool->slots.memory, heapSize);
        pc += 4;
        pool->heapSize = heapSize;
        pool->bufferSize = bufferSize;
        pool->packetSize = packetSize;
        buffer = pool->slots.memory + heapSize;
        pool->buffer = buffer;
        packets = buffer + bufferSize;
        pool->packetCursor = packets;
        pool->packetBase = packets;
        pool->slots.workBuffer = g_SgPacketPtr;
        pool->slots.buffer2C = g_SgPacketPtr;
        pool->callbacks->pool.initMemory(pool);
        break;
    }
    return pc;
}

/* Adds the position of this unit to the point list of the other unit (trail, 10) or to its own (17). Not while paused. */
u16 *opu_mfifo(ScriptThread *th, u16 *pc)
{
    OpusPool *pool = &th->pool;
    ScriptSub *sub = th->sub;
    ScriptSub *target = opus_no_get(&th->pool, sub, (s16)pc[1]);
    int self;
    u32 slot;

    switch (target->drawSelector) {
    case 10:
        if (sub == target) {
            self = 1;
            slot = 0;
        } else {
            self = 0;
            slot = (u32)((u8 *)sub - (u8 *)pool->slots.subs) / sizeof(*sub);
        }
        if (th->updatesPaused == 0) {
            op_mfifo_set(target->work.fifo, sub->pos, self, (u16)slot);
        }
        break;
    case 17:
        if (th->updatesPaused == 0) {
            op_mfifo_set(sub->work.fifo, sub->pos, 0, 0);
        }
        break;
    }
    return pc + 2;
}

/* 0: show the damage of the first target, 0x1000: of this character, 0x2000: MsMergeDamage. 0x800: mode 2,
 * which the debug message calls motion cancel. */
u16 *opu_damage(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    OpEffectStatus *effect;
    int mode;

    opu_code_name_print(th, pc);
    sub = th->sub;
    effect = &owu_eff_status[sub->effectIndex];
    if (th->flags & 0x800) {
        mode = 2;
        OpDebugPrintf(g_OpuDamageSetMotionCancelFmt, effect->key, sub->characterId);
    } else {
        mode = 0;
        OpDebugPrintf(g_OpuDamageSetFmt, effect->key, sub->characterId);
    }
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        MsSetDamage(effect->key, effect->targets[0], mode);
        pc++;
        break;
    case 0x1000:
        MsSetDamage(effect->key, sub->characterId, mode);
        pc++;
        break;
#ifndef FFX_OP_EARLY
    case 0x2000:
        MsMergeDamage(effect->key, sub->characterId);
        pc++;
        break;
#endif
    }
    return pc;
}

/* Damage motion 5 or 6 (0x1000) of the first target or this character (0x800) */
u16 *opu_damage_motion(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    OpEffectStatus *effect;
    int mode;
    int character;

    opu_code_name_print(th, pc);
    sub = th->sub;
    effect = &owu_eff_status[sub->effectIndex];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        mode = 5;
        break;
    case 0x1000:
        mode = 6;
        break;
    }
    if (!(th->flags & 0x800)) {
        character = effect->targets[0];
    } else {
        character = sub->characterId;
    }
    MsDamageSetMotion(character, mode, 1);
    return pc + 1;
}

/* 1: jump while paused. 2: the debug camera looks at the unit. 3: draw a sprite, TEX0 at the jump target. 4: number of
 * the magic for tests. */
u16 *opu_dbg(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)pc[1]) {
    case 1:
        if (th->updatesPaused != 0) {
            pc = opusJumpAt(pc, 2);
        } else {
            pc += 3;
        }
        break;
    case 2:
        pc += 2;
        g_OpuDebugCamTarget.x = sub->pos[0];
        g_OpuDebugCamTarget.y = sub->pos[1];
        g_OpuDebugCamTarget.z = sub->pos[2];
        break;
    case 3:
        opu_dbg_draw_sprite(th, sub, opusJumpAt(pc, 2));
        pc += 3;
        break;
    case 4:
        th->pool.debugMagicNum = pc[2];
        pc += 3;
        break;
    }
    return pc;
}

u16 *ope_dbg_draw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s16 extra = pc[1];

    sub->scratch.p = pc + 2;
    sub->drawSelector = 8;
    opus_draw_on(&th->pool.slots, th->slotIndex);
    return pc + 3 + extra;
}

/* 0: params[1] becomes distance (x) and angle (z) to another unit. 0x1000: stop, params[1] is the position. */
u16 *opu_fin_type(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *other;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        other = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 2;
        sub->params[1].xyz[2] = op_deg_get(sub->params[1].xyz, sub->params[1].xyz[0], sub->params[1].xyz[2],
                                           other->params[1].xyz[0], other->params[1].xyz[2]);
        break;
    case 0x1000:
        sub->updateSelector = 0;
        op_xyz_scale(sub->params[1].xyz, sub->pos, 16.0f);
        pc += 2;
        break;
    }
    sub->flags.mode &= ~OPUS_SKIP_POSITION_UPDATE;
    return pc;
}

/* Waits until MsGetDeathLevel of the character is not 0 */
u16 *opu_death(ScriptThread *th, u16 *pc) {
    ScriptSub *sub;

    opu_code_name_print(th, pc);
    sub = th->sub;
    if (((s16)th->flags & 0xF000) == 0) {
        if (MsGetDeathLevel(sub->characterId) == 0) {
            th->yieldTicks = 1;
        } else {
            pc += 1;
        }
    }
    return pc;
}

/* Sets or clears (0x1000 more) a mode flag of the unit; the first pair also MsEffectWaitFlag */
u16 *opu_sys(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        opu_code_name_print(th, pc);
        MsEffectWaitFlag(1);
        sub->flags.mode |= OPUS_GLOBAL_PACKET;
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        MsEffectWaitFlag(0);
        sub->flags.mode &= ~OPUS_GLOBAL_PACKET;
        break;
    case 0x2000:
        sub->flags.mode |= OPUS_SKIP_INTEGRATION;
        break;
    case 0x3000:
        sub->flags.mode &= ~OPUS_SKIP_INTEGRATION;
        break;
    case 0x4000:
        sub->flags.mode |= OPUS_SKIP_POSITION_UPDATE;
        break;
    case 0x5000:
        sub->flags.mode &= ~OPUS_SKIP_POSITION_UPDATE;
        break;
    }
    return pc + 1;
}

/* 1 / 2: set / clear the wait for the pray effect (g_OpSysFlags.b[1]), 3: wait until it is clear. 4 / 6: MsEffectReady 1 / 0, 5: wait for
 * MsEffectMotionLevel. 7 / 8: draw map, characters, menu and GUI, or none of them. */
u16 *opu_ffx(ScriptThread *th, u16 *pc)
{
    OpEffectStatus *effect = &owu_eff_status[th->sub->effectIndex];

    switch ((s16)(pc[1] - 1)) {
    case 0:
        g_OpSysFlags.b[1] = 1;
        pc += 2;
        break;
    case 1:
        pc += 2;
        g_OpSysFlags.b[1] = 0;
        break;
    case 2:
        if (g_OpSysFlags.b[1] != 0) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 3:
        pc += 2;
        MsEffectReady(effect->key, 1);
        return pc;
    case 4:
        if (MsEffectMotionLevel(effect->key) > 0) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 5:
        pc += 2;
        MsEffectReady(effect->key, 0);
        return pc;
    case 6:
        pc += 2;
        Sg_EnableDrawMap(1);
        Sg_EnableDrawChr(1);
        Sg_EnableDrawMenu(1);
        Sg_EnableDrawGui(1);
        return pc;
    case 7:
        pc += 2;
        Sg_EnableDrawMap(0);
        Sg_EnableDrawChr(0);
        Sg_EnableDrawMenu(0);
        Sg_EnableDrawGui(0);
        break;
    }
    return pc;
}

/* Sets a flag for the event script, or waits for one (0x1000) */
u16 *opu_signal(ScriptThread *th, u16 *pc)
{
    int signal = pc[1];

    switch ((s16)th->flags & 0xF000) {
    case 0:
        AtelSetEffectFlag(signal);
        pc += 2;
        break;
    case 0x1000:
        if (AtelGetEffectFlag(signal) != 0) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    }
    return pc;
}

void Ch_WindSet(Chr *chr, float speed, float horizontal, float vertical);

/* 0: wind on the character: params[0] is speed, direction (4096 to the circle) and vertical angle. 1: wind off. */
u16 *opu_en_etc(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    s16 command = pc[1];
    Chr *chr = owu_chr_hd[sub->characterId];
    float vertical, horizontal;
    int angle;

    switch (command) {
    case 0:
        angle = (int)sub->params[0].xyz[1];
        pc += 2;
        horizontal = (angle + 0x400) & 0xFFF;
        vertical = sub->params[0].xyz[2];
        horizontal = horizontal * (1.0f / 4096.0f) * 360.0f - 90.0f;
        vertical += op_random(10.0f);
        Ch_WindSet(chr, sub->params[0].xyz[0] * (1.0f / 256.0f), horizontal, vertical);
        break;
    case 1:
        Ch_WindSetEnable(chr, 0);
        pc += 2;
        break;
    }
    return pc;
}

/* The sprite command borrows the start of the thread for its DMA chain. */
typedef struct {
    u64 dma[2];
    u64 gif[2];
    u16 tex0[4];
    u64 tex0Reg;
    GsAdPacket tex1;
    u_long128 st0; /* floats s, t, q; written as one quadword, like the next four */
    u_long128 rgbaq;
    u_long128 xyz0; /* x and y in sixteenths of a pixel, z, fog */
    u_long128 st1;
    u_long128 xyz1;
    u_long128 restoreTex1;
} OpSpritePacket;

void opu_dbg_draw_sprite(ScriptThread *th, ScriptSub *sub, u16 *target)
{
    OpSpritePacket *pkt = (OpSpritePacket *)th;

    {
        u64 tag = 0x70000009ULL;
        pkt->dma[0] = tag;
    }
    pkt->gif[0] = 0x800B400000008001ULL;
    pkt->gif[1] = 0x00000000E42412EEULL;
    pkt->tex0[0] = target[0];
    pkt->tex0[1] = target[1];
    pkt->tex0[2] = target[2];
    pkt->tex0[3] = target[3];
    pkt->tex0Reg = GS_REG_TEX0_1;
    pkt->tex1.data = 1ULL;
    pkt->tex1.reg = GS_REG_TEX1_1;
    pkt->st0 = U128(000000003F800000, 0000000000000000);
    pkt->rgbaq = U128(0000008000000080, 0000008000000080);
    pkt->xyz0 = U128(00000000FFFFFFFE, 0000780000007200);
    pkt->st1 = U128(000000003F800000, 3F8000003F800000);
    pkt->xyz1 = U128(00000000FFFFFFFE, 0000880000008000);
    {
        GsEnvPacket *env = &g_GsEnvInitPacket;
        pkt->restoreTex1 = gsEnvQuad(&env->tex1);
    }
    sceGsSyncPath(0, 0);
    {
        DmaChannel *channel = g_OpDmaGif;
        u32 mask = 0x80000000U;
        sceDmaSend(channel, (void *)((uptr)pkt - mask));
    }
    sceGsSyncPath(0, 0);
}

void MsGetMapCenter(float *dst);
int op_point_get_line_circle(float *out1, float *out2, float cx, float cz, float r, float x0, float z0, float x1, float z1);
/* Defined with int color, but the original loads the constant below as an unsigned one */
void op_flash_path3_forced(u32 color, u8 blend, u8 fix);

/* Keeps the camera in a circle of 120 around the centre of the map: if the line of sight meets the circle, the eye goes to that
 * point and the screen depth shrinks with the distance. The original passes y of the point looked at where z belongs. */
void opus_camera_limit(OpusPool *pool) {
    float eye[4];
    float lookAt[4];
    float center[4];
    float hit[4];
    float otherHit[4];
    float depth;

    if ((s16)g_OpSysFlags.cameraLimitScale != 0) {
        MsGetMapCenter(center);
        MsCameraGetPosNow(1, eye);
        MsCameraGetPosNow(0, lookAt);
        depth = MsCameraGetScrDpt();
        if (op_point_get_line_circle(hit, otherHit, center[0], center[2], 120.0f, eye[0], eye[2], lookAt[0], lookAt[1]) != 0) {
            int camera = pool->camera;
            float distance;

            hit[1] = eye[1];
            distance = op_length_get(eye, hit) * (float)((s16)g_OpSysFlags.cameraLimitScale - 0x1000) * (1.0f / 256.0f);
            MsCameraSetRect(camera, 1, hit);
            MsCameraSetScrDpt(camera, depth - distance);
            if (g_OpDebugMode != 0 && g_OpDebugControls.flashOnCameraLimit != 0) {
                op_flash_path3_forced(0x80800000, 0x48, 0);
            }
        }
    }
}

#ifndef FFX_PARTIAL_EE
/* opu_debug_check orbits the target. It updates XYZ and leaves each
 * fourth lane intact when submitting the view to MsCameraSetRect. */
Vec4 g_OpuDebugCamPos PAL_DATA("op_debug_pos") = { 0, 0, 0, 1 };
Vec4 g_OpuDebugCamDir PAL_DATA("op_debug_dir") = { 0, 0, 0, 1 };
Vec4 g_OpuDebugCamTarget PAL_DATA("op_debug_target") = { 0, -10, 0, 1 };
float g_OpuDebugCamDist PAL_DATA("op_debug_dist") = 48;
float g_OpuDebugCamHeight PAL_DATA("op_debug_height") = -20;
s32 g_OpuDebugCamAngle PAL_DATA("op_debug_angle") = 224;
#endif
