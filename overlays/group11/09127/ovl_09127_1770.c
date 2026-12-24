/* Effect 09127 (Fira and Bomb Fragment, underwater): starts the scene. One particle effect appears at the point where
 * the first target is aimed at, with two sounds, and the background darkens to half. The task in ovl_09127_1668.c
 * deals the damage after 0.25 seconds and brings the background back after 1 second. The land version is 09126. */
/* EE Battle-Effect Overlay: group 0x11, file 09127 (shared by 9127, 9130, 9131)
 * .text: 0x01B01770..0x01B019E4 (1 function, 628B).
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

extern void fira_uw_task(EgoTaskCall *);

void fira_uw_start(ElementalSpell *eff)
{
    enum { SCALE, POSITION };

    ego_task_init(&eff->task, fira_uw_task, eff);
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

    ego_part_init(&eff->particle, (EgoNode *)g_effect_root, &eff->transform, g_particle_cfg, &g_particle_heap_mgr, 3);

    ego_se_init(&g_scene_ses[0], &g_scene_root, (EgoStdMat *)g_target_mat, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, (EgoStdMat *)g_target_mat, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    ego_bg_val_init(&g_bg_light, (EgoNode *)g_effect_root);

    g_bg_light.factors[0] = g_bg_light.factors[1] = g_bg_light.factors[2] = g_bg_light.factors[3] = 0.5f;
    g_bg_light.color[1] = g_bg_light.color[2] = 0.5f;
    g_bg_light.color[0] = 0.5f;
    ego_bg_val_start_fade(&g_bg_light, 0, 0.1f);
}
