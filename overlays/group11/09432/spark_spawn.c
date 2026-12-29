#include "sparks.h"
#include "shared/battle/resident_api.h"

extern void ego_spark_cleanup_task(EgoTaskCall *);

void ego_spark_spawn(EgoSpark *spark, EgoFloat4 *position, float size)
{
    ego_task_init(&spark->task, ego_spark_cleanup_task, spark);
    ego_task_push_back(&g_task_tag, &spark->task);

    ego_vec_init(&spark->position, &g_scene_root);
    sceVu0CopyVector(&spark->position.v, position);
    spark->position.v.w = 1.0f;

    ego_vec_init(&spark->scale, &g_scene_root);
    spark->scale.v.z = spark->scale.v.y = spark->scale.v.x = 1.0f;
    spark->scale.v.w = size * 0.25f + 0.1f;

    ego_std_mat_init(&spark->transform, &g_scene_root, &g_root_mat, &spark->position, &g_root_rot, &spark->scale);
    ego_part_init(&spark->part, &g_effect_root, &spark->transform, g_particle_cfg, &g_particle_heap_mgr, 0);
    spark->state = 0;
}
