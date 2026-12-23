#include "razzia.h"
#include "externs.h"

extern void razzia_lance_aura_task(EgoTaskCall *);

/* `end` is 0 or 1, the end of the lance. */
void razzia_lance_aura_start(RazziaLanceAura *o, EgoStdMat *parent, int end)
{
    ego_task_init(&o->task, razzia_lance_aura_task, o);
    ego_task_push_back(&D_01B008D0, &o->task);

    ego_vec_init(&o->position, &D_01B008E8);
    o->position.v.w = 1.0f;
    o->position.v.x = 0.0f;
    o->position.v.y = 0.0f;
    o->position.v.z = 0.0f;

    ego_ivec_init(&o->rotation, &D_01B008E8);
    o->rotation.v.x = 0;
    o->rotation.v.y = 0;
    o->rotation.v.z = 0x4000;

    ego_vec_init(&o->scale, &D_01B008E8);
    o->scale.v.x = 1.0f;
    o->scale.v.y = 1.0f;
    o->scale.v.z = 1.0f - end * 2.0f;
    o->scale.v.w = 0.2f;

    ego_std_mat_init(&o->transform, &D_01B008E8, parent, &o->position, &o->rotation, &o->scale);

    o->state = 0;
    o->delay = (1 - end) * 10;
}
