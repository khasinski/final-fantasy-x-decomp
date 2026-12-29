#include "attack_objects.h"
#include "shared/battle/resident_api.h"
#include "scene_resources.h"

extern int g_caster_id;
extern u8 g_target_ids;

void razzia_target_hit_task(EgoTaskCall *call)
{
    RazziaTargetHit *o = call->context;
    EgoFloat4 color;

retry:
    switch (o->state) {
    case 0:
        o->timer = 35;
        o->state++;
        break;
    case 1:
        if (o->timer <= 0) {
            ego_se_init(&o->sound, &g_scene_root, &g_root_mat, &o->position, g_effect_oef2, 1);
            ego_se_start(&o->sound, 0);

            if (o->targetFlying != 0) {
                ego_part_init(&o->hit, &g_effect_root, &o->transform, g_particle_cfg, &g_particle_heap_mgr, 2);
                ego_part_init(&o->groundHit, &g_effect_root, &o->groundTransform, g_particle_cfg, &g_particle_heap_mgr, 7);

                color.w = 1.0f - (o->position.v.y - o->groundPosition.v.y) / -65.0f;
                if (color.w < 0.0f) {
                    color.w = 0.0f;
                }
                o->groundHit.particle.scale[3] = color.w * 4096.0f;
            } else {
                ego_part_init(&o->hit, &g_effect_root, &o->transform, g_particle_cfg, &g_particle_heap_mgr, 1);
            }
            MsSetDamage(g_caster_id, g_target_ids, 0);
            o->state++;
        }
        break;
    case 2:
        if ((o->hit.flags & 4) && (o->targetFlying == 0 || (o->groundHit.flags & 4))) {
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
