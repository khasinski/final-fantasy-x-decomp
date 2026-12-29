#include "hit_emitter.h"
#include "shared/particle/shape_particle.h"
#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "resources.h"


void mana_beam_hit_sparks_task(P8Task *task)
{
    Vec4 v00;
    Vec4 v10;
    Vec4 v20;
    Vec4 v30;
    ManaBeamHitEmitter *p = (ManaBeamHitEmitter *)task->arg.work;
    ShapeParticle *s0;

    p->framesLeft--;
    if (p->framesLeft <= 0) {
        effect_task_free(task);
        return;
    }

    effect_target_get_pos(p->targetIndex, &v00, 1);
    v10.x = 0.0f;
    v10.y = effect_target_get_yaw(-1);
    v10.z = 0.0f;
    v10.w = 0.0f;
    v30.x = 0.0f;
    v30.y = 0.0f;
    v30.z = 2.0f;
    v30.w = 1.0f;
    vec3_add_rotated_offset(&v10, &v00, &v30);

    v20.x = v20.y = v20.z = 0.0f;
    v20.w = 1.0f;
    v30.x = 0.0f;
    v30.y = 0.0f;
    v30.z = -0.2f;
    v30.w = 1.0f;
    vec3_add_rotated_offset(&v10, &v20, &v30);

    s0 = simple_particle_pool_alloc();
    if (s0 != 0) {
        shape_player_init(&s0->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        s0->position[0] = v00.x + op_random(3.0f);
        s0->position[1] = v00.y + op_random(6.0f);
        s0->position[2] = v00.z + op_random(3.0f);
        s0->position[3] = 1.0f;
        s0->velocity[0] = v20.x * (op_random_p(0.5f) + 1.0f);
        s0->velocity[1] = op_random(0.1f);
        s0->velocity[2] = v20.z * (op_random_p(0.5f) + 1.0f);
        s0->angle = op_random(6.2831855f);
        {
            float sz = (op_random_p(1.0f) + 1.0f) * 0.12f;
            s0->colorDuration = 0;
            s0->life = -1;
            s0->scale = sz;
        }
    }
}
