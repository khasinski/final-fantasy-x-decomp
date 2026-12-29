#include "common.h"
#include "shared/particle/shape_particle.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "shared/battle/effect_api.h"
extern s32 g_dust_emit_frames_left;
extern u8 g_particle_mgr[];


void bash_charge_emit_dust_task(P8Task *task)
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
        ShapeParticle *particle = simple_particle_pool_alloc();
        s32 sz;

        if (particle == 0) {
            return;
        }
        if ((i & 1) == 0) {
            MMI_COPY_VEC_A3(&v00, &v10);
        } else {
            MMI_COPY_VEC_A3(&v00, &v20);
        }
        shape_player_init(particle, *particle_mgr_get_shape_anim(g_particle_mgr, 1));
        particle->position[0] = v00.x + op_random(5.0f);
        particle->position[1] = v00.y + op_random(5.0f);
        particle->position[2] = v00.z + op_random(5.0f);
        particle->position[3] = 1.0f;
        particle->velocity[0] = (frnd() - 1.5f) * 0.6f;
        particle->velocity[1] = (frnd() - 1.5f) * 0.8f - 0.38f;
        particle->velocity[2] = (frnd() - 1.5f) * 0.6f;
        particle->angle = op_random(3.1415927f);
        particle->scale = (op_random(1.0f) + 1.0f) * 0.03f;
        sz = (rand() % 16) + 16;
        particle->endColor.rgba[3] = 0;
        particle->life = sz;
        particle->colorDuration = sz;
        i++;
    } while (i < 8);

    i = 0;
    do {
        ShapeParticle *particle = simple_particle_pool_alloc();
        s32 sz;

        if (particle == 0) {
            return;
        }
        if ((i & 1) == 0) {
            MMI_COPY_VEC_A3(&v00, &v10);
        } else {
            MMI_COPY_VEC_A3(&v00, &v20);
        }
        shape_player_init(particle, *particle_mgr_get_shape_anim(g_particle_mgr, 0));
        particle->position[0] = v00.x + op_random(5.0f);
        particle->position[1] = v00.y + op_random(5.0f);
        particle->position[2] = v00.z + op_random(5.0f);
        particle->position[3] = 1.0f;
        particle->velocity[0] = (frnd() - 1.5f) * 0.6f;
        particle->velocity[1] = (frnd() - 1.5f) * 0.8f - 0.38f;
        particle->velocity[2] = (frnd() - 1.5f) * 0.6f;
        particle->angle = op_random(3.1415927f);
        particle->scale = (op_random(1.0f) + 1.0f) * 0.15f;
        sz = (rand() % 16) + 16;
        particle->startColor.rgba[3] = 64;
        particle->endColor.rgba[3] = 0;
        particle->startColor.rgba[1] = 160;
        particle->endColor.rgba[1] = 160;
        particle->life = sz;
        particle->colorDuration = sz;
        i++;
    } while (i < 2);
}
