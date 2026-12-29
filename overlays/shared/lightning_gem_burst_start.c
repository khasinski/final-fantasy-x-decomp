#include "lightning_gem_scene_state.h"
#include "shared/battle/resident_api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoTaskTag g_task_tag;

extern void rolling_thunder_burst_task(EgoTaskCall *);

void rolling_thunder_burst_start(MultiHitBurst *burst, EgoChr *target, float size)
{
    ego_task_init(&burst->task, rolling_thunder_burst_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->strikePosition, &g_scene_root);
    ego_vec_init(&burst->strikeScale, &g_scene_root);
    burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
    ego_std_mat_init(&burst->strikeTransform, &g_scene_root, &g_root_mat, &burst->strikePosition,
                     &g_root_rot, &burst->strikeScale);

    if (ego_chr_is_flying(target->id) != 0) {
        ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
        burst->strikePosition.v.y += (frnd() - 0.99f) * 20.0f + (-10.0f);
        burst->strikeScale.v.w = (size * 1.2f) * 0.9f;
        ego_part_init(&burst->strike, &g_effect_root, &burst->strikeTransform, g_ovl_res, &g_ovl_mgr, 2);
    } else {
        ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 1);
        burst->strikePosition.v.y -= 0.2f;
        burst->strikeScale.v.w = (size * 0.3f) * 0.8f;
        ego_part_init(&burst->strike, &g_effect_root, &burst->strikeTransform, g_ovl_res, &g_ovl_mgr, 1);
    }

    ego_se_init(&burst->se, &g_scene_root, &g_root_mat, &burst->strikePosition, g_effect_oef2, 0);
    ego_se_start(&burst->se, 0);

    burst->strikePosition.v.x += (frnd() - 0.99f) * 20.0f + (-10.0f);
    burst->strikePosition.v.z += (frnd() - 0.99f) * 20.0f + (-10.0f);
    burst->size = size;
    burst->target = target;
    burst->time = 0.0f;
    burst->w588 = 0;
    burst->state = 0;
}
