#include "ego_init.h"
#include "externs.h"

extern void ego_multi_hit_strike_damage_task_05s(EgoTaskCall *);
extern int ego_chr_is_flying(int);

extern EgoChr g_target_ego_chr;
extern u8 g_target_ids;
extern EgoStdMat g_root_mat;
extern EgoIVec g_root_rot;
extern EgoSe g_hit_ses[2];
extern EgoVec g_root_pos;

typedef struct {
    EgoTask task;       /* 0x00 */
    u8 pad18[8];
    EgoNdPart part;     /* 0x20 */
    EgoVec scl;         /* 0x120 */
    EgoVec pos;         /* 0x150 */
    EgoStdMat mat;      /* 0x180 */
    int w2D0;           /* 0x2D0 */
    u16 h2D4;           /* 0x2D4 */
} Ovl9124Eff_09124_1338;

void water_start(Ovl9124Eff_09124_1338 *eff)
{
    ego_task_init(&eff->task, ego_multi_hit_strike_damage_task_05s, eff);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &eff->task);

    eff->w2D0 = 0;
    eff->h2D4 = 0;

    ego_chr_init(&g_target_ego_chr, (EgoNode *)g_scene_root, g_target_ids, 0);

    ego_vec_init(&eff->pos, (EgoNode *)g_scene_root);
    ego_vec_init(&eff->scl, (EgoNode *)g_scene_root);
    eff->scl.v.x = 1.0f;
    eff->scl.v.y = 1.0f;
    eff->scl.v.z = 1.0f;
    eff->scl.v.w = 1.1f;
    ego_std_mat_init(&eff->mat, (EgoNode *)g_scene_root, &g_root_mat, &eff->pos, &g_root_rot, &eff->scl);

    if (ego_chr_is_flying(g_target_ids) != 0) {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->pos.v, 0);
        ego_part_init(&eff->part, (EgoNode *)g_effect_root, &eff->mat, (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 1);
    } else {
        ego_chr_get_optpos17_grounded(&g_target_ego_chr, &eff->pos.v, 1);
        eff->pos.v.y -= 0.2f;
        ego_part_init(&eff->part, (EgoNode *)g_effect_root, &eff->mat, (EgoPartRes *)g_particle_cfg, (struct HeapMgr *)g_particle_heap_mgr, 0);
    }

    ego_se_init(&g_hit_ses[0], (EgoNode *)g_scene_root, &eff->mat, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 0);
    ego_se_start(&g_hit_ses[0], 0);

    ego_se_init(&g_hit_ses[1], (EgoNode *)g_scene_root, &eff->mat, &g_root_pos, (struct Oef2Hdr *)g_effect_oef2, 1);
    ego_se_start(&g_hit_ses[1], 0);
}
