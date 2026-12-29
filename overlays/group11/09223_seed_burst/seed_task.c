#include "common.h"
#include "scene.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern s32 g_miss_result_sent;
extern s32 g_hit_motion_kinds[];

void seed_burst_seed_task(EgoTaskCall *call) {
    u8 pad[0x30];
    SeedBurstSeed *seed = call->context;
    (void)pad;

    seed->elapsed += 1.0f / 30.0f;
    if (seed->elapsed >= 1.0f) {
        seed->state = 1;
    }
    switch (seed->state) {
        case 0:
            if (seed->elapsed < 0.02f) {
                break;
            }
            if (seed->isFinal != 0) {
#ifdef FFX_EFFECT_EARLY
                MsSetDamage(g_caster_id, -5, 0);
#else
                if (g_attack_missed == 0) {
                    MsSetDamage(g_caster_id, -5, 0);
                }
            } else if (g_attack_missed != 0) {
                if (g_miss_result_sent == 0) {
                    MsSetDamage(g_caster_id, -5, 0);
                    g_miss_result_sent++;
                }
#endif
            } else {
                MsDamageSetMotion(g_target_ids, g_hit_motion_kinds[MsRnd() & 1], 1);
            }
#ifndef FFX_EFFECT_EARLY
            if (g_attack_missed == 0)
#endif
            {
                ego_vec_init(&seed->hitPos, &g_scene_root);
                sceVu0CopyVector(&seed->hitPos.v.x, &seed->targetPos);
                ego_std_mat_init(
                    &seed->hitMat, &g_scene_root, &g_root_mat,
                    &seed->hitPos, &g_hit_effect_rot, &g_hit_effect_scale
                );
                ego_part_init(
                    &seed->hitPart, &g_effect_root, &seed->hitMat,
                    g_particle_cfg, &g_particle_heap_mgr, 0
                );
            }
            seed->velX *= -0.01f;
            seed->velZ *= -0.01f;
            seed->state = 1;
            /* fallthrough */
        case 1:
            ego_task_unlink(call->task);
            break;
    }
}
