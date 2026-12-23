#include "camisade.h"
#include "ovl_resident.h"

void camisade_impact_hit_start(Burst *burst, EgoChr *target, EgoChr *caster)
{
    ego_task_init(&burst->task, camisade_impact_hit_task, burst);
    ego_task_push_back(&D_01B00A10, &burst->task);

    ego_vec_init(&burst->position, &D_01B00A28);
    ego_chr_get_optpos17(target, &burst->position.v);
    burst->position.v.w = 1.0f;
    ego_ivec_init(&burst->rotation, &D_01B00A28);
    ego_chr_get_yaw16(caster, &burst->rotation.v);
    ego_vec_init(&burst->scale, &D_01B00A28);
    ego_chr_get_clamped_width(target, &burst->scale.v, 10.0f, 20.0f);
    burst->scale.v.w *= 0.25f;
    ego_std_mat_init(&burst->mat, &D_01B00A28, &D_01B00800, &burst->position, &burst->rotation, &burst->scale);
    burst->state = 0;
}
