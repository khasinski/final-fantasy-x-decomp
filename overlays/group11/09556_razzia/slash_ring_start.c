#include "attack_objects.h"
#include "scene_resources.h"

extern void razzia_slash_ring_task(EgoTaskCall *);

void razzia_slash_ring_start(RazziaSlashRing *o, EgoStdMat *parent)
{
    ego_task_init(&o->task, razzia_slash_ring_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->position, &g_scene_root);
    o->position.v.w = 1.0f;
    o->position.v.x = 0.0f;
    o->position.v.z = 0.0f;
    o->position.v.y = -15.0f;

    ego_ivec_init(&o->rotation, &g_scene_root);
    o->rotation.v.x = 0;
    o->rotation.v.y = 0;
    o->rotation.v.z = 0;

    ego_vec_init(&o->scale, &g_scene_root);
    o->scale.v.x = 1.0f;
    o->scale.v.y = 1.0f;
    o->scale.v.z = 1.0f;
    o->scale.v.w = 300.0f;

    ego_std_mat_init(&o->transform, &g_scene_root, parent, &o->position, &o->rotation, &o->scale);

    o->state = 0;
}
