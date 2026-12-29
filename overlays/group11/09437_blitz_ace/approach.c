#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

extern float effect_target_get_width(s32);

void blitz_ace_approach_target(void)
{
    BlitzAceWork *w = g_scene_work;
    float rot[4];
    float offset[4];
    P8Vec *approach = &w->approach;
    P8PObj *dust;
    float r;

    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = effect_target_get_width(0) + 35.0f;
    effect_target_get_pos(0, approach, 3);
    w->approach.f[1] = w->origin.f[1];
    vec3_add_rotated_offset(rot, approach, offset);
    copy_vec(&w->casterPosition, approach);

    dust = &w->particles[12];
    r = (op_random(0.2f) + 1.0f) * 0.0125f;
    particle_mgr_start(&g_particle_mgr, dust, 9, r, 0, 0, 0);
    copy_vec(&w->particles[12].trans, approach);
    dust->rot.f[1] = w->yaw;
    dust->offset.f[2] = -5.0f;

    dust = &w->particles[13];
    r = (op_random(0.2f) + 1.0f) * 0.0125f;
    particle_mgr_start(&g_particle_mgr, dust, 9, r, 5, 0, 0);
    copy_vec(&w->particles[13].trans, approach);
    dust->rot.f[1] = w->yaw;
    dust->offset.f[2] = -13.0f;
    dust->offset.f[0] = 5.0f;

    dust = &w->particles[14];
    r = (op_random(0.2f) + 1.0f) * 0.0125f;
    particle_mgr_start(&g_particle_mgr, dust, 9, r, 8, 0, 0);
    copy_vec(&w->particles[14].trans, approach);
    dust->rot.f[1] = w->yaw;
    dust->offset.f[2] = -17.0f;
    dust->offset.f[0] = -3.0f;
}
