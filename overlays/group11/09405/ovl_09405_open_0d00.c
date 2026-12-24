/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B00D00..0x01B01AD8 (12 functions).
 */
#include "rcef_overlay.h"
#include "vu0.h"
#include "vu0_overlay.h"

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC4_SCALE(d, a, ki) \
    OVL_VEC4_SCALE(d, a, ki)

#define VEC4_SUB(d, a, b) \
    VU0_KE_SUB_XYZW(d, a, b)

#define VEC4_ADD(d, a, b) \
    VU0_KE_ADD_XYZW(d, a, b)

extern float g_target_base_mtx[4][4];
extern float g_target_base_mtx_pos[4];
extern float g_target_base_mtx_scaled[4];
extern float g_target_pos[4];
extern Vec4 g_target_velocity;
extern float g_target_accel[4];
extern int g_target_seq_counter;
extern int g_target_color_status;

extern void munch_task_end_seq(W3Task *t);
extern void munch_target_end_motion_seq(W3Task *t);

extern void rcefObjClearMode(RcefObj *o);
extern void MsSetChrPos_thunk(int chr_id, float *pos);
extern void rcefScaleMatrix100(float *m);
extern void rcMat4fSetScale001(float *m);
extern void rcefVecToField(float *v);
extern int rcefGetChrElemNo(int chr_id, int a1);
extern float rcefGetChrDir(int chr_id);
extern float rcefAngleWrap(float a);
extern void MsSetChrVisible_thunk(int chr_id, int visible);
extern void rcefWeaponSetHide(int chr_id, int hide);
extern void rcefCreateChrClut(int chr_id);
extern void rcefCalcChrClutAddMul(int chr_id, float *add, float *mul);
extern void rcefDisposeChrClut(int chr_id);
extern void rcefSetChrBaseMatrix(int chr_id, void *m, void *dst);
extern void rcefResetChrBaseMatrix(int chr_id);
extern void rcefCalcChrElemRotBaseMatrix(int chr_id, int elem, float *m, float *rot);
extern void rcefGetChrFrontVec(int chr_id, float *out);
extern void op_rt_m_yxz(void *out, void *m, void *rot, void *pos);

void munch_suction_par_wait_seq(W3Task *t);
void munch_bounce_splash_seq(W3Task *t);
void munch_target_hold_and_spit_seq(W3Task *t);
void munch_target_bounce_seq(W3Task *t);
void munch_target_recover_seq(W3Task *t);
void munch_target_clut_fade_seq(W3Task *t);

void munch_suction_par_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 5.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = -90.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.08f;
    o->scale[1] = 0.08f;
    o->scale[2] = 0.08f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 0);
    rcefTaskSetSeq(t, munch_suction_par_wait_seq);
    rcefTaskWait(t, 6);
}

void munch_suction_par_wait_seq(W3Task *t)
{
    rcefObjClearMode((RcefObj *)t);
    rcefTaskSetSeq(t, munch_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void munch_chew_splash_center_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 2.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 90.0f;
    o->rot[2] = 10.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, munch_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void munch_chew_splash_right_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 2.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 2.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 90.0f;
    o->rot[2] = 10.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, munch_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void munch_chew_splash_left_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 281);
    rcefObjSetMode(o, 256);
    o->pos[0] = 2.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = -2.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 90.0f;
    o->rot[2] = 10.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.25f;
    o->scale[1] = 0.25f;
    o->scale[2] = 0.25f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 1);
    rcefTaskSetSeq(t, munch_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void munch_spit_par_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChr(o, g_RcefMainCtx.caster, 281);
    o->pos[0] = 5.0f;
    o->pos[1] = 0.0f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->rot[0] = 0.0f;
    o->rot[1] = 0.0f;
    o->rot[2] = -90.0f;
    o->rot[3] = 0;
    o->scale[0] = 0.15f;
    o->scale[1] = 0.15f;
    o->scale[2] = 0.15f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 2);
    rcefTaskSetSeq(t, munch_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void munch_bounce_splash_seq(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;

    rcefObjAttachChrOpt(o, g_RcefMainCtx.targets[0], 0);
    rcefObjSetMode(o, 32);
    o->pos[0] = 0.0f;
    o->pos[1] = -1.5f;
    o->pos[2] = 0.0f;
    o->pos[3] = 0;
    o->scale[0] = 0.15f;
    o->scale[1] = 0.15f;
    o->scale[2] = 0.15f;
    o->scale[3] = 0.0f;
    rcefMainKickPar(&g_RcefMainCtx, o, 0, 3);
    rcefTaskSetSeq(t, munch_task_end_seq);
    rcefTaskCallSeq(t, rcefTaskWaitParEndSeq);
}

void munch_target_swallow_init_seq(W3Task *t)
{
    float dir[4];
    int caster = g_RcefMainCtx.caster;
    int target = g_RcefMainCtx.targets[0];
    int ki;
    float s;

    g_target_seq_counter = 0;
    rcefGetChrPos(target, 0, g_target_pos);
    rcefGetChrFrontVec(caster, dir);
    g_target_velocity.x = dir[0];
    g_target_velocity.y = -1.0f;
    g_target_velocity.z = dir[2];
    g_target_velocity.w = 0.0f;
    rcVec3fNormalize(&g_target_velocity);
    s = 1.5f;
    VEC3_SCALE(&g_target_velocity, &g_target_velocity, s);
    g_target_accel[0] = -g_target_velocity.x / 6.0f;
    g_target_accel[1] = -g_target_velocity.y / 6.0f;
    g_target_accel[2] = -g_target_velocity.z / 6.0f;
    rcefTaskSetSeqCont(t, munch_target_hold_and_spit_seq);
}

void munch_target_hold_and_spit_seq(W3Task *t)
{
    float bone_mtx[16];
    float rot_base_mtx[16];
    float scale_mtx[16];
    float rot[4];
    float clut_add[4];
    float clut_mul[4];
    int caster = g_RcefMainCtx.caster;
    Chr *chr = rcefGetChrHandle(caster);
    int target = g_RcefMainCtx.targets[0];
    int idx = rcefGetChrElemNo(target, 6);
    int ki;

    if (g_target_seq_counter < 10) {
        if (g_target_seq_counter >= 5) {
            VEC3_ADD(&g_target_velocity, &g_target_velocity, g_target_accel);
            VEC3_ADD(g_target_pos, g_target_pos, &g_target_velocity);
            rcMat4fSetScale001(scale_mtx);
            rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
            rot[1] = rcefGetChrDir(target);
            rot[0] = (float)g_target_seq_counter * 0.05f;
            rcefVecToField(rot);
            op_rt_m_yxz(g_target_base_mtx, scale_mtx, rot, g_target_pos);
            ki = 0x3DCCCCCD;
            VEC3_SCALE(g_target_base_mtx[0], g_target_base_mtx[0], ki);
            VEC3_SCALE(g_target_base_mtx[1], g_target_base_mtx[1], ki);
            VEC3_SCALE(g_target_base_mtx[2], g_target_base_mtx[2], ki);
            rcefSetChrBaseMatrix(target, g_target_base_mtx, 0);
        }
    } else {
        if (g_target_seq_counter == 10) {
            rcefSetMotion(target, 73);
            rcefWeaponSetHide(target, 0);
        }
        Ch_ElemGetMatrix(chr, 281, bone_mtx);
        rcefScaleMatrix100(bone_mtx);
        rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
        rot[1] = rcefAngleWrap(rcefGetChrDir(target) + 1.57079637f);
        rcefCalcChrElemRotBaseMatrix(target, idx, rot_base_mtx, rot);
        sceVu0MulMatrix(g_target_base_mtx, bone_mtx, rot_base_mtx);
        rcefSetChrBaseMatrix(target, g_target_base_mtx, g_target_base_mtx_scaled);
    }
    g_target_seq_counter++;
    if (t->frame[t->sp].count > 0) {
        clut_add[0] = 24.0f;
        clut_add[1] = 16.0f;
        clut_add[2] = 0.0f;
        clut_add[3] = 0.0f;
        clut_mul[0] = 1.4f;
        clut_mul[1] = 1.2f;
        clut_mul[2] = 0.1f;
        clut_mul[3] = 1.0f;
        if (g_target_color_status == 0) {
            rcefCreateChrClut(target);
            rcefCalcChrClutAddMul(target, clut_add, clut_mul);
        }
        MsSetChrVisible_thunk(target, 1);
        rcefWeaponSetHide(target, 1);
        rcefGetChrPos(target, 0, g_target_pos);
        rcefGetChrFrontVec(caster, &g_target_velocity.x);
        g_target_accel[0] = 0.0f;
        g_target_accel[1] = 1.0f;
        g_target_accel[2] = 0.0f;
        g_target_accel[3] = 0.0f;
        {
            float s = -2.0f;
            VEC3_SCALE(&g_target_velocity, &g_target_velocity, s);
        }
        g_target_accel[2] = -g_target_velocity.z / 20.0f;
        g_target_seq_counter = 0;
        g_target_velocity.y += 2.0f;
        g_target_velocity.z *= 2.5f;
        rcefSetMotion(target, 72);
        rcefTaskSetSeqCont(t, munch_target_bounce_seq);
    }
}

void munch_target_bounce_seq(W3Task *t)
{
    float m[16];
    float rot[4];
    int target = g_RcefMainCtx.targets[0];
    int ki;

    VEC3_ADD(&g_target_velocity, &g_target_velocity, g_target_accel);
    VEC3_ADD(g_target_pos, g_target_pos, &g_target_velocity);
    if (g_target_velocity.y >= 0.0f && g_target_pos[1] >= 0.0f) {
        VEC3_SCALE(&g_target_velocity, &g_target_velocity, 0.6f);
        VEC3_SCALE(g_target_accel, g_target_accel, 0.8f);
        g_target_pos[1] = 0.0f;
        g_target_velocity.y = -g_target_velocity.y;
        if (g_target_seq_counter == 0) {
            rcefSetDamage(target, 2);
        }
        rcefMainCreateTask(&g_RcefMainCtx, munch_bounce_splash_seq);
        g_target_seq_counter++;
        if (g_target_seq_counter >= 3) {
            g_target_seq_counter = 0;
            rcefTaskSetSeq(t, munch_target_recover_seq);
            rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
            t->frame[t->sp].count = target;
        }
    }
    rcMat4fSetScale001(m);
    rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
    rot[1] = rcefGetChrDir(target);
    rcefVecToField(rot);
    op_rt_m_yxz(g_target_base_mtx, m, rot, g_target_pos);
    ki = 0x3DCCCCCD;
    VEC3_SCALE(g_target_base_mtx[0], g_target_base_mtx[0], ki);
    VEC3_SCALE(g_target_base_mtx[1], g_target_base_mtx[1], ki);
    VEC3_SCALE(g_target_base_mtx[2], g_target_base_mtx[2], ki);
    rcefSetChrBaseMatrix(target, g_target_base_mtx, 0);
}

void munch_target_recover_seq(W3Task *t)
{
    int target = g_RcefMainFirstTarget;

    MsSetChrPos_thunk(target, g_target_base_mtx_pos);
    rcefResetChrBaseMatrix(target);
    rcefSetMotion(target, 74);
    rcefTaskSetSeq(t, munch_target_clut_fade_seq);
}

void munch_target_clut_fade_seq(W3Task *t)
{
    float clut_add[4];
    float neutral_mul[4];
    float tint_mul[4];
    float clut_mul[4];
    int target = g_RcefMainFirstTarget;

    if (g_target_color_status == 0) {
        float f;
        int ki;
        clut_add[0] = 24.0f;
        clut_add[1] = 16.0f;
        clut_add[2] = 0.0f;
        clut_add[3] = 0.0f;
        neutral_mul[0] = 1.0f;
        neutral_mul[1] = 1.0f;
        neutral_mul[2] = 1.0f;
        neutral_mul[3] = 1.0f;
        tint_mul[0] = 1.4f;
        tint_mul[1] = 1.2f;
        tint_mul[2] = 0.1f;
        tint_mul[3] = 1.0f;
        f = (float)(10 - g_target_seq_counter) / 10.0f;
        VEC4_SCALE(clut_add, clut_add, f);
        VEC4_SUB(clut_mul, tint_mul, neutral_mul);
        VEC4_SCALE(clut_mul, clut_mul, f);
        VEC4_ADD(clut_mul, clut_mul, neutral_mul);
        rcefCalcChrClutAddMul(target, clut_add, clut_mul);
    }
    g_target_seq_counter++;
    if (g_target_seq_counter >= 11) {
        if (g_target_color_status == 0) {
            rcefDisposeChrClut(target);
        }
        rcefTaskSetSeq(t, munch_target_end_motion_seq);
        rcefTaskCallSeq(t, rcefTaskWaitMotionSeq);
        t->frame[t->sp].count = target;
    }
}
