/* Effect 09141 (Waterga, underwater; also Dragon Scale): starts the scene, called at the end of the init function.
 * One particle part and two sounds start at the point of the first target that is aimed at, and the map is dimmed to
 * a third. The task, shared with the dry land version 09140, applies the damage at 0.95 seconds and brings the map
 * light back at 2 seconds. */
/* EE Battle-Effect Overlay: group 0x11, file 09141
 * .text: 0x01B01778..0x01B019E4 (1 function, 620B).
 */
#include "ego_objects.h"
#include "ovl_9141_types.h"
#include "externs.h"

extern EgoVec g_root_pos;
extern EgoNode g_scene_root;
extern EgoIVec g_target_ang;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;
extern ModelLight g_bg_light;
extern struct HeapMgr g_particle_heap_mgr;
extern EgoPartRes *g_particle_cfg;

extern void ego_multi_hit_strike_damage_fade_task_095s(EgoTaskCall *);

void waterga_uw_start(ElementalSpell *eff)
{
    enum { POSITION, SCALE };

    ego_task_init(&eff->task, ego_multi_hit_strike_damage_fade_task_095s, eff);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &eff->task);

    eff->elapsed = 0.0f;
    eff->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->vectors[POSITION], &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->vectors[POSITION].v, 0);

    ego_vec_init(&eff->vectors[SCALE], &g_scene_root);
    eff->vectors[SCALE].v.x = 1.0f;
    eff->vectors[SCALE].v.y = 1.0f;
    eff->vectors[SCALE].v.z = 1.0f;
    eff->vectors[SCALE].v.w = 1.0f;
    ego_std_mat_init(&eff->transform, &g_scene_root, (EgoStdMat *)g_root_mat, &eff->vectors[POSITION], &g_target_ang, &eff->vectors[SCALE]);

    ego_part_init(&eff->particle, (EgoNode *)g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 0);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &eff->transform, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &eff->transform, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    ego_bg_val_init(&g_bg_light, (EgoNode *)g_effect_root);

    g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 1.0f / 3.0f;
    g_bg_light.color[1] = g_bg_light.color[2] = 1.0f / 3.0f;
    g_bg_light.color[0] = 1.0f / 3.0f;
    ego_bg_val_start_fade(&g_bg_light, 0, 0.1f);
}
