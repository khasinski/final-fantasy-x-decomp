#include "common.h"
#include "shape_particle.h"
#include "vu0.h"

#include "ovl_vec.h"
#include "ovl_resident.h"
extern s32 g_dust_emit_frames_left;
extern u8 g_particle_mgr[];

extern void effect_target_get_bone_pos(s32, s32, void *, void *);
extern ShapeParticle *simple_particle_pool_alloc(void);
extern void **particle_mgr_get_shape_anim(void *, s32);
extern void shape_player_init(void *, void *);

void bash_charge_emit_dust_task(void)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    s32 i;

    if (g_dust_emit_frames_left <= 0) {
        return;
    }
    g_dust_emit_frames_left--;
    effect_target_get_bone_pos(-1, 6, 0, &v10);
    v10.y += 5.0f;
    v30.x = -800.0f;
    v30.y = 0.0f;
    v30.z = 0.0f;
    v30.w = 1.0f;
    effect_target_get_bone_pos(-1, 6, &v30, &v20);

    i = 0;
    do {
        ShapeParticle *s0 = simple_particle_pool_alloc();
        s32 sz;

        if (s0 == 0) {
            return;
        }
        if ((i & 1) == 0) {
            MMI_COPY_VEC_A3(&v00, &v10);
        } else {
            MMI_COPY_VEC_A3(&v00, &v20);
        }
        shape_player_init(s0, *particle_mgr_get_shape_anim(g_particle_mgr, 1));
        s0->position[0] = v00.x + op_random(5.0f);
        s0->position[1] = v00.y + op_random(5.0f);
        s0->position[2] = v00.z + op_random(5.0f);
        s0->position[3] = 1.0f;
        s0->velocity[0] = (frnd() - 1.5f) * 0.6f;
        s0->velocity[1] = (frnd() - 1.5f) * 0.8f - 0.38f;
        s0->velocity[2] = (frnd() - 1.5f) * 0.6f;
        s0->angle = op_random(3.1415927f);
        s0->scale = (op_random(1.0f) + 1.0f) * 0.03f;
        sz = (rand() % 16) + 16;
        s0->endColor.rgba[3] = 0;
        s0->life = sz;
        s0->colorDuration = sz;
        i++;
    } while (i < 8);

    i = 0;
    do {
        ShapeParticle *s0 = simple_particle_pool_alloc();
        s32 sz;

        if (s0 == 0) {
            return;
        }
        if ((i & 1) == 0) {
            MMI_COPY_VEC_A3(&v00, &v10);
        } else {
            MMI_COPY_VEC_A3(&v00, &v20);
        }
        shape_player_init(s0, *particle_mgr_get_shape_anim(g_particle_mgr, 0));
        s0->position[0] = v00.x + op_random(5.0f);
        s0->position[1] = v00.y + op_random(5.0f);
        s0->position[2] = v00.z + op_random(5.0f);
        s0->position[3] = 1.0f;
        s0->velocity[0] = (frnd() - 1.5f) * 0.6f;
        s0->velocity[1] = (frnd() - 1.5f) * 0.8f - 0.38f;
        s0->velocity[2] = (frnd() - 1.5f) * 0.6f;
        s0->angle = op_random(3.1415927f);
        s0->scale = (op_random(1.0f) + 1.0f) * 0.15f;
        sz = (rand() % 16) + 16;
        s0->startColor.rgba[3] = 64;
        s0->endColor.rgba[3] = 0;
        s0->startColor.rgba[1] = 160;
        s0->endColor.rgba[1] = 160;
        s0->life = sz;
        s0->colorDuration = sz;
        i++;
    } while (i < 2);
}
