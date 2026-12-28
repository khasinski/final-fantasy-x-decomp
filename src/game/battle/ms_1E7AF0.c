/* tu_214 0x1e7af0-0x1ea000: low; ~Ms (config/tu_map.tsv) */
/* Script functions 0x70xx and 0x71xx that battle scripts use to steer a character: play motions and wait for them,
 * turn it, measure distance and direction to its target, set scale, transparency and speed, link it to another
 * character, attach or detach its weapon, apply its damage to the targets and read the result. ms_motion_trans turns
 * general motion numbers into motion ids by the character's idle motion and attack type; ms_1CCC10.c uses it too. */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"

int Native_7039_btlTerminateDeath(Actor *a) {
    int id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    if (id != 0xFF) {
        MsDeathTerminate(id, c);
    }
    return 0;
}

int Native_710c_btlTerminateStone(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        MsGetChr(id);
        if (btl.effects.bytes.stoneMoves > 0) {
            btl.effects.bytes.stoneMoves--;
        }
    }
    return btl.effects.bytes.stoneMoves;
}

int Native_7031_btlStartMotion(Actor *a) {
    int id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    if (id != 0xFF) {
        c->motionPlaying = 1;
    }
    return 0;
}

int ms_motion_trans(BtlChr *c, int v) {
    int r = v;
    int sel = c->attackMotionType;
    int sel2 = c->returnMotionType;

    switch (v) {
    case 1:
        r = c->waitMotion;
        break;
    case 2:
        switch (sel) {
        case 1:
            r = -1;
            break;
        case 2:
            r = 0xB0;
            break;
        case 3:
            r = 0xB8;
            break;
        case 4:
            r = 0xC0;
            break;
        case 5:
            r = 0xC8;
            break;
        default:
            r = 0x58;
            break;
        }
        break;
    case 3:
        switch (sel) {
        case 1:
            r = 0x5C;
            break;
        case 2:
            r = 0xB1;
            break;
        case 3:
            r = 0xB9;
            break;
        case 4:
            r = 0xC1;
            break;
        case 5:
            r = 0xC9;
            break;
        default:
            r = 0x59;
            break;
        }
        break;
    case 12:
        sel = sel2;
    case 4:
        switch (sel) {
        case 2:
            r = 0xB2;
            break;
        case 3:
            r = 0xBA;
            break;
        case 4:
            r = 0xC2;
            break;
        case 5:
            r = 0xCA;
            break;
        case 1:
        default:
            r = 0x5A;
            break;
        }
        break;
    case 13:
        sel = sel2;
    case 5:
        switch (sel) {
        case 2:
            r = 0xB3;
            break;
        case 3:
            r = 0xBB;
            break;
        case 4:
            r = 0xC3;
            break;
        case 5:
            r = 0xCB;
            break;
        case 1:
        default:
            r = 0x5B;
            break;
        }
        break;
    case 6:
        r = 0x5D;
        break;
    }
    return r;
}

int MsMotBinFrame(int id, BtlChr *c, int mot, int old_mot);
void Ch_MotionSetHokan(Chr *chr, int v);

int Battle_ScriptPlayMotion(Actor *a, void *unused, ScriptCtx *ctx, int flag) {
    int r = 1;
    int mot = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);

    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        Chr *w = c->chr;
        c->fF4 = 1;
        if (w != 0 && c->motionReady != 0) {
            int hi = mot & 0x8000;
            mot = ms_motion_trans(c, mot & ~0x8000);
            if (c->motionDisabled == 0 && mot >= 0) {
                Ch_ResetMotion(w);
                Ch_SetSysMotion(w, c->systemMotionType, mot);
                if (hi != 0) {
                    Ch_MotionSetNextHokan(w, 0);
                    Ch_MotionSetHokan(w, 0);
                } else {
                    if ((c->flags & 0x80) == 0) {
                        Ch_MotionSetNextHokan(w, 0);
                    }
                    Ch_MotionSetHokan(w, MsMotBinFrame(id, c, mot, c->currentMotion));
                }
                if (c->motionSpeedNormalStart != 0) {
                    c->motionSpeedNormalStart = 0;
                    msMoveReset(c);
                }
                c->currentMotion = mot;
                c->attackReturnFlag = flag;
                MsCalcMotionSpeed(c);
                r = Ch_GetSeqFrame(w);
                if (r > 0) {
                    int div;
                    if (c->effectMotionSpeedOn == 1) {
                        div = (u16)c->effectMotionSpeed;
                    } else {
                        div = (c->motionSpeed * c->scaleMultiplier) / 8;
                    }
                    if (div != 0) {
                        r = (r << 8) / div;
                    }
                    c->fF4 = 0;
                } else {
                    r = 1;
                }
            }
        }
    }
    return r;
}

int Native_7007_btlSetMotion(Actor *a, AtelOpState *u, ScriptCtx *c) {
    return Battle_ScriptPlayMotion(a, u, c, 0);
}

int Native_706f_btlSetMotion2(Actor *a, AtelOpState *u, ScriptCtx *c) {
    return Battle_ScriptPlayMotion(a, u, c, 1);
}

int Native_70a3_btlSetMotionAbs(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    BtlChr *c = MsGetChr(*AtelGetBattleIdAdrs2(a));
    s8 old = c->motionReady;
    c->motionReady = 1;
    Battle_ScriptPlayMotion(a, unused, ctx, 0);
    c->motionReady = old;
    if (c->fF4 != 0) {
        c->motionDisabled = 1;
    }
    return old;
}

int MsWaitMotionPick(Chr *w, BtlChr *c, int r) {
    if (Ch_GetWaitMotion(w) != 0) {
        if (c->fF4 == 0) {
            r = 0;
        }
    }
    return r;
}

int Native_7008_btlWaitMotion(Actor *ctx)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    BtlChr *c;
    Chr *w;

    if (id != 0xFF) {
        c = MsGetChr(id);
        w = c->chr;
        if (c->motionDisabled != 0) {
            r = 0;
        } else if (w != 0) {
            r = MsWaitMotionPick(w, c, ATEL_POLL_DONE | ATEL_POLL_CONTINUE);
        }
    }
    return r;
}

int Native_709d_btlWaitMotion_avoid(Actor *a) {
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        if (MsGetChr(id)->avoidFlag != 0) {
            r = 0;
        }
    }
    return r;
}

int Native_702b_btlCheckMotion(Actor *ctx)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    Chr *w;

    if (id != 0xFF) {
        w = MsGetChr(id)->chr;
        if (w != 0) {
            if (Ch_GetWaitMotion(w) != 0) {
                return -1;
            }
        }
    }
    return 0;
}

int Native_7003_btlDirTarget(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int a = AtelPopStackInteger(ctx, arg);
    int b = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    MsSetChrDirTarget(id, 2, 0, -1, b, a);
    return 0;
}

int Native_7006_btlDirBasic(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (MsGetChr(id)->directionChangeEffect != 0) {
        MsSetChrDirTarget(id, 1, 0, -1, y, x);
    }
    return 0;
}

int Native_7108_btlDirBasic2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (MsGetChr(id)->directionChangeEffect != 0) {
        MsSetChrDirTarget(id, 1, 1, -1, y, x);
    }
    return 0;
}

int Native_7057_btlDirMove(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z;
    AtelPopStackFloat(a, ctx);
    z = AtelPopStackInteger(a, ctx);
    MsSetChrDirTarget(*AtelGetBattleIdAdrs2(a), z, 0, -1, y, x);
    return 0;
}

int Native_7112_btlDirMove2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z;
    AtelPopStackFloat(a, ctx);
    z = AtelPopStackInteger(a, ctx);
    MsSetChrDirTarget(*AtelGetBattleIdAdrs2(a), z, 1, -1, y, x);
    return 0;
}

int Native_7115_btlDirResetLeave(Actor *a) {
    MsSetChrDirLeave(*AtelGetBattleIdAdrs2(a));
    return 0;
}

s32 Native_7023_btlDistTarget(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    float var_f20;
    s32 temp_2;
    s32 var_16;
    s32 var_19;
    s32 var_2;
    u8 temp_17;

    var_19 = 0;
    var_f20 = 0.0f;
    temp_17 = *AtelGetBattleIdAdrs2(arg0);
    var_16 = 0;
    temp_2 = MsGetChrBit((s32) temp_17, AtelPopStackInteger(arg0, arg2), 0, 1);
    do {
        if ((temp_2 >> var_16) & 1) {
            var_19 += 1;
            var_f20 += MsGetChrTargetDist(var_16, 1);
        }
        var_16 += 1;
    } while (var_16 < 0x1F);
    if (var_19 > 0) {
        var_f20 /= (float) var_19;
    }
    return (s32) var_f20;
}

s32 Native_70c1_btlDistTarget2(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    float start[4];
    float end[4];
    s32 temp_17_2;
    s32 temp_19;
    u8 temp_17;

    temp_17 = *AtelGetBattleIdAdrs2(arg0);
    temp_19 = MsGetChrBit((s32) temp_17, AtelPopStackInteger(arg0, arg2), 0, 1);
    temp_17_2 = MsGetChrBit((s32) temp_17, AtelPopStackInteger(arg0, arg2), 0, 1);
    MsGetChrInfo(1, temp_19, -1, start);
    MsGetChrInfo(1, temp_17_2, -1, end);
    return (s32) MsPointLen2D(start, end);
}

int Native_7045_btlDistTargetFrame(Actor *a, AtelOpState *b, ScriptCtx *c) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v;
    float f;
    MsGetChr(id);
    v = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, c), 0, 1);
    f = dptofp(dpdiv(fptodp(MsGetChrTargetDist(v, 12)), 2.5));
    return f;
}

#ifndef FFX_TARGET_JP
float MsCueMoveSpeed(BtlChr *c) {
    float f = c->cueMoveSpeed;
    if (c->id == 0x1D) {
        if (MsGetChr(c->ownerId)->doubleAttackDistance != 0) {
            f += f;
        }
    }
    return f;
}
#endif

int Native_70b0_btlDistTargetFrame2(Actor *a, AtelOpState *b, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    float dist = MsGetChrTargetDist(v, 12);
    BtlChr *c = MsGetChr(v);
#ifdef FFX_TARGET_JP
    int r = c->flags;
#else
    int r = Battle_ChrMoveFlags(c);
#endif
    int count = c->attackMotionFrame;

    if (c->motionSpeedNormal > c->motionSpeed) {
        count = (count * c->motionSpeed) / c->motionSpeedNormal;
    }
    if (r & 3) {
        float step;
        float max_step;
        float accel;
        dist -= c->attackDistance;
        step = c->cueMoveInitialSpeed;
#ifdef FFX_TARGET_JP
        max_step = c->cueMoveSpeed;
#else
        max_step = MsCueMoveSpeed(c);
#endif
        accel = c->cueMoveAccel;
        while ((double)dist > 0.0) {
            step += accel;
            if (max_step < step) {
                step = max_step;
            }
            dist -= step;
            count++;
        }
    }
    return count;
}

int Native_70b6_btlDistTargetFrameSpd(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    int h = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
#ifdef FFX_TARGET_JP
    return (int)(MsGetChrTargetDist(h, 12) / c->cueMoveSpeed);
#else
    float d = MsCueMoveSpeed(c);
    return (int)(MsGetChrTargetDist(h, 12) / d);
#endif
}

int Native_7077_btlDistTargetFrameBall(Actor *a, AtelOpState *b, ScriptCtx *ctx) {
    int y = AtelPopStackInteger(a, ctx);
    float f = 0.0f;
    int x = AtelPopStackInteger(a, ctx);
    int id = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), x, 0, 1);

    if (id != 0xFF) {
        f = MsGetMoveTargetDist(id, y, 0);
    }
    f = dptofp(dpadd(dpdiv(fptodp(f), 20.0), 4.0));
    if (f > 20.0f) {
        f = 20.0f;
    }
    return f;
}

int Native_700e_btlSetDamage(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsSetDamage(id, v, 0);
    }
    return 0;
}

int Native_7013_btlChrSp(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        if (c->chr != 0) {
            Ch_SetSp(c->chr, f);
        }
    }
    return 0;
}

int Native_701c_btlSetMotionLevel(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->motionLevel = v;
    }
    return 0;
}

int Native_701d_btlGetMotionLevel(Actor *a) {
    int r = 0;
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        r = MsGetChr(id)->motionLevel;
    }
    return r;
}

int Native_7026_btlSetWeak(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->weakMotion = v;
    }
    return 0;
}

int Native_7027_btlGetWeak(Actor *a) {
    int r = 0;
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        r = MsGetChr(id)->weakMotion;
    }
    return r;
}

int Native_701f_btlChgWaitMotion(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != 0xFF) {
        MsGetChr(id)->waitMotion = v;
    }
    return 0;
}

int MsGetDirDivide(float *from, float *to, int id, int div, int full) {
    float base;
    float ang;
    int q;
    int r;

    MsGetChrDir(id, &base);
    base = MsNearRag(0.0f, base);
    if (MsPointLen(from, to) == 0.0) {
        ang = 0.0f;
    } else {
        MsVectorRect2Polar(from, to, &ang, 0, 0);
        ang = MsNearRag(base, ang) - base;
    }
    if (full != 0) {
        q = (ang * 180.0f / 3.1415927f + 360.0f) * (float)div / 360.0f;
        r = q % div;
    } else {
        q = (ang * 180.0f / 3.1415927f + 360.0f) * (float)div / 180.0f;
        r = (q + 1) % (div * 2);
        r /= 2;
    }
    return r;
}

int MsGetBasicDivide(int id, int div, int mode) {
    BtlChr *chr = MsGetChr(id);
    float sp0[4];
    float a, b, diff;
    int k;

    MsGetChrDir(id, sp0);
    a = MsNearRag(0.0f, sp0[0]);
    sp0[0] = a;
    b = MsNearRag(a, chr->battleDirections[chr->battleDirectionIndex]);
    diff = b - sp0[0];
    if (mode != 0) {
        k = (int)((diff * 180.0f / 3.1415927f + 360.0f) * (float)div / 360.0f);
        k %= div;
    } else {
        k = (int)((diff * 180.0f / 3.1415927f + 360.0f) * (float)div / 180.0f);
        k = (k + 1) % (div * 2);
        k /= 2;
    }
    return k;
}

int Native_700d_btlDirPos(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float p1[4];
    float p2[4];
    int r = 0;
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        if (c->damageDirection != 0 && x < 0) {
            if (c->damageDirection < 0) {
                r = 1;
            } else {
                r = 0;
            }
        } else {
            if (x < 0) {
                x = -x;
            }
            MsGetChrPos(id, p1);
            MsGetMoveTargetPos(id, c, y, p2, 0);
            r = MsGetDirDivide(p2, p1, id, x, 0);
        }
    }
    return r;
}

int Native_708f_btlDirPosBasic(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    return MsGetBasicDivide(*AtelGetBattleIdAdrs2(a), v, 1);
}

int Native_7107_btlDirPosBasic2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int n = AtelPopStackInteger(a, ctx);
    BtlChr *c = MsGetChr(*AtelGetBattleIdAdrs2(a));

    return (MsDirTurn(c, c->battleDirections[c->battleDirectionIndex]) - c->f150[0]) / 3.1415927f * (float)n;
}

int Native_7028_btlSetScale(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float x = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float z = AtelPopStackFloat(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        c->scaleX = z;
        c->scaleY = y;
        c->scaleZ = x;
        if (c->chr != 0) {
            Ch_SetScale(c->chr, 7, z, y, x);
        }
    }
    return 0;
}

int Native_70bf_btlSetBindScale(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        BtlChr *c = MsGetChr(id);
        c->bindScale = f;
        if (c->chr != 0) {
            Ch_BindSetScale(c->chr, f);
        }
    }
    return 0;
}

float Native_70c0_btlGetHeight(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    return MsGetChrBtlPosHeight(Battle_FirstSelectedActor(id, v, 0, 1));
}

float Native_702e_btlMoveTargetDist(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        return MsGetMoveTargetDist(id, v, 0);
    }
    return 0.0f;
}

float Native_7059_btlMoveTargetDist2D(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        return MsGetMoveTargetDist(id, v, 1);
    }
    return 0.0f;
}

s32 Native_7032_btlSetChrBtlDir(Actor *arg0, AtelOpState *arg1, ScriptCtx *arg2) {
    BtlChr *temp_2_2;
    float temp_f20;
    s32 mask;
    s32 var_18;

    var_18 = 0;
    temp_f20 = MsNearRag(0.0f, (AtelPopStackFloat(arg0, arg2) * 3.1415927f) / 180.0f);
    mask = AtelPopStackInteger(arg0, arg2);
    mask = MsGetChrBit((s32) *AtelGetBattleIdAdrs2(arg0), mask, 0, 1);
    do {
        if ((mask >> var_18) & 1) {
            temp_2_2 = MsGetChr(var_18);
            temp_2_2->battleDirectionFixed = 1;
            temp_2_2->battleDirections[0] = temp_f20;
            temp_2_2->battleDirections[1] = temp_f20;
        }
        var_18 += 1;
    } while (var_18 < 0x1F);
    return 0;
}

int Native_7036_btlSetTrans(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    float f1 = AtelPopStackFloat(a, ctx);
    float f2 = AtelPopStackFloat(a, ctx);
    if (id != 0xFF) {
        MsSetChrTransparentVisible(id, f2, f1, x, 1);
    }
    return 0;
}

s32 Native_7094_btlSetTransVisible(Actor *arg0, AtelOpState *unused1, ScriptCtx *arg2)
{
    float value;
    float other;
    s32 mode;
    u8 id;

    id = *AtelGetBattleIdAdrs2(arg0);
    mode = AtelPopStackInteger(arg0, arg2);
    other = AtelPopStackFloat(arg0, arg2);
    value = AtelPopStackFloat(arg0, arg2);
    if (id != 0xFF)
    {
        MsSetChrTransparentVisible((s32) id, value, other, mode, (s32) MsGetChr((s32) id)->appearInvisibleFlag);
    }
    return 0;
}

int Native_703a_btlSetSpeed(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    float v = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != 0xFF) {
        MsGetChr(id)->motionSpeed = v;
    }
    return 0;
}

int Native_704d_btlSetDeathLevel(void) {
    return 0;
}

int Native_704e_btlSetDeathPattern(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int v = AtelPopStackInteger(ctx, arg);
    BtlChr *c;

    if (id != 0xFF) {
        c = MsGetChr(id);
        c->deathPattern = v;
        c->defaultDeathPattern = v;
    }
    return 0;
}

void Native_704b_btlReqMotion(Actor *a, int *out, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int mask = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    int r = 0;
    int i;
    int res;

    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            MsSetMotion(i, y, x, 0, 1, a, &res);
            if (res) {
                r = 1;
            }
        }
    }
    *out = r;
}

int Native_704b_btlReqMotion_Poll(int a, int *b) {
    return MsGetNativePollResult(b);
}

void Native_7075_btlReqWeaponMotion(Actor *a, int *out, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int x;
    int y;
    int mask;
    int r = 0;
    int i;
    int res;
    BtlChr *o;

    MsGetChr(id);
    x = AtelPopStackInteger(a, ctx);
    y = AtelPopStackInteger(a, ctx);
    mask = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            o = MsGetWeaponSpecial(i, 0);
            if (o != 0) {
                MsSetMotion(o->id, y, x, 0, 1, a, &res);
                if (res) {
                    r = 1;
                }
            }
        }
    }
    *out = r;
}

int Native_7075_btlReqWeaponMotion_Poll(int a, int *b) {
    return MsGetNativePollResult(b);
}

int MsAnyChrMotion(int mask)
{
    int r = 0;
    int i;

    for (i = 0; i < 31; i++) {
        if ((mask >> i) & 1) {
            if (MsGetChr(i)->motionPlaying != 0) {
                r = 1;
            }
        }
    }
    return r;
}

void Native_704c_btlWaitReqMotion(Actor *ctx, int *out, ScriptCtx *arg)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    *out = MsGetChrBit(id, AtelPopStackInteger(ctx, arg), 0, 1);
}

int Native_704c_btlWaitReqMotion_Poll(Actor *ctx, int *p)
{
    int r = ATEL_POLL_DONE | ATEL_POLL_CONTINUE;

    if (MsAnyChrMotion(*p)) {
        r = 0;
    }
    return r;
}

int Native_7100_btlCheckReqMotion(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    return MsAnyChrMotion(MsGetChrBit(id, AtelPopStackInteger(ctx, arg), 0, 1));
}

int Native_7052_btlChrLink(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int v = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int x = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    float pos[4];

    x = Battle_FirstSelectedActor(id, x, 0, 1);
    y = Battle_FirstSelectedActor(id, y, 0, 1);
    if (x >= 0 && y >= 0) {
        c = MsGetChr(x);
        c->linkElement = v;
        c->linkParent = y;
        msSetChrBodyHit(c, 0, 0);
        MsGetChrPosFromBtlChr(c, pos);
        MsSetChrPos(x, pos);
        MsGetChr(y)->linkCount++;
    }
    return 0;
}

struct Chr;

int Native_7054_btlSetChrPosElem(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float pos[4];
    Chr *chr;
    u8 id = *AtelGetBattleIdAdrs2(a);
    int opt = AtelPopStackInteger(a, ctx);
    int target = AtelPopStackInteger(a, ctx);
    int user = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);

    target = Battle_FirstSelectedActor(id, target, 0, 1);
    if (user >= 0 && target >= 0) {
        chr = MsGetChr(target)->chr;
        if (chr != 0) {
            Ch_OptposGet(chr, opt, pos);
        }
        MsTransSpPos(0, pos);
        MsSetChrPosReset(user, pos);
    }
    return 0;
}

int Native_7058_btlCheckMotionNum(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int h = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), h, 0, 1);
    if (h >= 0) {
        c = MsGetChr(h);
        x = ms_motion_trans(c, x);
        if (c->currentMotion == x) return 0;
    }
    return -1;
}

int Native_706b_btlSetModelHide(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int z = AtelPopStackInteger(a, ctx);
    int h = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), z, 0, 1);
    if (h >= 0) {
        BtlChr *c = MsGetChr(h);
        if (c->chr != 0) {
            Ch_ModelSetHide(c->chr, y, x & 1);
        }
    }
    return 0;
}

int Native_7073_btlAttachWeapon(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    return MsAttachWeapon(*AtelGetBattleIdAdrs2(a), v);
}

#ifndef FFX_TARGET_JP
int Native_7125_ChrAttachWeapon(Actor *ctx)
{
    if (*AtelGetBattleIdAdrs2(ctx) == 4) {
        MsAttachWeapon(4, 0);
    }
    return 0;
}

int Native_7123_ChrAttachWeapon(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    return MsAttachWeapon(5, AtelPopStackInteger(ctx, arg));
}
#endif

int Native_7074_btlDetachWeapon(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int v = AtelPopStackInteger(a, ctx);
    return MsDetachWeapon(*AtelGetBattleIdAdrs2(a), v);
}

int Native_707a_btlGetCalcResult(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);
    int a = Battle_FirstSelectedActor(id, v, 0, 1);
    int b = Battle_FirstSelectedActor(a, -0x10, 0, 1);

    return MsGetDamageResult(a, b, 0, 0, 0);
}

int Native_70e4_btlGetCalcResultLimit(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int x = AtelPopStackInteger(a, ctx);
    int y = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    int h = Battle_FirstSelectedActor(id, y, 0, 1);
    return MsGetDamageLimit(h, Battle_FirstSelectedActor(id, x, 0, 1));
}
