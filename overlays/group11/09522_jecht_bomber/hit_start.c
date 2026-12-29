/* 09522: Jecht Bomber, start of the hit. */
#include "scene.h"
#include "shared/battle/resident_api.h"

void jecht_bomber_hit_start(HitEffect *w, EgoChr *target)
{
    ego_task_init(&w->task, jecht_bomber_hit_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    ego_vec_init(&w->origin, &g_scene_root);
    ego_chr_get_pos(target, &w->origin.v);
    w->groundY = w->origin.v.y;
    w->origin.v.w = 1.0f;
    ego_ivec_init(&w->rotation, &g_scene_root);
    ego_chr_get_yaw16(target, &w->rotation.v);
    ego_vec_init(&w->scale, &g_scene_root);
    ego_chr_get_scale(target, &w->scale.v);
    w->scaleY = w->scale.v.y;
    ego_std_mat_init(&w->transform, &g_scene_root, &g_root_mat, &w->origin, &w->rotation, &w->scale);
    ego_chr_set_org_mtx(target, &w->transform);
    w->height = MsGetChrBtlPosHeight(target->id);
    w->target = target;
    w->reaction = 0;
    w->state = 0;
}
