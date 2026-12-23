#include "camisade.h"
#include "ovl_resident.h"

void camisade_leap_burst_start(Burst *burst, EgoFloat4 *position, EgoIVec *rotation)
{
    ego_task_init(&burst->task, camisade_leap_burst_task, burst);
    ego_task_push_back(&D_01B00A10, &burst->task);

    ego_vec_init(&burst->position, &D_01B00A28);
    sceVu0CopyVector(&burst->position.v, position);
    ego_ivec_init(&burst->rotation, &D_01B00A28);
    ego_ivec_visit(rotation, D_01B00A24);
    burst->rotation.v.x = rotation->v.x;
    burst->rotation.v.y = rotation->v.y;
    burst->rotation.v.z = rotation->v.z;
    ego_vec_init(&burst->scale, &D_01B00A28);
    burst->scale.v.x = 1.0f;
    burst->scale.v.y = 1.0f;
    burst->scale.v.z = 1.0f;
    burst->scale.v.w = 1.0f;
    ego_std_mat_init(&burst->mat, &D_01B00A28, &D_01B00800, &burst->position, &burst->rotation, &burst->scale);
    ego_part_init(&burst->part, &D_01B00A48, &burst->mat, D_01B1055C, &D_01B10530, 0);
    screen_shake_start(&D_01B00A68, 0.0f, 0.0f, 5.0f, 12.0f, 1.0f, 0.0f, 5.0f, 0);

    TkSetVibrateStream(7, 1, op_oef2_a_get(D_01B00640, 5, 0));
    burst->state = 0;
}
