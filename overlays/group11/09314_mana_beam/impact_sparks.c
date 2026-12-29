#include "hit_emitter.h"
#include "shared/particle/shape_particle.h"
#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "resources.h"


void mana_beam_hit_sparks_task(P8Task *task)
{
    Vec4 position;
    Vec4 rotation;
    Vec4 velocity;
    Vec4 offset;
    ManaBeamHitEmitter *emitter = (ManaBeamHitEmitter *)task->arg.work;
    ShapeParticle *particle;

    emitter->framesLeft--;
    if (emitter->framesLeft <= 0) {
        effect_task_free(task);
        return;
    }

    effect_target_get_pos(emitter->targetIndex, &position, 1);
    rotation.x = 0.0f;
    rotation.y = effect_target_get_yaw(-1);
    rotation.z = 0.0f;
    rotation.w = 0.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 2.0f;
    offset.w = 1.0f;
    vec3_add_rotated_offset(&rotation, &position, &offset);

    velocity.x = velocity.y = velocity.z = 0.0f;
    velocity.w = 1.0f;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -0.2f;
    offset.w = 1.0f;
    vec3_add_rotated_offset(&rotation, &velocity, &offset);

    particle = simple_particle_pool_alloc();
    if (particle != 0) {
        shape_player_init(&particle->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 1));
        particle->position[0] = position.x + op_random(3.0f);
        particle->position[1] = position.y + op_random(6.0f);
        particle->position[2] = position.z + op_random(3.0f);
        particle->position[3] = 1.0f;
        particle->velocity[0] = velocity.x * (op_random_p(0.5f) + 1.0f);
        particle->velocity[1] = op_random(0.1f);
        particle->velocity[2] = velocity.z * (op_random_p(0.5f) + 1.0f);
        particle->angle = op_random(6.2831855f);
        {
            float sz = (op_random_p(1.0f) + 1.0f) * 0.12f;
            particle->colorDuration = 0;
            particle->life = -1;
            particle->scale = sz;
        }
    }
}
