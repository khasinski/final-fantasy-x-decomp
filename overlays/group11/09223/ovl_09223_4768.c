#include "scene.h"
#include "ovl_resident.h"
#include "externs.h"

extern void seed_burst_seed_start(void *, void *, void *, s32);

void seed_burst_volley_task(EgoTaskCall *a0) {
    float vec[4];
    EgoTask *p2;
    SeedBurstVolley *s0 = (SeedBurstVolley *)a0->context;

    s0->elapsed += 1.0f / 30.0f;
    if (s0->elapsed >= s0->nextFireTime) {
        ego_part_init(&s0->muzzleParts[s0->firedCount], (EgoNode *)g_effect_root, &s0->mat, (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 1);

        sceVu0CopyVector(vec, &s0->targetPos);
        vec[0] += (frnd() - 1.0f) * 4.0f - 2.0f;
        vec[1] += (frnd() - 1.0f) * 4.0f - 2.0f;
        vec[2] += (frnd() - 1.0f) * 4.0f - 2.0f;
        seed_burst_seed_start(s0->seeds[s0->firedCount], &s0->pos.v, vec, s0->firedCount >= 7);
        if (++s0->firedCount >= 8) {
            p2 = a0->task;
            EgoListItm_unlink(&p2);
        }
        s0->nextFireTime += 0.2f;
    }
}
