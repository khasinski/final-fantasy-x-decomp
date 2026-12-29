#include "shared/ego/paired_effects.h"
#include "shared/ego/task_and_control_init.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern EgoPairModes g_side_particle_ids[];

extern void MsEffectEndMotion(s32, s32);

void power_wave_parented_caster_task(EgoTaskCall *call) {
    EgoPair9693 *w = call->context;

    for (;;) {
        switch (w->common.state) {
        case 0:
            MsEffectSetMotion(w->common.actor->id, 178);
            w->common.state++;
            break;
        case 1:
            if (MsEffectCheckMotion(w->common.actor->id) != 0) {
                MsEffectSetMotion(w->common.actor->id, 179);

                ego_vec_init(&w->common.origin, &g_scene_root);
                w->common.origin.v.x = (w->common.side * 2.0f + -1.0f) * -12.0f;
                w->common.origin.v.y = 25.0f;
                w->common.origin.v.z = -4.0f;
                w->common.origin.v.w = 1.0f;
                ego_vec_init(&w->common.scale, &g_scene_root);
                w->common.scale.v.x = 1.0f;
                w->common.scale.v.y = 1.0f;
                w->common.scale.v.z = 1.0f;
                w->common.scale.v.w = 130.0f;
                ego_std_mat_init(&w->first, &g_scene_root, w->parent, &w->common.origin, &g_root_rot, &w->common.scale);
                ego_part_init(&w->firstEffect, &g_effect_root, &w->first, g_particle_cfg, &g_particle_heap_mgr,
                              g_side_particle_ids[w->common.side].first);

                w->common.timer = 40;
                w->common.state++;
            }
            break;
        case 2:
            if (w->common.timer <= 0) {
                w->common.state = 10;
                continue;
            }
            break;
        case 10:
            ego_vec_init(&w->common.secondScale, &g_scene_root);
            w->common.secondScale.v.x = 1.0f;
            w->common.secondScale.v.y = 1.0f;
            w->common.secondScale.v.z = 1.0f;
            w->common.secondScale.v.w = 600.0f;
            ego_std_mat_init(&w->second, &g_scene_root, w->parent, w->common.secondOrigin, &g_root_rot,
                             &w->common.secondScale);
            ego_part_init(&w->secondEffect, &g_effect_root, &w->second, g_particle_cfg, &g_particle_heap_mgr,
                          g_side_particle_ids[w->common.side].second);

            w->common.timer = 110;
            w->common.state++;
            break;
        case 11:
            if (w->common.timer <= 0) {
                w->common.state = 20;
                continue;
            }
            break;
        case 20:
            MsEffectSetMotion(w->common.actor->id, 180);
            w->common.side = 0;
            w->common.state++;
            break;
        case 21:
            if (MsEffectCheckMotion(w->common.actor->id) != 0) {
                MsEffectEndMotion(w->common.actor->id, 0);
                ego_task_unlink(call->task);
                w->common.state = 20000;
            }
            break;
        }
        w->common.timer--;
        break;
    }
}
