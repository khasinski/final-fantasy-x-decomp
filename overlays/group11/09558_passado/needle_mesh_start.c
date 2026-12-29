#include "attack_objects.h"
#include "shared/battle/resident_api.h"

void passado_needle_mesh_start(MeshEffect *s, EgoStdMat *parent, EgoVec *origin)
{
    ego_task_init(&s->task, passado_needle_mesh_task, s);
    ego_task_push_back(&g_task_tag, &s->task);

    ego_vec_init(&s->position, &g_scene_root);
    s->position.v.x = origin->v.x;
    s->position.v.y = -0.5f;
    s->position.v.z = origin->v.z;
    s->position.v.w = 1.0f;
    ego_vec_init(&s->scale, &g_scene_root);
    s->scale.v.x = 1.0f;
    s->scale.v.y = 1.0f;
    s->scale.v.z = 1.0f;
    s->scale.v.w = 0.049999997f;
    ego_std_mat_init(&s->transform, &g_scene_root, parent, &s->position, &g_root_rot, &s->scale);
    ego_omd_init(&s->draw, &g_effect_root, &s->transform, op_oef2_a_get(g_effect_oef2, 4, 0));
    s->state = 0;
    s->draw.alpha = 0x40;
}
