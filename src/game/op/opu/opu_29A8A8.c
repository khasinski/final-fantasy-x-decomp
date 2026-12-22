/* tu_317 0x29a8a8-0x29dc40: low; ~opu (config/tu_map.tsv) */
/* Module guess: event-script VM / field-event runtime (no __FILE__ string found for this range). */
#define MsCameraSetScrDpt _hdr_MsCameraSetScrDpt
#include "common.h"
#include "ffx/opus_operand.h"
#include "ffx/dma_channel.h"
#include "ffx/gs_env.h"
#include "vu0.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_work_ext.h"
#include "ffx/op_sif_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_light.h"
#include "ffx/op_trail.h"
#undef MsCameraSetScrDpt
void MsCameraSetScrDpt(int h, float a);

int op_file_read(const char *path, void *buffer);

void opu_test_data_read(int unusedMode)
{
    HwRegs2008250 *hw = &D_2008250;

    if (g_OpDebugMode != 0) {
        if (hw->h40 & OP_TEST_ENCOUNTER) {
            op_et_encount_effect_free(hw->encounter.header);
            op_file_read(hw->paths.encounter.header, hw->encounter.header);
            op_oef2_set2(hw->encounter.header);
            op_file_read(hw->paths.encounter.data, hw->encounter.data);
            op_oef2_set(hw->encounter.header, hw->encounter.data);
        }
        if (hw->h40 & OP_TEST_BATTLE) {
            op_file_read(hw->paths.battle.header, hw->battle.header);
            op_oef2_set2(hw->battle.header);
            op_file_read(hw->paths.battle.data, hw->battle.data);
            op_oef2_set(hw->battle.header, hw->battle.data);
        }
        if (hw->h40 & OP_TEST_MONSTER) {
            op_et_monster_free((Chr *)hw->monster.header); /* DEBT(CAST): the test loader uses the resource as a character lookup key. */
            op_file_read(hw->paths.monster.header, hw->monster.header);
            op_oef2_set2(hw->monster.header);
            if (hw->monster.data != 0) {
                op_file_read(hw->paths.monster.data, hw->monster.data);
                op_oef2_set(hw->monster.header, hw->monster.data);
            }
        }
        if (hw->h40 & OP_TEST_WEAPON) {
            op_et_weapon_free(hw->monster.header);
            op_file_read(hw->paths.weapon.header, hw->weapon.header);
            op_oef2_set2(hw->weapon.header);
            if (hw->weapon.data != 0) {
                op_file_read(hw->paths.weapon.data, hw->weapon.data);
                op_oef2_set(hw->weapon.header, hw->weapon.data);
            }
        }
        if (hw->h40 & OP_TEST_EXTRA) {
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
Chr *opd_target_handle_by_index();
void opd_camera_change(int a);
double func_002E9290(double a);
double func_002ED038(float a);
double func_002E8278(double a);
double func_002E7B28(double a);
extern u32 g_OpPad1State;
extern float g_OpuDebugCamDist;
extern float g_OpuDebugCamHeight;
extern s32 g_OpuDebugCamAngle;
extern R6Vec3 g_OpuDebugCamPos;
extern R6Vec3 g_OpuDebugCamDir;

typedef struct {
    u8 b0;
    s8 b1;
    u8 pad2[4];
    s16 h6;
    u16 h8;
    u16 hA;
    u8 bC;
    u8 padD;
    s8 bE;
    u8 padF;
    s8 b10;
    u8 pad11[4];
    s8 b15;
    u8 pad16[2];
    s32 w18;
    u8 pad1C[0x18];
    s32 w34;
    u8 pad38[6];
    s8 b3E;
    s8 b3F;
    s32 w40;
    u8 pad44;
    s8 b45;
} OpDbg;
#define DBG (*(OpDbg *)&g_OpRuntimeState)

void opu_debug_check(void)
{
    HwRegs2008250 *hw = &D_2008250;
    u32 *pad;
    s32 flag;
    s32 reload;
    s32 mode;
    OpusPool *obj0;
    OpusPool *obj1;
    u32 p2;
    u32 p3;
    s32 i;
    s16 speed;
    s32 pause_and;

    if (DBG.b10 == 0) {
        return;
    }

    flag = 0;
    pad = &g_OpPad1State;
    if ((pad[0] & 0x8) && (pad[2] & 0x2) && hw->b8 != 0) {
        if (DBG.b3F != 0) {
            DBG.b3F = 0;
            TkSetDebugMenuStatus(1);
        } else {
            DBG.b3F = 1;
            TkSetDebugMenuStatus(0);
        }
    }

    if (DBG.b3F == 0) {
        return;
    }

    if (pad[0] & 0x20 && pad[2] & 0x40) {
        func_206A6B0();
        goto tail; /* DEBT(GOTO): preserve ee-gcc CFG */
    }

    mode = 0;
    reload = 0;
    if (hw->h40 & OP_TEST_EXTRA) {
        mode = 1;
    }
    obj0 = D_0054D5E8[0];
    obj1 = D_0054D5E8[1];
    if (obj0 == 0) {
        return;
    }

    if (!(pad[0] & 0x30)) {
        if (pad[0] & 0x800) {
            if (pad[2] & 0x100) {
                obj0->callbacks->pool.releaseParticles(0);
                if (obj1 != 0) {
                    obj1->callbacks->pool.releaseParticles(0);
                }
                opu_test_data_read(mode);
                if (hw->b4 != 0) {
                    reload = 1;
                }
                goto do_reload; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else if (pad[2] & 0x100) {
            reload = 1;
do_reload:
            func_206C380();
            flag = 1;
            opus_ffxfocus_free_thunk(obj0);
            func_2069D88();
            op_oef2_tex_clut_ovl_clear(0xFFFFFFFFU);
            if (hw->h40 & OP_TEST_EXTRA) {
                op_vram_clear(0x3400, 0x800);
            }
            DBG.b0 = 0;
            DBG.b1 = 0;
            DBG.hA = 0;
            DBG.w40 = 0;
            {
                u8 *cs = (u8 *)owu_chr_status;
                for (i = 0; i < 0xF0; i++, cs += 0x20) {
                    cs[0x14] = 0xFF;
                    cs[0x15] = 0xFF;
                }
            }
            {
                struct Oef2Hdr *h0 = g_OpusHandlePool.cur;
                opu_et_init();
                obj0 = D_0054D5E8[0];
                obj0->callbacks = &g_OpusCallbacks;
                op_et_battle_init(h0);
                op_et_ffx_init(g_OpusHandlePool.encounter);
            }
            if (!(hw->h40 & 0xFE) && (hw->h40 & OP_TEST_BATTLE) && reload != 0) {
                opu_et_unit(g_OpusHandlePool.cur, 0, hw->battleIndex, -2);
            }
            if ((hw->h40 & OP_TEST_ENCOUNTER) && reload != 0 && hw->encounterIndex != 0) {
                opu_et_unit(hw->encounter.header, 0, hw->encounterIndex, -3);
            }
            if (hw->h40 & OP_TEST_MONSTER) {
                op_et_monster_init(0, -1);
                if (reload != 0 && hw->monsterIndex != 0) {
                    opu_et_unit(hw->monster.header, 0, hw->monsterIndex, -3);
                }
            }
            if (hw->h40 & OP_TEST_WEAPON) {
                op_et_weapon_init(hw->weapon.header, 0);
                if (reload != 0 && hw->weaponIndex != 0) {
                    opu_et_unit(hw->weapon.header, 0, hw->weaponIndex, -3);
                }
            }
            if (obj1 != 0) {
                OpusCallbacks *vt = obj1->callbacks;
                OpusPoolCallbacks *pool = &vt->pool;
                s8 saved = DBG.b15;
                DBG.b15 = 0;
                pool->f4C(0);
                vt->effect.start(DBG.w34);
                pool->f5C(0);
                DBG.b15 = saved;
            }
            goto tail; /* DEBT(GOTO): preserve ee-gcc CFG */
        }

        if (obj1 != 0) {
            obj0 = obj1;
        }
        if (pad[2] & 0x800) {
            flag = 1;
            DBG.b0 = ~DBG.b0;
        }
        if ((s8)DBG.b0 == 0) {
            DBG.b1 = 0;
            p3 = pad[3];
        } else {
            p3 = pad[3];
            DBG.b1 = -1;
            if (p3 & 0x80) {
                DBG.b1 = 0;
            }
        }
        {
            s16 idx = DBG.h6;
            if (p3 & 0x1) {
                idx--;
                if (idx < 0) {
                    idx = obj0->cur_used - 1;
                }
            }
            if (p3 & 0x2) {
                idx++;
                if (idx >= obj0->cur_used) {
                    idx = 0;
                }
            }
            DBG.h6 = idx;
        }
    }

    if (obj1 != 0) {
        obj0 = obj1;
    }
    if (pad[0] & 0x10) {
        p2 = pad[2];
        if (p2 & 0x80) {
            DBG.bC = ~DBG.bC;
        }
        if (p2 & 0x20) {
            DBG.h8 = (DBG.h8 + 1) & 1;
        }
        if (p2 & 0x40) {
            DBG.bE = ~(u8)DBG.bE;
            opd_camera_change(DBG.bE);
        }
    }

    {
        s16 bank = (s16)DBG.h8;
        s16 idx = DBG.h6;
        s16 *tbl = obj0->slots.lists[bank];
        s16 slot = tbl[idx];
        if (slot >= 0) {
            ScriptSub *sub = &obj0->slots.subs[slot];
            if (pad[0] & 0x20) {
                p3 = pad[3];
                if (p3 & 0x8000) sub->params[1].xyz[0] -= 8.0f;
                if (p3 & 0x2000) sub->params[1].xyz[0] += 8.0f;
                if (p3 & 0x1000) sub->params[1].xyz[1] -= 8.0f;
                if (p3 & 0x4000) sub->params[1].xyz[1] += 8.0f;
                if (p3 & 0x0004) sub->params[1].xyz[2] -= 8.0f;
                if (p3 & 0x0008) sub->params[1].xyz[2] += 8.0f;
                if (p3 & 0x0001) sub->params[1].w -= 8.0f;
                if (p3 & 0x0002) sub->params[1].w += 8.0f;
            }
            if (pad[0] & 0x10) {
                if (pad[3] & 0x8000) sub->params[0].xyz[0] -= 16.0f;
                if (pad[3] & 0x2000) sub->params[0].xyz[0] += 16.0f;
                if (pad[3] & 0x1000) sub->params[0].xyz[1] -= 16.0f;
                if (pad[3] & 0x4000) sub->params[0].xyz[1] += 16.0f;
                if (pad[3] & 0x0004) sub->params[0].xyz[2] -= 16.0f;
                if (pad[3] & 0x0008) sub->params[0].xyz[2] += 16.0f;
                if (pad[3] & 0x0001) sub->params[0].w -= 16.0f;
                if (pad[3] & 0x0002) sub->params[0].w += 16.0f;
            }
        }
    }

    if (DBG.w18 != 0) {
        if (!(pad[0] & 0x10)) {
            if (!(pad[0] & 0x20)) {
                float step = 1.0f;
                s32 astep = 0x10;
                float angle;

                if (pad[0] & 0x40) {
                    step = 8.0f;
                    astep = 0x80;
                }
                if (pad[0] & 0x80) {
                    if (pad[0] & 0x8000) g_OpuDebugCamTarget.x -= step;
                    if (pad[0] & 0x2000) g_OpuDebugCamTarget.x += step;
                    if (pad[0] & 0x1000) g_OpuDebugCamTarget.y -= step;
                    if (pad[0] & 0x4000) g_OpuDebugCamTarget.y += step;
                    if (pad[0] & 0x0004) g_OpuDebugCamTarget.z -= step;
                    if (pad[0] & 0x0008) g_OpuDebugCamTarget.z += step;
                } else {
                    if (pad[0] & 0x8000) g_OpuDebugCamDist -= step;
                    if (pad[0] & 0x2000) g_OpuDebugCamDist += step;
                    if (pad[0] & 0x1000) g_OpuDebugCamHeight -= step;
                    if (pad[0] & 0x4000) g_OpuDebugCamHeight += step;
                    if (pad[0] & 0x0004) g_OpuDebugCamAngle -= astep;
                    if (pad[0] & 0x0008) g_OpuDebugCamAngle += astep;
                }
                if (pad[0] & 0x80) {
                    if (pad[3] & 0x2) {
                        DBG.b3E += 1;
                        goto do_tgt; /* DEBT(GOTO): preserve ee-gcc CFG */
                    }
                    if (pad[3] & 0x1) {
                        float dx, dz;
                        DBG.b3E += 1;
do_tgt:
                        i = opus_chr_handle_count();
                        if (DBG.b3E < 0) {
                            DBG.b3E = i - 1;
                        }
                        if (DBG.b3E >= i) {
                            DBG.b3E = 0;
                        }
                        i = (s32)opd_target_handle_by_index(DBG.b3E);
                        if (i != 0) {
                            float pos[4];
                            Ch_OptposGet((Chr *)i, 0, pos);
                            op_xyz_scale(&g_OpuDebugCamTarget.x, pos, 1.0f);
                            DBG.b45 = ((u16 (*)(int))opus_chr_draw_index_nth)(DBG.b3E);
                        }
                        angle = g_OpuDebugCamTarget.y;
                        angle -= g_OpuDebugCamPos.y;
                        {
                            float bx = g_OpuDebugCamPos.x;
                            dx = g_OpuDebugCamTarget.x;
                            dx -= bx;
                        }
                        dz = g_OpuDebugCamTarget.z - g_OpuDebugCamPos.z;
                        angle = angle * angle;
                        dx = dx * dx;
                        {
                            float t = dx + angle;
                            angle = t;
                        }
                        angle += dz * dz;
                        (void)func_002ED038(angle);
                        dx = (float)func_002E9290((double)angle);
                        if (dx >= (float)hw->maxCameraDistance) {
                            dx = (float)hw->maxCameraDistance;
                        }
                        g_OpuDebugCamDist = dx;
                    }
                }
                angle = 3.141592f;
                angle = (float)g_OpuDebugCamAngle * angle;
                angle /= 2048.0f;
                g_OpuDebugCamPos.z = (float)(func_002E8278((double)angle) * (double)g_OpuDebugCamDist + (double)g_OpuDebugCamTarget.z);
                g_OpuDebugCamPos.y = g_OpuDebugCamHeight;
                g_OpuDebugCamPos.x = (float)(func_002E7B28((double)angle) * (double)g_OpuDebugCamDist + (double)g_OpuDebugCamTarget.x);
                g_OpuDebugCamDir.x = g_OpuDebugCamTarget.x - g_OpuDebugCamPos.x;
                g_OpuDebugCamDir.y = g_OpuDebugCamTarget.y - g_OpuDebugCamPos.y;
                g_OpuDebugCamDir.z = g_OpuDebugCamTarget.z - g_OpuDebugCamPos.z;
                MsCameraSetRect(DBG.w18, 1, (void *)&g_OpuDebugCamPos);
                MsCameraSetRect(DBG.w18, 0, (void *)&g_OpuDebugCamTarget);
            }
        }
    }

tail:
    pause_and = (s8)(DBG.b0 & (u8)DBG.b1);
    if (pause_and == 0) {
        DBG.hA += 1;
        DBG.w40 += 1;
    }
    speed = 0x100;
    if (pause_and != 0) {
        speed = 0;
    }
    if ((s8)DBG.b0 != 0 || flag != 0) {
        for (i = 0; i < 0xF0; i++) {
            if (owu_chr_hd[i] != 0) {
                Ch_SetMotionSpeed(owu_chr_hd[i], (s16)speed);
            }
        }
    }
}
#undef DBG

int opus_chr_handle_count(void) {
    int ofs = MsBattleGetStatus() ? 0 : 0x20;
    Chr **p = owu_chr_hd + ofs;
    int n = 0;
    int i;

    for (i = 0; i < 0xD0; i++) {
        if (p[i] != 0) {
            n++;
        }
    }
    return n;
}

Chr *opd_target_handle_by_index(idx)
int idx;
{
    int base;
    int i;
    int j;

    if (MsBattleGetStatus() != 0) {
        base = 0;
    } else {
        base = 0x20;
    }
    j = 0;

    for (i = 0; i < 0xD0; i++) {
        if (owu_chr_hd[base + i] != 0) {
            if (j == idx) {
                goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            j++;
        }
    }
    for (i = 0; i < 0xD0; i++) {
        if (owu_chr_hd[base + i] != 0) {
            goto found; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
    }
    return 0;
found:
    return owu_chr_hd[base + i];
}

u16 opus_chr_draw_index_nth(void) {
    Chr *key = opd_target_handle_by_index();
    int i;

    if (key == 0) {
        return 0;
    }
    i = opus_get_chr_status_index(key, 0, 0);
    if (i < 0) {
        return 0;
    }
    return owu_chr_status[i].characterIndex;
}

void func_0029B6D8(void) {
}

extern int g_OpRuntimeCameraHandle;
s32 MsCameraGet(s32 a, s32 b, s32 c);
int MsCameraFree(int h);

void opd_camera_change(int a) {
    HwRegs2008250 *hw = &D_2008250;

    if (a != 0) {
        g_OpRuntimeState.cameraHandle = MsCameraGet(3, 0, 7);
        MsCameraSetRoll(g_OpRuntimeState.cameraHandle, 0.0f);
        MsCameraSetScrDpt(g_OpRuntimeState.cameraHandle, 1024.0f);
        MsBattleSpecialCameraPause(1);
        MsSetMouseCamera(0);
        if (hw->b6 != 0) {
            Sg_EnableDrawMenu(0);
        } else {
            Sg_EnableDrawMenu(1);
        }
        if (hw->b5 != 0) {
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
    D_0054D5E8[0]->callbacks->pool.releaseParticles(0);
}

void opus_ffxfocus_free_thunk(OpusPool *unusedPool) {
    opus_ffxfocus_free();
}

void func_0029B810(int unused0, int unused1, int unused2) {
}

void func_0029B818(void) {
}

int op_et_battle_genko_counter_get(void) {
    return D_0054D5E8[0]->genkoCounter;
}

int op_et_cue_busy_check(int a) {
    int r;
    if (D_00703FF0.b[1] != 0) {
        r = -1;
    } else if (op_oef2_sound_cue_check(a) != 0) {
        r = -1;
    } else {
        r = op_oef2_tex_clut_cue_check(a) != 0 ? -1 : 0;
    }
    return r;
}

void op_et_prayeff_send_read_through(int key) {
    DebugPrintf(g_OpEtPrayEffSendReadThroughMsg);
    op_et_eff_send_signal(key, 0x1000);
}

/* DEBT(CAST): the void call signature prevents sibling calls in this wrapper. */
typedef void (*EncounterUnitCall)(struct Oef2Hdr *, int, int, int);

void op_et_encount_effect_on(int a, int b)
{
    HwRegs2008250 *hw = &D_2008250;

    if (g_OpDebugMode == 0) {
        if (g_OpEtEncountOef2Hdr != 0) {
            ((EncounterUnitCall)opu_et_unit)(g_OpEtEncountOef2Hdr, 0, a + 8, b);
        }
    } else if (hw->h40 & OP_TEST_ENCOUNTER) {
        ((EncounterUnitCall)opu_et_unit)(hw->encounter.header, 0, hw->encounterIndex, b);
    } else {
        if (g_OpEtEncountOef2Hdr != 0) {
            ((EncounterUnitCall)opu_et_unit)(g_OpEtEncountOef2Hdr, 0, a + 8, b);
        }
    }
}

u16 *opu_unit_max(ScriptThread *th, u16 *pc) {
    s16 max = pc[1];
    s16 n = max - th->pool.slots.count;
    ScriptSub *p = th->pool.slots.subs + th->pool.slots.count;

    for (; n > 0; n--, p++) {
        u_long128 *tasks = &p->tasks.packed;
        *tasks = 0;
    }
    pc += 2;
    th->pool.slots.count = max;
    return pc;
}

u16 *opu_jump(ScriptThread *th, u16 *pc) {
    return opusJumpAt(pc, 1);
}

extern u8 g_OpOvlEffect;
int op_irandom_p(int a);
int MsEffectGetLastMagicNum(void);
int MsCheckChrDisableMove(int id);
int yiGetLoadedMapIndex(void);
int MsBattleGetNum(void);
float Sg_GetSuimen(void);

u16 *opu_jump_etc(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    int v;
    int target;
    int ofs;
    float f;

    switch (th->flags & 0xF000) {
    case 0x0000:
        if ((s16)pc[1] <= op_irandom_p(0x100)) {
            pc += 3;
        } else {
            ofs = (s16)pc[2];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        v = MsEffectGetLastMagicNum();
        if (g_OpDebugMode != 0 && (s16)th->h3B8 != 0) {
            v = (s16)th->h3B8;
        }
        if (v != (s16)pc[1]) {
            pc += 3;
        } else {
            ofs = (s16)pc[2];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x2000:
        opu_code_name_print(th, pc);
        v = MsEffectGetLastMagicNum();
        if (g_OpDebugMode != 0 && (s16)th->h3B8 != 0) {
            v = (s16)th->h3B8;
        }
        if (v == (s16)pc[1]) {
            pc += 3;
        } else {
            ofs = (s16)pc[2];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x3000:
        if (th->inBattle != 0 && MsCheckChrDisableMove(sub->characterId) != 0) {
            ofs = (s16)pc[1];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            pc += 2;
        }
        break;
    case 0x4000:
        if (th->inBattle != 0 && MsCheckChrDisableJump(sub->characterId) != 0) {
            ofs = (s16)pc[1];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            pc += 2;
        }
        break;
    case 0x5000:
        v = yiGetLoadedMapIndex();
    cmp_u32:
        target = pc[1] + ((u32)pc[2] << 16);
        if (!(th->flags & 0x800)) {
            if (v != target) {
                pc += 4;
            } else {
                ofs = (s16)pc[3];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            if (v == target) {
                pc += 4;
            } else {
                ofs = (s16)pc[3];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 0x6000:
        v = 0;
        if (th->inBattle != 0) {
            v = MsBattleGetNum();
        }
        goto cmp_u32; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 0x7000:
    case 0x8000: {
        int idx = opus_get_chr_status_index(owu_chr_hd[sub->characterId], 0, 0);
        OpCharacterStatus *re = &owu_chr_status[idx];
        v = re->key;
        target = (s16)pc[1];
        if (th->flags & 0x1000) {
            if (v != target) {
                pc += 3;
            } else {
                ofs = (s16)pc[2];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            if (v == target) {
                pc += 3;
            } else {
                ofs = (s16)pc[2];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    }
    case 0x9000:
        v = MsGetChrAdjustPos(sub->characterId);
        if (th->flags & 0x800) {
            if (v == 0) {
                pc += 2;
            } else {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            if (v == 0) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
        }
        break;
    case 0xA000:
        if (g_OpDebugMode != 0) {
            HwRegs2008250 *hw = &D_2008250;
            u32 *pad = &g_OpPad1State;
            if (g_OpOvlEffect != 0 ? (hw->h40 & OP_TEST_EXTRA) : (hw->h40 & OP_TEST_BATTLE)) {
                if ((*pad & 0xA0) == 0xA0) {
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
        __asm__ volatile("lqc2     $vf31, 0(%0)\n"
                         "vmul.xyz $vf31, $vf31, $vf31\n"
                         "vaddy.x  $vf31, $vf31, $vf31y\n"
                         "vaddz.x  $vf31, $vf31, $vf31z\n"
                         "vsqrt    Q, $vf31x\n"
                         "vwaitq\n"
                         "vaddq.x  $vf31, $vf0, Q\n"
                         "sqc2     $vf31, 0x10(%0)"
                         :
                         : "r"(th)
                         : "memory");
        f = th->result.vectors[1].x;
        switch (th->flags & 0xF00) {
        case 0x000:
            if (f < 0.4f) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
            break;
        case 0x200:
            if (f >= 0.4f && f < 1.2f) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
            break;
        case 0x400:
            if (f >= 1.2f) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
            break;
        }
        break;
    case 0xC000:
        f = Sg_GetSuimen();
        Ch_OptposGet((Chr *)owu_chr_hd[sub->characterId], 1, th);
        if (f <= th->result.vectors[0].y) {
            ofs = (s16)pc[1];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            pc += 2;
        }
        break;
    case 0xD000:
        if (th->flags & 0x800) {
            if ((owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) != 0) {
                pc += 2;
            } else {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            if ((owu_chr_drawoff_back[sub->characterId] & sub->flags.drawOffMask) != 0) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
        }
        break;
    case 0xE000: {
        OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
        if (e->sources[0] == sub->characterId) {
            ofs = (s16)pc[1];
            goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            pc += 2;
        }
        break;
    }
    case 0xF000:
        v = (s16)(th->flags & 0x800);
        if (g_OpDebugMode != 0) {
            if (v == 0) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
        } else {
            if (v != 0) {
                ofs = (s16)pc[1];
                goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                pc += 2;
            }
        }
        break;
    }
    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
do_jump:
    pc = (u16 *)((char *)pc + ofs);
done:
    return pc;
}

int Sg_MemGetMaxFree(int a);

u16 *opu_jump_etc2(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
    s16 inv = th->flags & 0x800;
    OpCharacterStatus *re;
    int i;
    int idx;

    switch (th->flags & 0xF000) {
    case 0x0000:
        opu_code_name_print(th, pc);
        if (MsGetChrFly(sub->characterId) != 0) {
            if (inv == 0) {
                pc = opusJumpAt(pc, 1);
            } else {
                pc += 2;
            }
        } else {
            if (inv == 0) {
                pc += 2;
            } else {
                pc = opusJumpAt(pc, 1);
            }
        }
        break;
    case 0x1000:
        opu_code_name_print(th, pc);
        if (MsGetDamageResult(e->key, sub->characterId, 0, 0, th->result.words) == 1) {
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
            i = ((int (*)(Chr *))opus_get_chr_status_index)(chr);
            if (i >= 0) {
                u8 prev;
                re = &owu_chr_status[i];
                i = Ch_GetFieldMode(chr);
                prev = re->previousFieldMode;
                if (i != prev) {
                    if (i == 2) {
                        if (prev == 0) {
                            pc = opusJumpAt(pc, 1);
                        }
                        re->previousFieldMode = i;
                        break;
                    } else if (i == 0) {
                        if (prev == 2) {
                            pc = opusJumpAt(pc, 2);
                        }
                        re->previousFieldMode = 0;
                        break;
                    } else {
                        re->previousFieldMode = 0;
                    }
                }
            }
        }
        pc += 3;
        break;
    }
    case 0x4000:
        opu_code_name_print(th, pc);
        for (i = 0; i < e->targetCount; i++) {
            idx = opus_get_chr_status_index(owu_chr_hd[e->targets[i]], 0, 0);
            if (idx >= 0) {
                re = &owu_chr_status[idx];
                if (re->key == 0x10B2) {
                    goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (re->key == 0x10B3) {
                    goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (re->key == 0x10B4) {
                    goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (re->key == 0x1121) {
                    goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (re->key == 0x1122) {
                    goto do_jump; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
                if (re->key == 0x1123) {
do_jump:
                    pc = opusJumpAt(pc, 1);
                    goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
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
    case 0x6000:
        opu_code_name_print(th, pc);
        idx = opus_get_chr_status_index(owu_chr_hd[sub->characterId], 0, 0);
        re = &owu_chr_status[idx];
        if (re->statusFlags & OP_STATUS_STONE) {
            pc = opusJumpAt(pc, 1);
        } else {
            pc += 2;
        }
        break;
    }
done:
    return pc;
}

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

u16 *opu_et_no(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    OpEffectStatus *e = &owu_eff_status[sub->effectIndex];

    sub->serial = pc[1] + (e->sub->serial & 0x7FF0);
    return pc + 2;
}

u16 *opu_nop(ScriptThread *th, u16 *pc) {
    return pc + 1;
}

int MsGetDamageInfo(int a, int b, int *x, int *y, int *z);

u16 *opu_sloop(ScriptThread *th, u16 *pc) {
    u16 flags = th->flags;
    ScriptSub *sub = th->sub;
    int arg = pc[1];
    u32 idx = flags >> 12;
    OpEffectStatus *e;
    int r;
    s16 max;
    float f;

    switch (flags & 0xE00) {
    case 0x000:
        sub->control.loopcnt[idx] = arg;
        pc += 2;
        break;
    case 0x200:
        opu_code_name_print(th, pc);
        e = &owu_eff_status[sub->effectIndex];
        r = MsGetDamageInfo(e->key, sub->characterId, 0, 0, 0);
        sub->control.loopcnt[idx] = r;
        if (r != 0) {
            pc += 2;
        } else {
            pc = opusJumpAt(pc, 1);
        }
        break;
    case 0x400:
        r = op_irandom_p((s16)pc[2]);
        pc += 3;
        sub->control.loopcnt[idx] = arg + r;
        break;
    case 0x600:
        f = *OPUS_FLOAT_AT(sub, arg);
        pc += 2;
        sub->control.loopcnt[idx] = f;
        break;
    case 0x800:
        max = pc[2];
        f = opus_cscale_get(sub->characterId, th->inBattle);
        pc += 3;
        arg = f * arg;
        if (arg > max) {
            arg = max;
        }
        if (arg <= 0) {
            arg = 1;
        }
        sub->control.loopcnt[idx] = arg;
        break;
    }
    return pc;
}

u16 *opu_jloop(ScriptThread *th, u16 *pc) {
    u8 *cnt = th->sub->control.loopcnt;

    cnt += th->flags >> 12;
    if (--*cnt != 0) {
            return opusJumpAt(pc, 1);
    }
    return pc + 2;
}

Chr *AtelGetCharHandleFromBindPC2(int id);
Chr *opd_target_handle_by_index();

u16 *opu_en_lock(ScriptThread *th, u16 *pc)
{
    register int off __asm__("$4");
    register OpCharacterStatus *re __asm__("$2");
    register u8 v __asm__("$5");
    ScriptSub *sub = th->sub;
    OpEffectStatus *e = &owu_eff_status[sub->effectIndex];
    Chr *w;
    s16 id;

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0: {
        v = e->targets[0];
        if (v == 0xFF) {
            v = e->sources[0];
        }
        sub->characterId = v;
        pc += 1;
        break;
    }
    case 1:
        if (th->inBattle != 0) {
            v = (u8)pc[1];
            sub->characterId = v;
        } else {
            DebugPrintf(g_OpuEnLockFieldErrMsg);
        }
        pc += 2;
        break;
    case 3:
        if (g_OpDebugMode != 0) {
            u8 cid = (u8)pc[1];
            if (owu_chr_hd[cid] == 0) {
                int i = opus_get_chr_status_index(opd_target_handle_by_index(0), 0, 0);
                v = owu_chr_status[i].characterIndex;
                sub->characterId = v;
            } else {
                sub->characterId = cid;
            }
        }
        pc += 2;
        break;
    case 2:
        if (th->inBattle == 0) {
            u16 cid = pc[1];
            owu_chr_hd[cid] = AtelGetCharHandleFromBindPC2(cid);
        }
        pc += 2;
        break;
    case 5: {
        int idx;
        id = pc[1];
        idx = opus_get_chr_status_index_by_chrno(id);
        if (idx >= 0) {
            off = idx * sizeof(OpCharacterStatus);
            re = (OpCharacterStatus *)((u8 *)owu_chr_status + off);
            __asm__("" : "+r"(re)); /* DEBT(ORDER): finish the character-number lookup before loading the index. */
            sub->characterId = re->characterIndex;
        } else {
            DebugPrintf(g_OpuEnLockNoChrNoFmt, id);
        }
        pc += 2;
        break;
    }
    case 6: {
        int r = MsGetSummonerNum(sub->characterId);
        sub->characterId = r;
        if ((u8)r < 0x20) {
            pc += 2;
        } else {
            pc = opusJumpAt(pc, 1);
        }
        break;
    }
    case 8:
        sub->characterId = e->sources[0];
        pc += 1;
        break;
    case 9:
        w = MsGetWeaponHandle(sub->characterId, 0);
    weapon_common:
        if (w == 0) {
            pc = opusJumpAt(pc, 1);
        } else {
            int idx = opus_get_chr_status_index(w, 0, 0);
            if (idx >= 0) {
                off = idx * sizeof(OpCharacterStatus);
                re = (OpCharacterStatus *)((u8 *)owu_chr_status + off);
                __asm__("" : "+r"(re)); /* DEBT(ORDER): finish the handle lookup before loading the index. */
                sub->characterId = re->characterIndex;
            } else {
                DebugPrintf(g_OpuEnLockNoWeaponHandleMsg);
            }
            pc += 2;
        }
        break;
    case 10:
        w = MsGetWeaponHandle(sub->characterId, 1);
        goto weapon_common; /* DEBT(GOTO): preserve ee-gcc CFG */
    }
    return pc;
}

void Ch_DrawEnEffect(Chr *c, int on);
int Ch_SetHideEvent(Chr *c, int mode);

u16 *opu_en_on(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    OpEffectStatus *eff = &owu_eff_status[sub->effectIndex];
    Chr *chr = owu_chr_hd[sub->characterId];
    int on;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
    case 0x1000:
    case 0xC000:
    case 0xD000:
        on = (th->flags & 0x1000);
        on = (on != 0);
        if (th->inBattle != 0 && sub->characterId < 0x20) {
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
        Ch_SetHideEffect(owu_chr_hd[eff->sources[0]], 0);
        pc += 1;
        break;
    case 0x3000:
        Ch_SetHideEffect(owu_chr_hd[eff->sources[0]], 1);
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
            for (i = 0; i < 0x20; i++) {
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
        u8 ofs = ((u8 *)pc)[4];
        float *fp = OPUS_FLOAT_AT(sub, ofs);
        if (mode < 2) {
            on = Ch_SetHideEvent(chr, mode);
            if (ofs != 0) {
                *fp = (float)on;
            }
        } else {
            Ch_SetHideEvent(chr, (int)*fp);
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
        for (i = 0; i < eff->targetCount; i++) {
            th->result.targeted[eff->targets[i]] = 1;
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

void opus_camera_limit(OpusPool *pool);
void MsScreenOffset(float a, float b);
void MsEffectCameraSet(float *a, float *b, float c, float d);
void MsEffectCameraReset(void);
int MsCameraIsCurrentID(int cam);

u16 *opu_camera(ScriptThread *arg0, u16 *pc)
{
    ScriptThread *th = arg0;
    ScriptSub *sub = th->sub;
    int sw = th->flags >> 12;
    int cam = th->pool.camera;
    s16 s1;

    s1 = (s16)pc[1];
    switch (sw) {
    case 0:
        op_xyz_scale(th->result.values[0], sub->pos, 1.0f);
        if (s1 == 0) {
            op_xyz_scale(th->result.values[1], sub->params[0].xyz, 0.0625f);
        } else {
            op_xyz_scale(th->result.values[1], opus_no_get(&th->pool, sub, s1)->pos, 1.0f);
        }
        MsCameraSetRect(cam, 1, th->result.values[0]);
        MsCameraSetRect(cam, 0, th->result.values[1]);
        MsCameraSetRoll(cam, sub->params[1].w * 3.141592f * 0.00048828125f);
        MsCameraSetScrDpt(cam, sub->params[0].w + 1024.0f);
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
        if (cam != 0) {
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
        float d = (s16)pc[1];
        float pi;
        MsCameraSetScrDpt(cam, d + 1024.0f);
        pi = 3.141592f;
        d = (s16)pc[2];
        pc += 1;
        pi = d * pi;
        MsCameraSetRoll(cam, pi * 0.00048828125f);
        break;
    }
    case 7:
        op_xyz_scale(th->result.values[0], sub->pos, 1.0f);
        if (s1 == 0) {
            op_xyz_scale(th->result.values[1], sub->params[0].xyz, 0.0625f);
        } else {
            op_xyz_scale(th->result.values[1], opus_no_get(&th->pool, sub, s1)->pos, 1.0f);
        }
        MsEffectCameraSet(th->result.values[1], th->result.values[0], sub->params[0].w + 1024.0f, sub->params[1].w * 3.141592f * 0.00048828125f);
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
    case 11:
        MsBattleSpecialCameraPause(0);
        MsEffectCameraEnd(0);
        th->pool.camera = 0;
        break;
    case 12:
        if (cam != 0 && MsCameraIsCurrentID(cam) != 0) {
            return opusJumpAt(pc, 1);
        }
        break;
    }
    return pc + 2;
}

/* The displacement is relative to the scratch word and may reach other slot fields. */
u16 *opu_etc(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    s16 idx = pc[1];
    s16 val = pc[2];

    switch (((s16)th->flags & 0xF000) >> 12) {
    case 0:
        OPUS_BYTES_AT(sub, idx)[offsetof(ScriptSub, a8)] = val;
        pc += 3;
        break;
    case 1:
        OPUS_HALFWORDS_AT(OPUS_SCRATCH(sub), idx)[0] = val;
        pc += 3;
        break;
    case 2:
        OPUS_HALFWORDS_AT(OPUS_SCRATCH(sub), idx)[0] = val;
        OPUS_HALFWORDS_AT(OPUS_SCRATCH(sub), idx)[1] = pc[3];
        pc += 4;
        break;
    }
    return pc;
}

u8 *op_heap_init(u8 *buf, int size);
void op_free(void *a, void *ptr);

u16 *opu_mem(ScriptThread *th, u16 *pc) {
    OpusPool *o = &th->pool;
    ScriptSub *sub = th->sub;
    int s1, s2, s3;
    u8 *p1, *p2;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        if (sub->work.ptr != 0) {
            op_free(th->pool.heap, sub->work.ptr);
            sub->work.ptr = 0;
        }
        pc += 1;
        break;
    case 0x1000:
        s1 = pc[1] << 8;
        s2 = pc[2] << 8;
        s3 = pc[3] << 8;
        o->heap = op_heap_init(o->slots.memory, s1);
        pc += 4;
        o->heapSize = s1;
        o->bufferSize = s2;
        o->packetSize = s3;
        p1 = o->slots.memory + s1;
        o->buffer = p1;
        p2 = p1 + s2;
        o->packetCursor = p2;
        o->packetBase = p2;
        o->slots.workBuffer = g_SgPacketPtr;
        o->slots.buffer2C = g_SgPacketPtr;
        o->callbacks->pool.initMemory(o);
        break;
    }
    return pc;
}

u16 *opu_mfifo(ScriptThread *th, u16 *pc)
{
    OpusPool *o = &th->pool;
    ScriptSub *sub = th->sub;
    ScriptSub *tgt = opus_no_get(&th->pool, sub, (s16)pc[1]);
    int self;
    u32 idx;

    switch (tgt->drawSelector) {
    case 10:
        if (sub == tgt) {
            self = 1;
            idx = 0;
        } else {
            self = 0;
            idx = (u32)((u8 *)sub - (u8 *)o->slots.subs) / sizeof(*sub);
        }
        if (th->updatesPaused == 0) {
            op_mfifo_set(tgt->work.fifo, sub->pos, self, (u16)idx);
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

u16 *opu_damage(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    OpEffectStatus *e;
    int mode;

    opu_code_name_print(th, pc);
    sub = th->sub;
    e = &owu_eff_status[sub->effectIndex];
    if (th->flags & 0x800) {
        mode = 2;
        DebugPrintf(g_OpuDamageSetMotionCancelFmt, e->key, sub->characterId);
    } else {
        mode = 0;
        DebugPrintf(g_OpuDamageSetFmt, e->key, sub->characterId);
    }
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        MsSetDamage(e->key, e->targets[0], mode);
        pc++;
        break;
    case 0x1000:
        MsSetDamage(e->key, sub->characterId, mode);
        pc++;
        break;
    case 0x2000:
        MsMergeDamage(e->key, sub->characterId);
        pc++;
        break;
    }
    return pc;
}

u16 *opu_damage_motion(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub;
    OpEffectStatus *e;
    int mode;
    int id;

    opu_code_name_print(th, pc);
    sub = th->sub;
    e = &owu_eff_status[sub->effectIndex];
    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        mode = 5;
        break;
    case 0x1000:
        mode = 6;
        break;
    }
    if (!(th->flags & 0x800)) {
        id = e->targets[0];
    } else {
        id = sub->characterId;
    }
    MsDamageSetMotion(id, mode, 1);
    return pc + 1;
}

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
        th->h3B8 = pc[2];
        pc += 3;
        break;
    }
    return pc;
}

u16 *ope_dbg_draw(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    s16 n = pc[1];

    sub->a8.p = pc + 2;
    sub->drawSelector = 8;
    opus_draw_on(&th->pool.slots, th->slotIndex);
    return pc + 3 + n;
}

u16 *opu_fin_type(ScriptThread *th, u16 *pc)
{
    ScriptSub *sub = th->sub;
    ScriptSub *other;

    switch ((s16)th->flags & 0xF000) {
    case 0x0000:
        other = opus_no_get(&th->pool, sub, (s16)pc[1]);
        pc += 2;
        sub->params[1].xyz[2] = op_deg_get(sub->params[1].xyz, sub->params[1].xyz[0], sub->params[1].xyz[2], other->params[1].xyz[0], other->params[1].xyz[2]);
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

u16 *opu_ffx(ScriptThread *th, u16 *pc)
{
    OpEffectStatus *e = &owu_eff_status[th->sub->effectIndex];

    switch ((s16)(pc[1] - 1)) {
    case 0:
        D_00703FF0.b[1] = 1;
        pc += 2;
        break;
    case 1:
        pc += 2;
        D_00703FF0.b[1] = 0;
        break;
    case 2:
        if (D_00703FF0.b[1] != 0) {
            th->yieldTicks = 1;
        } else {
            pc += 2;
        }
        break;
    case 3:
        pc += 2;
        MsEffectReady(e->key, 1);
        return pc;
    case 4:
        if (MsEffectMotionLevel(e->key) > 0) {
            pc += 2;
        } else {
            th->yieldTicks = 1;
        }
        break;
    case 5:
        pc += 2;
        MsEffectReady(e->key, 0);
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

u16 *opu_signal(ScriptThread *o, u16 *p)
{
    int a = p[1];

    switch ((s16)o->flags & 0xF000) {
    case 0:
        AtelSetEffectFlag(a);
        p += 2;
        break;
    case 0x1000:
        if (AtelGetEffectFlag(a) != 0) {
            p += 2;
        } else {
            o->yieldTicks = 1;
        }
        break;
    }
    return p;
}

void Ch_WindSet(Chr *chr, float a, float b, float c);

u16 *opu_en_etc(ScriptThread *th, u16 *pc) {
    ScriptSub *sub = th->sub;
    s16 op = pc[1];
    Chr *chr = owu_chr_hd[sub->characterId];
    float f0, f1;
    int a;

    switch (op) {
    case 0:
        a = (int)sub->params[0].xyz[1];
        pc += 2;
        f1 = (a + 0x400) & 0xFFF;
        f0 = sub->params[0].xyz[2];
        f1 = f1 * 0.000244140625f * 360.0f - 90.0f;
        f0 += op_random(10.0f);
        Ch_WindSet(chr, sub->params[0].xyz[0] * 0.00390625f, f1, f0);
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
    u_long128 st0;
    u_long128 rgbaq;
    u_long128 xyz0;
    u_long128 st1;
    u_long128 xyz1;
    u_long128 restoreTex1;
} OpSpritePacket;

void opu_dbg_draw_sprite(ScriptThread *th, ScriptSub *sub, u16 *target)
{
    OpSpritePacket *pkt = (OpSpritePacket *)th;

    {
        u64 tag0 = 0x70000009ULL;
        pkt->dma[0] = tag0;
    }
    pkt->gif[0] = 0x800B400000008001ULL;
    pkt->gif[1] = 0x00000000E42412EEULL;
    pkt->tex0[0] = target[0];
    pkt->tex0[1] = target[1];
    pkt->tex0[2] = target[2];
    pkt->tex0[3] = target[3];
    pkt->tex0Reg = 6ULL;
    pkt->tex1.data = 1ULL;
    pkt->tex1.reg = 0x14ULL;
    pkt->st0 = (u_long128)0x000000003F8000000000000000000000;
    pkt->rgbaq = (u_long128)0x00000080000000800000008000000080;
    pkt->xyz0 = (u_long128)0x00000000FFFFFFFE0000780000007200;
    pkt->st1 = (u_long128)0x000000003F8000003F8000003F800000;
    pkt->xyz1 = (u_long128)0x00000000FFFFFFFE0000880000008000;
    {
        GsEnvPacket *gs = &g_GsEnvInitPacket;
        pkt->restoreTex1 = gsEnvQuad(&gs->tex1);
    }
    func_002DA610(0, 0);
    {
        DmaChannel *ch = g_OpDmaGif;
        u32 mask = 0x80000000U;
        sceDmaSend(ch, (void *)((u32)pkt - mask));
    }
    func_002DA610(0, 0);
}

void MsGetMapCenter(float *out);
int op_point_get_line_circle(float *out1, float *out2, float cx, float cz, float r, float x0, float z0, float x1, float z1);
void op_flash_path3_forced(u32 color, u8 a, u8 b);

void opus_camera_limit(OpusPool *pool) {
    float v0[4];
    float v1[4];
    float v2[4];
    float v3[4];
    float v4[4];
    float dpt;

    if ((s16)D_00703FF0.hC != 0) {
        MsGetMapCenter(v2);
        MsCameraGetPosNow(1, v0);
        MsCameraGetPosNow(0, v1);
        dpt = MsCameraGetScrDpt();
        if (op_point_get_line_circle(v3, v4, v2[0], v2[2], 120.0f, v0[0], v0[2], v1[0], v1[1]) != 0) {
            int cam = pool->camera;
            float d;

            v3[1] = v0[1];
            d = op_length_get(v0, v3) * (float)((s16)D_00703FF0.hC - 0x1000) * 0.00390625f;
            MsCameraSetRect(cam, 1, v3);
            MsCameraSetScrDpt(cam, dpt - d);
            if (g_OpDebugMode != 0 && D_2008250.b0B != 0) {
                op_flash_path3_forced(0x80800000, 0x48, 0);
            }
        }
    }
}
