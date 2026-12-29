#include "shared/motion/motion_sequence.h"
#include "shared/battle/effect_types.h"
#include "common.h"
#include "ffx/chr_shade.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "particle_resources.h"
#include "scene_work.h"
#include "shared/battle/effect_api.h"


extern u8 g_spawn_sound_cmds[];
extern u8 g_arrival_sound_cmds[];
extern u8 g_impact_sound_cmds[];
extern P8Motion g_actor_motion_seq;

extern void rising_actor_spawn(void);
extern void rising_actor_emit_particles(void);

void rising_actor_main_task(P8Task *task)
{
    AngelSceneWork *work = g_scene_work;
    s32 state;

    switch (work->state) {
    case 0:
        {
            P8PObj *obj;

            rising_actor_spawn();
            effect_screen_fade_gray_start(&work->darken, 1.0f, 0.3f, 30, 0);
            obj = &work->particles[2];
            particle_mgr_start(g_particle_mgr, obj, 2, 0.035f, 0, 0, 0);
            MMI_COPY_VEC_A3(&obj->trans, &work->startPosition);
            obj->rot.v.y = work->yaw;
            obj->trans.v.y -= 70.0f;
            effect_sound_seq_init(&work->spawnSound, &g_effect_oef2_data, g_spawn_sound_cmds);
            obj->attachment = &work->spawnSound;

            particle_mgr_start(g_particle_mgr, &work->particles[0], 0, 0.03f, 125, 0, 0);
            MMI_COPY_VEC_A3(&work->particles[0].trans, &work->startPosition);
            work->particles[0].rot.v.y = work->yaw;
            work->particles[0].offset.v.z = -3.0f;
            work->particles[0].trans.v.y -= 1.5f;
            effect_sound_seq_init(&work->arrivalSound, &g_effect_oef2_data, g_arrival_sound_cmds);
            work->particles[0].attachment = &work->arrivalSound;

            obj = &work->particles[1];
            particle_mgr_start(g_particle_mgr, obj, 1, 0.5f, 189, 0, effect_apply_damage_all);
            effect_target_get_pos(0, &obj->trans, 0);
            obj->rot.v.y = work->yaw;
            obj->trans.v.y -= 1.0f;
            effect_sound_seq_init(&work->impactSound, &g_effect_oef2_data, g_impact_sound_cmds);
            obj->attachment = &work->impactSound;

            work->moveFrames = 80;
            work->moveDelay = 45;
            work->state = 1;
        }
        break;
    case 1:
        {
            s32 total = 80;
            work->alpha = ((total - work->moveFrames) << 7) / total;
            if (work->moveFrames > 0) {
                if (work->moveDelay > 0) {
                    work->moveDelay--;
                } else {
                    work->moveFrames--;
                    work->position.v.y = bezier_eval_cubic(work->startPosition.v.y, work->startPosition.v.y, work->startPosition.v.y - 5.0f, work->startPosition.v.y - 50.0f, (float)work->moveFrames / 80.0f);
                }
            } else {
                work->holdFrames = 70;
                work->state = 2;
            }
        }
        break;
    case 2:
        if (--work->holdFrames <= 0) {
            Ch_SetTransparent(effect_target_get_handle(1), 0.0f, 24);
            work->fadeFrames = 25;
            work->state = 3;
        }
        break;
    case 3:
        work->fadeFrames--;
        work->alpha = (work->fadeFrames << 7) / 25;
        if (work->fadeFrames <= 0) {
            effect_motion_seq_end(&g_actor_motion_seq, 0);
            Ch_Dispose(effect_target_get_handle(1));
            effect_chr_dispose_with_mgrp(12308);
            effect_screen_fade_gray_start(&work->brighten, 0.3f, 1.0f, 30, 10);
            work->done = 1;
            work->state = 4;
        }
        break;
    case 4:
        break;
    }

    state = work->state;
    if (state != 0 && state != 4) {
        rising_actor_emit_particles();
    }
    MMI_COPY_VEC_A3(&work->drawnPosition, &work->position);
    effect_motion_seq_update(&g_actor_motion_seq);
}
