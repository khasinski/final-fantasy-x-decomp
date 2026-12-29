/* EE Battle-Effect Overlay: group 0x11, file 09405
 * .text: 0x01B00D00..0x01B01AD8 (12 functions).
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

/* Motions of the target (names by role) */
enum { MOTION_TARGET_FLY = 72, MOTION_TARGET_HELD = 73, MOTION_TARGET_RISE = 74 };

/* Particles of table 0 */
enum { PAR_SUCTION, PAR_CHEW_SPLASH, PAR_SPIT, PAR_BOUNCE_SPLASH };

/* The mouth of the caster */
#define MOUTH_ELEMENT 281

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC4_SCALE(d, a, scale) \
    OVL_VEC4_SCALE(d, a, scale)

#define VEC4_SUB(d, a, b) \
    VU0_KE_SUB_XYZW(d, a, b)

#define VEC4_ADD(d, a, b) \
    VU0_KE_ADD_XYZW(d, a, b)

extern float g_target_base_mtx[4][4];
extern float g_target_base_mtx_scaled[4];
extern float g_target_pos[4];
extern Vec4 g_target_velocity;
extern float g_target_accel[4];
extern int g_target_seq_counter;
extern int g_target_color_status;

extern void munch_task_end_seq(W3Task *task);
extern void munch_target_end_motion_seq(W3Task *task);

extern void rcefObjClearMode(RcefObj *o);
extern void MsSetChrPos_thunk(int chr_id, float *pos);
extern void rcefScaleMatrix100(float *m);
extern void rcMat4fSetScale001(float *m);
extern void rcefVecToField(float *v);
extern int rcefGetChrElemNo(int chr_id, int optPos);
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

void munch_suction_par_wait_seq(W3Task *task);
void munch_bounce_splash_seq(W3Task *task);
void munch_target_hold_and_spit_seq(W3Task *task);
void munch_target_bounce_seq(W3Task *task);
void munch_target_recover_seq(W3Task *task);
void munch_target_clut_fade_seq(W3Task *task);

void munch_suction_par_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    rcef_obj_set_pos(obj, 5.0f, 0.0f, 0.0f);
    rcef_obj_set_rot(obj, 0.0f, 0.0f, -90.0f);
    rcef_obj_set_scale(obj, 0.08f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_SUCTION);
    rcefTaskSetSeq(task, munch_suction_par_wait_seq);
    rcefTaskWait(task, 6);
}

void munch_suction_par_wait_seq(W3Task *task)
{
    rcefObjClearMode((RcefObj *)task);
    rcefTaskSetSeq(task, munch_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void munch_chew_splash_center_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    rcef_obj_set_pos(obj, 2.0f, 0.0f, 0.0f);
    rcef_obj_set_rot(obj, 0.0f, 90.0f, 10.0f);
    rcef_obj_set_scale(obj, 0.25f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_CHEW_SPLASH);
    rcefTaskSetSeq(task, munch_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void munch_chew_splash_right_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    rcef_obj_set_pos(obj, 2.0f, 0.0f, 2.0f);
    rcef_obj_set_rot(obj, 0.0f, 90.0f, 10.0f);
    rcef_obj_set_scale(obj, 0.25f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_CHEW_SPLASH);
    rcefTaskSetSeq(task, munch_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void munch_chew_splash_left_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    rcef_obj_set_pos(obj, 2.0f, 0.0f, -2.0f);
    rcef_obj_set_rot(obj, 0.0f, 90.0f, 10.0f);
    rcef_obj_set_scale(obj, 0.25f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_CHEW_SPLASH);
    rcefTaskSetSeq(task, munch_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void munch_spit_par_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcef_obj_set_pos(obj, 5.0f, 0.0f, 0.0f);
    rcef_obj_set_rot(obj, 0.0f, 0.0f, -90.0f);
    rcef_obj_set_scale(obj, 0.15f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_SPIT);
    rcefTaskSetSeq(task, munch_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void munch_bounce_splash_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.targets[0], 0);
    rcefObjSetMode(obj, RCEF_OBJ_UPRIGHT);
    rcef_obj_set_pos(obj, 0.0f, -1.5f, 0.0f);
    rcef_obj_set_scale(obj, 0.15f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_BOUNCE_SPLASH);
    rcefTaskSetSeq(task, munch_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void munch_target_swallow_init_seq(W3Task *task)
{
    float dir[4];
    int caster = g_RcefMainCtx.caster;
    int target = g_RcefMainCtx.targets[0];
    float speed;

    g_target_seq_counter = 0;
    rcefGetChrPos(target, 0, g_target_pos);
    rcefGetChrFrontVec(caster, dir);
    g_target_velocity.x = dir[0];
    g_target_velocity.y = -1.0f;
    g_target_velocity.z = dir[2];
    g_target_velocity.w = 0.0f;
    rcVec3fNormalize(&g_target_velocity);
    speed = 1.5f;
    VEC3_SCALE(&g_target_velocity, &g_target_velocity, speed);
    g_target_accel[0] = -g_target_velocity.x / 6.0f;
    g_target_accel[1] = -g_target_velocity.y / 6.0f;
    g_target_accel[2] = -g_target_velocity.z / 6.0f;
    rcefTaskSetSeqCont(task, munch_target_hold_and_spit_seq);
}

void munch_target_hold_and_spit_seq(W3Task *task)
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
    int element = rcefGetChrElemNo(target, 6);
    float scale;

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
            scale = 0.1f;
            VEC3_SCALE(g_target_base_mtx[0], g_target_base_mtx[0], scale);
            VEC3_SCALE(g_target_base_mtx[1], g_target_base_mtx[1], scale);
            VEC3_SCALE(g_target_base_mtx[2], g_target_base_mtx[2], scale);
            rcefSetChrBaseMatrix(target, g_target_base_mtx, 0);
        }
    } else {
        if (g_target_seq_counter == 10) {
            rcefSetMotion(target, MOTION_TARGET_HELD);
            rcefWeaponSetHide(target, 0);
        }
        Ch_ElemGetMatrix(chr, MOUTH_ELEMENT, bone_mtx);
        rcefScaleMatrix100(bone_mtx);
        rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
        rot[1] = rcefAngleWrap(rcefGetChrDir(target) + 1.57079637f);
        rcefCalcChrElemRotBaseMatrix(target, element, rot_base_mtx, rot);
        sceVu0MulMatrix(g_target_base_mtx, bone_mtx, rot_base_mtx);
        rcefSetChrBaseMatrix(target, g_target_base_mtx, g_target_base_mtx_scaled);
    }
    g_target_seq_counter++;
    if (task->frame[task->sp].count > 0) {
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
            float speed = -2.0f;
            VEC3_SCALE(&g_target_velocity, &g_target_velocity, speed);
        }
        g_target_accel[2] = -g_target_velocity.z / 20.0f;
        g_target_seq_counter = 0;
        g_target_velocity.y += 2.0f;
        g_target_velocity.z *= 2.5f;
        rcefSetMotion(target, MOTION_TARGET_FLY);
        rcefTaskSetSeqCont(task, munch_target_bounce_seq);
    }
}

void munch_target_bounce_seq(W3Task *task)
{
    float scale_mtx[16];
    float rot[4];
    int target = g_RcefMainCtx.targets[0];
    float scale;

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
            rcefTaskSetSeq(task, munch_target_recover_seq);
            rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
            task->frame[task->sp].count = target;
        }
    }
    rcMat4fSetScale001(scale_mtx);
    rot[0] = rot[1] = rot[2] = rot[3] = 0.0f;
    rot[1] = rcefGetChrDir(target);
    rcefVecToField(rot);
    op_rt_m_yxz(g_target_base_mtx, scale_mtx, rot, g_target_pos);
    scale = 0.1f;
    VEC3_SCALE(g_target_base_mtx[0], g_target_base_mtx[0], scale);
    VEC3_SCALE(g_target_base_mtx[1], g_target_base_mtx[1], scale);
    VEC3_SCALE(g_target_base_mtx[2], g_target_base_mtx[2], scale);
    rcefSetChrBaseMatrix(target, g_target_base_mtx, 0);
}

void munch_target_recover_seq(W3Task *task)
{
    int target = g_RcefMainFirstTarget;

    MsSetChrPos_thunk(target, g_target_base_mtx[3]);
    rcefResetChrBaseMatrix(target);
    rcefSetMotion(target, MOTION_TARGET_RISE);
    rcefTaskSetSeq(task, munch_target_clut_fade_seq);
}

void munch_target_clut_fade_seq(W3Task *task)
{
    float clut_add[4];
    float neutral_mul[4];
    float tint_mul[4];
    float clut_mul[4];
    int target = g_RcefMainFirstTarget;

    if (g_target_color_status == 0) {
        float strength;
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
        strength = (float)(10 - g_target_seq_counter) / 10.0f;
        VEC4_SCALE(clut_add, clut_add, strength);
        VEC4_SUB(clut_mul, tint_mul, neutral_mul);
        VEC4_SCALE(clut_mul, clut_mul, strength);
        VEC4_ADD(clut_mul, clut_mul, neutral_mul);
        rcefCalcChrClutAddMul(target, clut_add, clut_mul);
    }
    g_target_seq_counter++;
    if (g_target_seq_counter >= 11) {
        if (g_target_color_status == 0) {
            rcefDisposeChrClut(target);
        }
        rcefTaskSetSeq(task, munch_target_end_motion_seq);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = target;
    }
}
