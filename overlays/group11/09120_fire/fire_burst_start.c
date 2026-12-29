#include "fire_scene.h"
#include "shared/ego/task_and_control_init.h"

extern u8 g_target_ids;
extern EgoChr g_target_ego_chr;
extern EgoSe g_burst_ses[2];
extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern struct Oef2Hdr *g_effect_oef2;

void fire_burst_start(FireBurstScene *eff)
{
    EgoVec *basePos = &eff->basePos;

    ego_task_init(&eff->task, fire_burst_task, eff);
    ego_task_push_back(&g_task_tag, &eff->task);

    ego_chr_init(&g_target_ego_chr, &g_scene_root, g_target_ids, 0);
    ego_vec_init(basePos, &g_scene_root);
    ego_chr_get_optpos17_grounded(&g_target_ego_chr, &basePos->v, 0);

    ego_se_init(&g_burst_ses[0], &g_scene_root, &g_root_mat, basePos, g_effect_oef2, 0);
    ego_se_start(&g_burst_ses[0], 0);

    ego_se_init(&g_burst_ses[1], &g_scene_root, &g_root_mat, basePos, g_effect_oef2, 1);
    ego_se_start(&g_burst_ses[1], 0);

    eff->elapsed = 0.0f;
    eff->nextBurst = 0;
}
