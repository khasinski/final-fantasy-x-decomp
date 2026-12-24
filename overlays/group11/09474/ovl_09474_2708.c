#include "vector_ops.h"
#include "yojimbo_scene.h"

void vec3_add_rotated_offset(void *a0, void *a1, void *a2);
void yojimbo_summon_get_staff_tip_pos(void *a0);

void yojimbo_summon_staff_burst_start(void)
{
    float v0[4];
    float v1[4];
    YojimboWork *w = g_scene;
    P8PObj *burst = &w->particles[6];
    P8Vec *tip;

    particle_mgr_start(&g_particle_mgr, burst, 6, 0, 0, 0, 0.0075f);
    tip = &w->particles[6].trans;
    copy_vec(tip, &w->origin);
    burst->rot.f[1] = w->yaw;
    v0[0] = 0.0f;
    v0[1] = w->yaw;
    v0[2] = 0.0f;
    v0[3] = 1.0f;
    v1[0] = -6.0f;
    v1[1] = -24.0f;
    v1[2] = 0.0f;
    v1[3] = 1.0f;
    vec3_add_rotated_offset(v0, tip, v1);
    yojimbo_summon_get_staff_tip_pos(tip);
}
