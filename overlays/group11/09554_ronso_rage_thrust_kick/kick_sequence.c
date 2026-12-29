/* Effect 09554 (Thrust Kick): whole scene as steps of the resident RCEF task system. The caster approaches the first
 * target, kicks and moves back, with three particle effects in front of the caster. If the damage data gives the
 * target the Eject status, the target turns over while it rises and then flies away from the caster; otherwise it
 * only plays a damage motion. Both ways apply the damage. 09356 belongs to another command of that name. */
/* EE Battle-Effect Overlay: group 0x11, file 09554
 * Load base: 0x01B00000, .text: 0x01B005F8..0x01B01410 (27 functions)
 *
 * Thrust Kick. The sequence tasks (_seq_) move the caster: run up, kick (motion 200), jump back (201), land (202). Three tasks
 * (_par0_ to _par2_) start the particles of the kick. A target with the status "eject" turns and flies out of the battle, any
 * other one only staggers.
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern int rcefGetChrElemNo(int, int);

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
/* The target, moved by hand while it is hit. */
extern int g_target_motion_frame;
extern u8 g_target_base_mtx[];
extern float g_target_offset[4];
extern float g_target_velocity[4];
extern float g_target_accel[4];
extern int g_target_ejected;
extern float g_target_scale[3];
extern Chr *g_target_chr;
extern int g_skip_caster_move;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)

#define VEC3_SCALEF(d, a, kf, tmp) \
    OVL_VEC3_SCALE_F(d, a, kf, tmp)

int MsGetDamageStatus(int eff_id, int chr_id, u32 *o0, u32 *o1, u32 *o2, u32 *o3, u32 *o4, u32 *o5);
void MsEffectSetCameraBuf(u32 index, int value);
void rcefPlaySe(int se_id);
void rcefSetVibrate(int id, int stream);
void rcefSetMove(int chr_id, int mode, int to, int frames, int d0, int d1, float speed, float offset, float scale, float z, float accel);
void rcefSetMotion(int chr_id, int motion_id);
float rcefGetChrDir(int chr_id);
float rcefLerp(int mode, float start, float end, float t);
void rcefBlurStart(int mode, int intensity, int duration);
void rcefSetChrBaseMatrix(s32 id, float *src, float *dst);
void rcefResetChrBaseMatrix(int chr_id);
void rcefCalcChrElemRotMatrix(int chr_id, int elem, void *out, float *in);
void rcefColorFade(unsigned char r0, unsigned char g0, unsigned char b0, unsigned char alpha0, unsigned char r1, unsigned char g1, unsigned char b1, unsigned char alpha1, int frames);
void MsDamageSetMotion(int chr_id, int kind, int arg);

void rcef_seq_ready0_wait_motion(W3Task *task);
void thrust_kick_kimahri_seq_approach_kick(W3Task *task);
void thrust_kick_kimahri_seq_impact_burst(W3Task *task);
void thrust_kick_seq_wait_kick_motion(W3Task *task);
void thrust_kick_kimahri_seq_retreat_201(W3Task *task);
void thrust_kick_kimahri_seq_land_202(W3Task *task);
void rcef_seq_reset_caster_wait_sound(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void thrust_kick_kimahri_par0_task(W3Task *task);
void thrust_kick_kimahri_par1_task(W3Task *task);
void thrust_kick_kimahri_par2_delay23(W3Task *task);
void thrust_kick_kick_par2_wait(W3Task *task);
void thrust_kick_eject_setup_delay18(W3Task *task);
void thrust_kick_eject_spin_phase1(W3Task *task);
void thrust_kick_eject_spin_phase2(W3Task *task);
void thrust_kick_stagger_setup_delay18(W3Task *task);
void thrust_kick_stagger_step_task(W3Task *task);

void thrust_kick_kimahri_seq_init_wait_cue(W3Task *task)
{
    int status;
    int ejected;
    int target;

    g_target_motion_frame = 0;
    g_target_offset[0] = g_target_offset[1] = g_target_offset[2] = g_target_offset[3] = 0;
    g_target_velocity[0] = g_target_velocity[1] = g_target_velocity[2] = g_target_velocity[3] = 0;
    g_target_accel[0] = g_target_accel[1] = g_target_accel[2] = g_target_accel[3] = 0;
    target = g_RcefMainCtx.targets[0];
    MsGetDamageStatus(g_RcefMainCtx.eff_id, target, 0, 0, &status, 0, 0, 0);
    ejected = (status >> BTL_ST2_EJECT) & 1;
    g_target_ejected = ejected;
    MsEffectSetCameraBuf(0, ejected);
    g_target_chr = rcefGetChrHandle(target);
    Ch_GetScale(g_target_chr, &g_target_scale[0], &g_target_scale[1], &g_target_scale[2]);
    rcefPlayStream(1, 0);
    g_skip_caster_move = MsGetBattleScene() == 0x02050000;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, thrust_kick_kimahri_seq_approach_kick);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void thrust_kick_kimahri_seq_approach_kick(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    rcefPlaySe(0);
    rcefSetVibrate(0, 0);
    if (g_target_ejected) {
        rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_eject_setup_delay18);
    } else {
        rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_stagger_setup_delay18);
    }
    if (!g_skip_caster_move) {
        float z = 0;
        rcefSetMove(caster, 2, 0, 20, 32, 32, z, 15.0f, z, z, z);
    }
    rcefSetMotion(caster, 200);
    rcefTaskSetSeq(task, thrust_kick_kimahri_seq_impact_burst);
    rcefTaskWait(task, 19);
}

void thrust_kick_kimahri_seq_impact_burst(W3Task *task)
{
    rcefSetVibrate(0, 1);
    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_kimahri_par0_task);
    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_kimahri_par1_task);
    rcefMainCreateTask(&g_RcefMainCtx, thrust_kick_kimahri_par2_delay23);
    rcefTaskSetSeq(task, thrust_kick_seq_wait_kick_motion);
    rcefTaskWait(task, 24);
}

void thrust_kick_seq_wait_kick_motion(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefTaskSetSeq(task, thrust_kick_kimahri_seq_retreat_201);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void thrust_kick_kimahri_seq_retreat_201(W3Task *task)
{
    int caster = g_RcefMainCaster;

    if (!g_skip_caster_move) {
        rcefSetMove(caster, 1, 0, 10, 32, 32, 0, 0, 1.0f, 0.4f, 0);
    }
    rcefSetMotion(caster, 201);
    rcefTaskSetSeq(task, thrust_kick_kimahri_seq_land_202);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void thrust_kick_kimahri_seq_land_202(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 202);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_wait_sound);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_wait_sound(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitSoundCueSeq);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void thrust_kick_kimahri_par0_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcef_obj_set_pos(obj, 0, 0, -30.0f);
    rcef_obj_set_rot(obj, 0, 180.0f, 0);
    rcef_obj_set_scale(obj, 0.1f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void thrust_kick_kimahri_par1_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCtx.caster, 0);
    rcef_obj_set_pos(obj, 0, -10.0f, -30.0f);
    rcef_obj_set_scale(obj, 0.1f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void thrust_kick_kimahri_par2_delay23(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChrOpt(obj, g_RcefMainCaster, 0);
    rcef_obj_set_pos(obj, 0, -12.0f, -30.0f);
    rcef_obj_set_scale(obj, 0.1f);
    rcefTaskSetSeq(task, thrust_kick_kick_par2_wait);
    rcefTaskWait(task, 23);
}

void thrust_kick_kick_par2_wait(W3Task *task)
{
    rcefMainKickPar(&g_RcefMainCtx, (RcefObj *)task, 0, 2);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void thrust_kick_eject_setup_delay18(W3Task *task)
{
    float y = g_target_scale[1];

    g_target_velocity[1] = y * -2.5f;
    g_target_accel[1] = y * 4.75f / 20.0f;
    rcefTaskSetSeq(task, thrust_kick_eject_spin_phase1);
    rcefTaskWait(task, 18);
}

#define SHARED_FN thrust_kick_eject_spin_phase1
#define SHARED_S1 g_target_motion_frame
#define SHARED_S2 g_target_base_mtx
#define SHARED_S3 g_target_offset
#define SHARED_S4 g_target_velocity
#define SHARED_S5 g_target_accel
#define SHARED_S6 g_target_scale
#define SHARED_S7 thrust_kick_eject_spin_phase2
#include "group11/09356_ykt_thrust_kick/thrust_kick_eject_spin.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3
#undef SHARED_S4
#undef SHARED_S5
#undef SHARED_S6
#undef SHARED_S7

void thrust_kick_eject_spin_phase2(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];
    int elem;
    float rotation[4];

    elem = rcefGetChrElemNo(target, 6);
    rotation[0] = 0;
    rotation[1] = rcefGetChrDir(target);
    rotation[2] = (float)g_target_motion_frame * 1.5707964f / 30.0f + 3.1415927f;
    rcefCalcChrElemRotMatrix(target, elem, g_target_base_mtx, rotation);
    VEC3_ADD(g_target_base_mtx + 48, g_target_base_mtx + 48, g_target_offset);
    VEC3_ADD(g_target_offset, g_target_offset, g_target_velocity);
    VEC3_ADD(g_target_velocity, g_target_velocity, g_target_accel);
    rcefSetChrBaseMatrix(target, (float *)g_target_base_mtx, 0);
    if (g_target_motion_frame == 5) {
        rcefColorFade(255, 255, 255, 64, 0, 0, 0, 0, 16);
    }
    g_target_motion_frame++;
    if (g_target_motion_frame >= 31) {
        rcefSetDamage(target, 0);
        rcefResetChrBaseMatrix(target);
        rcefTaskSetSeq(task, rcef_seq_task_finish);
    }
}

void thrust_kick_stagger_setup_delay18(W3Task *task)
{
    g_target_velocity[1] = g_target_accel[1] = 0;
    rcefTaskSetSeq(task, thrust_kick_stagger_step_task);
    rcefTaskWait(task, 18);
}

void thrust_kick_stagger_step_task(W3Task *task)
{
    int target = g_RcefMainCtx.targets[0];
    int elem;
    float rotation[4];
    float z;

    elem = rcefGetChrElemNo(target, 6);
    if (g_target_motion_frame == 0) {
        MsDamageSetMotion(target, 5, 1);
    }
    z = 0;
    rotation[0] = z;
    rotation[1] = rcefGetChrDir(target);
    rotation[2] = z;
    rcefCalcChrElemRotMatrix(target, elem, g_target_base_mtx, rotation);
    VEC3_ADD(g_target_base_mtx + 48, g_target_base_mtx + 48, g_target_offset);
    VEC3_ADD(g_target_offset, g_target_offset, g_target_velocity);
    VEC3_ADD(g_target_velocity, g_target_velocity, g_target_accel);
    rcefSetChrBaseMatrix(target, (float *)g_target_base_mtx, 0);
    g_target_motion_frame++;
    if (g_target_motion_frame >= 21) {
        rcefSetDamage(target, 0);
        rcefResetChrBaseMatrix(target);
        task->flags |= RCEF_TASK_END;
    }
}

#define RCEF_FIRST_SEQ thrust_kick_kimahri_seq_init_wait_cue
#include "shared/script/rcef/rcef_callbacks.inc.c"
