#include "shared/battle/effect_types.h"
#include "shared/particle/shape_particle.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "resources.h"


void mana_beam_charge_sparks_task(P8Task *task)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    s32 i;

    task->arg.value--;
    if (task->arg.value <= 0) {
        effect_task_free(task);
        return;
    }

    effect_target_get_pos(-1, &v00, 3);
    v00.y -= 1.0f;
    v20.x = 0.0f;
    v20.z = 0.0f;
    v20.w = 0.0f;
    v10.x = 0.0f;
    v10.y = 0.0f;
    v10.w = 1.0f;

    for (i = 0; i < 6; i++) {
        ShapeParticle *s1 = simple_particle_pool_alloc();
        if (s1 == 0) {
            return;
        }
        shape_player_init(s1, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        MMI_COPY_VEC_A3(&s1->position, &v00);
        v20.y = op_random(6.2831855f);
        v10.z = op_random(10.0f) + 20.0f;
        vec3_add_rotated_offset(&v20, &s1->position, &v10);
        s1->velocity[0] = 0.0f;
        s1->velocity[1] = 0.0f;
        s1->velocity[2] = 0.0f;
        s1->angle = op_random(6.2831855f);
        {
            float sz = (op_random_p(0.5f) + 1.0f) * 0.3f;
            s1->life = -1;
            s1->colorDuration = 0;
            s1->scale = sz;
            s1->endColor.rgba[3] = 16;
        }
    }
}
