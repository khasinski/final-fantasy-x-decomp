#include "attack_objects.h"
#include "shared/particle/particle_config.h"
#include "shared/battle/resident_api.h"
#include "scene_resources.h"

extern void razzia_lance_trail_task(EgoTaskCall *);

void razzia_lance_trail_start(RazziaLanceTrail *o, EgoStdMat *source, int end)
{
    ego_task_init(&o->task, razzia_lance_trail_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->position, &g_scene_root);
    sceVu0CopyVector(&o->position.v, &source->worldMatrix[3]);

    ego_vec_init(&o->scale, &g_scene_root);
    sceVu0CopyVector(&o->scale.v, &source->scaleNode->v);
    o->scale.v.w *= 350.0f;

    ego_ivec_init(&o->rotation, &g_scene_root);
    o->rotation.v.x = source->rotationNode->v.x + 0x8000;
    o->rotation.v.y = source->rotationNode->v.y;
    o->rotation.v.z = source->rotationNode->v.z;

    ego_std_mat_init(&o->transform, &g_scene_root, &g_root_mat, &o->position, &o->rotation, &o->scale);

    o->source = source;
    o->animation = op_oef2_a_get(g_effect_oef2, 9, 0);
    o->state = 0;
    o->timer = (1 - end) * 15;
}
