#include "death_scene.h"

#include "ovl_resident.h"
#include "externs.h"

extern void ego_death_burst_wait_task(EgoTaskCall *);

void ego_death_burst_start(DeathBurst *burst, void *position) {
    ego_task_init(&burst->task, ego_death_burst_wait_task, burst);
    ego_task_push_back(&D_01B009E0, &burst->task);

    ego_vec_init(&burst->position, &D_01B009F8);
    sceVu0CopyVector(&burst->position.v, position);
    burst->position.v.w = 1.0f;

    ego_vec_init(&burst->scale, &D_01B009F8);
    burst->scale.v.x = 1.0f;
    burst->scale.v.y = 1.0f;
    burst->scale.v.z = 1.0f;
    burst->scale.v.w = 0.2f;

    ego_std_mat_init(&burst->transform, &D_01B009F8, &D_01B007D0, &burst->position, &D_01B007A0, &burst->scale);
    ego_part_init(&burst->particle, &D_01B00A18, &burst->transform, D_01B12D24, &D_01B12CF8, 1);

    burst->state = 0;
}
