#include "scene.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern EgoVec g_ego_unit_scale;
extern EgoIVec g_root_rot;
extern EgoStdMat g_root_mat;
extern void meteor_rock_task(EgoTaskCall *);

void meteor_rock_start(MeteorRock *rock, void *center, int yaw, EgoChr **targets, int targetCount)
{
    ego_task_init(&rock->task, meteor_rock_task, rock);
    ego_task_push_back(&g_task_tag, &rock->task);

    rock->targets = targets;
    rock->targetCount = targetCount;

    ego_vec_init(&rock->groundPosition, &g_scene_root);
    sceVu0CopyVector(&rock->groundPosition.v.x, center);
    rock->groundPosition.v.x += (frnd() - 1.49f) * 70.0f;
    rock->groundPosition.v.y -= 0.2f;
    rock->groundPosition.v.z += (frnd() - 1.49f) * 70.0f;
    rock->groundPosition.v.w = 1.0f;

    ego_ivec_init(&rock->rotation, &g_scene_root);
    rock->rotation.v.x = 0;
    rock->rotation.v.y = yaw - 16384;
    rock->rotation.v.z = (MsRnd() & 0x400) + 1308;

    ego_std_mat_init(
        &rock->groundTransform, &g_scene_root, &g_root_mat,
        &rock->groundPosition, &rock->rotation, &g_ego_unit_scale
    );

    ego_vec_init(&rock->fallPosition, &g_scene_root);
    rock->groundY = rock->groundPosition.v.y;
    rock->fallPosition.v.x = 0.0f;
    rock->fallPosition.v.y = -200.0f;
    rock->fallPosition.v.z = 0.0f;
    rock->fallPosition.v.w = 1.0f;

    rock->size = frnd() - 0.99f;

    ego_vec_init(&rock->scale, &g_scene_root);
    rock->scale.v.x = 1.0f;
    rock->scale.v.y = 1.0f;
    rock->scale.v.z = 1.0f;
    rock->scale.v.w = rock->size * 1.5f + 0.5f;

    ego_std_mat_init(
        &rock->transform, &g_scene_root, &rock->groundTransform,
        &rock->fallPosition, &g_root_rot, &rock->scale
    );

    rock->fallSpeed = (1.0f - rock->size) * 3.0f + 3.0f;

    ego_part_init(
        &rock->particle, &g_effect_root, &rock->transform,
        g_particle_cfg, &g_particle_heap_mgr, 2
    );

    rock->state = 0;
}
