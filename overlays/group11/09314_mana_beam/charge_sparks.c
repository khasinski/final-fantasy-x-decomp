#include "shared/battle/effect_types.h"
#include "shared/particle/shape_particle.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "resources.h"


void mana_beam_charge_sparks_task(P8Task *task)
{
    Vec4 center;
    Vec4 offset;
    Vec4 rotation;
    s32 i;

    task->arg.value--;
    if (task->arg.value <= 0) {
        effect_task_free(task);
        return;
    }

    effect_target_get_pos(-1, &center, 3);
    center.y -= 1.0f;
    rotation.x = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (i = 0; i < 6; i++) {
        ShapeParticle *particle = simple_particle_pool_alloc();
        if (particle == 0) {
            return;
        }
        shape_player_init(particle, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        MMI_COPY_VEC_A3(&particle->position, &center);
        rotation.y = op_random(6.2831855f);
        offset.z = op_random(10.0f) + 20.0f;
        vec3_add_rotated_offset(&rotation, &particle->position, &offset);
        particle->velocity[0] = 0.0f;
        particle->velocity[1] = 0.0f;
        particle->velocity[2] = 0.0f;
        particle->angle = op_random(6.2831855f);
        {
            float sz = (op_random_p(0.5f) + 1.0f) * 0.3f;
            particle->life = -1;
            particle->colorDuration = 0;
            particle->scale = sz;
            particle->endColor.rgba[3] = 16;
        }
    }
}
