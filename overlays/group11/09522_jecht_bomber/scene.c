/* Effect 09522 (Jecht Bomber): the scene task, run every tick by the Ego task queue. It dims the map and starts a
 * particle and a sound at the first target. For 45 ticks it waits, then brings the light back. Meanwhile the task in
 * hit.c moves that target: it trembles, rises by about half its height, trembles there and falls back; the
 * damage is applied when the fall begins. */
#include "scene.h"
#include "shared/battle/resident_api.h"

static __inline__ void light_set_target(ModelLight *light, float level)
{
    light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = level;
    light->color[0] = light->color[1] = light->color[2] = level;
}

void jecht_bomber_scene_task(EgoTaskCall *call)
{
    EgoFloat4 unused; /* DEBT(PADDING): never used; stack space of the original */
    EffectScene *w = call->context;

again:
    switch (w->state) {
    case 0:
        ego_chr_init(&w->character, &g_scene_root, g_caster_id, 0);
        ego_tgts_init(&w->targets, &g_scene_root, g_caster_id, 0, 0);
        ego_vec_init(&w->origin, &g_scene_root);
        ego_chr_get_optpos17_grounded(&w->targets.chrs[0], &w->origin.v, 1);
        w->origin.v.y -= 0.5f;
        w->origin.v.w = 1.0f;
        ego_ivec_init(&w->rotation, &g_scene_root);
        ego_chr_get_yaw16(&w->targets.chrs[0], &w->rotation.v);
        ego_vec_init(&w->scale, &g_scene_root);
        w->scale.v.x = 1.0f;
        w->scale.v.y = 1.0f;
        w->scale.v.z = 1.0f;
        w->scale.v.w = MsGetChrWidth(w->targets.chrs[0].id) * 0.1f * 0.7f;
        if (w->scale.v.w > 1.0f) {
            w->scale.v.w = 1.0f;
        }
        ego_std_mat_init(&w->target, &g_scene_root, &g_root_mat, &w->origin, &w->rotation, &w->scale);
        ego_part_init(&w->part, &g_effect_root, &w->target, g_particle_cfg, &g_particle_heap_mgr, 0);

        ego_bg_val_init(&g_bg_light, &g_effect_root);
        light_set_target(&g_bg_light, 0.5f);
        ego_bg_val_start_fade(&g_bg_light, 0, 0.03f);
        ego_se_init(&w->sound, &g_scene_root, &w->target, &g_root_pos, g_effect_oef2, 0);
        ego_se_start(&w->sound, 0);
        jecht_bomber_hit_start(&w->hit, &w->targets.chrs[0]);
        w->state = 20;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 20:
        w->timer = 45;
        w->state = 21;
        /* fallthrough */
    case 21:
        if (w->timer > 0) {
            break;
        }
        light_set_target(&g_bg_light, 1.0f);
        ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.03f, 1.0f);
        w->state = 10000;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */

    case 10000:
        ego_tgts_detach(&w->targets);
        ego_tgts_free(&w->targets);
        ego_chr_detach(&w->character);
        ego_chr_restore(&w->character);
        ego_task_unlink(call->task);
        break;
    }
    w->timer--;
    w->frame++;
}
