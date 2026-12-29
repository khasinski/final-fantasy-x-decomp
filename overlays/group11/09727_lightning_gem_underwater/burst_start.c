/* Effect 09727 (Rolling Thunder, Lightning Bolt, Thunderblast, Lightning Gem, underwater): Starts one hit on a
 * target: a particle at a slightly random position, its sound, and a task that adds a second particle and deals the
 * damage after 1 second. Unlike 09726 it treats all targets as flying. The scene task in 09726 calls it once per hit. */
#include "shared/particle/burst_work.h"
#include "shared/battle/resident_api.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void rolling_thunder_uw_burst_task(EgoTaskCall *);

void rolling_thunder_uw_burst_start(MultiHitBurst *burst, EgoChr *target, float size)
{
    ego_task_init(&burst->task, rolling_thunder_uw_burst_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->strikePosition, &g_scene_root);
    ego_vec_init(&burst->strikeScale, &g_scene_root);
    burst->strikeScale.v.z = burst->strikeScale.v.y = burst->strikeScale.v.x = 1.0f;
    ego_std_mat_init(&burst->strikeTransform, &g_scene_root, &g_root_mat, &burst->strikePosition, &g_root_rot,
                     &burst->strikeScale);

    ego_chr_get_optpos17_grounded(target, &burst->strikePosition.v, 0);
    burst->strikePosition.v.y += (frnd() - 0.99f) * 20.0f + -10.0f;
    burst->strikeScale.v.w = size * 1.2f * 0.9f;
    ego_part_init(&burst->strike, &g_effect_root, &burst->strikeTransform, g_particle_cfg, &g_particle_heap_mgr, 2);

    ego_se_init(&burst->se, &g_scene_root, &g_root_mat, &burst->strikePosition, g_effect_oef2, 0);
    ego_se_start(&burst->se, 0);

    burst->strikePosition.v.x += (frnd() - 0.99f) * 20.0f + -10.0f;
    burst->strikePosition.v.z += (frnd() - 0.99f) * 20.0f + -10.0f;
    burst->size = size;
    burst->target = target;
    burst->time = 0.0f;
    burst->w588 = 0;
    burst->state = 0;
}
