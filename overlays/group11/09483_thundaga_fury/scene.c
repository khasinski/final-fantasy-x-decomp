/* Effect 09483 (Thundaga Fury): scene task that strikes once for every hit of the command. It darkens the map, then
 * starts a lightning burst about every 29 frames at a target picked at random, weighted by the hits that target still
 * has to take. Each burst applies the damage of its hit. After the last one the caster plays its end motion and the
 * light returns. The burst itself is the one of Rolling Thunder, in families/elemental_magic/lightning_gem_burst_start.c and families/elemental_magic/lightning_gem_burst.c. */
/* Thundaga Fury: the director shares the hits out among the targets and starts them one after another. */
#include "shared/particle/burst_work.h"
#include "shared/ego/objects.h"
#include "shared/ego/character/tgts.h"
#include "shared/battle/resident_api.h"

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float share[8];             /* 0x1C of the remaining hits, for each target */
    int timer;                  /* 0x3C frames until the next hit */
    int frame;                  /* 0x40 */
    int total;                  /* 0x44 hits that are left */
    int hits[10];               /* 0x48 the same for each target */
    MultiHitBurst bursts[6];    /* 0x70 */
} ThundagaFuryScene;

extern EgoTgts g_target_group;
extern ModelLight g_bg_light;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern int g_effect_id;
extern int g_caster_id;

extern void rolling_thunder_burst_start(MultiHitBurst *, EgoChr *, float);

void thundaga_fury_scene_task(EgoTaskCall *call)
{
    ThundagaFuryScene *scene = call->context;
    EgoTgts *targets = &g_target_group;
    ModelLight *light = &g_bg_light;
    int i;
    int dummy;                  /* also the number of the chosen target */

    switch (scene->state) {
    case 0:
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        ego_bg_val_init(light, &g_effect_root);
        light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = 0.3f;
        light->color[0] = light->color[1] = light->color[2] = 0.3f;
        ego_bg_val_start_fade(light, 0, 0.1f);
        scene->state = 10;
        /* fallthrough */
    case 10:
        scene->total = 0;
        for (i = 0; i < targets->count; i++) {
            int n = MsGetDamageInfo(g_caster_id, targets->chrs[i].id, &dummy, &dummy, &dummy);
            scene->hits[i] = n;
            scene->total += n;
        }
        {
            float total = (float)scene->total;
            for (i = 0; i < targets->count; i++) {
                scene->share[i] = (float)scene->hits[i] / total;
            }
        }
        for (i = 0; i < 6; i++) {
            scene->bursts[i].state = 255;
        }
        scene->timer = 0;
        scene->state++;
        /* fallthrough */
    case 11:
        if (scene->timer-- > 0) {
            break;
        }
        i = scene->total % 5;
        if (scene->bursts[i].state != 255) {
            break;
        }
        {
            float r = frnd() - 0.99f;
            for (dummy = 0; dummy < targets->count - 1; dummy++) {
                if (r < scene->share[dummy]) break; /* braces here change the registers of the loop */
                r -= scene->share[dummy];
            }
            rolling_thunder_burst_start(&scene->bursts[i], &targets->chrs[dummy], (frnd() - 0.99f) * 0.4f + 0.8f);
            scene->total--;
            if (scene->total == 0) {
#ifdef FFX_EFFECT_JP
                MsEffectSetMotion(g_caster_id, 114);
#else
                MsEffectPlayEndMotion(g_effect_id);
#endif
                scene->frame = 0;
                scene->state++;
                break;
            }
            scene->hits[dummy]--;
            scene->timer = 28;
            for (i = 0; i < targets->count; i++) {
                scene->share[i] = (float)scene->hits[i] / (float)scene->total;
            }
        }
        break;
    case 12:
        if (scene->frame < 60) {
            break;
        }
        light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = 1.0f;
        light->color[0] = light->color[1] = light->color[2] = 1.0f;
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
    scene->frame++;
}
