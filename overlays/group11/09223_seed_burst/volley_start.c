#include "scene.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern void seed_burst_volley_task(EgoTaskCall *);

extern EgoSe g_scene_se;
extern EgoVec g_root_pos;
extern float g_caster_world_mtx[4][4];
extern u8 g_target_pos_vec[];
extern struct Oef2Hdr *g_effect_oef2;
extern float g_target_scale_y;

void seed_burst_volley_start(SeedBurstVolley *volley) {
    float vec[4];

    ego_task_init(&volley->task, seed_burst_volley_task, volley);
    ego_task_push_back(&g_task_tag, &volley->task);

    volley->firedCount = 0;
    volley->elapsed = 0.0f;
    volley->nextFireTime = 0.0f;

    ego_vec_init(&volley->pos, &g_scene_root);
    vec[0] = 0.0f;
    vec[1] = -7.5f;
    vec[2] = -10.0f;
    vec[3] = 1.0f;
    sceVu0ApplyMatrix(&volley->pos.v, g_caster_world_mtx, vec);

    ego_vec_init(&volley->scl, &g_scene_root);
    volley->scl.v.x = 1.0f;
    volley->scl.v.y = 1.0f;
    volley->scl.v.z = 1.0f;
    volley->scl.v.w = 0.35999998f;
    ego_std_mat_init(&volley->mat, &g_scene_root, &g_root_mat, &volley->pos, &g_caster_ang, &volley->scl);

    ego_se_init(&g_scene_se, &g_scene_root, &g_target_mat, &g_root_pos, g_effect_oef2, 0);
    ego_se_start(&g_scene_se, 0);

    sceVu0CopyVector(&volley->targetPos, g_target_pos_vec);
    volley->targetPos.y -= g_target_scale_y * 10.0f;
}
