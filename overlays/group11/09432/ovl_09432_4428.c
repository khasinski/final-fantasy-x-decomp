#include "ego_spark.h"
#include "ovl_resident.h"

extern void ego_spark_cleanup_task(EgoTaskCall *);

void ego_spark_spawn(EgoSpark *spark, EgoFloat4 *position, float size)
{
    ego_task_init(&spark->task, ego_spark_cleanup_task, spark);
    ego_task_push_back(&D_01B00B50, &spark->task);

    ego_vec_init(&spark->position, &D_01B00B68);
    sceVu0CopyVector(&spark->position.v, position);
    spark->position.v.w = 1.0f;

    ego_vec_init(&spark->scale, &D_01B00B68);
    spark->scale.v.z = spark->scale.v.y = spark->scale.v.x = 1.0f;
    spark->scale.v.w = size * 0.25f + 0.1f;

    ego_std_mat_init(&spark->transform, &D_01B00B68, &D_01B00940, &spark->position, &D_01B00910, &spark->scale);
    ego_part_init(&spark->part, &D_01B00B88, &spark->transform, D_01B0FA7C, &D_01B0FA50, 0);
    spark->state = 0;
}
