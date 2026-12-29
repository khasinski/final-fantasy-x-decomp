/* Effect 09138 (Thundaga; also Lightning Marble and Thundaja): starts the scene. The first particle part starts on
 * the ground below the first target, or a different one at its body if it flies, and the map is dimmed to a third.
 * thundaga_task starts a second part together with the damage, after 1 second (1.3 if it flies), at 1.9 a third part
 * 50 units above the first one, and at 2 seconds brings the map light back. The underwater version is 09139. */

#include "shared/ego/objects.h"
#include "scene_globals.h"

extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_root_pos;
extern EgoTaskTag g_task_tag;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;

extern void thundaga_task(EgoTaskCall *);
extern s32 ego_chr_is_flying(s32);

void thundaga_start(ThundagaWork *w)
{
    ego_task_init(&w->task, thundaga_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    w->time = 0.0f;
    w->state = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&w->strikePos, &g_scene_root);
    ego_vec_init(&w->strikeScale, &g_scene_root);

    w->strikeScale.v.x = 1.0f;
    w->strikeScale.v.y = 1.0f;
    w->strikeScale.v.z = 1.0f;
    ego_std_mat_init(&w->strikeMat, &g_scene_root, &g_root_mat, &w->strikePos, &g_target_ang, &w->strikeScale);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &w->strikeMat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &w->strikeMat, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->strikePos.v, 0);
        w->strikeScale.v.w = 0.96000004f;
        w->hitTime = 1.3f;
        ego_part_init(&w->strikePart, &g_effect_root, &w->strikeMat, g_particle_cfg, &g_particle_heap_mgr, 3);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->strikePos.v, 1);
        w->strikePos.v.y -= 0.2f;
        w->hitTime = 1.0f;
        w->strikeScale.v.w = 0.24000001f;
        ego_part_init(&w->strikePart, &g_effect_root, &w->strikeMat, g_particle_cfg, &g_particle_heap_mgr, 0);
    }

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
