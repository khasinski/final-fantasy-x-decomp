#include "attack_objects.h"
#include "shared/battle/resident_api.h"

void camisade_impact_hit_start(Burst *burst, EgoChr *target, EgoChr *caster)
{
    ego_task_init(&burst->task, camisade_impact_hit_task, burst);
    ego_task_push_back(&g_task_tag, &burst->task);

    ego_vec_init(&burst->position, &g_scene_root);
    ego_chr_get_optpos17(target, &burst->position.v);
    burst->position.v.w = 1.0f;
    ego_ivec_init(&burst->rotation, &g_scene_root);
    ego_chr_get_yaw16(caster, &burst->rotation.v);
    ego_vec_init(&burst->scale, &g_scene_root);
    ego_chr_get_clamped_width(target, &burst->scale.v, 10.0f, 20.0f);
    burst->scale.v.w *= 0.25f;
    ego_std_mat_init(&burst->mat, &g_scene_root, &g_root_mat, &burst->position, &burst->rotation, &burst->scale);
    burst->state = 0;
}
