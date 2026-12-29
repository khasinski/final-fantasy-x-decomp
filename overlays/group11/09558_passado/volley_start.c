#include "attack_objects.h"

void passado_volley_start(EffectBatch *s, EgoStdMat *source, EgoStdMat *target, EgoChr *targetChr, EgoIVec *rotation)
{
    s32 i;

    ego_task_init(&s->task, passado_volley_task, s);
    ego_task_push_back(&D_01B00B80, &s->task);

    ego_vec_init(&s->origin, &D_01B00B98);
    s->origin.v.x = 0.0f;
    s->origin.v.y = -4.5f;
    s->origin.v.z = -3.2f;
    s->origin.v.w = 1.0f;
    ego_vec_init(&s->scale, &D_01B00B98);
    s->scale.v.x = 1.0f;
    s->scale.v.y = 1.0f;
    s->scale.v.z = 1.0f;
    s->scale.v.w = 75.0f;
    ego_std_mat_init(&s->transform, &D_01B00B98, source, &s->origin, &D_01B00940, &s->scale);
    ego_part_init(&s->part, &D_01B00BB8, &s->transform, D_01B110FC, &D_01B110D0, 1);

    for (i = 0; i < 5; i++) {
        s->meshes[i].state = 20000;
        s->secondary[i].state = 20000;
    }
    s->rotation = rotation;
    s->targetChr = targetChr;
    s->target = target;
    s->source = source;
    s->state = 0;
}
