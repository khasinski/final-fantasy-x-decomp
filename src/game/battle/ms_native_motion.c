/* tu_214 0x1e7af0-0x1ea000: low; ~Ms (config/tu_map.tsv) */
/* Script functions 0x70xx and 0x71xx that battle scripts use to steer a character: play motions and wait for them,
 * turn it, measure distance and direction to its target, set scale, transparency and speed, link it to another
 * character, attach or detach its weapon, apply its damage to the targets and read the result. ms_motion_trans turns
 * general motion numbers into motion ids by the character's idle motion and attack type; ms_effect.c uses it too. */
#include "common.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/battle_ids.h"
#include "ms_move.h"

enum {
    MOTION_WAIT = 1,
    MOTION_RETURN_FIRST = 12,
    MOTION_RETURN_SECOND = 13,
    MOTION_NO_BLEND = 0x8000,
    MOTION_SPEED_SHIFT = 8,
    SCALE_ALL_AXES = 7,
    BALL_MIN_FRAMES = 4,
    BALL_MAX_FRAMES = 20
};

int Native_7039_btlTerminateDeath(Actor *a) {
    int id = *AtelGetBattleIdAdrs2(a);
    BtlChr *c = MsGetChr(id);
    if (id != BTL_NO_ACTOR) {
        MsDeathTerminate(id, c);
    }
    return 0;
}

int Native_710c_btlTerminateStone(Actor *a) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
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
    if (id != BTL_NO_ACTOR) {
        c->motionPlaying = 1;
    }
    return 0;
}

/* Attack types 2 to 5 use groups of four clips starting at B0, B8, C0 and C8.
 * The two return selectors reuse the last two clips of the return motion type. */
int ms_motion_trans(BtlChr *c, int motion) {
    int r = motion;
    int motionType = c->attackMotionType;
    int returnType = c->returnMotionType;

    switch (motion) {
    case MOTION_WAIT:
        r = c->waitMotion;
        break;
    case 2:
        switch (motionType) {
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
        switch (motionType) {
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
    case MOTION_RETURN_FIRST:
        motionType = returnType;
        /* fallthrough */
    case 4:
        switch (motionType) {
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
    case MOTION_RETURN_SECOND:
        motionType = returnType;
        /* fallthrough */
    case 5:
        switch (motionType) {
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

int Battle_ScriptPlayMotion(Actor *a, void *unused, ScriptCtx *ctx, int attackReturn) {
    int frames = 1;
    int mot = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);

    if (id != BTL_NO_ACTOR) {
        BtlChr *c = MsGetChr(id);
        Chr *w = c->chr;
        c->motionNotStarted = 1;
        if (w != 0 && c->motionReady != 0) {
            int noBlend = mot & MOTION_NO_BLEND;
            mot = ms_motion_trans(c, mot & ~MOTION_NO_BLEND);
            if (c->motionDisabled == 0 && mot >= 0) {
                Ch_ResetMotion(w);
                Ch_SetSysMotion(w, c->systemMotionType, mot);
                if (noBlend != 0) {
                    Ch_MotionSetNextHokan(w, 0);
                    Ch_MotionSetHokan(w, 0);
                } else {
                    if ((c->flags & BTL_CHR_KEEP_NEXT_HOKAN) == 0) {
                        Ch_MotionSetNextHokan(w, 0);
                    }
                    Ch_MotionSetHokan(w, MsMotBinFrame(id, c, mot, c->currentMotion));
                }
                if (c->motionSpeedNormalStart != 0) {
                    c->motionSpeedNormalStart = 0;
                    msMoveReset(c);
                }
                c->currentMotion = mot;
                c->attackReturnFlag = attackReturn;
                MsCalcMotionSpeed(c);
                frames = Ch_GetSeqFrame(w);
                if (frames > 0) {
                    int speed;
                    if (c->effectMotionSpeedOn == 1) {
                        speed = (u16)c->effectMotionSpeed;
                    } else {
                        speed = (c->motionSpeed * c->scaleMultiplier) / 8;
                    }
                    if (speed != 0) {
                        frames = (frames << MOTION_SPEED_SHIFT) / speed;
                    }
                    c->motionNotStarted = 0;
                } else {
                    frames = 1;
                }
            }
        }
    }
    return frames;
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
    if (c->motionNotStarted != 0) {
        c->motionDisabled = 1;
    }
    return old;
}

int MsWaitMotionPick(Chr *w, BtlChr *c, int r) {
    if (Ch_GetWaitMotion(w) != 0) {
        if (c->motionNotStarted == 0) {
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

    if (id != BTL_NO_ACTOR) {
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
    if (id != BTL_NO_ACTOR) {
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

    if (id != BTL_NO_ACTOR) {
        w = MsGetChr(id)->chr;
        if (w != 0) {
            if (Ch_GetWaitMotion(w) != 0) {
                return -1;
            }
        }
    }
    return 0;
}

int Native_7003_btlDirTarget(Actor *actor, AtelOpState *unused, ScriptCtx *ctx)
{
    int hold = AtelPopStackInteger(actor, ctx);
    int ramp = AtelPopStackInteger(actor, ctx);
    u8 id = *AtelGetBattleIdAdrs2(actor);

    MsSetChrDirTarget(id, BTL_DIR_TARGET, 0, -1, ramp, hold);
    return 0;
}

int Native_7006_btlDirBasic(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int hold = AtelPopStackInteger(a, ctx);
    int ramp = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (MsGetChr(id)->directionChangeEffect != 0) {
        MsSetChrDirTarget(id, BTL_DIR_BATTLE, 0, -1, ramp, hold);
    }
    return 0;
}

int Native_7108_btlDirBasic2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int hold = AtelPopStackInteger(a, ctx);
    int ramp = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (MsGetChr(id)->directionChangeEffect != 0) {
        MsSetChrDirTarget(id, BTL_DIR_BATTLE, 1, -1, ramp, hold);
    }
    return 0;
}

int Native_7057_btlDirMove(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int hold = AtelPopStackInteger(a, ctx);
    int ramp = AtelPopStackInteger(a, ctx);
    int mode;
    AtelPopStackFloat(a, ctx);
    mode = AtelPopStackInteger(a, ctx);
    MsSetChrDirTarget(*AtelGetBattleIdAdrs2(a), mode, 0, -1, ramp, hold);
    return 0;
}

int Native_7112_btlDirMove2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int hold = AtelPopStackInteger(a, ctx);
    int ramp = AtelPopStackInteger(a, ctx);
    int mode;
    AtelPopStackFloat(a, ctx);
    mode = AtelPopStackInteger(a, ctx);
    MsSetChrDirTarget(*AtelGetBattleIdAdrs2(a), mode, 1, -1, ramp, hold);
    return 0;
}

int Native_7115_btlDirResetLeave(Actor *a) {
    MsSetChrDirLeave(*AtelGetBattleIdAdrs2(a));
    return 0;
}

/* Average each selected character's distance to its own targets. */
s32 Native_7023_btlDistTarget(Actor *actor, AtelOpState *unused, ScriptCtx *ctx) {
    float distance;
    s32 mask;
    s32 id;
    s32 count;
    u8 caller;

    count = 0;
    distance = 0.0f;
    caller = *AtelGetBattleIdAdrs2(actor);
    id = 0;
    mask = MsGetChrBit(caller, AtelPopStackInteger(actor, ctx), 0, 1);
    do {
        if ((mask >> id) & 1) {
            count += 1;
            distance += MsGetChrTargetDist(id, BTL_INFO_POSITION);
        }
        id += 1;
    } while (id < BTL_CHR_MAX);
    if (count > 0) {
        distance /= (float) count;
    }
    return (s32) distance;
}

/* Measure horizontal distance between the centers of two selected groups. */
s32 Native_70c1_btlDistTarget2(Actor *actor, AtelOpState *unused, ScriptCtx *ctx) {
    float start[4];
    float end[4];
    s32 endMask;
    s32 startMask;
    u8 caller;

    caller = *AtelGetBattleIdAdrs2(actor);
    startMask = MsGetChrBit(caller, AtelPopStackInteger(actor, ctx), 0, 1);
    endMask = MsGetChrBit(caller, AtelPopStackInteger(actor, ctx), 0, 1);
    MsGetChrInfo(BTL_INFO_POSITION, startMask, -1, start);
    MsGetChrInfo(BTL_INFO_POSITION, endMask, -1, end);
    return (s32) MsPointLen2D(start, end);
}

int Native_7045_btlDistTargetFrame(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int selected;
    float frames;
    MsGetChr(id);
    selected = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    frames = dptofp(dpdiv(fptodp(MsGetChrTargetDist(selected, BTL_INFO_PREDICTED_POSITION)), 2.5));
    return frames;
}

#ifndef FFX_TARGET_JP
float MsCueMoveSpeed(BtlChr *c) {
    float f = c->cueMoveSpeed;
    if (c->id == BTL_LULU_WEAPON) {
        if (MsGetChr(c->ownerId)->doubleAttackDistance != 0) {
            f += f;
        }
    }
    return f;
}
#endif

/* Add the time to close the gap to attack range, accelerating up to the cue speed. */
int Native_70b0_btlDistTargetFrame2(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int selected = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
    float dist = MsGetChrTargetDist(selected, BTL_INFO_PREDICTED_POSITION);
    BtlChr *c = MsGetChr(selected);
#ifdef FFX_TARGET_JP
    int moveFlags = c->flags;
#else
    int moveFlags = Battle_ChrMoveFlags(c);
#endif
    int count = c->attackMotionFrame;

    if (c->motionSpeedNormal > c->motionSpeed) {
        count = (count * c->motionSpeed) / c->motionSpeedNormal;
    }
    if (moveFlags & 3) {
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
        while (dist > 0.0) {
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
    int selected = Battle_FirstSelectedActor(id, AtelPopStackInteger(a, ctx), 0, 1);
#ifdef FFX_TARGET_JP
    return (int)(MsGetChrTargetDist(selected, BTL_INFO_PREDICTED_POSITION) / c->cueMoveSpeed);
#else
    float speed = MsCueMoveSpeed(c);
    return (int)(MsGetChrTargetDist(selected, BTL_INFO_PREDICTED_POSITION) / speed);
#endif
}

int Native_7077_btlDistTargetFrameBall(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int mode = AtelPopStackInteger(a, ctx);
    float frames = 0.0f;
    int selector = AtelPopStackInteger(a, ctx);
    int id = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), selector, 0, 1);

    if (id != BTL_NO_ACTOR) {
        frames = MsGetMoveTargetDist(id, mode, 0);
    }
    frames = dptofp(dpadd(dpdiv(fptodp(frames), 20.0), BALL_MIN_FRAMES));
    if (frames > BALL_MAX_FRAMES) {
        frames = BALL_MAX_FRAMES;
    }
    return frames;
}

int Native_700e_btlSetDamage(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsSetDamage(id, v, 0);
    }
    return 0;
}

int Native_7013_btlChrSp(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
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

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->motionLevel = v;
    }
    return 0;
}

int Native_701d_btlGetMotionLevel(Actor *a) {
    int r = 0;
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        r = MsGetChr(id)->motionLevel;
    }
    return r;
}

int Native_7026_btlSetWeak(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->weakMotion = v;
    }
    return 0;
}

int Native_7027_btlGetWeak(Actor *a) {
    int r = 0;
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        r = MsGetChr(id)->weakMotion;
    }
    return r;
}

int Native_701f_btlChgWaitMotion(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    int v = AtelPopStackInteger(ctx, arg);
    u8 id = *AtelGetBattleIdAdrs2(ctx);

    if (id != BTL_NO_ACTOR) {
        MsGetChr(id)->waitMotion = v;
    }
    return 0;
}

/* Return the angular sector relative to the character's facing. The second mode
 * offsets the boundaries by half a sector so that sector zero faces forward. */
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

    if (id != BTL_NO_ACTOR) {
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

    return (MsDirTurn(c, c->battleDirections[c->battleDirectionIndex]) - c->direction) / 3.1415927f * (float)n;
}

int Native_7028_btlSetScale(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float z = AtelPopStackFloat(a, ctx);
    float y = AtelPopStackFloat(a, ctx);
    float x = AtelPopStackFloat(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        BtlChr *c = MsGetChr(id);
        c->scaleX = x;
        c->scaleY = y;
        c->scaleZ = z;
        if (c->chr != 0) {
            Ch_SetScale(c->chr, SCALE_ALL_AXES, x, y, z);
        }
    }
    return 0;
}

int Native_70bf_btlSetBindScale(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    float f = AtelPopStackFloat(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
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
    if (id != BTL_NO_ACTOR) {
        return MsGetMoveTargetDist(id, v, 0);
    }
    return 0.0f;
}

float Native_7059_btlMoveTargetDist2D(Actor *a, AtelOpState *u, ScriptCtx *c) {
    int v = AtelPopStackInteger(a, c);
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
        return MsGetMoveTargetDist(id, v, 1);
    }
    return 0.0f;
}

s32 Native_7032_btlSetChrBtlDir(Actor *actor, AtelOpState *unused, ScriptCtx *ctx) {
    BtlChr *chr;
    float angle;
    s32 mask;
    s32 id;

    id = 0;
    angle = MsNearRag(0.0f, (AtelPopStackFloat(actor, ctx) * 3.1415927f) / 180.0f);
    mask = AtelPopStackInteger(actor, ctx);
    mask = MsGetChrBit(*AtelGetBattleIdAdrs2(actor), mask, 0, 1);
    do {
        if ((mask >> id) & 1) {
            chr = MsGetChr(id);
            chr->battleDirectionFixed = 1;
            chr->battleDirections[0] = angle;
            chr->battleDirections[1] = angle;
        }
        id += 1;
    } while (id < BTL_CHR_MAX);
    return 0;
}

int Native_7036_btlSetTrans(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int id = *AtelGetBattleIdAdrs2(a);
    int frames = AtelPopStackInteger(a, ctx);
    float endOpacity = AtelPopStackFloat(a, ctx);
    float startOpacity = AtelPopStackFloat(a, ctx);
    if (id != BTL_NO_ACTOR) {
        MsSetChrTransparentVisible(id, startOpacity, endOpacity, frames, 1);
    }
    return 0;
}

s32 Native_7094_btlSetTransVisible(Actor *actor, AtelOpState *unused, ScriptCtx *ctx)
{
    float startOpacity;
    float endOpacity;
    s32 frames;
    u8 id;

    id = *AtelGetBattleIdAdrs2(actor);
    frames = AtelPopStackInteger(actor, ctx);
    endOpacity = AtelPopStackFloat(actor, ctx);
    startOpacity = AtelPopStackFloat(actor, ctx);
    if (id != BTL_NO_ACTOR)
    {
        MsSetChrTransparentVisible(id, startOpacity, endOpacity, frames, MsGetChr(id)->appearInvisibleFlag);
    }
    return 0;
}

int Native_703a_btlSetSpeed(Actor *a, AtelOpState *u, ScriptCtx *ctx) {
    float v = AtelPopStackInteger(a, ctx);
    u8 id = *AtelGetBattleIdAdrs2(a);
    if (id != BTL_NO_ACTOR) {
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

    if (id != BTL_NO_ACTOR) {
        c = MsGetChr(id);
        c->deathPattern = v;
        c->defaultDeathPattern = v;
    }
    return 0;
}

void Native_704b_btlReqMotion(Actor *a, int *out, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int trackMotion = AtelPopStackInteger(a, ctx);
    int motion = AtelPopStackInteger(a, ctx);
    int mask = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    int r = 0;
    int i;
    int sameActor;

    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            MsSetMotion(i, motion, trackMotion, 0, 1, a, &sameActor);
            if (sameActor) {
                r = 1;
            }
        }
    }
    *out = r;
}

int Native_704b_btlReqMotion_Poll(int unused, int *result) {
    return MsGetNativePollResult(result);
}

void Native_7075_btlReqWeaponMotion(Actor *a, int *out, ScriptCtx *ctx) {
    u8 id = *AtelGetBattleIdAdrs2(a);
    int trackMotion;
    int motion;
    int mask;
    int r = 0;
    int i;
    int sameActor;
    BtlChr *weapon;

    MsGetChr(id);
    trackMotion = AtelPopStackInteger(a, ctx);
    motion = AtelPopStackInteger(a, ctx);
    mask = MsGetChrBit(id, AtelPopStackInteger(a, ctx), 0, 1);
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            weapon = MsGetWeaponSpecial(i, 0);
            if (weapon != 0) {
                MsSetMotion(weapon->id, motion, trackMotion, 0, 1, a, &sameActor);
                if (sameActor) {
                    r = 1;
                }
            }
        }
    }
    *out = r;
}

int Native_7075_btlReqWeaponMotion_Poll(int unused, int *result) {
    return MsGetNativePollResult(result);
}

int MsAnyChrMotion(int mask)
{
    int r = 0;
    int i;

    for (i = 0; i < BTL_CHR_MAX; i++) {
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
    int element = AtelPopStackInteger(a, ctx);
    int parent = AtelPopStackInteger(a, ctx);
    int child = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    float pos[4];

    child = Battle_FirstSelectedActor(id, child, 0, 1);
    parent = Battle_FirstSelectedActor(id, parent, 0, 1);
    if (child >= 0 && parent >= 0) {
        c = MsGetChr(child);
        c->linkElement = element;
        c->linkParent = parent;
        msSetChrBodyHit(c, 0, 0);
        MsGetChrPosFromBtlChr(c, pos);
        MsSetChrPos(child, pos);
        MsGetChr(parent)->linkCount++;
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
    int motion = AtelPopStackInteger(a, ctx);
    int selected = AtelPopStackInteger(a, ctx);
    BtlChr *c;
    selected = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), selected, 0, 1);
    if (selected >= 0) {
        c = MsGetChr(selected);
        motion = ms_motion_trans(c, motion);
        if (c->currentMotion == motion) return 0;
    }
    return -1;
}

int Native_706b_btlSetModelHide(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int hide = AtelPopStackInteger(a, ctx);
    int model = AtelPopStackInteger(a, ctx);
    int selector = AtelPopStackInteger(a, ctx);
    int id = Battle_FirstSelectedActor(*AtelGetBattleIdAdrs2(a), selector, 0, 1);
    if (id >= 0) {
        BtlChr *c = MsGetChr(id);
        if (c->chr != 0) {
            Ch_ModelSetHide(c->chr, model, hide & 1);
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
    if (*AtelGetBattleIdAdrs2(ctx) == BTL_WAKKA) {
        MsAttachWeapon(BTL_WAKKA, 0);
    }
    return 0;
}

int Native_7123_ChrAttachWeapon(Actor *ctx, AtelOpState *unused, ScriptCtx *arg)
{
    return MsAttachWeapon(BTL_LULU, AtelPopStackInteger(ctx, arg));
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
    int source = Battle_FirstSelectedActor(id, v, 0, 1);
    int target = Battle_FirstSelectedActor(source, BTL_SELECT_TARGETS, 0, 1);

    return MsGetDamageResult(source, target, 0, 0, 0);
}

int Native_70e4_btlGetCalcResultLimit(Actor *a, AtelOpState *unused, ScriptCtx *ctx) {
    int target = AtelPopStackInteger(a, ctx);
    int source = AtelPopStackInteger(a, ctx);
    int id = *AtelGetBattleIdAdrs2(a);
    int selected = Battle_FirstSelectedActor(id, source, 0, 1);
    return MsGetDamageLimit(selected, Battle_FirstSelectedActor(id, target, 0, 1));
}
