#include "attack_objects.h"
#include "scene_resources.h"

extern void razzia_target_hit_task(EgoTaskCall *);

void razzia_target_hit_start(RazziaTargetHit *o, EgoChr *target, EgoChr *sandy, int targetFlying)
{
    ego_task_init(&o->task, razzia_target_hit_task, o);
    ego_task_push_back(&g_task_tag, &o->task);

    ego_vec_init(&o->position, &g_scene_root);
    ego_chr_get_optpos17_grounded(target, &o->position.v, targetFlying == 0);
    o->position.v.w = 1.0f;
    o->position.v.y -= 0.2f;

    ego_ivec_init(&o->rotation, &g_scene_root);
    ego_chr_get_yaw16(sandy, &o->rotation.v);

    ego_vec_init(&o->scale, &g_scene_root);
    ego_chr_get_clamped_width(target, &o->scale.v, 10.0f, 18.0f);
    o->scale.v.w *= 0.08400001f;

    ego_std_mat_init(&o->transform, &g_scene_root, &g_root_mat, &o->position, &o->rotation, &o->scale);

    ego_vec_init(&o->groundPosition, &g_scene_root);
    ego_chr_get_optpos17_grounded(target, &o->groundPosition.v, 1);
    o->groundPosition.v.w = 1.0f;
    o->groundPosition.v.y -= 0.2f;

    ego_vec_init(&o->groundScale, &g_scene_root);
    ego_chr_get_clamped_width(target, &o->groundScale.v, 10.0f, 18.0f);
    o->groundScale.v.w *= 0.08400001f;

    ego_std_mat_init(&o->groundTransform, &g_scene_root, &g_root_mat, &o->groundPosition, &o->rotation, &o->groundScale);

    o->state = 0;
    o->targetFlying = targetFlying;
}
