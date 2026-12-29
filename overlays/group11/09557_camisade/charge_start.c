#include "attack_objects.h"
#include "shared/battle/resident_api.h"

void camisade_charge_burst_start(Burst *burst, EgoFloat4 *position, EgoIVec *rotation)
{
    ego_task_init(&burst->task, camisade_charge_burst_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->position, &g_scene_root);
    sceVu0CopyVector(&burst->position.v, position);
    burst->position.v.y -= 0.4f;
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
    burst->state = 0;
}
