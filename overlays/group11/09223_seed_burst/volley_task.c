#include "scene.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern void seed_burst_seed_start(SeedBurstSeed *, void *, void *, s32);

void seed_burst_volley_task(EgoTaskCall *call) {
    float vec[4];
    SeedBurstVolley *volley = (SeedBurstVolley *)call->context;

    volley->elapsed += 1.0f / 30.0f;
    if (volley->elapsed >= volley->nextFireTime) {
        ego_part_init(&volley->muzzleParts[volley->firedCount], &g_effect_root, &volley->mat, g_particle_cfg, &g_particle_heap_mgr, 1);

        sceVu0CopyVector(vec, &volley->targetPos);
        vec[0] += (frnd() - 1.0f) * 4.0f - 2.0f;
        vec[1] += (frnd() - 1.0f) * 4.0f - 2.0f;
        vec[2] += (frnd() - 1.0f) * 4.0f - 2.0f;
        seed_burst_seed_start(&volley->seeds[volley->firedCount], &volley->pos.v, vec, volley->firedCount >= 7);
        if (++volley->firedCount >= 8) {
            ego_task_unlink(call->task);
        }
        volley->nextFireTime += 0.2f;
    }
}
