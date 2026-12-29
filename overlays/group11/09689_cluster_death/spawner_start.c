#include "death_work.h"
#include "shared/battle/resident_api.h"
#include "scene_state.h"

extern void ego_death_burst_spawner_task(EgoTaskCall *);
extern float g_burst_origin_offset_z;

void ego_death_burst_spawner_start(DeathBurstSpawner *spawner, EgoChr *character) {
    EgoFloat4 matrix[4];
    EgoFloat4 offset;
    s32 i;

    ego_task_init(&spawner->task, ego_death_burst_spawner_task, spawner);
    ego_task_push_back(&g_task_tag, &spawner->task);

    for (i = 0; i < 2; i++) {
        spawner->bursts[i].state = 20000;
    }

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = g_burst_origin_offset_z;
    offset.w = 1.0f;
    ego_chr_get_root_mtx(character, matrix);
    sceVu0ApplyMatrix(spawner->position, matrix, &offset);

    spawner->source = character;
    spawner->count = 0;
    spawner->timer = 0;
    spawner->state = 0;
}
