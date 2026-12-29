/* Effect 09537 (Fire Fury): the scene task, run every frame by the Ego task queue. It deals the hits out to the
 * targets at random, weighted by the hits each one takes, and starts them one after the other. Every hit is a series
 * of four fire bursts around the target within half a second (burst.c); the third one applies the damage.
 * With the last hit the caster plays its end motion. */
#include "burst.h"
#include "shared/ego/character/tgts.h"
#include "shared/battle/resident_api.h"

/* Spreads the hits over the targets, each with the probability of its share of the hits that are left. */
typedef struct FireFuryScene {
    EgoTask task;
    u32 state;                  /* 0x18 */
    float shares[8];            /* 0x1C */
    int delay;                  /* 0x3C */
    int hitsLeft;               /* 0x40 */
    int hits[8];                /* 0x44 per target */
    FireFuryBurst bursts[6];    /* 0x70 */
} FireFuryScene;

extern struct Oef2Hdr *g_effect_oef2;
extern int g_effect_id;
extern EgoTaskTag g_task_tag;
extern EgoTgts g_target_group;

void fire_fury_burst_start(FireFuryBurst *burst, EgoChr *target, float size)
{
    ego_task_init(&burst->task, fire_fury_burst_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);
    ego_vec_init(&burst->center, &g_scene_root);
    ego_chr_get_optpos17(target, &burst->center.v);
    burst->center.v.w = 1.0f;
    ego_se_init(&burst->se, &g_scene_root, &g_root_mat, &burst->center, g_effect_oef2, 0);
    ego_se_start(&burst->se, 0);
    burst->size = size;
    burst->target = target;
    burst->time = 0.0f;
    burst->index = 0;
    burst->state = 0;
}

void fire_fury_scene_task(EgoTaskCall *call)
{
    FireFuryScene *scene = call->context;
    EgoTgts *targets = &g_target_group;
    int target;
    int i;
    float total;
    float pick;

    switch (scene->state) {
    case 0:
        ego_tgts_init(targets, &g_scene_root, g_effect_id, 0, 1);
        scene->state = 10;
        /* fallthrough */
    case 10:
        scene->hitsLeft = 0;
        for (i = 0; i < targets->count; i++) {
            scene->hits[i] = MsGetDamageInfo(g_caster_id, targets->chrs[i].id, &target, &target, &target);
            scene->hitsLeft += scene->hits[i];
        }
        total = scene->hitsLeft;
        for (i = 0; i < targets->count; i++) {
            scene->shares[i] = scene->hits[i] / total;
        }
        for (i = 0; i < 6; i++) {
            scene->bursts[i].state = 255;
        }
        scene->delay = 0;
        scene->state++;
        /* fallthrough */
    case 11:
        if (scene->delay-- <= 0) {
            i = scene->hitsLeft % 5;
            if (scene->bursts[i].state == 255) {
                pick = frnd() - 0.99f;
                for (target = 0; target < targets->count - 1 && !(pick < scene->shares[target]); target++) {
                    pick -= scene->shares[target];
                }
                fire_fury_burst_start(&scene->bursts[i], &targets->chrs[target], (frnd() - 0.99f) * 0.4f + 0.8f);
                if (--scene->hitsLeft == 0) {
                    MsEffectSetMotion(g_caster_id, 0x6A);
                    scene->state = 10000;
                } else {
                    scene->hits[target]--;
                    scene->delay = 20;
                    for (i = 0; i < targets->count; i++) {
                        scene->shares[i] = (float)scene->hits[i] / (float)scene->hitsLeft;
                    }
                }
            }
        }
        break;
    case 10000:
        if (MsEffectCheckMotion(g_caster_id)) {
            MsEffectEndMotion(g_caster_id, 0);
            ego_task_unlink(call->task);
        }
        break;
    }
}
