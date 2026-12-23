/* tu_200 0x1d27c0-0x1d48d0: low; ~Ms (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/battle_core_ext.h"
#include "ffx/battle_excel.h"
#include "ffx/battle_tables.h"
#include "ffx/battle_party_stats.h"
#include "ffx/battle_number_event.h"
#include "ffx/field_particle.h"
float MsNearRag(float, float);
float MsVectorLen2D(float *);
void MsVectorNormal2(float *dst, float *a, float *b, float t);
void MsTurnMoveVector(int id, void *c, float *pos, float ang);

int MsCheckStartEffect(int id, int mask) {
    int n = 0;
    int i;
    for (i = 0; i < 0x1F; i++) {
        if ((mask >> i) & 1) {
            BtlChr *c = MsGetChr(i);
            if ((id != i && c->adjustPos != 0) || c->dying != 0) {
                D_003172F0.effects.bytes.actorId = id;
                n++;
                D_003172F0.effects.bytes.effectId = 0xFF;
            }
        }
    }
    return n;
}

s32 MsGetChrTargetInfo(s32 arg0, s32 arg1, float *arg2, float *arg3, float *arg4)
{
    float value;
    BtlChr *chr;
    s32 result;
    s32 resource;

    chr = MsGetChr(arg0);
    resource = MsEffectCheckTarget(chr->targets);
    result = msCheckSameTarget(arg0, chr, resource);
    MsGetChrInfo(arg1, resource, 0, arg2);
    MsGetChrInfo(4, resource, 0, &value);
    if (arg3 != 0)
    {
        *arg3 = value;
    }
    MsGetChrInfo(3, resource, 0, &value);
    if (arg4 != 0)
    {
        *arg4 = value;
    }
    return result;
}

float MsVectorLen(float *);
float MsPointLen2D(float *, float *);
float MsPointLen(float *, float *);
void MsAddPoint(float *, float *, float *);
void MsSetMove(int id, int mode, int a2, float f12, int frames, int d0, int d1,
               float f13, float f14, float f15, float f16);
int MsGetChrMoveAccelPos(BtlChr *, float, int, float *, float *);
int MsCameraMoveCalc(int, float *, R2Fade *, float);

void MsMoveChrOne(int arg0)
{
    register float a0 __asm__("$f0");
    float pos[4];
    float target_pos[4];
    float vel[4];
    R2Fade fade;
    float ang;
    float pitch;
    s32 out_ok;
    s32 out_ang_flag;
    BtlChr *chr = MsGetChr(arg0);
    void *obj = *(void **)chr;

    if (obj == 0) {
        return;
    }
    switch (chr->moveMode & 0x7F) {
    case 0:
        break;
    case 7: {
        ScriptSpline *sp;
        u16 cnt = ++chr->moveFrame;

        if (cnt >= chr->moveFrames) {
            chr->moveMode = 0;
            chr->moveAttack = 0;
        }
        if (chr->accelFrames == 2) {
            MsSetBallSpline(arg0);
        }
        sp = &g_BtlMoveSplineData[chr->accelFrames].path;
        TkMtCalcSpline(pos, sp->points, sp->count, (float)chr->moveFrame / (float)chr->moveFrames);
        MsSetChrPos(arg0, pos);
        {
            int a = chr->moveFrame;
            TkMtCalcSplineTangent(pos, sp->points, sp->count, (float)a / (float)chr->moveFrames);
        }
        if ((double)chr->homingRate != 0.0) {
            if ((double)MsVectorLen(pos) != 0.0) {
                float d;
                s8 flg;

                MsVectorRect2Polar(pos, 0, &ang, 0, 0);
                ang = MsNearRag(chr->f150[0], ang);
                d = ang - chr->f150[0];
                flg = ((s8 *)chr)[0xEA];
                if (flg < 0 && d > 1.5707964f) {
                    d = -d;
                } else if (flg > 0 && d < -1.5707964f) {
                    d = -d;
                }
                chr->f150[0] = chr->f150[0] + d * chr->homingRate;
                Ch_SetDirF(chr->chr, chr->f150[0]);
            }
        }
        break;
    }
    case 0x10: {
        u16 cnt;

        MsGetChrPos(arg0, pos);
        MsVectorPolar2Rect(vel, 0, chr->moveYaw, chr->movePitch, chr->moveSpeed);
        MsAddPoint(pos, pos, vel);
        MsSetChrPos(arg0, pos);
        cnt = ++chr->moveFrame;
        if (cnt >= chr->moveFrames) {
            chr->moveMode = 0;
            chr->moveAttack = 0;
        }
        break;
    }
    default: {
        float *tp = target_pos;
        float ret = MsGetMoveTargetPos(arg0, chr, chr->moveMode, tp, 0);

        if (arg0 == 0) {
            MMI_COPY_VEC_T0(g_BtlMoveTarget, tp);
        }
        if (chr->moveMode & 0x80) {
            register float d __asm__("$f1");

            MsGetChrPos(arg0, pos);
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
            {
                float cur = chr->moveYaw + d;
                chr->moveYaw = cur;
                a0 = ang;
                d = a0 - cur;
                if (chr->moveFrame > chr->moveFrames) {
                    int dt = chr->moveFrame - chr->moveFrames;

                    a0 = d * dt;
                    d = a0 / (chr->moveFrames * 4 + 1);
                    d = cur + d;
                    chr->moveYaw = d;
                }
            }
            if (((s8 *)chr)[0x34] == 0) {

                chr->pitchSpeed += chr->pitchAccel;
                pitch = MsNearRag(chr->movePitch, pitch);
                d = pitch - chr->movePitch;
                if (d > chr->pitchSpeed) {
                    d = chr->pitchSpeed;
                }
                if (d < -chr->pitchSpeed) {
                    d = -chr->pitchSpeed;
                }
                a0 = chr->movePitch + d;
                chr->movePitch = a0;
            }
            MsVectorPolar2Rect(vel, 0, chr->moveYaw, chr->movePitch, chr->moveSpeed);
            MsAddPoint(pos, pos, vel);
            if ((double)chr->homingRate != 0.0) {

                ang = MsNearRag(chr->f150[0], chr->moveYaw);
                d = ang - chr->f150[0];
                if (d > chr->homingRate) {
                    d = chr->homingRate;
                }
                if (d < -chr->homingRate) {
                    d = -chr->homingRate;
                }
                a0 = chr->f150[0] + d;
                chr->f150[0] = a0;
                Ch_SetDirF(chr->chr, a0);
            }
            chr->moveFrame += 1;
            MsSetChrPos(arg0, pos);
            {
                int lim = chr->moveFrames;
                if (chr->moveFrame > lim * 2) {
                    float dist = (((s8 *)chr)[0x34] != 0) ? MsPointLen2D(pos, tp) : MsPointLen(pos, tp);
                    register int f0 __asm__("$2") = (int)(dist / chr->maxSpeed);
                    int frames = f0 | 1;

                    MsSetChrDirTarget(arg0, 8, 0, 0, frames / 4, 1);
                    MsSetMove(arg0, chr->moveMode & 0x7F, chr->moveTargetId, chr->moveSpeed, frames, 0, 0x20, chr->targetOffset, chr->f14C, chr->f150[2], chr->verticalAccel);
                }
            }
        } else {
            int cnt;

            chr->moveFrame += 1;
            cnt = chr->moveFrame;
            if (MsGetChrMoveAccelPos(chr, ret, cnt, tp, pos) != 0) {
                MsSetChrPos(arg0, pos);
            }
            if (cnt >= chr->moveFrames) {
                chr->moveMode = 0;
                chr->moveAttack = 0;
            }
        }
        if (chr->moveArc != 0) {
            int t_int = chr->moveFrames;
            float t_total = t_int;
            float v0 = ((target_pos[1] - chr->moveStartPos[1]) - chr->verticalAccel * t_total * t_total * 0.5f) / t_total;
            float t;

            t_int = chr->moveFrame;
            MsGetChrPos(arg0, pos);
            t = t_int;
            pos[1] = chr->moveStartPos[1] + v0 * t + chr->verticalAccel * t * t * 0.5f;
            MsSetChrPos(arg0, pos);
        }
        break;
    }
    }
    if (chr->directionFramesLeft != 0) {
        fade.h4 = 0;
        fade.mode = 2;
        fade.t0 = chr->directionRampFrames;
        fade.t1 = chr->directionHoldFrames;
        fade.t2 = chr->directionRampFrames;
        fade.total = chr->directionRampFrames + (chr->directionRampFrames + chr->directionHoldFrames);
        fade.time = fade.total - chr->directionFramesLeft;
        chr->directionFramesLeft -= 1;
        ang = MsGetDirMode(arg0, chr, target_pos, 1, &out_ok, &out_ang_flag);
        chr->fixedDirection = ang;
        if (out_ok != 0) {
            MsCameraMoveCalc(out_ang_flag, &ang, &fade, chr->f150[0]);
            Ch_SetDirF(obj, ang);
        }
    }
}

extern s8 g_BtlSummoner;
extern u8 g_BtlCommandActor;
extern s32 g_BtlMoveFrame;
float MsDirTurn(BtlChr *c, float ang);

float MsGetDirMode(int id, BtlChr *c, float *pos, int flag, s32 *out_s3, s32 *out_s7)
{
    float self_pos[4];
    float ang = 0.0f;
    float add_ang = 0.0f;
    int r;
    int s7;

    r = 0;
    MsGetChrPos(id, self_pos);
    s7 = 1;
    switch (c->directionMode) {
    case 1:
        r = -1;
        ang = c->battleDirections[c->battleDirectionIndex];
        break;
    case 6: {
        BtlChr *p = MsGetChr(g_BtlSummoner);
        r = -1;
        ang = p->battleDirections[p->battleDirectionIndex];
        break;
    }
    case 3:
        MsGetChrBtlPos(id, pos);
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 9:
        add_ang = 3.1415927f;
        /* fallthrough */
    case 2:
        if (c->directionTargetId == 0xFF) {
            g_BtlMoveFrame = 4;
            r = MsGetChrTargetInfo(id, 12, pos, 0, 0);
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
    case 7:
        g_BtlMoveFrame = 4;
        r = MsGetChrTargetInfo(g_BtlCommandActor, 12, pos, 0, 0);
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 4:
        MsGetChrPos(c->moveTargetId, pos);
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 10:
        add_ang = 3.1415927f;
        /* fallthrough */
    case 5:
        MsGetChrPos(c->actionSourceId, pos);
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 13:
        MsGetChrEscapePos(id, pos);
        add_ang = 3.1415927f;
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 8:
        r = -1;
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 11:
        r = -1;
        if (c->directionCached == 0 && flag != 0) {
            c->directionCached = 1;
            pos = c->directionTarget;
            MsGetChrPos(c->actionSourceId, pos);
        } else {
            pos = c->directionTarget;
        }
        MsVectorRect2Polar(pos, self_pos, &ang, 0, 0);
        break;
    case 12:
        ang = c->fixedDirection;
        r = -1;
        break;
    }

    if (c->fEC != 0) {
        s7 = 0;
        ang = MsDirTurn(c, ang);
    }
    ang += add_ang;
    if (out_s3 != 0) {
        *out_s3 = r;
    }
    if (out_s7 != 0) {
        *out_s7 = s7;
    }
    return ang;
}

float MsDirTurn(BtlChr *chr, float angle)
{
    float current, delta;
    angle = MsNearRag(chr->f150[0], angle);
    current = chr->f150[0];
    delta = angle - current;
    if (delta >= 0.0) {
        if (chr->f150[1] < -2.094395160675049 && delta > 2.094395160675049) {
            angle = current + delta - 6.2831854820251465f;
        }
    } else {
        if (chr->f150[1] > 2.094395160675049 && delta < -2.094395160675049) {
            angle = current + delta + 6.2831854820251465f;
        }
    }
    return angle;
}

void MsResetDirMove(BtlChr *c)
{
    c->directionFramesLeft = 0;
    c->directionMode = 0;
    c->fEC = 0;
}

void MsMotionSpeedResetChr(int arg)
{
    u8 id = arg;
    MsMotionSpeedReset(MsGetChr(id));
}

void MsMotionSpeedReset(BtlChr *c)
{
    c->moveMode = 0;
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
    if ((double)rem == 0.0) {
        total_dist = 0.0f;
    } else {
        total_dist = (dist * chr->moveDistance) / rem;
    }
    MsVectorNormal(vec, vec);
    MsMulVector(vec, total_dist);
    MsSubPoint(pos, target, vec);
    if ((double)total_dist != 0.0) {
        float move_dist = total_dist - offset;
        float a0;
        float d;
        float a2;
        float v1;
        float s0;
        float s1;
        int i;

        a0 = (move_dist * 2.0f - (float)(chr->brakeFrames + (chr->accelFrames + chr->cruiseFrames) * 2) * chr->initialSpeed)
             / (float)((chr->accelFrames + chr->cruiseFrames * 2 + chr->brakeFrames) * chr->accelFrames);
        if (frame < chr->accelFrames) {
            d = chr->initialSpeed * (float)frame + a0 * (float)frame * (float)frame * 0.5f;
        } else {
            a2 = 0.0f;
            if (chr->accelFrames != 0) {
                float ft0 = (float)chr->accelFrames;
                s0 = chr->initialSpeed * ft0 + a0 * ft0 * ft0 * 0.5f;
                v1 = chr->initialSpeed + a0 * ft0;
                a2 = -v1 / (float)chr->brakeFrames;
                s1 = v1 * (float)chr->cruiseFrames;
            } else if (chr->brakeFrames != 0) {
                s0 = 0.0f;
                a2 = (move_dist * 2.0f) / (float)(chr->brakeFrames * -(chr->cruiseFrames * 2) - chr->brakeFrames * chr->brakeFrames);
                v1 = -a2 * (float)chr->brakeFrames;
                s1 = v1 * (float)chr->cruiseFrames;
            } else {
                s0 = 0.0f;
                v1 = move_dist / (float)chr->cruiseFrames;
                s1 = v1 * (float)chr->cruiseFrames;
            }
            if (frame < chr->accelFrames + chr->cruiseFrames) {
                frame -= chr->accelFrames;
                d = s0 + v1 * (float)frame;
            } else {
                frame -= (chr->accelFrames + chr->cruiseFrames);
                d = s0 + s1 + v1 * (float)frame + a2 * (float)frame * (float)frame * 0.5f;
            }
        }
        if (orig_frame >= chr->moveFrames) {
            d = move_dist;
        }
        for (i = 0; i < 3; i++) {
            vec[i] = (vec[i] * d) / total_dist;
        }
        MsAddPoint(out, pos, vec);
        chr->distanceMoved = d;
        chr->moveDistance = total_dist;
        ret = 1;
    }
    return ret;
}

/* DEBT(CAST): signed/width views follow the existing shared interfaces. */
s32 MsSetMotion(s32 a, s32 b, s32 c, s32 d, s32 e, Actor *f, s32 *g)
{
    s32 result;
    s32 saved_state;
    BtlChr *chr;
    s32 event;
    s32 status;
    s8 saved_flag;

    chr = MsGetChr(a);
    result = 0;
    if (b >= 0)
    {
        saved_state = (s32) chr->heightOn;
        saved_flag = (s8) chr->waitMotionFlag;
        chr->doubleAttackDistance = chr->nextDoubleAttackDistance;
        chr->heightOn = 0;
        chr->waitMotionFlag = 0;
        chr->motionSignalCount = 0;
        if (chr->fD4 != 0)
        {
            chr->motionSignals = -1;
        }
        if (c != 0)
        {
            chr->fAB2 = (u8) d;
            chr->motionPlaying = 1;
        }
        if (MsGetRamChrMonster(a) != 0)
        {
            MsAtelRequestInit();
            if ((s8) chr->motionRequestOn == 1)
            {
                MsAtelRequestAdd(3, a, 0x40, b);
                MsAtelRequestAdd(2, 1, 4, b);
                MsAtelRequestAdd(3, a, 4, b);
                MsAtelRequestAdd(2, 0, 4, b);
            }
            else
            {
                MsAtelRequestAdd(3, a, 0x40, b);
                MsAtelRequestAdd(2, 1, 3, b);
                MsAtelRequestAdd(3, a, 4, b);
                MsAtelRequestAdd(2, 0, 3, b);
            }
            status = MsAtelRequestExe(2, 0, a + 5, e, f, g);
        }
        else
        {
            event = a + 5;
            MsAtelRequestInit();
            MsAtelRequestAdd(2, 1, event, b);
            MsAtelRequestAdd(2, 1, 3, b);
            MsAtelRequestAdd(2, 0, event, b);
            MsAtelRequestAdd(2, 0, 3, b);
            status = MsAtelRequestExe(2, 0, event, e, f, g);
        }
        if (status < 0)
        {
            chr->waitMotionFlag = (u8) saved_flag;
            chr->heightOn = (s8) saved_state;
            if (c != 0)
            {
                chr->fAB2 = 0;
                MsTerminateMotion(chr);
            }
        }
        else
        {
            result = 1;
            if (c == 0)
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
    MsGetChr(id)->effectState = 7;
}

void MsSetMotionAttackWait(int id) {
    MsGetChr(id)->effectState = 0xF;
}

void MsTerminateMotion(BtlChr *c)
{
    c->motionPlaying = 0;
    c->hitTerminateFlag = 0;
    c->liveMotion = 0;
    c->effectMotionSpeedOn = 0;
    c->motionSpeedNormalStart = 0;
    if (c->effectState == 2) {
        c->effectState = 3;
    }
}

float MsGetChrTargetDist(int id, int v)
{
    float position[4];
    float target[4];
    float radius;
    float distance;
    float result;
    MsGetChr(id);
    result = 0.0f;
    MsGetChrPos(id, position);
    if (MsGetChrTargetInfo(id, v, target, &radius, 0)) {
        MsSubPoint(position, position, target);
        distance = MsVectorLen(position);
        result = distance - (radius + MsGetChrWidth(id));
    }
    return result;
}

float MsGetMoveTargetPos(int arg_id, BtlChr *c, int mode, float *arg_pos, int *out_flag)
{
    int id = arg_id;
    float *pos = arg_pos;
    float tmp[4];
    float w;
    float h;
    float ret = 0.0f;
    int flag = 0;

    switch (mode & 0x7F) {
    case 3:
        MsGetChrEscapePos(id, pos);
        break;
    case 4:
        c = MsGetChr(g_BtlSummoner);
        MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind, c->battlePosition.index, pos);
        break;
    case 18:
        MsGetSummonerPos(MsGetChr(D_003172F0.summoner), D_003172F0.summoner, 3, pos);
        break;
    case 5:
        c = MsGetChr(g_BtlSummoner);
        MsBtlGetPos(0, c, c->battlePosition.formation, c->battlePosition.kind + BTL_POS_ESCAPE_DELTA, c->battlePosition.index, pos);
        break;
    case 1:
        MsGetChrBtlPos(id, pos);
        break;
    case 6:
        MsGetChrPos(id, pos);
        break;
    case 15:
        Ch_OptposGet(MsGetChrHandle(c->ownerId), 0xE, pos);
        break;
    case 8:
        MsGetChrPos(c->actionSourceId, pos);
        break;
    case 9:
        if (c->moveTargetPosSet == 0) {
            c->moveTargetPosSet = 1;
            MsGetChrPos(c->actionSourceId, c->moveTargetPos);
        }
        if (c->moveMode == 0) {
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
    case 2:
        MsGetChrTargetInfo(id, 1, pos, &w, &h);
        if ((1 << id) != c->targets) {
            float cw = MsGetChrWidth(id);
            float py = pos[1] - h * c->f150[2];
            ret = w + cw + c->targetOffset;
            pos[1] = py;
        } else {
            ret = 0.0f;
        }
        break;
    case 11:
        MsGetChrTargetInfo(id, 1, pos, &w, &h);
        if ((1 << id) != c->targets) {
            ret = c->targetOffset;
            pos[1] -= h * c->f150[2];
        } else {
            ret = 0.0f;
        }
        break;
    case 10:
        MsGetChrPos(c->moveTargetId, pos);
        ret = MsGetChrWidth(c->moveTargetId) + MsGetChrWidth(id) + c->targetOffset;
        break;
    case 12:
        if ((1 << id) != c->targets) {
            g_BtlMoveFrame = c->attackNormalFrame + 1;
            if ((s8)c->moveAttack != 0) {
                g_BtlMoveFrame -= c->moveFrame;
            }
            MsGetChrTargetInfo(id, 12, pos, &w, &h);
            {
                float cw = MsGetChrWidth(id);
                float py = pos[1] - h * c->f150[2];
                ret = w + cw + c->targetOffset;
                pos[1] = py;
            }
        } else {
            ret = 0.0f;
            MsGetChrTargetInfo(id, 1, pos, &w, &h);
            flag = -1;
        }
        break;
    case 13:
        MsGetChrBtlPos(id, pos);
        pos[1] = MsGetChrGround(id) - MsGetChrHeight(id) * 0.25f;
        break;
    case 14:
        MsGetChrPos(id, pos);
        pos[1] = MsGetChrGround(id);
        break;
    case 17: {
        register int tid __asm__("$17") = c->ownerId;
        MsGetChrPos(tid, tmp);
        MsGetChrDir(tid, &w);
        MsVectorPolar2Rect(pos, 0, w, 0.0f, 10.0f);
        MsAddPoint(pos, tmp, pos);
        break;
    }
    case 7:
    case 16:
        break;
    }
    if (out_flag != 0) {
        *out_flag = flag;
    }
    return ret;
}

float MsGetMoveTargetDist(int id, int v, int flag) {
    float pos1[4];
    float pos2[4];
    BtlChr *c = MsGetChr(id);
    float d = MsGetMoveTargetPos(id, c, v, pos2, 0);

    MsGetChrPos(id, pos1);
    MsSubPoint(pos1, pos1, pos2);
    if (flag != 0) {
        pos1[1] = 0.0f;
    }
    return MsVectorLen(pos1) - d;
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

void MsSetMove(int id, int mode, int a2, float f12, int frames, int d0, int d1,
               float f13, float f14, float f15, float f16)
{
    float pos[4];
    float target[4];
    BtlChr *chr = MsGetChr(id);
    int v0 = (frames * d0) / 128;
    int v1 = (frames * d1) / 128;

    chr->moveMode = mode & 0x3F;
    chr->moveTargetPosSet = 0;
    chr->moveFrame = 0;
    chr->accelFrames = v0;
    chr->brakeFrames = v1;
    chr->cruiseFrames = frames - v0 - v1;
    if (mode & 0x40) {
        chr->initialSpeed = chr->moveSpeed;
    } else {
        chr->initialSpeed = f12;
    }
    chr->moveTargetId = a2;
    chr->moveFrames = frames;
    chr->targetOffset = f13;
    chr->f14C = f14;
    chr->f150[2] = f15;
    MsGetChrPos(id, pos);
    chr->moveStartPos[0] = pos[0];
    chr->moveStartPos[1] = pos[1];
    chr->moveStartPos[2] = pos[2];
    if ((double)f16 != 0.0) {
        chr->verticalAccel = f16;
        chr->moveArc = -1;
    } else {
        chr->moveArc = 0;
        chr->verticalAccel = 0.0f;
    }
    MsGetMoveTargetPos(id, chr, chr->moveMode, target, 0);
    MsSubPoint(pos, target, pos);
    if (((s8 *)chr)[0x34] == 0) {
        chr->moveDistance = MsVectorLen(pos);
    } else {
        chr->moveDistance = MsVectorLen2D(pos);
    }
    chr->distanceMoved = 0.0f;
}

void MsMoveSplineSet(u32 i) {
    if (i < 3) {
        g_BtlMoveSplineCounts[i] = 0;
    }
}

void MsMoveSplineRegist(u32 idx, int chr_id, int mode, const float *pos)
{
    if (idx < 3) {
        int cnt = g_BtlMoveSplineCounts[idx];
        if (cnt < 0x20) {
            u_long128 *dst;
            g_BtlMoveSplineCounts[idx] = cnt + 1;
            dst = (u_long128 *)((u8 *)&g_BtlMoveSplineData[idx] + (cnt + 1) * sizeof(Vec4));
            if (pos != 0) {
                MMI_COPY_VEC_T0(dst, pos);
            }
            MsGetMoveTargetPos(chr_id, MsGetChr(chr_id), mode, (float *)dst, 0);
        }
    }
}

/* DEBT(CAST): signed/width views follow the existing shared interfaces. */
void MsMoveSpline(s32 a, s32 b, s32 c, float f, s32 d)
{
    BtlChr *chr;
    float value;
    s32 count;

    value = f;
    if ((u32) a < 3U)
    {
        count = g_BtlMoveSplineCounts[a];
        if (count > 0)
        {
            g_BtlMoveSplineData[a].path.count = count;
            chr = MsGetChr(b);
            chr->moveMode = 7;
            chr->moveFrames = (u16) c;
            chr->accelFrames = (u16)a;
            chr->moveTargetPosSet = 0;
            chr->moveFrame = 0;
            if (chr->directionFixFlag != 0)
            {
                value = 0.0f;
            }
            chr->homingRate = value;
            chr->fEA = (u8) d;
            MsGetChrDir(b, chr->f150);
        }
    }
}

int MsMoveCheck(int id) {
    return MsGetChr(id)->moveMode != 0;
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

    if (((u8 *)chr)[0xE5] != 0) {
        MMI_COPY_VEC_T0(out, (u8 *)chr + 0x80);
        return;
    }
    MsGetChrPos(id, out);
    mode = chr->moveMode & 0x7F;
    cnt = chr->moveFrame;
    if (mode == 7) {
        ScriptSpline *sp;
        cnt += g_BtlMoveFrame;
        if (cnt > chr->moveFrames) {
            cnt = chr->moveFrames;
        }
        sp = &g_BtlMoveSplineData[chr->accelFrames].path;
        TkMtCalcSpline(tmp, sp->points, sp->count, (float)cnt / (float)chr->moveFrames);
        MsAddPoint(out, out, tmp);
    } else if (mode != 0) {
        float ret = MsGetMoveTargetPos(id, chr, chr->moveMode, tmp, &flag);
        if (flag == 0) {
            if (chr->moveMode & 0x80) {
                float max_spd = chr->maxSpeed;
                int n = g_BtlMoveFrame;
                float dist = 0.0f;
                float spd = chr->moveSpeed;
                float accel;
                __asm__("");
                accel = chr->moveAccel;
                if (n > 0) {
                    do {
                        spd += accel;
                        if (spd > max_spd) {
                            spd = max_spd;
                        }
                        dist += spd;
                    } while (--n != 0);
                }
                {
                    register float d __asm__("$f20") = MsPointLen(out, tmp);
                    if (dist > d) {
                        dist = d;
                    }
                }
                MsVectorNormal2(tmp, tmp, out, dist);
                MsAddPoint(out, out, tmp);
            } else {
                float s164 = chr->moveDistance;
                float s160 = chr->distanceMoved;
                MsGetChrMoveAccelPos(chr, ret, cnt + g_BtlMoveFrame, tmp, out);
                chr->moveDistance = s164;
                chr->distanceMoved = s160;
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
    k = c->moveMode & 0x7F;
    r = 0;
    if (k != 7) {
        if (k != 0) {
            MsGetMoveTargetPos(id, c, c->moveMode, tmp, 0);
            if (c->moveMode & 0x80) {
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
