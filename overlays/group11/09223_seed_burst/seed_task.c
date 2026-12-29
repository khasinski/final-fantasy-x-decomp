#include "common.h"
#include "scene.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern s32 g_miss_result_sent;
extern s32 g_hit_motion_kinds[];

void seed_burst_seed_task(EgoTaskCall *a0) {
    u8 pad[0x30];
    SeedBurstSeed *s4 = a0->context;
    (void)pad;

    s4->elapsed += 1.0f / 30.0f;
    if (s4->elapsed >= 1.0f) {
        s4->state = 1;
    }
    switch (s4->state) {
        case 0:
            if (s4->elapsed < 0.02f) {
                break;
            }
            if (s4->isFinal != 0) {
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
                ego_vec_init(&s4->hitPos, &g_scene_root);
                sceVu0CopyVector(&s4->hitPos.v.x, &s4->targetPos);
                ego_std_mat_init(
                    &s4->hitMat, &g_scene_root, &g_root_mat,
                    &s4->hitPos, &g_hit_effect_rot, &g_hit_effect_scale
                );
                ego_part_init(
                    &s4->hitPart, &g_effect_root, &s4->hitMat,
                    g_particle_cfg, &g_particle_heap_mgr, 0
                );
            }
            s4->velX *= -0.01f;
            s4->velZ *= -0.01f;
            s4->state = 1;
            /* fallthrough */
        case 1:
            ego_task_unlink(a0->task);
            break;
    }
}
