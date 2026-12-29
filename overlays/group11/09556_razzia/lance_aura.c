#include "attack_objects.h"
#include "scene_resources.h"

void razzia_lance_aura_task(EgoTaskCall *call)
{
    RazziaLanceAura *o = call->context;
    EgoFloat4 color;

retry:
    switch (o->state) {
    case 0:
        o->timer = 12;
        o->state = 1;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            ego_part_init(&o->particle, &g_effect_root, &o->transform, g_particle_cfg, &g_particle_heap_mgr, 0);
            o->state++;
            o->timer = o->delay + 30;
        }
        break;
    case 2:
        if (o->timer <= 0) {
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            color.w = 0.0f;
            ego_part_start_color_fade(&o->particle, &color, 20);
            o->state++;
        }
        break;
    case 3:
        if (!(o->particle.flags & 1)) {
            o->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_part_free(&o->particle);
        ego_part_stop(&o->particle);
        ego_std_mat_detach(&o->transform);
        ego_std_mat_free(&o->transform);
        ego_vec_detach(&o->scale);
        ego_vec_free(&o->scale);
        ego_vec_detach(&o->position);
        ego_vec_free(&o->position);
        ego_ivec_detach(&o->rotation);
        ego_ivec_free(&o->rotation);
        ego_task_unlink(call->task);
        o->state = 20000;
        break;
    }

    o->timer--;
}
