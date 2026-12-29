#include "shared/ego/objects.h"

#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern s32 g_caster_id;
extern int ego_chr_is_flying(s32);

void thundaga_task(EgoTaskCall *call)
{
    ThundagaWork *w = (ThundagaWork *)call->context;
    float t;

    t = w->time + (1.0f / 30.0f);
    w->time = t;
    switch (w->state) {
    case 0:
        if (t >= w->hitTime) {
            ego_vec_init(&w->hitPos, &g_scene_root);

            sceVu0CopyVector(&w->hitPos.v, &w->strikePos.v);
            if (ego_chr_is_flying(g_target_ids) != 0) {
                w->hitPos.v.y += 20.0f;
            } else {
                w->hitPos.v.y += 4.0f;
            }

            ego_vec_init(&w->hitScale, &g_scene_root);
            w->hitScale.v.x = 1.0f;
            w->hitScale.v.y = 1.0f;
            w->hitScale.v.z = 1.0f;
            w->hitScale.v.w = 0.8f * 0.36f;
            ego_std_mat_init(&w->hitMat, &g_scene_root, &g_root_mat, &w->hitPos, &g_target_ang, &w->hitScale);

            ego_part_init(&w->hitPart, &g_effect_root, &w->hitMat, g_particle_cfg, &g_particle_heap_mgr, 2);

            MsSetDamage(g_caster_id, -5, 0);
            w->state = 1;
        }
        break;
    case 1:
        if (t >= 1.9f) {
            ego_vec_init(&w->afterPos, &g_scene_root);

            sceVu0CopyVector(&w->afterPos.v, &w->strikePos.v);
            w->afterPos.v.y -= 50.0f;

            ego_vec_init(&w->afterScale, &g_scene_root);
            w->afterScale.v.x = 1.0f;
            w->afterScale.v.y = 1.0f;
            w->afterScale.v.z = 1.0f;
            w->afterScale.v.w = 0.8f * 0.2f;
            ego_std_mat_init(&w->afterMat, &g_scene_root, &g_root_mat, &w->afterPos, &g_target_ang, &w->afterScale);

            ego_part_init(&w->afterPart, &g_effect_root, &w->afterMat, g_particle_cfg, &g_particle_heap_mgr, 1);

            w->state++;
        }
        break;
    case 2:
        if (t >= 2.0f) {
            g_bg_light.factors[3] = 1.0f;
            g_bg_light.factors[2] = 1.0f;
            g_bg_light.factors[1] = 1.0f;
            g_bg_light.factors[0] = 1.0f;
            g_bg_light.color[2] = 1.0f;
            g_bg_light.color[1] = 1.0f;
            g_bg_light.color[0] = 1.0f;

            ego_bg_val_start_fade_with_threshold(&g_bg_light, 0, 0.05f, 1.0f);
            ego_task_unlink(call->task);
        }
        break;
    }
}
