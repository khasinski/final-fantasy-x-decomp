#include "scene.h"
#include "vu0.h"

float angle_unwrap_signed(float a0, float a1);
void effect_target_set_yaw(int a0, float a1);
void effect_target_get_bone_pos(int a0, int a1, int a2, void *a3);

void tornado_turn_step(void)
{
    SceneWork_09441 *s0 = D_01B093A8;
    float f0;
    float t;
    float ang;

    if (s0->turnFrames > 0) {
        s0->turnFrames -= 1;
    }
    f0 = angle_unwrap_signed(s0->initialYaw, s0->targetYaw);
    t = (float)s0->turnFrames * 0.0625f;
    ang = f0 * (1.0f - t) + s0->initialYaw * t;
    if (ang > 3.1415927f) {
        ang -= 6.2831855f;
    } else if (ang < -3.1415927f) {
        ang += 6.2831855f;
    }
    effect_target_set_yaw(-1, ang);
}

void tornado_vortex_follow_tick(P8PObj *a0)
{
    float v0[4];
    float v1[4];
    float v2[4];
    SceneWork_09441 *v = D_01B093A8;

    if (a0->frame < 0xC0) {
        effect_target_get_bone_pos(-1, 1, 0, v0);
        a0->trans.v.x = v0[0];
        a0->trans.v.z = v0[2];
    } else {
        v1[0] = 0.0f;
        v1[1] = v->targetYaw;
        v1[2] = 0.0f;
        v1[3] = 0.0f;
        v2[0] = 0.0f;
        v2[1] = 0.0f;
        v2[2] = -1.5f;
        v2[3] = 1.0f;
        vec3_add_rotated_offset(v1, a0->trans.f, v2);
    }
}

void tornado_vortex_start(void)
{
    SceneWork_09441 *s0 = D_01B093A8;

    particle_mgr_start(&D_01B092E0, &s0->objects[0], 0.04f, 0, 0, 0, 0);
    {
        float *dst = s0->objects[0].trans.f;
        float *src = s0->origin;
        MMI_COPY_VEC_A3(dst, src);
    }
    s0->objects[0].on_tick = tornado_vortex_follow_tick;
    s0->objects[0].rot.v.y = s0->targetYaw;
    s0->objects[0].trans.v.y -= 0.5f;
    effect_screen_fade_gray_start(&s0->effects[0], 0x28, 0, 1.0f, 0.5f);
}
