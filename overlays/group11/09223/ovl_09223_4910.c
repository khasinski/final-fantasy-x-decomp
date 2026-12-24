#include "ego_init.h"

#include "ovl_resident.h"
#include "externs.h"
extern void seed_burst_volley_task(EgoTaskCall *);

extern EgoSe g_scene_se;
extern EgoVec g_root_pos;
extern float g_caster_world_mtx[4][4];
extern u8 g_target_pos_vec[];
extern struct Oef2Hdr *g_effect_oef2;
extern float g_target_scale_y;

typedef struct {
    EgoTask task;
    float unk18;
    float unk1C;
    s16 unk20;
    u8 pad22[0x80E];
    EgoVec pos;         /* 0x830 */
    EgoVec scl;         /* 0x860 */
    EgoStdMat mat;      /* 0x890 */
    EgoFloat4 unk9E0;   /* 0x9E0 */
} Sub4910;

void seed_burst_volley_start(Sub4910 *a0) {
    float vec[4];

    ego_task_init(&a0->task, seed_burst_volley_task, a0);
    ego_task_push_back((EgoTaskTag *)g_task_tag, &a0->task);

    a0->unk20 = 0;
    a0->unk18 = 0.0f;
    a0->unk1C = 0.0f;

    ego_vec_init(&a0->pos, (EgoNode *)g_scene_root);
    vec[0] = 0.0f;
    vec[1] = -7.5f;
    vec[2] = -10.0f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(&a0->pos.v, g_caster_world_mtx, vec);

    ego_vec_init(&a0->scl, (EgoNode *)g_scene_root);
    a0->scl.v.x = 1.0f;
    a0->scl.v.y = 1.0f;
    a0->scl.v.z = 1.0f;
    a0->scl.v.w = 0.35999998f;
    ego_std_mat_init(&a0->mat, (EgoNode *)g_scene_root, (EgoStdMat *)g_root_mat, &a0->pos, (EgoIVec *)g_caster_ang, &a0->scl);

    ego_se_init(&g_scene_se, (EgoNode *)g_scene_root, (EgoStdMat *)g_target_mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_se, 0);

    sceVu0CopyVector(&a0->unk9E0, g_target_pos_vec);
    a0->unk9E0.y -= g_target_scale_y * 10.0f;
}
