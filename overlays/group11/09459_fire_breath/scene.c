/* Effect 09459 (Fire Breath): the whole scene, a chain of tasks on the rcef system of the main program. The caster
 * breathes in and out, then a stream of fire flies from bone 11 of the caster to each target in turn, starting with
 * the last one of the target list, and leaves smoke and ember puffs behind. When a stream arrives, it plays the hit
 * sound, applies the damage to that target and starts the hit particles. */
/* EE Battle-Effect Overlay: group 0x11, file 09459
 * Load base: 0x01B00000, .text: 0x01B00490..0x01B011A8 (26 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

void rcefSetVibrate(int, int);

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[0x38];
extern int g_target_index;
extern u8 g_effect_oef2_packet[];

/* Motions of the caster (names by role) */
enum { MOTION_INHALE = 192, MOTION_EXHALE = 193, MOTION_RECOVER = 194 };

/* Particles of table 0 */
enum { PAR_MOUTH_FLARE, PAR_STREAM, PAR_IMPACT };

/* The mouth of the caster */
#define MOUTH_ELEMENT 11

#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

#define VEC3_SCALE_L(d, a, scale) \
    OVL_VEC3_SCALE_L(d, a, scale)

float rcVec3fLength(Vec4 *v);
int MsGetBattleScene(void);
void rcefGetChrPosOpt(int chr, int idx, float *out);
void rcefReverseList(void);
void rcefSetChrDirTarget2(int chr, int target, int rampFrames, int holdFrames);
void rcefSetChrDirTarget(int chr, int rampFrames, int holdFrames);
extern s32 g_RcefMainCaster;

void rcef_seq_ready0_wait_motion(W3Task *task);
void fire_breath_seq_inhale_motion_wait(W3Task *task);
void fire_breath_seq_exhale_motion(W3Task *task);
void fire_breath_seq_launch_flame(W3Task *task);
void fire_breath_seq_next_target_spread(W3Task *task);
void rcef_seq_reset_caster_motion(W3Task *task);
void rcef_seq_task_finish(W3Task *task);
void fire_breath_mouth_flare_par_task(W3Task *task);
void fire_breath_stream_par_task(W3Task *task);
void fire_breath_stream_trail_tick(W3Task *task);
void fire_breath_smoke_puff_anime_task(W3Task *task);
void fire_breath_fade_out_12f(W3Task *task);
void fire_breath_ember_puff_anime_task(W3Task *task);
void fire_breath_fade_out_6f(W3Task *task);
void fire_breath_target_impact_par_se1(W3Task *task);

void fire_breath_seq_init_wait_cue(W3Task *task)
{
    g_target_index = 0;
    rcefTaskSetSeq(task, rcef_seq_ready0_wait_motion);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
    rcefReverseList();
}

void rcef_seq_ready0_wait_motion(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, fire_breath_seq_inhale_motion_wait);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void fire_breath_seq_face_target(W3Task *task)
{
    rcefSetChrDirTarget2(g_RcefMainCtx.caster, g_RcefMainCtx.targets[g_target_index], 1, 2);
    rcefTaskSetSeq(task, fire_breath_seq_inhale_motion_wait);
    rcefTaskWait(task, 3);
}

void fire_breath_seq_inhale_motion_wait(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, MOTION_INHALE);
    rcefTaskSetSeq(task, fire_breath_seq_exhale_motion);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void fire_breath_seq_exhale_motion(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, MOTION_EXHALE);
    rcefTaskSetSeqCont(task, fire_breath_seq_launch_flame);
}

void fire_breath_seq_launch_flame(W3Task *task)
{
    W3Task *stream;

    rcefMainCreateTask(&g_RcefMainCtx, fire_breath_mouth_flare_par_task);
    stream = RcefStartTask(&g_RcefMainCtx, fire_breath_stream_par_task);
    stream->frame[stream->sp].count = g_target_index;
    rcefTaskSetSeqCont(task, fire_breath_seq_next_target_spread);
}

void fire_breath_seq_next_target_spread(W3Task *task)
{
    int caster = g_RcefMainCtx.caster;

    g_target_index++;
    if (g_target_index < g_RcefMainCtx.target_count) {
        int delay = 40 / (g_RcefMainCtx.target_count - 1);
        rcefTaskSetSeq(task, fire_breath_seq_launch_flame);
        rcefTaskWait(task, delay);
    } else {
        rcefSetMotion(caster, MOTION_RECOVER);
        rcefSetChrDirTarget(caster, 2, 4);
        rcefTaskSetSeq(task, rcef_seq_reset_caster_motion);
        rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
        task->frame[task->sp].count = caster;
    }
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

void fire_breath_mouth_flare_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, MOUTH_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0, -1.0f, -2.5f);
    rcef_obj_set_rot(obj, 0, 0, 0);
    rcef_obj_set_scale(obj, 0.55f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_MOUTH_FLARE);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void fire_breath_stream_par_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float start[4];
    float end[4];
    float velocity[4];
    int frames;
    float rate;
    int index;
    int target;
    float distance;

    index = task->frame[task->sp].count;
    target = g_RcefMainCtx.targets[index];
    rcefGetChrPos(g_RcefMainCtx.caster, MOUTH_ELEMENT, start);
    if (MsGetBattleScene() == 0x02380000 /* one single scene; which one is not known */) {
        rcefGetChrPosOpt(target, 0, end);
        VEC3_SUB(velocity, end, start);
        distance = rcVec3fLength((Vec4 *)velocity) * 0.4f;
    } else {
        rcefGetChrPosOpt(target, 6, end);
        VEC3_SUB(velocity, end, start);
        distance = rcVec3fLength((Vec4 *)velocity);
    }
    frames = (int)(distance / 6.0f);
    rate = 1.0f / (float)frames;
    VEC3_SCALE(velocity, velocity, rate);
    rcef_obj_set_pos(obj, start[0], start[1], start[2]);
    obj->vel[0] = velocity[0];
    obj->vel[1] = velocity[1];
    obj->vel[2] = velocity[2];
    obj->vel[3] = 0;
    rcef_obj_set_scale(obj, 0.17f);
    task->frame[task->sp].arg1 = frames;
    rcefPlaySe(0);
    rcefSetVibrate(0, 0);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_STREAM);
    rcefTaskSetSeq(task, fire_breath_stream_trail_tick);
}

void fire_breath_stream_trail_tick(W3Task *task)
{
    W3Task *child;

    task->frame[task->sp].arg1--;
    if (task->frame[task->sp].arg1 > 0) {
        child = RcefStartTask(&g_RcefMainCtx, fire_breath_smoke_puff_anime_task);
        child->frame[child->sp].count = (sptr)task;
        child = RcefStartTask(&g_RcefMainCtx, fire_breath_ember_puff_anime_task);
        child->frame[child->sp].count = (sptr)task;
        child = RcefStartTask(&g_RcefMainCtx, fire_breath_ember_puff_anime_task);
        child->frame[child->sp].count = (sptr)task;
    } else {
        child = RcefStartTask(&g_RcefMainCtx, fire_breath_target_impact_par_se1);
        child->frame[child->sp].count = task->frame[task->sp].count;
        task->flags |= RCEF_TASK_END;
    }
}

void fire_breath_smoke_puff_anime_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    RcefObj *stream = (RcefObj *)task->frame[task->sp].count;
    float pos[4];
    float velocity[4];
    float angle;
    float scale;
    float rise;
    float inherited;

    angle = RCEF_RANDOM() * 360.0f;
    scale = RCEF_RANDOM() * 0.15f + 0.15f;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    VEC3_COPY(pos, stream->pos);
    VEC3_COPY(velocity, stream->vel);
    inherited = 0.06f;
    VEC3_SCALE_L(velocity, velocity, inherited);
    rise = RCEF_RANDOM() * 0.1f + 0.1f;
    velocity[1] -= rise;
    obj->rot[2] = angle;
    obj->scale[0] = scale;
    obj->scale[1] = scale;
    obj->scale[2] = scale;
    obj->pos[3] = 0;
    obj->vel[3] = 0;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->scale_vel[3] = 0;
    obj->pos[0] = pos[0];
    obj->pos[1] = pos[1];
    obj->pos[2] = pos[2];
    obj->vel[0] = velocity[0];
    obj->vel[1] = velocity[1];
    obj->vel[2] = velocity[2];
    obj->scale_vel[0] = 0.008f;
    obj->scale_vel[1] = 0.008f;
    obj->scale_vel[2] = 0.008f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, fire_breath_fade_out_12f);
    rcefTaskWait(task, 20);
}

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

void fire_breath_ember_puff_anime_task(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    RcefObj *stream = (RcefObj *)task->frame[task->sp].count;
    float pos[4];
    float velocity[4];
    float angle;
    float scale;
    float inherited;

    angle = RCEF_RANDOM() * 360.0f;
    scale = RCEF_RANDOM() * 0.15f + 0.25f;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    VEC3_COPY(pos, stream->pos);
    VEC3_COPY(velocity, stream->vel);
    inherited = 0.1f;
    VEC3_SCALE(velocity, velocity, inherited);
    obj->rot[2] = angle;
    obj->pos[3] = 0;
    obj->vel[3] = 0;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->pos[0] = pos[0];
    obj->pos[1] = pos[1];
    obj->pos[2] = pos[2];
    obj->vel[0] = velocity[0];
    obj->vel[1] = velocity[1];
    obj->vel[2] = velocity[2];
    rcef_obj_set_scale(obj, scale);
    obj->rgba[0] = 1.42f;
    obj->rgba[1] = 1.11f;
    obj->rgba[2] = 0.8f;
    obj->rgba[3] = 1.0f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 1);
    rcefTaskSetSeq(task, fire_breath_fade_out_6f);
    rcefTaskWait(task, 10);
}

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

void fire_breath_target_impact_par_se1(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int target;

    rcefPlaySe(1);
    target = g_RcefMainCtx.targets[task->frame[task->sp].count];
    rcefSetDamage(target, 0);
    rcefObjAttachChrOpt(obj, target, 6);
    rcefObjSetMode(obj, RCEF_OBJ_CHR_YAW);
    rcef_obj_set_pos(obj, 0, 0, -4.0f);
    rcef_obj_set_scale(obj, 0.3f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_IMPACT);
    rcefTaskSetSeq(task, rcef_seq_task_finish);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

#define RCEF_FIRST_SEQ fire_breath_seq_init_wait_cue
#include "shared/script/rcef/rcef_callbacks.inc.c"
