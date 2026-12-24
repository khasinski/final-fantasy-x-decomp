#include "ego_init.h"
#include "ovl_resident.h"

/* Burst of one hit. */
typedef struct FlashFloodBurst {
    EgoTask task;
    u8 pad018[8];
    EgoNdPart part;             /* 0x020 */
    EgoVec position;            /* 0x120 */
    EgoVec scale;               /* 0x150 */
    EgoStdMat transform;        /* 0x180 */
    int w2D0;
    float size;                 /* 0x2D4 */
    int w2D8;
    int w2DC;
    EgoChr *target;             /* 0x2E0 */
    EgoSe se;                   /* 0x2E4 */
} FlashFloodBurst;

extern struct Oef2Hdr *g_effect_oef2;
extern EgoIVec g_root_rot;      /* default rotation */
extern EgoStdMat g_root_mat;    /* world */
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;      /* parent of the transforms */
extern EgoNode g_effect_root;      /* parent of the drawn objects */
extern struct HeapMgr g_ovl_mgr;
extern EgoPartRes *g_ovl_res;

extern void ego_multi_hit_strike_damage_task_09s(EgoTaskCall *);

void flash_flood_uw_burst_start(FlashFloodBurst *burst, EgoChr *target, float size)
{
    ego_task_init(&burst->task, ego_multi_hit_strike_damage_task_09s, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->position, &g_scene_root);
    ego_vec_init(&burst->scale, &g_scene_root);
    burst->scale.v.z = burst->scale.v.y = burst->scale.v.x = 1.0f;
    burst->scale.v.w = size;
    ego_std_mat_init(&burst->transform, &g_scene_root, &g_root_mat, &burst->position, &g_root_rot,
                     &burst->scale);
    ego_chr_get_optpos17_grounded(target, &burst->position.v, 0);

    ego_part_init(&burst->part, &g_effect_root, &burst->transform, g_ovl_res, &g_ovl_mgr, 1);
    ego_se_init(&burst->se, &g_scene_root, &g_root_mat, &burst->position, g_effect_oef2, 0);
    ego_se_start(&burst->se, 0);

    burst->position.v.x += (frnd() - 0.99f) * 10.0f + (-5.0f);
    burst->position.v.z += (frnd() - 0.99f) * 10.0f + (-5.0f);
    burst->size = size;
    burst->target = target;
    burst->w2D0 = 0;
    burst->w2D8 = 0;
    burst->w2DC = 0;
}
