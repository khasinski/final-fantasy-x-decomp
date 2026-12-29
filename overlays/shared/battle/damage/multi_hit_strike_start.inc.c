/* Start of one hit. The including file defines STRIKE_START_FUNC, STRIKE_SCALE and STRIKE_PARTICLE (number of the particle). */
#include "multi_hit.h"
#include "shared/battle/resident_api.h"

extern void ego_multi_hit_strike_task(EgoTaskCall *);

extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern EgoNode g_effect_root;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern int g_caster_id;

void STRIKE_START_FUNC(MultiHitStrike *strike, EgoChr *target, float size)
{
    ego_task_init(&strike->task, ego_multi_hit_strike_task, strike);
    ego_task_push_back(&g_task_tag, &strike->task);

    ego_vec_init(&strike->position, &g_scene_root);
    ego_chr_get_optpos17_grounded(target, &strike->position.v, 0);

    ego_vec_init(&strike->scale, &g_scene_root);
    strike->scale.v.x = 1.0f;
    strike->scale.v.y = 1.0f;
    strike->scale.v.z = 1.0f;
    strike->scale.v.w = size * STRIKE_SCALE;
    ego_std_mat_init(&strike->transform, &g_scene_root, &g_root_mat, &strike->position, &g_root_rot, &strike->scale);
    ego_part_init(&strike->part, &g_effect_root, &strike->transform, g_particle_cfg, &g_particle_heap_mgr, STRIKE_PARTICLE);

    ego_se_init(&strike->se, &g_scene_root, &g_root_mat, &strike->position, g_effect_oef2, 0);
    ego_se_start(&strike->se, 0);

#ifndef STRIKE_NO_SYS_CALL
    MsSetDamage(g_caster_id, target->id, 32);
#endif

    strike->position.v.x += (frnd() - 0.99f) * 10.0f + (-5.0f);
    strike->position.v.y += (frnd() - 0.99f) * 4.0f + (-2.0f);
    strike->position.v.z += (frnd() - 0.99f) * 10.0f + (-5.0f);

    strike->size = size;
    strike->target = target;
    strike->time = 0;
    strike->w2D8 = 0;
    strike->state = 0;
}
