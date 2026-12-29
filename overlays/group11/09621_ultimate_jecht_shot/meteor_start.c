#include "shot_work.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"

extern EgoTaskTag g_task_tag;
extern EgoFloat4 g_meteor_start_offset;            /* way of the meteor */

extern void jecht_shot_meteor_task(EgoTaskCall *);
extern struct Chr *Ch_Allocate(s32 id);

/* The meteor starts high above `frame`; its model turns with the rotation of that matrix. */
void jecht_shot_meteor_start(Meteor *w, EgoStdMat *hand, EgoStdMat *frame, ScreenShake *shake)
{
    EgoFloat4 target;
    EgoFloat4 start;

    ego_task_init(&w->task, jecht_shot_meteor_task, w);
    ego_task_push_back(&g_task_tag, &w->task);
    ChN_ReadSystemMGRP(0x301E, 1);
    ego_chr_init_from_handle(&w->model, &g_scene_root, Ch_Allocate(0x301E), 0);
    ego_chr_set_clip(&w->model, 0);
    ego_chr_set_transparent(&w->model, 0.0f, 0);
    ego_ivec_init(&w->sourceRotation, &g_scene_root);
    w->sourceRotation.v.x = frame->rotationNode->v.x - 0x2000;
    w->sourceRotation.v.y = frame->rotationNode->v.y + 0x4000;
    w->sourceRotation.v.z = frame->rotationNode->v.z;
    ego_add_ivec_init(&w->spin, &w->sourceRotation);
    w->spin.v.x = 0;
    w->spin.v.y = 0;
    w->spin.v.z = -0x800;
    ego_vec_init(&w->modelScale, &g_scene_root);
    w->modelScale.v.x = 1.0f;
    w->modelScale.v.y = 1.0f;
    w->modelScale.v.z = 1.0f;
    w->modelScale.v.w = 0.004f;
    ego_mov_mat_init_scaled(&w->tracking, &g_scene_root, &g_root_mat, &w->sourceRotation, &w->modelScale, &w->model);
    w->tracking.base.order = 4;
    target.x = 0.0f;
    target.y = -75000.0f;
    target.z = -25000.0f;
    target.w = 1.0f;
    sceVu0ApplyMatrix(&w->target, frame->worldMatrix, &target);
    start.x = 0.0f;
    start.y = -600000.0f;
    start.z = -450000.0f;
    start.w = 1.0f;
    sceVu0ApplyMatrix(&w->start, frame->worldMatrix, &start);
    sceVu0CopyVector(&w->tracking.position, &w->start);
    sceVu0CopyVector(&g_meteor_pos, &w->start);
    sceVu0SubVector(&g_meteor_start_offset, &start, &target);
    ego_chr_set_org_mtx(&w->model, &w->tracking.base);
    w->frame = frame;
    w->state = 0;
    w->hand = hand;
    w->shake = shake;
}
