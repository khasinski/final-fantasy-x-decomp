#include "attack_objects.h"
#include "shared/battle/resident_api.h"

void camisade_leap_burst_start(Burst *burst, EgoFloat4 *position, EgoIVec *rotation)
{
    ego_task_init(&burst->task, camisade_leap_burst_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->position, &g_scene_root);
    sceVu0CopyVector(&burst->position.v, position);
    ego_ivec_init(&burst->rotation, &g_scene_root);
    ego_ivec_visit(rotation, g_ego_visit_mark);
    burst->rotation.v.x = rotation->v.x;
    burst->rotation.v.y = rotation->v.y;
    burst->rotation.v.z = rotation->v.z;
    ego_vec_init(&burst->scale, &g_scene_root);
    burst->scale.v.x = 1.0f;
    burst->scale.v.y = 1.0f;
    burst->scale.v.z = 1.0f;
    burst->scale.v.w = 1.0f;
    ego_std_mat_init(&burst->mat, &g_scene_root, &g_root_mat, &burst->position, &burst->rotation, &burst->scale);
    ego_part_init(&burst->part, &g_effect_root, &burst->mat, g_particle_cfg, &g_particle_heap_mgr, 0);
    screen_shake_start(&g_screen_shake, 0.0f, 0.0f, 5.0f, 12.0f, 1.0f, 0.0f, 5.0f, 0);

    TkSetVibrateStream(7, 1, op_oef2_a_get(g_effect_oef2, 5, 0));
    burst->state = 0;
}
