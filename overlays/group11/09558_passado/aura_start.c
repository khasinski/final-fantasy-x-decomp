#include "attack_objects.h"

void passado_muzzle_aura_start(AttachedEffect *s, EgoStdMat *source)
{
    ego_task_init(&s->task, passado_muzzle_aura_task, s);
    ego_task_push_back(&D_01B00B80, &s->task);

    ego_vec_init(&s->origin, &D_01B00B98);
    s->origin.v.x = 0.0f;
    s->origin.v.y = -4.5f;
    s->origin.v.z = -1.5f;
    s->origin.v.w = 1.0f;
    ego_vec_init(&s->scale, &D_01B00B98);
    s->scale.v.x = 1.0f;
    s->scale.v.y = 1.0f;
    s->scale.v.z = 1.0f;
    s->scale.v.w = 120.0f;
    ego_std_mat_init(&s->transform, &D_01B00B98, source, &s->origin, &D_01B00940, &s->scale);
    ego_part_init(&s->part, &D_01B00BB8, &s->transform, D_01B110FC, &D_01B110D0, 0);
    s->state = 0;
}
