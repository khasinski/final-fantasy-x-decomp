#include "triumphant_grasp.h"
#include "externs.h"

extern void triumphant_grasp_scale_task(EgoTaskCall *);

void triumphant_grasp_scale_start(GraspScale *o, EgoStdMat *parent, EgoVec *position) {
    ego_task_init(&o->task, triumphant_grasp_scale_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->scale, &g_scene_root);
    o->scale.v.x = 1.0f;
    o->scale.v.y = 1.0f;
    o->scale.v.z = 1.0f;
    o->scale.v.w = 0.0f;
    ego_std_mat_init(&o->transform, &g_scene_root, parent, position, &g_root_rot, &o->scale);
    ego_part_init(&o->particle, &g_effect_root, &o->transform, g_particle_cfg, &g_particle_heap_mgr, 0);

    o->minSize = 0.0f;
    o->w1C = 0;
    o->state = 0;
}
