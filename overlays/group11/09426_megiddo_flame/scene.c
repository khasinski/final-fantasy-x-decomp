/* Effect 09426 (Megiddo Flame): a ball grows at the caster, then flies in a curve to the first target. Red embers
 * trail behind it, and a flat sprite on the ground follows below it. The impact plays a sound, starts a burst at the
 * target and deals the damage. The steps are task callbacks of the resident rcef effect runtime. */
/* EE Battle-Effect Overlay: group 0x11, file 09426
 * Load base: 0x01B00000, .text: 0x01B00760..0x01B01738 (32 functions)
 */
#include "shared/script/rcef/rcef_overlay.h"
#include "shared/script/rcef/rcef_pose.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern int g_particle_prop_ops_tbl[];
extern u8 g_particle_heap_mgr[];
extern RcefObj *g_orb_obj;
extern RcefObj *g_shadow_obj;
extern int g_orb_charge_frame;
extern int g_ember_frames_left;
extern int g_orb_flight_frames;
extern float g_orb_start_pos[3];
extern float g_target_pos[4];
extern float g_orb_bone_offset[4];
extern float g_orb_velocity[4];
extern u8 g_effect_oef2_packet[];
extern s32 g_RcefMainCaster;

/* Motions of the caster (names by role) */
enum { MOTION_CAST = 184, MOTION_CHARGE = 185, MOTION_RECOVER = 186 };

/* Particles of table 0 */
enum { PAR_CASTER_SPARK, PAR_IMPACT, PAR_ORB, PAR_CHARGE_AURA };

/* The element of the caster in front of which the ball grows */
#define ORB_ELEMENT 41

#define VEC3_ADD(d, a, b) RC_VEC3_ADD(d, a, b)
#define VEC3_COPY(d, s) RC_VEC4_COPY(d, s)

void rcefGetChrElemPos(int chr, int bone, float offset[4], float pos[4]);
void rcefGetChrPosOpt(int chr, int point, float out[4]);
void rcVec3fMul(float *out, float *a, float *b);
float rcVec3fLength(Vec4 *v);
void rcVec3fNormalize(Vec4 *v);

void rcefTaskWaitAnimeEndSeq(W3Task *task);
void megiddo_flame_ready_seq(W3Task *task);
void megiddo_flame_cast_motion_seq(W3Task *task);
void megiddo_flame_charge_motion_seq(W3Task *task);
void megiddo_flame_charge_start_seq(W3Task *task);
void megiddo_flame_orb_start_seq(W3Task *task);
void megiddo_flame_orb_delay_seq(W3Task *task);
void megiddo_flame_orb_spawn_seq(W3Task *task);
void megiddo_flame_recover_motion_seq(W3Task *task);
void megiddo_flame_finish_seq(W3Task *task);
void megiddo_flame_task_end_seq(W3Task *task);
void megiddo_flame_caster_spark_seq(W3Task *task);
void megiddo_flame_orb_charge_seq(W3Task *task);
void megiddo_flame_orb_launch_seq(W3Task *task);
void megiddo_flame_orb_impact_seq(W3Task *task);
void megiddo_flame_follow_orb_pos_seq(W3Task *task);
void megiddo_flame_ember_emitter_seq(W3Task *task);
void megiddo_flame_impact_hit_seq(W3Task *task);
void megiddo_flame_orb_flare_seq(W3Task *task);
void megiddo_flame_orb_ember_seq(W3Task *task);
void megiddo_flame_charge_aura_seq(W3Task *task);
void megiddo_flame_shadow_init_seq(W3Task *task);
void megiddo_flame_shadow_track_seq(W3Task *task);

void megiddo_flame_init_seq(W3Task *task)
{
    g_orb_obj = g_shadow_obj = 0;
    rcefTaskSetSeq(task, megiddo_flame_ready_seq);
    rcefTaskCallSeq(task, rcefTaskWaitCueIdleSeq);
}

void megiddo_flame_ready_seq(W3Task *task)
{
    rcefEffectReady(0);
    rcefTaskSetSeq(task, megiddo_flame_charge_start_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMotionLevelSeq);
}

void megiddo_flame_cast_motion_seq(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, MOTION_CAST);
    rcefTaskSetSeq(task, megiddo_flame_charge_motion_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void megiddo_flame_charge_motion_seq(W3Task *task)
{
    rcefSetMotion(g_RcefMainCaster, MOTION_CHARGE);
    rcefTaskSetSeq(task, megiddo_flame_charge_start_seq);
}

void megiddo_flame_charge_start_seq(W3Task *task)
{
    rcefPlaySe(0);
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_charge_aura_seq);
    rcefTaskSetSeq(task, megiddo_flame_orb_start_seq);
    rcefTaskWait(task, 35);
}

void megiddo_flame_orb_start_seq(W3Task *task)
{
    rcefTaskSetSeq(task, megiddo_flame_orb_delay_seq);
}

void megiddo_flame_orb_delay_seq(W3Task *task)
{
    g_orb_charge_frame = 0;
    g_ember_frames_left = g_orb_flight_frames;
    rcefTaskSetSeq(task, megiddo_flame_orb_spawn_seq);
    rcefTaskWait(task, 8);
}

void megiddo_flame_orb_spawn_seq(W3Task *task)
{
    g_orb_obj = rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_orb_charge_seq);
    rcefTaskSetSeq(task, megiddo_flame_recover_motion_seq);
    rcefTaskWait(task, 20);
}

void megiddo_flame_recover_motion_seq(W3Task *task)
{
    int caster = g_RcefMainCaster;

    rcefSetMotion(caster, MOTION_RECOVER);
    rcefTaskSetSeq(task, megiddo_flame_finish_seq);
    rcefTaskCallSeq(task, rcefTaskWaitMotionSeq);
    task->frame[task->sp].count = caster;
}

void megiddo_flame_finish_seq(W3Task *task)
{
    rcefResetCasterMotion();
    rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitOnlyTaskSeq);
}

void megiddo_flame_task_end_seq(W3Task *task)
{
    task->flags |= RCEF_TASK_END;
}

void megiddo_flame_caster_spark_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, ORB_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    obj->pos[2] = 0;
    obj->pos[3] = 0;
    obj->scale[3] = 0;
    obj->pos[1] = obj->pos[0] = 2.5f;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.02f;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_CASTER_SPARK);
    rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void megiddo_flame_orb_charge_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int target;
    int frame;
    float scale;
    float *offset = g_orb_bone_offset;
    int caster;

    caster = g_RcefMainCtx.caster;
    g_orb_bone_offset[0] = 2.5f;
    offset[1] = 2.5f;
    target = g_RcefMainCtx.targets[0];
    offset[2] = 0;
    offset[3] = 0;
    rcefGetChrElemPos(caster, ORB_ELEMENT, offset, g_orb_start_pos);
    scale = 0.03f;
    if (g_orb_charge_frame == 0) {
        rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_ORB);
    }
    frame = ++g_orb_charge_frame;
    if (frame < 50) {
        if (frame < 25) {
            scale = (float)frame * scale / 25.0f;
        }
    } else {
        int flightFrames;

        rcefGetChrPosOpt(target, 2, g_target_pos);
        VEC3_SUB(g_orb_velocity, g_target_pos, g_orb_start_pos);
        flightFrames = (int)(rcVec3fLength((Vec4 *)g_orb_velocity) * 0.125f);
        g_orb_flight_frames = flightFrames;
        g_ember_frames_left = flightFrames;
        VEC3_SCALE(g_orb_velocity, g_orb_velocity, 1.0f / (float)flightFrames);
        g_shadow_obj = rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_shadow_init_seq);
        rcefTaskSetSeqCont(task, megiddo_flame_orb_launch_seq);
    }
    obj->pos[0] = g_orb_start_pos[0];
    obj->pos[1] = g_orb_start_pos[1];
    obj->pos[2] = g_orb_start_pos[2];
    obj->scale[2] = obj->scale[1] = obj->scale[0] = scale;
    obj->pos[3] = 0.0f;
    obj->scale[3] = 0;
}

void megiddo_flame_orb_launch_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float direction[4];
    float up[4];
    float accel[4];
    float halfFrames;
    float accel_x;
    float accel_y;
    float accel_z;

    VEC3_COPY(direction, g_orb_velocity);
    rcVec3fNormalize((Vec4 *)direction);
    up[1] = -1.0f;
    up[0] = 0;
    up[2] = 0;
    up[3] = 0;
    rcVec3fMul(accel, direction, up);
    VEC3_SCALE(accel, accel, 0.2f);
    accel_x = accel[0];
    accel_y = accel[1];
    accel_z = accel[2];
    halfFrames = (float)(g_orb_flight_frames / 2 + 1);
    g_orb_velocity[0] += -accel_x * halfFrames;
    g_orb_velocity[1] += -accel_y * halfFrames;
    g_orb_velocity[2] += -accel_z * halfFrames;
    obj->pos[0] = g_orb_start_pos[0];
    obj->pos[1] = g_orb_start_pos[1];
    obj->pos[2] = g_orb_start_pos[2];
    obj->pos[3] = 0.0f;
    obj->vel[0] = g_orb_velocity[0];
    obj->vel[1] = g_orb_velocity[1];
    obj->vel[2] = g_orb_velocity[2];
    obj->vel[3] = 0;
    obj->acc[3] = 0.0f;
    obj->scale[3] = 0;
    obj->acc[0] = accel_x;
    obj->acc[1] = accel_y;
    obj->acc[2] = accel_z;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.03f;
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_ember_emitter_seq);
    g_shadow_obj->pos[0] = g_orb_start_pos[0];
    g_shadow_obj->pos[1] = -0.1f;
    g_shadow_obj->pos[2] = g_orb_start_pos[2];
    g_shadow_obj->pos[3] = 0.0f;
    rcefTaskSetSeq(task, megiddo_flame_orb_impact_seq);
    rcefTaskWait(task, g_orb_flight_frames);
}

void megiddo_flame_orb_impact_seq(W3Task *task)
{
    rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_impact_hit_seq);
    task->flags |= RCEF_TASK_END;
}

void megiddo_flame_follow_orb_pos_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float pos[4];
    int frame = task->frame[task->sp].count;

    frame++;

    if (frame >= g_orb_flight_frames) {
        task->flags |= RCEF_TASK_END;
    } else {
        VEC3_COPY(pos, obj->pos);
        g_shadow_obj->pos[0] = pos[0];
        task->frame[task->sp].count = frame;
        g_shadow_obj->pos[1] = pos[1];
        g_shadow_obj->pos[2] = pos[2];
        g_shadow_obj->pos[3] = 0.0f;
    }
}

void megiddo_flame_ember_emitter_seq(W3Task *task)
{
    if (--g_ember_frames_left >= 0) {
        int i;

        for (i = 0; i < 6; i++) {
            rcefMainCreateTask(&g_RcefMainCtx, megiddo_flame_orb_ember_seq);
        }
    } else {
        rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    }
}

void megiddo_flame_impact_hit_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    int target = g_RcefMainCtx.targets[0];

    rcefPlaySe(1);
    rcefObjAttachChrOpt(obj, g_RcefMainCtx.targets[0], 6);
    rcefObjSetMode(obj, RCEF_OBJ_WORLD_AXES);
    rcef_obj_set_scale(obj, 0.075f);
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_IMPACT);
    rcefSetDamage(target, 0);
    rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void megiddo_flame_orb_flare_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float angle;
    float orbPos[4];
    float scale;

    angle = RCEF_RANDOM() * 360.0f;
    scale = RCEF_RANDOM() * 0.1f + 0.1f;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    VEC3_COPY(orbPos, g_orb_obj->pos);
    obj->rot[2] = angle;
    obj->pos[3] = 0;
    obj->rot[0] = 0;
    obj->rot[1] = 0;
    obj->rot[3] = 0;
    obj->scale[3] = 0;
    obj->rgba_vel[0] = 0;
    obj->rgba_vel[1] = 0;
    obj->rgba_vel[2] = 0;
    obj->pos[0] = orbPos[0];
    obj->pos[1] = orbPos[1];
    obj->pos[2] = orbPos[2];
    obj->scale[2] = obj->scale[1] = obj->scale[0] = scale;
    obj->rgba_vel[3] = -0.09f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
    rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitAnimeEndSeq);
}

void megiddo_flame_orb_ember_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float scale;
    float orbPos[4];
    float velocity[4];
    float range;
    float halfRange;

    scale = RCEF_RANDOM() * 0.005f + 0.005f;
    range = 1.2f;
    halfRange = 0.6f;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    VEC3_COPY(orbPos, g_orb_obj->pos);
    rcef_obj_set_pos(obj, orbPos[0], orbPos[1], orbPos[2]);
    VEC3_COPY(velocity, g_orb_obj->vel);
    OVL_VEC3_SCALE_INPLACE_NR(velocity, -0.2f);
    velocity[0] += RCEF_RANDOM() * range - halfRange;
    velocity[1] += RCEF_RANDOM() * range - halfRange;
    velocity[2] += RCEF_RANDOM() * range - halfRange;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = scale;
    obj->vel[3] = 0;
    obj->scale[3] = 0;
    obj->rgba_vel[0] = 0;
    obj->rgba_vel[1] = 0;
    obj->rgba_vel[2] = 0;
    obj->vel[0] = velocity[0];
    obj->vel[1] = velocity[1];
    obj->vel[2] = velocity[2];
    obj->rgba[0] = 1.0f;
    obj->rgba[1] = 0.2f;
    obj->rgba[2] = 0.2f;
    obj->rgba[3] = 1.0f;
    obj->rgba_vel[3] = -0.09f;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 1);
    rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitAnimeEndSeq);
}

void megiddo_flame_charge_aura_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcefObjAttachChr(obj, g_RcefMainCtx.caster, ORB_ELEMENT);
    rcefObjSetMode(obj, RCEF_OBJ_FOLLOW);
    obj->pos[2] = 0;
    obj->pos[3] = 0;
    obj->scale[3] = 0;
    obj->pos[1] = obj->pos[0] = 2.5f;
    obj->scale[2] = obj->scale[1] = obj->scale[0] = 0.04f;
    rcefMainKickPar(&g_RcefMainCtx, obj, 0, PAR_CHARGE_AURA);
    rcefTaskSetSeq(task, megiddo_flame_task_end_seq);
    rcefTaskCallSeq(task, rcefTaskWaitParEndSeq);
}

void megiddo_flame_shadow_init_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;

    rcef_obj_set_scale(obj, 3.0f);
    rcef_obj_set_rot(obj, 90.0f, 0, 0);
    obj->rgba[1] = obj->rgba[0] = 1.0f;
    obj->rgba[2] = 1.0f;
    obj->rgba[3] = 0.4f;
    rcefObjSetupDraw(&g_RcefMainCtx, obj, 2);
    *(u8 *)&obj->draw.draw.request.alphaBlend = 72; /* low byte only */
    rcefTaskSetSeq(task, megiddo_flame_shadow_track_seq);
}

void megiddo_flame_shadow_track_seq(W3Task *task)
{
    RcefObj *obj = (RcefObj *)task;
    float orbPos[4];
    int frame = task->frame[task->sp].count;

    frame++;

    if (frame >= g_orb_flight_frames) {
        task->flags |= RCEF_TASK_END;
    } else {
        VEC3_COPY(orbPos, g_orb_obj->pos);
        task->frame[task->sp].count = frame;
        obj->pos[0] = orbPos[0];
        obj->pos[1] = -0.1f;
        obj->pos[2] = orbPos[2];
        obj->pos[3] = 0.0f;
    }
}

#define RCEF_FIRST_SEQ megiddo_flame_init_seq
#include "shared/script/rcef/rcef_callbacks.inc.c"
