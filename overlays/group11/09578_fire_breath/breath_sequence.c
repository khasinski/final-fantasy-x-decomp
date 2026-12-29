/* Effect 09578 (Fire Breath): the whole scene, a chain of steps run by the rcef task system. The caster plays its
 * motions while a stream of smoke and ember sprites flies from its joint 0x48 to the target. With several targets it
 * fires at one after the other, 15 frames apart. When a stream arrives, the hit particle starts on that target and
 * the damage is applied. */
/* EE Battle-Effect Overlay: group 0x11, file 09578
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B01200 (27 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;
extern s32 g_RcefMainTargetCount;

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

#define VEC3_SCALE_L(d, a, ki) \
    OVL_VEC3_SCALE_L(d, a, ki)

float rcVec3fLength(Vec4 *v);
void rcefGetChrElemPos(int chr, int bone, float *in_off, float *out_pos);
void rcefGetChrPosOpt(int chr_id, int idx, float *out);
void rcefSetChrDirTarget(int chr, int rampFrames, int holdFrames);

void fire_breath_enemy_seq_ready_branch(W3Task *task);
void fire_breath_seq_inhale_motion_wait(W3Task *task);
void fire_breath_seq_exhale_motion(W3Task *task);
void fire_breath_seq_launch_flame(W3Task *task);
void fire_breath_seq_next_target_15f(W3Task *task);
void fire_breath_seq_single_inhale_wait(W3Task *task);
void fire_breath_seq_single_launch_end(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void fire_breath_bone48_flare_par_task(W3Task *task);
void fire_breath_bone48_stream_par_task(W3Task *task);
void fire_breath_stream_trail_tick(W3Task *task);
void fire_breath_smoke_puff_anime_task(W3Task *task);
void fire_breath_fade_out_12f(W3Task *task);
void fire_breath_ember_puff_anime_task(W3Task *task);
void fire_breath_fade_out_6f(W3Task *task);
void fire_breath_target_impact_par_task(W3Task *task);

void fire_breath_enemy_seq_init_wait_cue(W3Task *task)
{
    g_target_index = 0;
    rcefTaskSetSeq(task, fire_breath_enemy_seq_ready_branch);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void fire_breath_enemy_seq_ready_branch(W3Task *task)
{
    rcefEffectReady(0);
    if (g_RcefMainTargetCount >= 2) {
        rcefTaskSetSeq(task, fire_breath_seq_inhale_motion_wait);
        rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
    } else {
        rcefTaskSetSeq(task, fire_breath_seq_single_inhale_wait);
        rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
    }
}

void fire_breath_seq_inhale_motion_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xC0);
    rcefTaskSetSeq(task, fire_breath_seq_exhale_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void fire_breath_seq_exhale_motion(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, 0xC1);
    rcefTaskSetSeqCont(task, fire_breath_seq_launch_flame);
}

void fire_breath_seq_launch_flame(W3Task *task)
{
    W3Task *r;

    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_bone48_flare_par_task);
    r = RcefStartTask(&g_RcefMainCtx, fire_breath_bone48_stream_par_task);
    r->frame[r->sp].count = g_target_index;
    rcefTaskSetSeqCont(task, fire_breath_seq_next_target_15f);
}

void fire_breath_seq_next_target_15f(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    if (++g_target_index < g_RcefMainCtx.target_count) {
        rcefTaskSetSeq(task, fire_breath_seq_launch_flame);
        rcefTaskWait(task, 15);
    } else {
        rcefSetMotion(caster, 0xC2);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = caster;
    }
}

void fire_breath_seq_single_inhale_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, 0xC0);
    rcefTaskSetSeq(task, fire_breath_seq_single_launch_end);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void fire_breath_seq_single_launch_end(W3Task *task)
{
    W3Task *r;
    int caster = g_RcefMainCtx.caster;

    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_bone48_flare_par_task);
    r = RcefStartTask(&g_RcefMainCtx, fire_breath_bone48_stream_par_task);
    r->frame[r->sp].count = g_target_index;
    rcefSetMotion(caster, 0xC2);
    rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void rcef_seq_reset_caster_motion(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, rcef_seq_task_finish);
}

void rcef_seq_task_finish(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void fire_breath_bone48_flare_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, 0x48);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_scale(obj, 0.55f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 0);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void fire_breath_bone48_stream_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float a[4];
    float b[4];
    float c[4];
    float d[4];
    int n;
    float k;
    int caster = g_RcefMainCtx.caster;
    int idx;
    int target;
    float z = 0;

    d[2] = z;
    d[1] = z;
    d[0] = z;
    idx = task->frame[task->sp].count;
    target = g_RcefMainCtx.targets[idx];
    rcefGetChrElemPos(caster, 0x48, d, a);
    rcefGetChrPosOpt(target, 6, b);
    VEC3_SUB(c, b, a);
    n = (int)(rcVec3fLength((Vec4 *)c) / 6.0f);
    k = 1.0f / (float)n;
    VEC3_SCALE(c, c, k);
    obj->pos[0] = a[0];
    obj->pos[1] = a[1];
    obj->pos[2] = a[2];
    obj->pos[3] = z;
    obj->vel[0] = c[0];
    obj->vel[1] = c[1];
    obj->vel[2] = c[2];
    obj->vel[3] = 0;
    rcef_obj_set_scale(obj, 0.17f);
    task->frame[task->sp].arg1 = n;
    rcefPlaySe(0);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 1);
    rcefTaskSetSeq(task, fire_breath_stream_trail_tick);
}

#define SHARED_FN fire_breath_stream_trail_tick
#define SHARED_S1 fire_breath_smoke_puff_anime_task
#define SHARED_S2 fire_breath_ember_puff_anime_task
#define SHARED_S3 fire_breath_target_impact_par_task
#include "shared/fire_breath_stream_trail.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
#undef SHARED_S3

#define SHARED_FN fire_breath_smoke_puff_anime_task
#define SHARED_S1 fire_breath_fade_out_12f
#include "shared/fire_breath_smoke_puff.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void fire_breath_fade_out_12f(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    obj->rgba_vel[0] = 0;
    obj->rgba_vel[1] = 0;
    obj->rgba_vel[2] = 0;
    obj->rgba_vel[3] = -0.08f;
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, 12);
}

#define SHARED_FN fire_breath_ember_puff_anime_task
#define SHARED_S1 fire_breath_fade_out_6f
#include "shared/fire_breath_ember_puff.inc.c"
#undef SHARED_FN
#undef SHARED_S1

void fire_breath_fade_out_6f(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    obj->rgba_vel[0] = 0;
    obj->rgba_vel[1] = 0;
    obj->rgba_vel[2] = 0;
    obj->rgba_vel[3] = -0.16f;
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskWait(task, 6);
}

void fire_breath_target_impact_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int target = g_RcefMainCtx.targets[task->frame[task->sp].count];

    rcefSetDamage(target, 0);
    rcefObjAttachChrOpt(obj, target, 6);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0, 0, -4.0f);
    rcef_obj_set_scale(obj, 0.3f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, 2);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ fire_breath_enemy_seq_init_wait_cue
#include "shared/script/rcef/rcef_callbacks.inc.c"
