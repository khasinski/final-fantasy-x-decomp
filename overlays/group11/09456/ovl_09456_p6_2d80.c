#include "fury_scene.h"
#include "ovl_resident.h"

extern void ego_multi_hit_strike_start(FuryHit *hit, EgoChr *target, float volume);   /* the last parameter is guessed */

void ovl_09456_p6_2d80(EgoTaskCall *call) {
    FuryScene *scene = call->context;
    EgoTgts *targets = &g_target_group;
    ModelLight *light = &g_bg_light;
    int i;
    int dummy;

    switch (scene->state) {
    case 0:
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        ego_bg_val_init(light, &g_effect_root);
        light->factors[3] = 0.5f;
        light->factors[2] = 0.5f;
        light->factors[1] = 0.5f;
        light->factors[0] = 0.5f;
        light->color[2] = 0.5f;
        light->color[1] = 0.5f;
        light->color[0] = 0.5f;
        ego_bg_val_start_fade(light, 0, 0.1f);
        scene->state = 10;
    case 10:
        scene->total = 0;
        for (i = 0; i < targets->count; i++) {
            int n = MsGetDamageInfo(g_caster_id, targets->chrs[i].id, &dummy, &dummy, &dummy);
            scene->counts[i] = n;
            scene->total += n;
        }
        {
            float total = (float)scene->total;
            for (i = 0; i < targets->count; i++) {
                scene->chances[i] = (float)scene->counts[i] / total;
            }
        }
        for (i = 0; i < 6; i++) {
            FuryHit *hit = &scene->hits[i];
            hit->state = FURY_HIT_FREE;
        }
        scene->timer = 0;
        scene->state += 1;
    case 11:
        if (scene->timer-- > 0) {
            break;
        }
        i = scene->total % 5;
        if (scene->hits[i].state != FURY_HIT_FREE) {
            break;
        }
        {
            float r = frnd() - 0.99f;
            for (dummy = 0; dummy < targets->count - 1; dummy++) {
                if (r < scene->chances[dummy]) break;
                r -= scene->chances[dummy];
            }
            ego_multi_hit_strike_start(&scene->hits[i], &targets->chrs[dummy],
                        (frnd() - 0.99f) * 0.4f + 0.8f);
            scene->total -= 1;
            if (scene->total == 0) {
                MsEffectSetMotion(g_caster_id, 106);
                scene->frame = 0;
                scene->state += 1;
                break;
            }
            scene->counts[dummy] -= 1;
            scene->timer = 20;
            for (i = 0; i < targets->count; i++) {
                scene->chances[i] = (float)scene->counts[i] / (float)scene->total;
            }
        }
        break;
    case 12:
        if (scene->frame < 40) {
            break;
        }
        light->factors[3] = 1.0f;
        light->factors[2] = 1.0f;
        light->factors[1] = 1.0f;
        light->factors[0] = 1.0f;
        light->color[2] = 1.0f;
        light->color[1] = 1.0f;
        light->color[0] = 1.0f;
        ego_bg_val_start_fade_with_threshold(light, 0, 0.05f, 1.0f);
        scene->state = 10000;
        break;
    case 10000:
        if (MsEffectCheckMotion(g_caster_id) != 0) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(call->task);
        }
        break;
    }
    scene->frame += 1;
}
