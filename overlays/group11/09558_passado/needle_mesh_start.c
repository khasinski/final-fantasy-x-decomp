#include "attack_objects.h"
#include "shared/battle/resident_api.h"

void passado_needle_mesh_start(MeshEffect *s, EgoStdMat *parent, EgoVec *origin)
{
    ego_task_init(&s->task, passado_needle_mesh_task, s);
    ego_task_push_back(&D_01B00B80, &s->task);

    ego_vec_init(&s->position, &D_01B00B98);
    s->position.v.x = origin->v.x;
    s->position.v.y = -0.5f;
    s->position.v.z = origin->v.z;
    s->position.v.w = 1.0f;
    ego_vec_init(&s->scale, &D_01B00B98);
    s->scale.v.x = 1.0f;
    s->scale.v.y = 1.0f;
    s->scale.v.z = 1.0f;
    s->scale.v.w = 0.049999997f;
    ego_std_mat_init(&s->transform, &D_01B00B98, parent, &s->position, &D_01B00940, &s->scale);
    ego_omd_init(&s->draw, &D_01B00BB8, &s->transform, op_oef2_a_get(D_01B007A8, 4, 0));
    s->state = 0;
    s->draw.alpha = 0x40;
}
