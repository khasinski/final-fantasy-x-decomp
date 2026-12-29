/* Effect 09718 (Heat Blaster, Brimstone): Starts one hit on a target: a particle at a slightly random position, its
 * sound and a task that deals the damage after 0.25 seconds. A target on the ground gets a different particle and
 * task than a flying one. The scene task in 09662 calls it once per hit, picks the targets at random by their number
 * of hits and dims the map light meanwhile. Also used by 09455 (Fira Fury). */
#include "shared/particle/burst_work.h"
#include "shared/battle/resident_api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoTaskTag g_task_tag;
extern EgoIVec g_root_rot;       /* default rotation */
extern EgoStdMat g_root_mat;     /* world */
extern EgoNode g_scene_root;       /* parent of the transforms */
extern EgoNode g_effect_root;       /* parent of the drawn objects */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void ego_multi_hit_strike_damage_task_025s(EgoTaskCall *);
extern void ego_multi_hit_strike_burst_damage_task_025s(EgoTaskCall *);

void heat_blaster_burst_start(MultiHitBurst *burst, EgoChr *target, float size)
{
    if (ego_chr_is_flying(target->id) != 0) {
        ego_task_init(&burst->task, ego_multi_hit_strike_damage_task_025s, burst);
        ego_task_push_back(&g_task_tag, &burst->task);

        ego_vec_init(&burst->strikePosition, &g_scene_root);
        ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
        ego_vec_init(&burst->strikeScale, &g_scene_root);
        burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
        burst->strikeScale.v.w = size;
        ego_std_mat_init(&burst->strikeTransform, &g_scene_root, &g_root_mat, &burst->strikePosition,
                         &g_root_rot, &burst->strikeScale);
        ego_part_init(&burst->strike, &g_effect_root, &burst->strikeTransform, g_particle_cfg, &g_particle_heap_mgr, 3);
    } else {
        ego_task_init(&burst->task, ego_multi_hit_strike_burst_damage_task_025s, burst);
        ego_task_push_back(&g_task_tag, &burst->task);

        ego_vec_init(&burst->strikePosition, &g_scene_root);
        ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
        ego_vec_init(&burst->strikeScale, &g_scene_root);
        burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
        burst->strikeScale.v.w = size;
        ego_std_mat_init(&burst->strikeTransform, &g_scene_root, &g_root_mat, &burst->strikePosition,
                         &g_root_rot, &burst->strikeScale);
        ego_part_init(&burst->strike, &g_effect_root, &burst->strikeTransform, g_particle_cfg, &g_particle_heap_mgr, 2);
    }

    ego_se_init(&burst->se, &g_scene_root, &g_root_mat, &burst->strikePosition, g_effect_oef2, 0);
    ego_se_start(&burst->se, 0);

    burst->strikePosition.v.x += (frnd() - 0.99f) * 10.0f + -5.0f;
    burst->strikePosition.v.y += (frnd() - 0.99f) * 4.0f + -2.0f;
    burst->strikePosition.v.z += (frnd() - 0.99f) * 10.0f + -5.0f;
    burst->time = 0.0f;
    burst->size = size;
    burst->w588 = 0;
    burst->target = target;
    burst->state = 0;
}
