#include "energy_ray_short.h"

extern u8 g_target_ids[];
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;
extern EgoVec g_caster_pos;
extern EgoIVec g_caster_rot;
extern EgoVec g_target_center;
extern EgoChr g_summoner_ego_chr[2];

extern void energy_ray_short_scene_task(EgoTaskCall *);

void energy_ray_short_scene_start(EnergyRayScene *scene)
{
    float weight;

    ego_task_init(&scene->task, energy_ray_short_scene_task, scene);
    ego_task_push_back(&g_task_tag, &scene->task);
    scene->state = 0;
    ego_look_ang_init(&scene->casterLook, &g_caster_rot, &g_target_center, &g_caster_pos);
    weight = 0.1f;
    scene->casterVelocity.x = 0.0f;
    scene->casterLook.weight[0] = 0.0f;
    scene->casterLook.weight[2] = 0.0f;
    scene->casterLook.offset[0] = -0x2000;
    scene->casterLook.flags[1] = 1;
    scene->casterVelocity.y = -3.0f;
    scene->casterLook.weight[1] = weight;
    ego_chr_init(&g_summoner_ego_chr[0], &g_scene_root, 1, 0);
    ego_chr_init(&g_summoner_ego_chr[1], &g_scene_root, g_target_ids[0], 0);
}
