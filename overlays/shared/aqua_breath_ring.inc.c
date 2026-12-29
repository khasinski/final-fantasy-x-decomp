/* A ring of water that flies from the mouth of the caster, for 09428, 09465 and 09579. The includer defines
 *   AQUA_BREATH_MOUTH_BONE, AQUA_BREATH_MOUTH_X   the bone and the offset of the mouth on it
 *   AQUA_BREATH_MOUTH_MIST, AQUA_BREATH_SWEEP_NEXT   where the sweep function is wanted too: the task of the mist at the
 *                                                    mouth and the function after the sweep */
#include "aqua_breath.h"
#include "shared/script/rcef/rcef_pose.h"
#include "shared/draw/vu0_overlay.h"

#define VEC3_ADD(d, a, b) \
    OVL_ADD_XYZ_NR(d, a, b)

extern float cosf(float);
extern float sinf(float);

void aqua_breath_ring_particle_spawn(RcefObj *obj, float angle, int index, int count)
{
    float offset[4];
    float pos[4];
    float vel[4];
    float ahead[4];
    float scale;
    float growth;

    if (index != 0) {
        angle += RCEF_RANDOM() * 0.34906584f - 0.17453292f;
    }
    vel[0] = -sinf(angle) * g_breath_distance;
    vel[1] = g_breath_height_delta;
    vel[2] = -cosf(angle) * g_breath_distance;
    VEC3_SCALE(vel, vel, 1.0f / (float)g_breath_travel_frames);
    offset[0] = AQUA_BREATH_MOUTH_X;
    offset[1] = 0.0f;
    offset[2] = 0.0f;
    offset[3] = 0.0f;
    rcefGetChrElemPos(g_RcefMainCtx.caster, AQUA_BREATH_MOUTH_BONE, offset, pos);
    angle = RCEF_RANDOM() * 360.0f;     /* of the picture, in degrees */
    scale = RCEF_RANDOM() * 0.2f + 0.14f;
    growth = scale * 1.5f;
    scale = scale * 0.5f;
    growth = (growth - scale) / (float)g_breath_travel_frames;
    VEC3_SCALE(ahead, vel, (float)index / (float)count);
    VEC3_ADD(pos, pos, ahead);
    vel[1] -= RCEF_RANDOM() * 15.0f / (float)g_breath_travel_frames;
    obj->flagsBC |= RCEF_OBJ_BILLBOARD;
    rcef_obj_set_pos(obj, pos[0], pos[1], pos[2]);
    obj->vel[0] = vel[0];
    obj->vel[1] = vel[1];
    obj->vel[2] = vel[2];
    obj->vel[3] = 0.0f;
    rcef_obj_set_rot(obj, 0.0f, 0.0f, angle);
    rcef_obj_set_scale(obj, scale);
    obj->scale_vel[0] = growth;
    obj->scale_vel[1] = growth;
    obj->scale_vel[2] = growth;
    obj->scale_vel[3] = 0;
    obj->rgba[0] = 0.7f;
    obj->rgba[1] = 1.1f;
    obj->rgba[2] = 1.0f;
    obj->rgba[3] = 0.4f;
    obj->task.frame[obj->task.sp].arg1 = index;
    rcefObjAnimeStart(&g_RcefMainCtx, obj, 0);
}

#ifdef AQUA_BREATH_SWEEP_NEXT
extern void AQUA_BREATH_MOUTH_MIST(W3Task *task);
extern void AQUA_BREATH_SWEEP_NEXT(W3Task *task);

void aqua_breath_ring_sweep_seq(W3Task *task)
{
    float pos[4];
    float vel[4];
    float angle;
    RcefObj *obj;
    int i;

    angle = rcefLerp(1, g_sweep_angles[2], g_sweep_angles[1], (float)g_breath_frame / 38.0f);
    if (g_breath_frame == 0) {
        rcefMainCreateTask(&g_RcefMainCtx, AQUA_BREATH_MOUTH_MIST);
    }
    obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
    aqua_breath_ring_particle_spawn(obj, angle, 0, 2);
    if ((g_breath_frame & 0xF) == 0) {
        RC_VEC4_COPY(pos, obj->pos);
        RC_VEC4_COPY(vel, obj->vel);
        obj = rcefMainCreateTask(&g_RcefMainCtx, rcef_kick_par_fade_in_task);
        obj->pos[0] = pos[0];
        obj->pos[1] = pos[1];
        obj->pos[2] = pos[2];
        obj->pos[3] = 0.0f;
        obj->vel[0] = vel[0];
        obj->vel[1] = vel[1];
        obj->vel[2] = vel[2];
        obj->vel[3] = 0.0f;
    }
    for (i = 1; i < 2; i++) {
        RcefObj *ring = rcefMainCreateTask(&g_RcefMainCtx, rcef_spark_trail_parent_task_thunk);
        aqua_breath_ring_particle_spawn(ring, angle, i, 2);
    }
    g_breath_frame++;
    if (g_breath_frame >= 38) {
        g_breath_frame = 0;
        rcefTaskSetSeq(task, AQUA_BREATH_SWEEP_NEXT);
    }
}
#endif
