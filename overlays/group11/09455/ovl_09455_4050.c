/* 09455: Fira Fury, scene task. The hits are the bursts of Heat Blaster. */
#include "../09726/multi_hit_burst.h"
#include "ego_objects.h"
#include "ego_tgts.h"
#include "ovl_resident.h"

enum { BURST_FREE = 255 };      /* MultiHitBurst.state */

typedef struct {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float shares[8];            /* 0x1C; part of the remaining hits that belongs to each target */
    int delay;                  /* 0x3C; frames until the next hit */
    int frame;                  /* 0x40 */
    int hitsLeft;               /* 0x44; of all targets */
    int targetHitsLeft[8];      /* 0x48 */
    u8 pad68[8];
    MultiHitBurst bursts[6];    /* 0x070 */
} FiraFuryScene;

extern EgoTgts g_target_group;
extern ModelLight g_bg_light;
extern int g_effect_id;
extern int g_caster_id;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;

extern void heat_blaster_burst_start(MultiHitBurst *burst, EgoChr *target, float size);
extern void MsEffectEndMotion(int, int);

void fira_fury_scene_task(EgoTaskCall *call)
{
    int tmp;
    FiraFuryScene *scene;
    EgoTgts *targets;
    ModelLight *light;
    int i;
    int hits;
    float rnd;
    float total;

    scene = call->context;
    targets = &g_target_group;
    light = &g_bg_light;
    switch (scene->state) {
    case 0:
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        ego_bg_val_init(light, &g_effect_root);
        light->factors[0] = light->factors[1] = light->factors[2] = light->factors[3] = 0.5f;
        light->color[0] = light->color[1] = light->color[2] = 0.5f;
        ego_bg_val_start_fade(light, 0, 0.1f);
        scene->state = 10;
        /* fallthrough */
    case 10:
        scene->hitsLeft = 0;
        for (i = 0; i < targets->count; i++) {
            hits = MsGetDamageInfo(g_caster_id, targets->chrs[i].id, &tmp, &tmp, &tmp);
            scene->targetHitsLeft[i] = hits;
            scene->hitsLeft += hits;
        }
        total = (float)scene->hitsLeft;
        for (i = 0; i < targets->count; i++) {
            scene->shares[i] = (float)scene->targetHitsLeft[i] / total;
        }
        for (i = 0; i < 6; i++) {
            scene->bursts[i].state = BURST_FREE;
        }
        scene->delay = 0;
        scene->state++;
        /* fallthrough */
    case 11:
        if (scene->delay-- <= 0) {
            i = scene->hitsLeft % 5;
            if (scene->bursts[i].state == BURST_FREE) {
                rnd = frnd() - 0.99f;
                for (tmp = 0; tmp < targets->count - 1 && !(rnd < scene->shares[tmp]); tmp++) {
                    rnd -= scene->shares[tmp];
                }
                heat_blaster_burst_start(&scene->bursts[i], &targets->chrs[tmp], (frnd() - 0.99f) * 0.4f + 0.8f);
                if (--scene->hitsLeft == 0) {
                    MsEffectSetMotion(g_caster_id, 0x6A);
                    scene->frame = 0;
                    scene->state++;
                } else {
                    scene->targetHitsLeft[tmp]--;
                    scene->delay = 22;
                    for (i = 0; i < targets->count; i++) {
                        scene->shares[i] = (float)scene->targetHitsLeft[i] / (float)scene->hitsLeft;
                    }
                }
            }
        }
        break;
    case 12:
        if (scene->frame >= 40) {
            light->color[0] = light->color[1] = light->color[2] = light->factors[0] = light->factors[1] = light->factors[2] =
                light->factors[3] = 1.0f;
            ego_bg_val_start_fade_with_threshold(light, 0, 0.05f, 1.0f);
            scene->state = 10000;
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(g_caster_id)) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(call->task);
        }
        break;
    }
    scene->frame++;
}
