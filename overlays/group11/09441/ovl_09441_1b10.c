#include "scene.h"
#include "vu0.h"

float angle_unwrap_signed(float a0, float a1);
void effect_target_set_yaw(int a0, float a1);
void effect_target_get_bone_pos(int a0, int a1, int a2, void *a3);

void tornado_turn_step(void)
{
    SceneWork_09441 *work = g_scene;
    float endYaw;
    float t;
    float ang;

    if (work->turnFrames > 0) {
        work->turnFrames -= 1;
    }
    endYaw = angle_unwrap_signed(work->initialYaw, work->targetYaw);
    t = (float)work->turnFrames * 0.0625f;
    ang = endYaw * (1.0f - t) + work->initialYaw * t;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    effect_target_set_yaw(-1, ang);
}

void tornado_vortex_follow_tick(P8PObj *pobj)
{
    float bone_pos[4];
    float rot[4];
    float offset[4];
    SceneWork_09441 *v = g_scene;

    if (pobj->frame < 0xC0) {
        effect_target_get_bone_pos(-1, 1, 0, bone_pos);
        pobj->trans.v.x = bone_pos[0];
        pobj->trans.v.z = bone_pos[2];
    } else {
        rot[0] = 0.0f;
        rot[1] = v->targetYaw;
        rot[2] = 0.0f;
        rot[3] = 0.0f;
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = -1.5f;
        offset[3] = 1.0f;
        vec3_add_rotated_offset(rot, pobj->trans.f, offset);
    }
}

void tornado_vortex_start(void)
{
    SceneWork_09441 *work = g_scene;

    particle_mgr_start(&g_particle_mgr, &work->objects[0], 0.04f, 0, 0, 0, 0);
    {
        float *dst = work->objects[0].trans.f;
        float *src = work->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    work->objects[0].on_tick = tornado_vortex_follow_tick;
    work->objects[0].rot.v.y = work->targetYaw;
    work->objects[0].trans.v.y -= 0.5f;
    effect_screen_fade_gray_start(&work->effects[0], 0x28, 0, 1.0f, 0.5f);
}
