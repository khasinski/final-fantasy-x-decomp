#include "death_work.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern void ego_death_sprite_batch_task(EgoTaskCall *);

void ego_death_sprite_batch_start(DeathSprites *sprites, EgoChr *source) {
    EgoTask *task = &sprites->task;

    ego_task_init(task, ego_death_sprite_batch_task, sprites);
    ego_task_push_back(&g_task_tag, task);

    sprites->fading = 0;
    sprites->animation = op_oef2_a_get(g_effect_oef2, 9, 0);
    sprites->source = source;
    sprites->state = 0;
}

void ego_death_subpart_task(EgoTaskCall *call) {
    DeathSubpart *part = call->context;

    part->position.v.x = part->originX + (0.5f - (frnd() - 0.99f)) * 3.0f;
    part->position.v.z = part->originZ + (0.5f - (frnd() - 0.99f)) * 3.0f;

retry:
    switch (part->state) {
    case 0:
        part->timer = 30;
        part->state = 1;
        break;
    case 1:
        if (part->timer <= 0) {
            part->state = 20;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 20:
        part->fallAcceleration = 0.005f;
        part->fallSpeed = 0.05f;
        part->timer = 180;
        part->state = 21;
        /* fallthrough */
    case 21:
        if (part->timer <= 0) {
            ego_chr_set_transparent(part->source, 0.0f, 64);
            part->sprites.fading = 1;
            part->timer = 64;
            part->state++;
            /* fallthrough */
        } else {
            break;
        }
    case 22:
        if (part->timer <= 0) {
            part->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        ego_task_free(call->task);
        part->state = 20000;
        break;
    }
    part->timer--;
}
