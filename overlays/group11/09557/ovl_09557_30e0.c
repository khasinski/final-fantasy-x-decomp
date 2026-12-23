#include "camisade.h"
#include "ovl_resident.h"

void camisade_charge_burst_start(Burst *burst, EgoFloat4 *position, EgoIVec *rotation)
{
    ego_task_init(&burst->task, camisade_charge_burst_task, burst);
    ego_task_push_back(&D_01B00A10, &burst->task);

    ego_vec_init(&burst->position, &D_01B00A28);
    sceVu0CopyVector(&burst->position.v, position);
    burst->position.v.y -= 0.4f;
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
    burst->state = 0;
}
