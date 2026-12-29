#include "shared/math/vector_ops.h"
#include "shared/yojimbo_scene.h"

void vec3_add_rotated_offset(void *rotation, void *position, void *offset);
void yojimbo_summon_get_staff_tip_pos(void *out_pos);

void yojimbo_summon_staff_burst_start(void)
{
    float rot[4];
    float offset[4];
    YojimboWork *w = g_scene;
    P8PObj *burst = &w->particles[6];
    P8Vec *tip;

    particle_mgr_start(&g_particle_mgr, burst, 6, 0.0075f, 0, 0, 0);
    tip = &w->particles[6].trans;
    copy_vec(tip, &w->origin);
    burst->rot.f[1] = w->yaw;
    rot[0] = 0.0f;
    rot[1] = w->yaw;
    rot[2] = 0.0f;
    rot[3] = 1.0f;
    offset[0] = -6.0f;
    offset[1] = -24.0f;
    offset[2] = 0.0f;
    offset[3] = 1.0f;
    vec3_add_rotated_offset(rot, tip, offset);
    yojimbo_summon_get_staff_tip_pos(tip);
}
