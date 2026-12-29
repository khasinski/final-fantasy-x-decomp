#include "attack_objects.h"
#include "scene_resources.h"

void razzia_slash_arc_task(EgoTaskCall *call)
{
    RazziaSlashArc *o = call->context;
    EgoFloat4 color;

retry:
    switch (o->state) {
    case 0:
        o->state = 1;
        /* fallthrough */
    case 1:
        if (o->timer <= 0) {
            if (o->targetFlying != 0) {
                ego_part_init(&o->arc, &g_effect_root, &o->span.base, g_particle_cfg, &g_particle_heap_mgr, 4);
                ego_part_init(&o->groundArc, &g_effect_root, &o->groundSpan.base, g_particle_cfg, &g_particle_heap_mgr, 6);
                ego_part_set_delay(&o->groundArc, 1);

                color.w = 1.0f - o->height / -30.0f;
                if (color.w < 0.0f) {
                    color.w = 0.0f;
                }
                o->groundArc.particle.scale[3] = color.w * 4096.0f;
            } else {
                ego_part_init(&o->arc, &g_effect_root, &o->span.base, g_particle_cfg, &g_particle_heap_mgr, 3);
            }
            o->state++;
            o->timer = o->delay + 30;
        }
        break;
    case 2:
        if (o->timer <= 0) {
            o->state = 3;
            color.x = 1.0f;
            color.y = 1.0f;
            color.z = 1.0f;
            color.w = 0.0f;
        }
        break;
    case 3:
        o->state = 10000;
        goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 10000:
        ego_task_unlink(call->task);
        o->state = 20000;
        break;
    }

    o->timer--;
}
