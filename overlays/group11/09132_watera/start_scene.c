/* Effect 09132 (Watera, Fish Scale, Multi-Watera): starts the scene on the first target. A flying target gets one
 * particle effect at the point where it is aimed at; a target on the ground gets another one on the ground below. One
 * sound plays and the background darkens to half. A task deals the damage after 0.5 seconds and brings the background
 * back after 1 second. */
#include "shared/ego/objects.h"
#include "families/elemental_spells/elemental_spell.h"

extern void ego_multi_hit_strike_damage_fade_task_05s(EgoTaskCall *);
extern int ego_chr_is_flying(int);

extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoChr g_target_ego_chr;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoIVec g_target_ang;
extern EgoNode g_effect_root;
extern EgoPartRes *g_particle_cfg;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoSe g_scene_se;
extern EgoVec g_root_pos;
extern ModelLight g_bg_light;

void watera_start(ElementalSpell *eff)
{
    enum { SCALE, POSITION };

    ego_task_init(&eff->task, ego_multi_hit_strike_damage_fade_task_05s, eff);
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
    ego_std_mat_init(&eff->transform, &g_scene_root, &g_root_mat, &eff->vectors[POSITION], &g_target_ang, &eff->vectors[SCALE]);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 0);
        ego_part_init(&eff->particle, &g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 1);
        eff->vectors[POSITION].v.y -= 0.2f;
        ego_part_init(&eff->particle, &g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 0);
    }

    ego_se_init(&g_scene_se, &g_scene_root, &eff->transform, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_se, 0);

    ego_bg_val_init(&g_bg_light, &g_effect_root);

    g_bg_light.factors[3] = 0.5f;
    g_bg_light.factors[2] = 0.5f;
    g_bg_light.factors[1] = 0.5f;
    g_bg_light.factors[0] = 0.5f;
    g_bg_light.color[2] = 0.5f;
    g_bg_light.color[1] = 0.5f;
    g_bg_light.color[0] = 0.5f;
    ego_bg_val_start_fade(&g_bg_light, 0, 0.1f);
}
