#include "common.h"
#include "shared/ego/objects.h"
#include "anima_scene.h"

extern EgoTaskTag g_task_tag;
extern EgoNode g_viewport_parent_root;

extern void anima_summon_viewport_task(EgoTaskCall *);

extern s32 MsCameraGet(s32, s32, s32);
extern void MsSetScreenInfo(u32, s32, s32);
extern void MsSetScreenData(u32, s32, s32, s32, s32, s32, s32);
extern void MsSetDrawData(u32, s32, s32, s32, s32);
extern void Sg_AccSetAlpha(s32, s32);

void anima_summon_viewport_start(AnimaViewport *view, EgoStdMat *parent) {
    ego_task_init(&view->task, anima_summon_viewport_task, view);
    ego_task_push_back(&g_task_tag, &view->task);

    view->cameraId = MsCameraGet(1, 1, 7);
    MsSetScreenInfo(0, 1, 0);
    MsSetScreenInfo(1, 1, 1);
    MsSetScreenData(0, 0, 0, 0x200, 0x1A0, 0, -1);
    MsSetDrawData(0, 0, 0, 0x200, 0x1A0);
    MsSetScreenData(1, 0, 0, 0x200, 0x1A0, 1, -1);
    MsSetDrawData(1, 0, 0, 0x200, 0x1A0);
    Sg_AccSetAlpha(0x28, 0x14);

    ego_vec_init(&view->position, &g_viewport_parent_root);
    view->position.v.x = 1.0f;
    view->position.v.w = 1.0f;
    view->position.v.z = 0.0f;
    view->position.v.y = -15.0f;

    ego_vec_init(&view->scale, &g_viewport_parent_root);
    view->scale.v.x = 1.0f;
    view->scale.v.y = 1.0f;
    view->scale.v.z = 1.0f;
    view->scale.v.w = 1000.0f;

    ego_ivec_init(&view->rotation, &g_viewport_parent_root);
    view->rotation.v.x = 0x1000;
    view->rotation.v.y = -0x1000;
    view->rotation.v.z = 0;
    ego_std_mat_init(&view->frame, &g_viewport_parent_root, parent, &view->position, &view->rotation, &view->scale);

    ego_rt_pos2_init(&view->eyePoint, &g_viewport_parent_root, &view->frame);
    view->eyePoint.translation[0] = 0.0f;
    view->eyePoint.translation[1] = 0.0f;
    view->eyePoint.translation[2] = -10.0f;

    ego_rt_pos2_init(&view->targetPoint, &g_viewport_parent_root, &view->frame);

    view->eye = &view->eyePoint.node;
    view->target = &view->targetPoint.node;
    view->parent = parent;
    view->targetPoint.translation[0] = 0.0f;
    view->targetPoint.translation[1] = 0.0f;
    view->targetPoint.translation[2] = 0.0f;
    view->state = 0;
}
