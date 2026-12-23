#include "razzia.h"
#include "externs.h"

extern void razzia_target_hit_task(EgoTaskCall *);

void razzia_target_hit_start(RazziaTargetHit *o, EgoChr *target, EgoChr *sandy, int targetFlying)
{
    ego_task_init(&o->task, razzia_target_hit_task, o);
    ego_task_push_back(&D_01B008D0, &o->task);

    ego_vec_init(&o->position, &D_01B008E8);
    ego_chr_get_optpos17_grounded(target, &o->position.v, targetFlying == 0);
    o->position.v.w = 1.0f;
    o->position.v.y -= 0.2f;

    ego_ivec_init(&o->rotation, &D_01B008E8);
    ego_chr_get_yaw16(sandy, &o->rotation.v);

    ego_vec_init(&o->scale, &D_01B008E8);
    ego_chr_get_clamped_width(target, &o->scale.v, 10.0f, 18.0f);
    o->scale.v.w *= 0.08400001f;

    ego_std_mat_init(&o->transform, &D_01B008E8, &D_01B006C0, &o->position, &o->rotation, &o->scale);

    ego_vec_init(&o->groundPosition, &D_01B008E8);
    ego_chr_get_optpos17_grounded(target, &o->groundPosition.v, 1);
    o->groundPosition.v.w = 1.0f;
    o->groundPosition.v.y -= 0.2f;

    ego_vec_init(&o->groundScale, &D_01B008E8);
    ego_chr_get_clamped_width(target, &o->groundScale.v, 10.0f, 18.0f);
    o->groundScale.v.w *= 0.08400001f;

    ego_std_mat_init(&o->groundTransform, &D_01B008E8, &D_01B006C0, &o->groundPosition, &o->rotation, &o->groundScale);

    o->state = 0;
    o->targetFlying = targetFlying;
}
