/* Effect 09138 (Thundaga; also Lightning Marble and Thundaja): starts the scene. The first particle part starts on
 * the ground below the first target, or a different one at its body if it flies, and the map is dimmed to a third.
 * thundaga_task starts a second part together with the damage, after 1 second (1.3 if it flies), at 1.9 a third part
 * 50 units above the first one, and at 2 seconds brings the map light back. The underwater version is 09139. */

#include "shared/ego/objects.h"
#include "scene_globals.h"

typedef struct {
    EgoTask task;       /* 0x000 */
    u8 pad18[8];
    EgoNdPart part20;   /* 0x020 */
    u8 pad120[0x260];
    EgoVec pos380;      /* 0x380 */
    EgoVec scl3B0;      /* 0x3B0 */
    u8 pad3E0[0x60];
    EgoStdMat mat440;   /* 0x440 */
    u8 pad590[0x2A0];
    s32 w830;           /* 0x830 */
    float f834;         /* 0x834 */
    s16 h838;           /* 0x838 */
} Work9138_09138_2278;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoVec g_root_pos;
extern EgoTaskTag g_task_tag;
extern EgoSe g_scene_ses[2];
extern EgoChr g_target_ego_chr;

extern void thundaga_task(EgoTaskCall *);
extern s32 ego_chr_is_flying(s32);

void thundaga_start(Work9138_09138_2278 *w)
{
    ego_task_init(&w->task, thundaga_task, w);
    ego_task_push_back(&g_task_tag, &w->task);

    w->w830 = 0;
    w->h838 = 0;

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);

    ego_vec_init(&w->pos380, &g_scene_root);
    ego_vec_init(&w->scl3B0, &g_scene_root);

    w->scl3B0.v.x = 1.0f;
    w->scl3B0.v.y = 1.0f;
    w->scl3B0.v.z = 1.0f;
    ego_std_mat_init(&w->mat440, &g_scene_root, &g_root_mat, &w->pos380, &g_target_ang, &w->scl3B0);

    ego_se_init(&g_scene_ses[0], &g_scene_root, &w->mat440, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_ses[0], 0);

    ego_se_init(&g_scene_ses[1], &g_scene_root, &w->mat440, &g_root_pos, g_effect_oef2, 1);
    ego_se_start(&g_scene_ses[1], 0);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos380.v, 0);
        w->scl3B0.v.w = 0.96000004f;
        w->f834 = 1.3f;
        ego_part_init(&w->part20, &g_effect_root, &w->mat440, g_particle_cfg, &g_particle_heap_mgr, 3);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &w->pos380.v, 1);
        w->pos380.v.y -= 0.2f;
        w->f834 = 1.0f;
        w->scl3B0.v.w = 0.24000001f;
        ego_part_init(&w->part20, &g_effect_root, &w->mat440, g_particle_cfg, &g_particle_heap_mgr, 0);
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
