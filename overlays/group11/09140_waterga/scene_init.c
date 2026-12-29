/* Effect 09140 (Waterga; also Dragon Scale): starts the scene. One particle part and two sounds start at the first
 * target: part 0 at ground height, or part 1 at the point that is aimed at if the target flies. The map is dimmed to
 * a third. The task, shared with the underwater version 09141, applies the damage at 0.95 seconds and brings the map
 * light back at 2 seconds. */
#include "shared/ego/objects.h"
#include "families/elemental_spells/elemental_spell.h"

extern void ego_multi_hit_strike_damage_fade_task_095s(EgoTaskCall *);
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoNode g_effect_root;
extern EgoIVec g_target_ang;
extern EgoStdMat g_root_mat;
extern EgoVec g_root_pos;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;
extern ModelLight g_bg_light;
extern u8 g_target_ids;
extern struct Oef2Hdr *g_effect_oef2;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern int ego_chr_is_flying(int);

void waterga_start(ElementalSpell *spell)
{
    enum { POSITION, SCALE };

    ego_task_init(&spell->task, ego_multi_hit_strike_damage_fade_task_095s, spell);
    ego_task_push_back(&g_task_tag, &spell->task);

    spell->elapsed = 0.0f;
    spell->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&spell->vectors[POSITION], &g_scene_root);
    ego_vec_init(&spell->vectors[SCALE], &g_scene_root);
    spell->vectors[SCALE].v.x = 1.0f;
    spell->vectors[SCALE].v.y = 1.0f;
    spell->vectors[SCALE].v.z = 1.0f;
    spell->vectors[SCALE].v.w = 1.0f;
    ego_std_mat_init(&spell->transform, &g_scene_root, &g_root_mat, &spell->vectors[POSITION], &g_target_ang, &spell->vectors[SCALE]);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &spell->vectors[POSITION].v, 0);
        ego_part_init(&spell->particle, &g_effect_root, &spell->transform, g_particle_cfg, &g_particle_heap_mgr, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &spell->vectors[POSITION].v, 1);
        spell->vectors[POSITION].v.y -= 0.2f;
        ego_part_init(&spell->particle, &g_effect_root, &spell->transform, g_particle_cfg, &g_particle_heap_mgr, 0);
    }

    ego_se_init(&g_scene_ses[0], &g_scene_root, &spell->transform, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &spell->transform, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    ego_bg_val_init(&g_bg_light, &g_effect_root);

    g_bg_light.factors[3] = 1.0f / 3.0f;
    g_bg_light.factors[2] = 1.0f / 3.0f;
    g_bg_light.factors[1] = 1.0f / 3.0f;
    g_bg_light.factors[0] = 1.0f / 3.0f;
    g_bg_light.color[2] = 1.0f / 3.0f;
    g_bg_light.color[1] = 1.0f / 3.0f;
    g_bg_light.color[0] = 1.0f / 3.0f;

    ego_bg_val_start_fade(&g_bg_light, 0, 0.1f);
}
