#include "attack_objects.h"
#include "scene_resources.h"

void razzia_slash_ring_task(EgoTaskCall *call)
{
    RazziaSlashRing *o = call->context;
    EgoFloat4 color; /* DEBT(PADDING): 16 bytes of the stack, nothing uses them */

retry:
    switch (o->state) {
    case 0:
        o->timer = 8;
        o->state++;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            ego_part_init(&o->particle, &g_effect_root, &o->transform, g_particle_cfg, &g_particle_heap_mgr, 5);
            o->state++;
        }
        break;
    case 2:
        if (o->particle.flags & 4) {
            o->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        ego_task_unlink(call->task);
        o->state = 20000;
        break;
    }

    o->timer--;
}
