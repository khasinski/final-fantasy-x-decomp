#include "shared/motion/motion_sequence.h"
#include "shared/particle/animated/animated_particle_slot.h"
#include "vu0.h"

#include "shared/math/vector_types.h"
#include "shared/battle/resident_api.h"
#include "particle_resources.h"
#include "scene_work.h"
#include "shared/battle/effect_api.h"
#include "shared/math/effect_interpolation.h"


extern P8Targets g_targets;
extern P8Motion g_actor_motion_seq;
extern const P8MotCmd g_actor_motion_cmds[];


void rising_actor_spawn(void)
{
    AngelSceneWork *work = g_scene_work;
    P8Targets *targets = &g_targets;
    void *actor;
    float yaw;

    actor = effect_chr_alloc_with_mgrp(12308);
    targets->ids[1] = 32;
    targets->handles[32] = (sptr)actor;
    Ch_EnClip(actor, 0);
    {
        s32 count = targets->count;
        work->pitch = 0;
        targets->count = count + 1;
    }
    yaw = wrapped_angle(effect_target_get_yaw(0) + 3.1415927f);
    work->roll = 0;
    work->rotationW = 0;
    work->yaw = yaw;
    effect_target_get_pos(0, &work->startPosition, 0);
    work->startPosition.v.y -= 20.0f;
    MMI_COPY_VEC_A3(&work->position, &work->startPosition);
    work->position.v.y -= 50.0f;
    effect_target_set_org_mtx(1, work->actorMatrix);
    effect_target_make_scale_rot_mtx(1, work->actorMatrix, &work->pitch);
    effect_motion_seq_init_sys(1, &g_actor_motion_seq, g_actor_motion_cmds);
}

void rising_actor_emit_particles(void)
{
    AngelSceneWork *work = g_scene_work;
    AnimatedParticleSlot *particle = animated_particle_pool_alloc();

    if (particle != 0) {
        shape_player_init(&particle->animation, op_oef2_a_get(&g_effect_oef2_data, 9, 0));
        MMI_COPY_VEC_A3(&particle->pos, &work->position);
        particle->pos[0] += op_random(4.0f);
        particle->pos[1] += op_random(4.0f);
        particle->pos[2] += op_random(4.0f);
        particle->velocity[0] = op_random(0.001f);
        particle->velocity[1] = -op_random_p(0.001f);
        particle->velocity[2] = op_random(0.001f);
        particle->angle = 0.0f;
        particle->acceleration[0] = 0.0f;
        particle->acceleration[1] = op_random(0.005f) + (-0.01f);
        particle->acceleration[2] = 0.0f;
        particle->accelerationScale = 1.0f;
        {
            float scale = (op_random(0.3f) + 0.7f) * 0.01f;
            particle->scaleFrame = 0;
            particle->life = 24;
            particle->colorDuration = 24;
            particle->scaleFactor = 0.5f;
            particle->scaleDuration = 24;
            particle->endColor.rgba[3] = 0;
            particle->baseScale = scale;
        }
    }
}
