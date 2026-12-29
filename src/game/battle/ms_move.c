/* tu_200 0x1d27c0-0x1d48d0: low; ~Ms (config/tu_map.tsv) */
/* Movement and motion start of a battle character. MsMoveChrOne, called each frame through MsMoveChr, moves one
 * character along a spline, at a fixed velocity, homing to its goal, or with acceleration and braking, and turns it.
 * Helpers compute the goal of each move mode (target, battle position, escape position, summoner) and predict where a
 * moving character will be. MsSetMotion starts a motion by requests to the battle scripts. */
#include "common.h"
#include "vu0.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/field_particle.h"
#include "ffx/effect_overlay.h"
#include "ms_move.h"

enum {
    MOVE_SPLINE_COUNT = 3,
    BALL_SPLINE = 2,
    MOVE_SPLINE_POINTS = 32,
    MOVE_PHASE_SCALE = 128,
    TARGET_LOOKAHEAD_FRAMES = 4,
    MOTION_TAG_COMMON = 3,
    MOTION_TAG_MONSTER = 4,
    MOTION_TAG_ACTOR_BASE = 5,
    MOTION_TAG_MONSTER_OVERRIDE = 0x40
};

float MsNearRag(float, float);
float MsVectorLen2D(float *);
void MsVectorNormal2(float *dst, float *a, float *b, float t);
void MsTurnMoveVector(int id, void *c, float *pos, float ang);

int MsCheckStartEffect(int id, int mask) {
    int n = 0;
    int i;
    for (i = 0; i < BTL_CHR_MAX; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            if ((id != i && c->adjustPos != 0) || c->dying != 0) {
                btl.effects.bytes.actorId = id;
                n++;
                btl.effects.bytes.effectId = 0xFF;
            }
        }
    }
    return n;
}

s32 MsGetChrTargetInfo(s32 id, s32 kind, float *out, float *width, float *height)
{
    /* Even scalar properties pass through the vector accumulator in MsGetChrInfo. */
    float value[4];
    BtlChr *chr;
    s32 result;
    s32 targets;

    chr = MsGetChr(id);
    targets = MsEffectCheckTarget(chr->targets);
    result = msCheckSameTarget(id, chr, targets);
    MsGetChrInfo(kind, targets, 0, out);
    MsGetChrInfo(BTL_INFO_WIDTH, targets, 0, value);
    if (width != 0)
    {
        *width = value[0];
    }
    MsGetChrInfo(BTL_INFO_HEIGHT, targets, 0, value);
    if (height != 0)
    {
        *height = value[0];
    }
    return result;
}

float MsVectorLen(float *);
float MsPointLen2D(float *, float *);
float MsPointLen(float *, float *);
void MsAddPoint(float *, float *, float *);
void MsSetMove(int id, int mode, int targetId, float initialSpeed, int frames, int accelRatio, int brakeRatio,
               float targetOffset, float offset14C, float heightScale, float verticalAccel);
int MsGetChrMoveAccelPos(BtlChr *, float, int, float *, float *);
int MsCameraMoveCalc(int, float *, R2Fade *, float);

#ifdef FFX_TARGET_SEP28
extern char g_MsDirectionStartFmt[], g_MsDirectionAngleFmt[], g_MsDirectionFramesFmt[];
#endif

void MsMoveChrOne(int id)
{
    float pos[4];
    float target_pos[4];
    float vel[4];
    R2Fade fade;
    int frames;
    float ang;
    float pitch;
    s32 out_ok;
    s32 out_ang_flag;
    BtlChr *chr = MsGetChr(id);
    Chr *obj = chr->chr;

    if (obj == 0) {
        return;
    }
    switch (chr->moveMode & BTL_MOVE_WITHOUT_HOMING) {
    case BTL_MOVE_IDLE:
        break;
    case BTL_MOVE_SPLINE: {
        ScriptSpline *sp;
        u16 cnt = ++chr->moveFrame;

        if (cnt >= chr->moveFrames) {
            chr->moveMode = BTL_MOVE_IDLE;
            chr->moveAttack = 0;
        }
        /* Spline playback stores the path index in accelFrames. */
        if (chr->accelFrames == BALL_SPLINE) {
            MsSetBallSpline(id);
        }
        sp = &g_BtlMoveSplineData[chr->accelFrames].path;
        TkMtCalcSpline(pos, sp->points, sp->count, (float)chr->moveFrame / (float)chr->moveFrames);
        MsSetChrPos(id, pos);
        {
            int frame = chr->moveFrame;
            TkMtCalcSplineTangent(pos, sp->points, sp->count, (float)frame / (float)chr->moveFrames);
        }
        if (chr->homingRate != 0.0) {
            if (MsVectorLen(pos) != 0.0) {
                float d;
                s8 flg;

                MsVectorRect2Polar(pos, 0, &ang, 0, 0);
                ang = MsNearRag(chr->direction, ang);
                d = ang - chr->direction;
                flg = (s8)chr->turnSign;
                if (flg < 0 && d > 1.5707964f) {
                    d = -d;
                } else if (flg > 0 && d < -1.5707964f) {
                    d = -d;
                }
                chr->direction = chr->direction + d * chr->homingRate;
                Ch_SetDirF(chr->chr, chr->direction);
            }
        }
        break;
    }
    case BTL_MOVE_VELOCITY: {
        u16 cnt;

        MsGetChrPos(id, pos);
        MsVectorPolar2Rect(vel, 0, chr->moveYaw, chr->movePitch, chr->moveSpeed);
        MsAddPoint(pos, pos, vel);
        MsSetChrPos(id, pos);
        cnt = ++chr->moveFrame;
        if (cnt >= chr->moveFrames) {
            chr->moveMode = BTL_MOVE_IDLE;
            chr->moveAttack = 0;
        }
        break;
    }
    default: {
        float *tp = target_pos;
        float offset = MsGetMoveTargetPos(id, chr, chr->moveMode, tp, 0);

        if (id == 0) {
            MMI_COPY_VEC_T0(g_BtlMoveTarget, tp);
        }
        if (chr->moveMode & BTL_MOVE_HOMING) {
            float d;

            MsGetChrPos(id, pos);
            MsVectorRect2Polar(tp, pos, &ang, &pitch, 0);
            chr->moveSpeed += chr->moveAccel;
            if (chr->moveSpeed > chr->maxSpeed) {
                chr->moveSpeed = chr->maxSpeed;
            }
            chr->yawSpeed += chr->yawAccel;
            ang = MsNearRag(chr->moveYaw, ang);
            d = ang - chr->moveYaw;
            if (d > chr->yawSpeed) {
                d = chr->yawSpeed;
            }
            if (d < -chr->yawSpeed) {
                d = -chr->yawSpeed;
            }
            chr->moveYaw += d;
            d = ang - chr->moveYaw;
            if (chr->moveFrame > chr->moveFrames) {
                int dt = chr->moveFrame - chr->moveFrames;

                d = d * dt / (chr->moveFrames * 4 + 1);
                chr->moveYaw += d;
            }
            if (chr->gravityMode == 0) {
                chr->pitchSpeed += chr->pitchAccel;
                pitch = MsNearRag(chr->movePitch, pitch);
                d = pitch - chr->movePitch;
                if (d > chr->pitchSpeed) {
                    d = chr->pitchSpeed;
                }
                if (d < -chr->pitchSpeed) {
                    d = -chr->pitchSpeed;
                }
                chr->movePitch += d;
            }
            MsVectorPolar2Rect(vel, 0, chr->moveYaw, chr->movePitch, chr->moveSpeed);
            MsAddPoint(pos, pos, vel);
            if (chr->homingRate != 0.0) {
                ang = MsNearRag(chr->direction, chr->moveYaw);
                d = ang - chr->direction;
                if (d > chr->homingRate) {
                    d = chr->homingRate;
                }
                if (d < -chr->homingRate) {
                    d = -chr->homingRate;
                }
                chr->direction += d;
                Ch_SetDirF(chr->chr, chr->direction);
            }
            chr->moveFrame += 1;
            MsSetChrPos(id, pos);
            {
                int lim = chr->moveFrames;
                if (chr->moveFrame > lim * 2) {
                    float dist = (chr->gravityMode != 0) ? MsPointLen2D(pos, tp) : MsPointLen(pos, tp);
                    frames = (int)(dist / chr->maxSpeed) | 1;

                    /* After twice the allotted time, finish with a straight approach and brake for its final quarter. */
                    MsSetChrDirTarget(id, BTL_DIR_POINT, 0, 0, frames / 4, 1);
                    MsSetMove(id, chr->moveMode & BTL_MOVE_WITHOUT_HOMING, chr->moveTargetId, chr->moveSpeed, frames,
                              0, MOVE_PHASE_SCALE / 4, chr->targetOffset, chr->f14C, chr->moveHeightScale, chr->verticalAccel);
                }
            }
        } else {
            chr->moveFrame += 1;
            frames = chr->moveFrame;
            if (MsGetChrMoveAccelPos(chr, offset, frames, tp, pos) != 0) {
                MsSetChrPos(id, pos);
            }
            if (frames >= chr->moveFrames) {
                chr->moveMode = BTL_MOVE_IDLE;
                chr->moveAttack = 0;
            }
        }
        if (chr->moveArc != 0) {
            int t_int = chr->moveFrames;
            float t_total = t_int;
            float v0 = ((target_pos[1] - chr->moveStartPos[1]) - chr->verticalAccel * t_total * t_total * 0.5f) / t_total;
            float t;

            t_int = chr->moveFrame;
            MsGetChrPos(id, pos);
            t = t_int;
            pos[1] = chr->moveStartPos[1] + v0 * t + chr->verticalAccel * t * t * 0.5f;
            MsSetChrPos(id, pos);
        }
        break;
    }
    }
    if (chr->directionFramesLeft != 0) {
        fade.startDivisor = 0;
        fade.mode = 2;
        fade.t0 = chr->directionRampFrames;
        fade.t1 = chr->directionHoldFrames;
        fade.t2 = chr->directionRampFrames;
        fade.total = chr->directionRampFrames + (chr->directionRampFrames + chr->directionHoldFrames);
        fade.time = fade.total - chr->directionFramesLeft;
        chr->directionFramesLeft -= 1;
        ang = MsGetDirMode(id, chr, target_pos, 1, &out_ok, &out_ang_flag);
        chr->fixedDirection = ang;
        if (out_ok != 0) {
            MsCameraMoveCalc(out_ang_flag, &ang, &fade, chr->direction);
#ifdef FFX_TARGET_SEP28
            if (ang < -62.831856f || ang > 62.831856f) {
                printf(g_MsDirectionStartFmt, id, chr->directionMode, chr->fixedDirection, chr->direction);
                printf(g_MsDirectionAngleFmt, out_ang_flag, fade.mode, ang);
                printf(g_MsDirectionFramesFmt, chr->directionRampFrames, chr->directionHoldFrames,
                       chr->directionRampFrames, chr->directionFramesLeft);
            }
#endif
            Ch_SetDirF(obj, ang);
        }
    }
}

extern s8 g_BtlSummoner;
extern u8 g_BtlCommandActor;
extern s32 g_BtlMoveFrame;
float MsDirTurn(BtlChr *c, float ang);

float MsGetDirMode(int id, BtlChr *c, float *pos, int cacheSource, s32 *outValid, s32 *outWrapAngle)
{
    float self_pos[4];
    float ang = 0.0f;
    float add_ang = 0.0f;
    int r;
    int wrapAngle;

    r = 0;
    MsGetChrPos(id, self_pos);
    wrapAngle = 1;
    switch (c->directionMode) {
    case BTL_DIR_BATTLE:
        r = -1;
        ang = c->battleDirections[c->battleDirectionIndex];
        break;
    case BTL_DIR_SUMMONER: {
        BtlChr *p = MsGetChr(g_BtlSummoner);
        r = -1;
        ang = p->battleDirections[p->battleDirectionIndex];
        break;
    }
    case BTL_DIR_BATTLE_POSITION:
        MsGetChrBtlPos(id, pos);
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_AWAY_FROM_TARGET:
        add_ang = 3.1415927f;
        /* fallthrough */
    case BTL_DIR_TARGET:
        if (c->directionTargetId == BTL_NO_ACTOR) {
            g_BtlMoveFrame = TARGET_LOOKAHEAD_FRAMES;
            r = MsGetChrTargetInfo(id, BTL_INFO_PREDICTED_POSITION, pos, 0, 0);
        } else if (id != c->directionTargetId) {
            MsGetChrPos(c->directionTargetId, pos);
            r = -1;
        }
        if (r == 0) {
            r = -1;
            ang = c->battleDirections[c->battleDirectionIndex];
        } else {
            MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        }
        break;
    case BTL_DIR_COMMAND_TARGET:
        g_BtlMoveFrame = TARGET_LOOKAHEAD_FRAMES;
        r = MsGetChrTargetInfo(g_BtlCommandActor, BTL_INFO_PREDICTED_POSITION, pos, 0, 0);
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_MOVE_TARGET:
        MsGetChrPos(c->moveTargetId, pos);
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_AWAY_FROM_SOURCE:
        add_ang = 3.1415927f;
        /* fallthrough */
    case BTL_DIR_ACTION_SOURCE:
        MsGetChrPos(c->actionSourceId, pos);
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_AWAY_FROM_ESCAPE:
        MsGetChrEscapePos(id, pos);
        add_ang = 3.1415927f;
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_POINT:
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_CACHED_SOURCE:
        r = -1;
        if (c->directionCached == 0 && cacheSource != 0) {
            c->directionCached = 1;
            pos = c->directionTarget;
            MsGetChrPos(c->actionSourceId, pos);
        } else {
            pos = c->directionTarget;
        }
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case BTL_DIR_FIXED:
        ang = c->fixedDirection;
        r = -1;
        break;
    }

    if (c->keepTurnSide != 0) {
        wrapAngle = 0;
        ang = MsDirTurn(c, ang);
    }
    ang += add_ang;
    if (outValid != 0) {
        *outValid = r;
    }
    if (outWrapAngle != 0) {
        *outWrapAngle = wrapAngle;
    }
    return ang;
}

/* Keep the original turn direction when both deltas cross 120 degrees on opposite sides. */
float MsDirTurn(BtlChr *chr, float angle)
{
    float current, delta;
    angle = MsNearRag(chr->direction, angle);
    current = chr->direction;
    delta = angle - current;
    if (delta >= 0.0) {
        if (chr->turnDelta < -2.094395160675049 && delta > 2.094395160675049) {
            angle = current + delta - 6.2831854820251465f;
        }
    } else {
        if (chr->turnDelta > 2.094395160675049 && delta < -2.094395160675049) {
            angle = current + delta + 6.2831854820251465f;
        }
    }
    return angle;
}

void MsResetDirMove(BtlChr *c)
{
    c->directionFramesLeft = 0;
    c->directionMode = BTL_DIR_NONE;
    c->keepTurnSide = 0;
}

void MsMotionSpeedResetChr(int arg)
{
    u8 id = arg;
    MsMotionSpeedReset(MsGetChr(id));
}

void MsMotionSpeedReset(BtlChr *c)
{
    c->moveMode = BTL_MOVE_IDLE;
    c->moveTargetPosSet = 0;
    c->moveAttack = 0;
}

/* Integrate the acceleration, cruise and braking phases up to frame. */
int MsGetChrMoveAccelPos(BtlChr *chr, float offset, int frame, float *target, float *out)
{
    float vec[4];
    float pos[4];
    int orig_frame = frame;
    int ret = 0;
    float dist;
    float rem;
    float total_dist;

    MsGetChrPos(chr->id, pos);
    MsSubPoint(vec, target, pos);
    if (chr->gravityMode == 0) {
        dist = MsVectorLen(vec);
    } else {
        dist = MsVectorLen2D(vec);
        vec[1] = 0.0f;
    }
    rem = chr->moveDistance - chr->distanceMoved;
    if (rem == 0.0) {
        total_dist = 0.0f;
    } else {
        total_dist = (dist * chr->moveDistance) / rem;
    }
    MsVectorNormal(vec, vec);
    MsMulVector(vec, total_dist);
    MsSubPoint(pos, target, vec);
    if (total_dist != 0.0) {
        float move_dist = total_dist - offset;
        float acceleration;
        float distance;
        float braking;
        float cruiseSpeed;
        float accelDistance;
        float cruiseDistance;
        int i;

        acceleration = (move_dist * 2.0f - (float)(chr->brakeFrames + (chr->accelFrames + chr->cruiseFrames) * 2) * chr->initialSpeed)
             / (float)((chr->accelFrames + chr->cruiseFrames * 2 + chr->brakeFrames) * chr->accelFrames);
        if (frame < chr->accelFrames) {
            distance = chr->initialSpeed * (float)frame + acceleration * (float)frame * (float)frame * 0.5f;
        } else {
            braking = 0.0f;
            if (chr->accelFrames != 0) {
                float accelTime = (float)chr->accelFrames;
                accelDistance = chr->initialSpeed * accelTime + acceleration * accelTime * accelTime * 0.5f;
                cruiseSpeed = chr->initialSpeed + acceleration * accelTime;
                braking = -cruiseSpeed / (float)chr->brakeFrames;
                cruiseDistance = cruiseSpeed * (float)chr->cruiseFrames;
            } else if (chr->brakeFrames != 0) {
                accelDistance = 0.0f;
                braking = (move_dist * 2.0f) / (float)(chr->brakeFrames * -(chr->cruiseFrames * 2) - chr->brakeFrames * chr->brakeFrames);
                cruiseSpeed = -braking * (float)chr->brakeFrames;
                cruiseDistance = cruiseSpeed * (float)chr->cruiseFrames;
            } else {
                accelDistance = 0.0f;
                cruiseSpeed = move_dist / (float)chr->cruiseFrames;
                cruiseDistance = cruiseSpeed * (float)chr->cruiseFrames;
            }
            if (frame < chr->accelFrames + chr->cruiseFrames) {
                frame -= chr->accelFrames;
                distance = accelDistance + cruiseSpeed * (float)frame;
            } else {
                frame -= (chr->accelFrames + chr->cruiseFrames);
                distance = accelDistance + cruiseDistance + cruiseSpeed * (float)frame + braking * (float)frame * (float)frame * 0.5f;
            }
        }
        if (orig_frame >= chr->moveFrames) {
            distance = move_dist;
        }
        for (i = 0; i < 3; i++) {
            vec[i] = (vec[i] * distance) / total_dist;
        }
        MsAddPoint(out, pos, vec);
        chr->distanceMoved = distance;
        chr->moveDistance = total_dist;
        ret = 1;
    }
    return ret;
}

/* Try the motion handlers in order. Scene bank 1 belongs to this encounter, bank 0 holds common scripts. */
s32 MsSetMotion(s32 id, s32 motion, s32 trackMotion, s32 actionPending, s32 flags, Actor *caller, s32 *sameActor)
{
    s32 result;
    s8 savedHeightOn;
    BtlChr *chr;
    s32 event;
    s32 status;
    s8 savedWaitMotion;

    chr = MsGetChr(id);
    result = 0;
    if (motion >= 0)
    {
        savedHeightOn = chr->heightOn;
        savedWaitMotion = chr->waitMotionFlag;
#ifndef FFX_TARGET_JP
        chr->doubleAttackDistance = chr->nextDoubleAttackDistance;
#endif
        chr->heightOn = 0;
        chr->waitMotionFlag = 0;
        chr->motionSignalCount = 0;
        if (chr->clearMotionSignals != 0)
        {
            chr->motionSignals = -1;
        }
        if (trackMotion != 0)
        {
            chr->actionPending = actionPending;
            chr->motionPlaying = 1;
        }
        if (MsGetRamChrMonster(id) != 0)
        {
            MsAtelRequestInit();
#ifndef FFX_TARGET_JP
            if (chr->motionRequestOn == 1)
#endif
            {
                MsAtelRequestAdd(BTL_SCRIPT_MONSTER, id, MOTION_TAG_MONSTER_OVERRIDE, motion);
                MsAtelRequestAdd(BTL_SCRIPT_SCENE, 1, MOTION_TAG_MONSTER, motion);
                MsAtelRequestAdd(BTL_SCRIPT_MONSTER, id, MOTION_TAG_MONSTER, motion);
                MsAtelRequestAdd(BTL_SCRIPT_SCENE, 0, MOTION_TAG_MONSTER, motion);
            }
#ifndef FFX_TARGET_JP
            else
            {
                MsAtelRequestAdd(BTL_SCRIPT_MONSTER, id, MOTION_TAG_MONSTER_OVERRIDE, motion);
                MsAtelRequestAdd(BTL_SCRIPT_SCENE, 1, MOTION_TAG_COMMON, motion);
                MsAtelRequestAdd(BTL_SCRIPT_MONSTER, id, MOTION_TAG_MONSTER, motion);
                MsAtelRequestAdd(BTL_SCRIPT_SCENE, 0, MOTION_TAG_COMMON, motion);
            }
#endif
            status = MsAtelRequestExe(BTL_SCRIPT_SCENE, 0, id + MOTION_TAG_ACTOR_BASE, flags, caller, sameActor);
        }
        else
        {
            event = id + MOTION_TAG_ACTOR_BASE;
            MsAtelRequestInit();
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 1, event, motion);
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 1, MOTION_TAG_COMMON, motion);
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 0, event, motion);
            MsAtelRequestAdd(BTL_SCRIPT_SCENE, 0, MOTION_TAG_COMMON, motion);
            status = MsAtelRequestExe(BTL_SCRIPT_SCENE, 0, event, flags, caller, sameActor);
        }
        if (status < 0)
        {
            chr->waitMotionFlag = savedWaitMotion;
            chr->heightOn = savedHeightOn;
            if (trackMotion != 0)
            {
                chr->actionPending = 0;
                MsTerminateMotion(chr);
            }
        }
        else
        {
            result = 1;
            if (trackMotion == 0)
            {
                chr->motionPlaying = 0;
            }
        }
    }
    return result;
}

int MsGetMotionNum(int arg)
{
    u8 id = arg;
    return MsGetChr(id)->currentMotion;
}

void MsSetMotionReturn(int id) {
    MsGetChr(id)->effectState = EFFECT_STATE_MOTION_RETURN;
}

void MsSetMotionAttackWait(int id) {
    MsGetChr(id)->effectState = EFFECT_STATE_ATTACK_WAIT;
}

void MsTerminateMotion(BtlChr *c)
{
    c->motionPlaying = 0;
    c->hitTerminateFlag = 0;
    c->liveMotion = 0;
    c->effectMotionSpeedOn = 0;
    c->motionSpeedNormalStart = 0;
    if (c->effectState == EFFECT_STATE_WAIT_MOTION) {
        c->effectState = EFFECT_STATE_WAIT_READY;
    }
}

float MsGetChrTargetDist(int id, int positionKind)
{
    float position[4];
    float target[4];
    float radius;
    float distance;
    float result;
    MsGetChr(id);
    result = 0.0f;
    MsGetChrPos(id, position);
    if (MsGetChrTargetInfo(id, positionKind, target, &radius, 0)) {
        MsSubPoint(position, position, target);
        distance = MsVectorLen(position);
        result = distance - (radius + MsGetChrWidth(id));
    }
    return result;
}

float MsGetMoveTargetPos(int id, BtlChr *c, int mode, float *pos, int *out_flag)
{
    float tmp[4];
    float w;
    float h;
    float ret = 0.0f;
    int flag = 0;

    switch (mode & BTL_MOVE_WITHOUT_HOMING) {
    case BTL_MOVE_ESCAPE:
        MsGetChrEscapePos(id, pos);
        break;
    case BTL_MOVE_SUMMONER_BATTLE_POSITION:
        c = MsGetChr(g_BtlSummoner);
        MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind, c->battlePosition.index, pos);
        break;
    case BTL_MOVE_SUMMONER_POSITION:
        MsGetSummonerPos(MsGetChr(btl.summoner), btl.summoner, 3, pos);
        break;
    case BTL_MOVE_SUMMONER_ESCAPE:
        c = MsGetChr(g_BtlSummoner);
        MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind + BTL_POS_ESCAPE_DELTA, c->battlePosition.index, pos);
        break;
    case BTL_MOVE_BATTLE_POSITION:
        MsGetChrBtlPos(id, pos);
        break;
    case BTL_MOVE_CURRENT_POSITION:
        MsGetChrPos(id, pos);
        break;
    case BTL_MOVE_OWNER_ATTACHMENT:
        Ch_OptposGet(MsGetChrHandle(c->ownerId), 0xE, pos);
        break;
    case BTL_MOVE_ACTION_SOURCE:
        MsGetChrPos(c->actionSourceId, pos);
        break;
    case BTL_MOVE_STEP_TOWARD_SOURCE:
        if (c->moveTargetPosSet == 0) {
            c->moveTargetPosSet = 1;
            MsGetChrPos(c->actionSourceId, c->moveTargetPos);
        }
        if (c->moveMode == BTL_MOVE_IDLE) {
            MsGetChrPos(id, tmp);
            MsVectorNormal2(pos, tmp, c->moveTargetPos, 10.0f);
            if (c->defensePosOn != 0) {
                MsTurnMoveVector(id, c, pos, 0.7853981852531433f);
            }
            MsAddPoint(pos, tmp, pos);
        } else {
            MsVectorNormal2(pos, c->moveStartPos, c->moveTargetPos, 10.0f);
            if (c->defensePosOn != 0) {
                MsTurnMoveVector(id, c, pos, 0.7853981852531433f);
            }
            MsAddPoint(pos, c->moveStartPos, pos);
        }
        break;
    case BTL_MOVE_TARGET_EDGE:
        MsGetChrTargetInfo(id, BTL_INFO_POSITION, pos, &w, &h);
        if ((1 << id) != c->targets) {
            float cw = MsGetChrWidth(id);
            float py = pos[1] - h * c->moveHeightScale;
            ret = w + cw + c->targetOffset;
            pos[1] = py;
        } else {
            ret = 0.0f;
        }
        break;
    case BTL_MOVE_TARGET_CENTER:
        MsGetChrTargetInfo(id, BTL_INFO_POSITION, pos, &w, &h);
        if ((1 << id) != c->targets) {
            ret = c->targetOffset;
            pos[1] -= h * c->moveHeightScale;
        } else {
            ret = 0.0f;
        }
        break;
    case BTL_MOVE_CHARACTER_EDGE:
        MsGetChrPos(c->moveTargetId, pos);
        ret = MsGetChrWidth(c->moveTargetId) + MsGetChrWidth(id) + c->targetOffset;
        break;
    case BTL_MOVE_PREDICTED_TARGET:
        if ((1 << id) != c->targets) {
            g_BtlMoveFrame = c->attackNormalFrame + 1;
            if ((s8)c->moveAttack != 0) {
                g_BtlMoveFrame -= c->moveFrame;
            }
            MsGetChrTargetInfo(id, BTL_INFO_PREDICTED_POSITION, pos, &w, &h);
            {
                float cw = MsGetChrWidth(id);
                float py = pos[1] - h * c->moveHeightScale;
                ret = w + cw + c->targetOffset;
                pos[1] = py;
            }
        } else {
            ret = 0.0f;
            MsGetChrTargetInfo(id, BTL_INFO_POSITION, pos, &w, &h);
            flag = -1;
        }
        break;
    case BTL_MOVE_ABOVE_BATTLE_POSITION:
        MsGetChrBtlPos(id, pos);
        pos[1] = MsGetChrGround(id) - MsGetChrHeight(id) * 0.25f;
        break;
    case BTL_MOVE_GROUND:
        MsGetChrPos(id, pos);
        pos[1] = MsGetChrGround(id);
        break;
    case BTL_MOVE_AHEAD_OF_OWNER: {
        id = c->ownerId;
        MsGetChrPos(id, tmp);
        MsGetChrDir(id, &w);
        MsVectorPolar2Rect(pos, 0, w, 0.0f, 10.0f);
        MsAddPoint(pos, tmp, pos);
        break;
    }
    case BTL_MOVE_SPLINE:
    case BTL_MOVE_VELOCITY:
        break;
    }
    if (out_flag != 0) {
        *out_flag = flag;
    }
    return ret;
}

float MsGetMoveTargetDist(int id, int mode, int horizontalOnly) {
    float pos1[4];
    float pos2[4];
    BtlChr *c = MsGetChr(id);
    float offset = MsGetMoveTargetPos(id, c, mode, pos2, 0);

    MsGetChrPos(id, pos1);
    MsSubPoint(pos1, pos1, pos2);
    if (horizontalOnly != 0) {
        pos1[1] = 0.0f;
    }
    return MsVectorLen(pos1) - offset;
}

float MsGetEscapeDir(int id) {
    float pos1[4];
    float pos2[4];
    float dir;

    MsGetChrEscapePos(id, pos2);
    MsGetChrPos(id, pos1);
    MsVectorRect2Polar(pos2, pos1, &dir, 0, 0);
    dir = MsNearRag(0.0f, dir);
    return dir;
}


float MsGetSummonDir(int id) {
    float pos1[4];
    float pos2[4];
    float dir;
    BtlChr *c = MsGetChr(g_BtlSummoner);

    MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind, c->battlePosition.index, pos2);
    MsGetChrPos(id, pos1);
    MsVectorRect2Polar(pos2, pos1, &dir, 0, 0);
    dir = MsNearRag(0.0f, dir);
    return dir;
}

void MsSetMove(int id, int mode, int targetId, float initialSpeed, int frames, int accelRatio, int brakeRatio,
               float targetOffset, float offset14C, float heightScale, float verticalAccel)
{
    float pos[4];
    float target[4];
    BtlChr *chr = MsGetChr(id);
    int accelFrames = (frames * accelRatio) / MOVE_PHASE_SCALE;
    int brakeFrames = (frames * brakeRatio) / MOVE_PHASE_SCALE;

    chr->moveMode = mode & BTL_MOVE_MODE_MASK;
    chr->moveTargetPosSet = 0;
    chr->moveFrame = 0;
    chr->accelFrames = accelFrames;
    chr->brakeFrames = brakeFrames;
    chr->cruiseFrames = frames - accelFrames - brakeFrames;
    if (mode & BTL_MOVE_KEEP_SPEED) {
        chr->initialSpeed = chr->moveSpeed;
    } else {
        chr->initialSpeed = initialSpeed;
    }
    chr->moveTargetId = targetId;
    chr->moveFrames = frames;
    chr->targetOffset = targetOffset;
    chr->f14C = offset14C;
    chr->moveHeightScale = heightScale;
    MsGetChrPos(id, pos);
    chr->moveStartPos[0] = pos[0];
    chr->moveStartPos[1] = pos[1];
    chr->moveStartPos[2] = pos[2];
    if (verticalAccel != 0.0) {
        chr->verticalAccel = verticalAccel;
        chr->moveArc = -1;
    } else {
        chr->moveArc = 0;
        chr->verticalAccel = 0.0f;
    }
    MsGetMoveTargetPos(id, chr, chr->moveMode, target, 0);
    MsSubPoint(pos, target, pos);
    if (chr->gravityMode == 0) {
        chr->moveDistance = MsVectorLen(pos);
    } else {
        chr->moveDistance = MsVectorLen2D(pos);
    }
    chr->distanceMoved = 0.0f;
}

void MsMoveSplineSet(u32 i) {
    if (i < MOVE_SPLINE_COUNT) {
        g_BtlMoveSplineCounts[i] = 0;
    }
}

void MsMoveSplineRegist(u32 idx, int chr_id, int mode, const float *pos)
{
    if (idx < MOVE_SPLINE_COUNT) {
        int cnt = g_BtlMoveSplineCounts[idx];
        if (cnt < MOVE_SPLINE_POINTS) {
            float *dst;
            /* Slot zero holds ScriptSpline's header. */
            int slot = cnt + 1;
            g_BtlMoveSplineCounts[idx] = slot;
            dst = g_BtlMoveSplineData[idx].slots[slot];
            if (pos != 0) {
                MMI_COPY_VEC_T0(dst, pos);
            }
            MsGetMoveTargetPos(chr_id, MsGetChr(chr_id), mode, dst, 0);
        }
    }
}

void MsMoveSpline(s32 spline, s32 id, s32 frames, float homingRate, s32 turnSign)
{
    BtlChr *chr;
    float rate;
    s32 count;

    rate = homingRate;
    if (spline >= 0 && spline < MOVE_SPLINE_COUNT)
    {
        count = g_BtlMoveSplineCounts[spline];
        if (count > 0)
        {
            g_BtlMoveSplineData[spline].path.count = count;
            chr = MsGetChr(id);
            chr->moveMode = BTL_MOVE_SPLINE;
            chr->moveFrames = frames;
            chr->accelFrames = spline;
            chr->moveTargetPosSet = 0;
            chr->moveFrame = 0;
            if (chr->directionFixFlag != 0)
            {
                rate = 0.0f;
            }
            chr->homingRate = rate;
            chr->turnSign = turnSign;
            MsGetChrDir(id, &chr->direction);
        }
    }
}

int MsMoveCheck(int id) {
    return MsGetChr(id)->moveMode != BTL_MOVE_IDLE;
}

void MsSetChrHeight(int id) {
    BtlChr *c = MsGetChr(id);
    switch (c->heightMode) {
    case 0:
        c->battleHeight = g_BtlGround - MsGetChrHeight(id) * 0.5f + c->battleHeightOffset;
        break;
    case 1:
        c->battleHeight = 0;
        break;
    }
}

void MsGetChrPredictPos(int id, float *out)
{
    float tmp[4];
    int flag;
    BtlChr *chr = MsGetChr(id);
    int mode;
    int cnt;

    if (chr->avoidFlag != 0) {
        MMI_COPY_VEC_T0(out, chr->savedMovePos);
        return;
    }
    MsGetChrPos(id, out);
    mode = chr->moveMode & BTL_MOVE_WITHOUT_HOMING;
    cnt = chr->moveFrame;
    if (mode == BTL_MOVE_SPLINE) {
        ScriptSpline *sp;
        cnt += g_BtlMoveFrame;
        if (cnt > chr->moveFrames) {
            cnt = chr->moveFrames;
        }
        sp = &g_BtlMoveSplineData[chr->accelFrames].path;
        TkMtCalcSpline(tmp, sp->points, sp->count, (float)cnt / (float)chr->moveFrames);
        MsAddPoint(out, out, tmp);
    } else if (mode != BTL_MOVE_IDLE) {
        float ret = MsGetMoveTargetPos(id, chr, chr->moveMode, tmp, &flag);
        if (flag == 0) {
            float dist;
            float len;

            if (chr->moveMode & BTL_MOVE_HOMING) {
                float spd;
                float accel;
                float max_spd;
                int k;

                dist = 0.0f;
                spd = chr->moveSpeed;
                accel = chr->moveAccel;
                max_spd = chr->maxSpeed;
                for (k = 0; k < g_BtlMoveFrame; k++) {
                    spd += accel;
                    if (spd > max_spd) {
                        spd = max_spd;
                    }
                    dist += spd;
                }
                len = MsPointLen(out, tmp);
                if (dist > len) {
                    dist = len;
                }
                MsVectorNormal2(tmp, tmp, out, dist);
                MsAddPoint(out, out, tmp);
            } else {
                dist = chr->moveDistance;
                len = chr->distanceMoved;
                MsGetChrMoveAccelPos(chr, ret, cnt + g_BtlMoveFrame, tmp, out);
                chr->moveDistance = dist;
                chr->distanceMoved = len;
            }
        }
    }
}

int MsGetChrMoveFrameRest(int id) {
    BtlChr *c = MsGetChr(id);
    float pos[3];
    float tmp[3];
    int r;
    int k;
    MsGetChrPos(id, pos);
    k = c->moveMode & BTL_MOVE_WITHOUT_HOMING;
    r = 0;
    if (k != BTL_MOVE_SPLINE) {
        if (k != BTL_MOVE_IDLE) {
            MsGetMoveTargetPos(id, c, c->moveMode, tmp, 0);
            if (c->moveMode & BTL_MOVE_HOMING) {
                r = (int)(MsPointLen(pos, tmp) / c->maxSpeed);
            } else {
                r = c->moveFrames - c->moveFrame;
            }
        }
    } else {
        r = c->moveFrames - c->moveFrame;
    }
    return r;
}

u8 *MsMoveTargetPos(void) {
    return g_BtlMoveTarget;
}
