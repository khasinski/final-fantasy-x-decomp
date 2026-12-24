/* Effect 09124 (Water): starts the scene on the first target. A flying target gets one particle effect at the point
 * where it is aimed at; a target on the ground gets another one on the ground below. Two sounds play, and a task
 * deals the damage after 0.5 seconds. */
#include "ego_init.h"
#include "ovl_9141_types.h"
#include "externs.h"

extern void ego_multi_hit_strike_damage_task_05s(EgoTaskCall *);
extern int ego_chr_is_flying(int);

extern EgoChr g_target_ego_chr;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoIVec g_root_rot;
extern EgoSe g_hit_ses[2];
extern EgoVec g_root_pos;

void water_start(ElementalSpell *eff)
{
    enum { SCALE, POSITION };

    ego_task_init(&eff->task, ego_multi_hit_strike_damage_task_05s, eff);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &eff->task);

    eff->elapsed = 0.0f;
    eff->state = 0;

    ego_chr_init(&g_target_ego_chr, (EgoNode *)g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->vectors[POSITION], (EgoNode *)g_scene_root);
    ego_vec_init(&eff->vectors[SCALE], (EgoNode *)g_scene_root);
    eff->vectors[SCALE].v.x = 1.0f;
    eff->vectors[SCALE].v.y = 1.0f;
    eff->vectors[SCALE].v.z = 1.0f;
    eff->vectors[SCALE].v.w = 1.1f;
    ego_std_mat_init(&eff->transform, (EgoNode *)g_scene_root, &g_root_mat, &eff->vectors[POSITION], &g_root_rot, &eff->vectors[SCALE]);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 0);
        ego_part_init(&eff->particle, (EgoNode *)g_effect_root, &eff->transform, (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 1);
        eff->vectors[POSITION].v.y -= 0.2f;
        ego_part_init(&eff->particle, (EgoNode *)g_effect_root, &eff->transform, (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 0);
    }

    ego_se_init(&g_hit_ses[0], (EgoNode *)g_scene_root, &eff->transform, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 0);
    ego_se_start(&g_hit_ses[0], 0);

    ego_se_init(&g_hit_ses[1], (EgoNode *)g_scene_root, &eff->transform, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 1);
    ego_se_start(&g_hit_ses[1], 0);
}
