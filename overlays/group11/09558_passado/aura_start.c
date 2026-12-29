#include "attack_objects.h"

void passado_muzzle_aura_start(AttachedEffect *s, EgoStdMat *source)
{
    ego_task_init(&s->task, passado_muzzle_aura_task, s);
    ego_task_push_back(&g_task_tag, &s->task);

    ego_vec_init(&s->origin, &g_scene_root);
    s->origin.v.x = 0.0f;
    s->origin.v.y = -4.5f;
    s->origin.v.z = -1.5f;
    s->origin.v.w = 1.0f;
    ego_vec_init(&s->scale, &g_scene_root);
    s->scale.v.x = 1.0f;
    s->scale.v.y = 1.0f;
    s->scale.v.z = 1.0f;
    s->scale.v.w = 120.0f;
    ego_std_mat_init(&s->transform, &g_scene_root, source, &s->origin, &g_root_rot, &s->scale);
    ego_part_init(&s->part, &g_effect_root, &s->transform, g_particle_cfg, &g_particle_heap_mgr, 0);
    s->state = 0;
}
