#include "death_work.h"

#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern void ego_death_burst_wait_task(EgoTaskCall *);

void ego_death_burst_start(DeathBurst *burst, void *position, float unused) {
    ego_task_init(&burst->task, ego_death_burst_wait_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->position, &g_scene_root);
    sceVu0CopyVector(&burst->position.v, position);
    burst->position.v.w = 1.0f;

    ego_vec_init(&burst->scale, &g_scene_root);
    burst->scale.v.x = 1.0f;
    burst->scale.v.y = 1.0f;
    burst->scale.v.z = 1.0f;
    burst->scale.v.w = 0.2f;

    ego_std_mat_init(&burst->transform, &g_scene_root, &g_root_mat, &burst->position, &g_root_rot, &burst->scale);
    ego_part_init(&burst->particle, &g_effect_root, &burst->transform, g_particle_cfg, &g_particle_heap_mgr, 1);

    burst->state = 0;
}
