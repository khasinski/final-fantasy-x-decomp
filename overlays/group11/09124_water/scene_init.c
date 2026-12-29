/* Effect 09124 (Water): starts the scene on the first target. A flying target gets one particle effect at the point
 * where it is aimed at; a target on the ground gets another one on the ground below. Two sounds play, and a task
 * deals the damage after 0.5 seconds. */
#include "shared/ego/task_and_control_init.h"
#include "families/elemental_spells/elemental_spell.h"
#include "scene_resources.h"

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
    ego_task_push_back(&g_task_tag, &eff->task);

    eff->elapsed = 0.0f;
    eff->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->vectors[POSITION], &g_scene_root);
    ego_vec_init(&eff->vectors[SCALE], &g_scene_root);
    eff->vectors[SCALE].v.x = 1.0f;
    eff->vectors[SCALE].v.y = 1.0f;
    eff->vectors[SCALE].v.z = 1.0f;
    eff->vectors[SCALE].v.w = 1.1f;
    ego_std_mat_init(&eff->transform, &g_scene_root, &g_root_mat, &eff->vectors[POSITION], &g_root_rot, &eff->vectors[SCALE]);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 0);
        ego_part_init(&eff->particle, &g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 1);
        eff->vectors[POSITION].v.y -= 0.2f;
        ego_part_init(&eff->particle, &g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 0);
    }

    ego_se_init(&g_hit_ses[0], &g_scene_root, &eff->transform, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_hit_ses[0], 0);

    ego_se_init(&g_hit_ses[1], &g_scene_root, &eff->transform, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_hit_ses[1], 0);
}
