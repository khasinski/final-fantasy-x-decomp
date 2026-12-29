/* Effect 09126 (Fira, Bomb Fragment, Multi-Fira): starts the scene on the first target, with two sounds and a darker
 * background. A flying target gets one particle effect; a target on the ground gets a different one and, 0.25 seconds
 * later, a second one on the ground. In both cases the damage comes after 0.25 seconds and the background brightens
 * again after 1 second. The underwater version is 09127. */
#include "scene_globals.h"

extern struct Oef2Hdr *g_effect_oef2;
extern u8 g_target_ids;
extern EgoVec g_root_pos;
extern EgoTaskTag g_task_tag;
extern EgoStdMat g_target_mat;
extern EgoSe g_scene_ses[2];

extern int ego_chr_is_flying(s32);

void fira_start(FiraScene *w)
{
    ModelLight *o = &g_bg_light;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_task_init(&w->task, fira_single_task, w);
        ego_task_push_back(&g_task_tag, &w->task);

        w->elapsed = 0.0f;
        w->state = 0;

        ego_vec_init(&w->positions[0], &g_scene_root);
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->positions[0].v, 0);

        ego_vec_init(&w->scales[0], &g_scene_root);
        w->scales[0].v.x = 1.0f;
        w->scales[0].v.y = 1.0f;
        w->scales[0].v.z = 1.0f;
        w->scales[0].v.w = 1.0f;
        ego_std_mat_init(&w->transforms[0], &g_scene_root, &g_root_mat, &w->positions[0], &g_target_ang, &w->scales[0]);

        ego_part_init(&w->particles[0], &g_effect_root, &w->transforms[0], g_particle_cfg, &g_particle_heap_mgr, 2);
    } else {
        ego_task_init(&w->task, fira_multi_task, w);
        ego_task_push_back(&g_task_tag, &w->task);

        w->elapsed = 0.0f;
        w->state = 0;

        ego_vec_init(&w->positions[0], &g_scene_root);
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->positions[0].v, 0);

        ego_vec_init(&w->scales[0], &g_scene_root);
        w->scales[0].v.x = 1.0f;
        w->scales[0].v.y = 1.0f;
        w->scales[0].v.z = 1.0f;
        w->scales[0].v.w = 1.0f;
        ego_std_mat_init(&w->transforms[0], &g_scene_root, &g_root_mat, &w->positions[0], &g_target_ang, &w->scales[0]);

        ego_part_init(&w->particles[0], &g_effect_root, &w->transforms[0], g_particle_cfg, &g_particle_heap_mgr, 1);
    }

    ego_se_init(&g_scene_ses[0], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    ego_bg_val_init(o, &g_effect_root);

    o->factors[3] = 0.5f;
    o->factors[2] = 0.5f;
    o->factors[1] = 0.5f;
    o->factors[0] = 0.5f;
    o->color[2] = 0.5f;
    o->color[1] = 0.5f;
    o->color[0] = 0.5f;

    ego_bg_val_start_fade(o, 0, 0.1f);
}
