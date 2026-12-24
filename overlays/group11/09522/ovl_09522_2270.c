/* 09522 unique setup function (380 B). */
#include "jecht_bomber.h"

extern EgoStdMat g_root_mat;
extern EgoTaskTag g_task_tag;
extern EgoNode g_scene_root;

extern void jecht_bomber_hit_task(EgoTaskCall *call);
extern float MsGetChrBtlPosHeight(int id);

void jecht_bomber_hit_start(JechtBomberHit *hit, EgoChr *target)
{
    ego_task_init(&hit->task, jecht_bomber_hit_task, hit);
    ego_task_push_back(&g_task_tag, &hit->task);
    ego_vec_init(&hit->position, &g_scene_root);
    ego_chr_get_pos(target, &hit->position.v);
    hit->groundY = hit->position.v.y;
    hit->position.v.w = 1.0f;
    ego_ivec_init(&hit->rotation, &g_scene_root);
    ego_chr_get_yaw16(target, &hit->rotation.v);
    ego_vec_init(&hit->scale, &g_scene_root);
    ego_chr_get_scale(target, &hit->scale.v);
    hit->baseScaleY = hit->scale.v.y;
    ego_std_mat_init(&hit->transform, &g_scene_root, &g_root_mat, &hit->position, &hit->rotation, &hit->scale);
    ego_chr_set_org_mtx(target, &hit->transform);
    hit->height = MsGetChrBtlPosHeight(target->id);
    hit->target = target;
    hit->motionState = 0;
    hit->state = 0;
}
