/* Effect 09134 (Firaga; also Bomb Core): starts the scene, called at the end of firaga_init. One particle part starts
 * at the point of the first target that is aimed at, and the map is dimmed, less in the red. firaga_task then plays
 * the second sound at 0.1 seconds, applies the damage at 0.8 and brings the map light back at 2 seconds. The
 * underwater version is 09135. */
#include "shared/ego/objects.h"
#include "families/elemental_spells/elemental_spell.h"

extern void firaga_task(EgoTaskCall *);

extern EgoTaskTag g_task_tag;
extern EgoChr g_target_ego_chr;
extern u8 g_target_ids;
extern EgoNode g_scene_root;
extern EgoStdMat g_root_mat;
extern EgoIVec g_target_ang;
extern EgoPartRes *g_particle_cfg;
extern EgoNode g_effect_root;
extern struct HeapMgr g_particle_heap_mgr;
extern struct Oef2Hdr *g_effect_oef2;
extern EgoSe g_scene_ses[2];
extern ModelLight g_bg_light;

void firaga_start(ElementalSpell *eff) {
    enum { POSITION, SCALE };

    ego_task_init(&eff->task, firaga_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    eff->elapsed = 0.0f;
    eff->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->vectors[POSITION], &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 0);

    ego_vec_init(&eff->vectors[SCALE], &g_scene_root);
    eff->vectors[SCALE].v.x = 1.0f;
    eff->vectors[SCALE].v.y = 1.0f;
    eff->vectors[SCALE].v.z = 1.0f;
    eff->vectors[SCALE].v.w = 0.9f;
    ego_std_mat_init(&eff->transform, &g_scene_root, &g_root_mat, &eff->vectors[POSITION], &g_target_ang, &eff->vectors[SCALE]);

    ego_part_init(&eff->particle, &g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 0);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &eff->transform, &eff->vectors[POSITION], g_effect_oef2, 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &eff->transform, &eff->vectors[POSITION], g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    ego_bg_val_init(&g_bg_light, &g_effect_root);

    g_bg_light.color[0] = g_bg_light.factors[0] = 0.5f;
    g_bg_light.color[2] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f / 3.0f;
    g_bg_light.color[1] = 1.0f / 3.0f;
    ego_bg_val_start_fade(&g_bg_light, 0, 0.1f);
}
