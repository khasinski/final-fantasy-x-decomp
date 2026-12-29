#include "common.h"
#include "camera.h"
#include "shared/ego/objects.h"
#include "shared/battle/resident_api.h"
#include "scene_globals.h"

extern EgoTaskTag g_task_tag;
extern EgoNode g_effect_root;

extern void anima_summon_event_camera_task(EgoTaskCall *);

extern void MsCameraGetPosNow(s32, float *);

void anima_summon_event_camera_start(AnimaEventCamera *s0) {
    ego_task_init(&s0->task, anima_summon_event_camera_task, s0);
    ego_task_push_back(&g_task_tag, &s0->task);

    ego_ivec_init(&s0->rotation, &g_scene_root);
    s0->rotation.v.x = 0;
    s0->rotation.v.y = 0;
    s0->rotation.v.z = 0;
    ego_std_mat_init(
        &s0->eye, &g_scene_root, &g_scene_origin_pos_mat,
        &g_root_pos, &s0->rotation, &g_ego_unit_scale
    );

    s0->eye.order = 1;
    ego_vec_init(&s0->eyeOffset, &g_scene_root);
    MsCameraGetPosNow(1, &s0->eyeOffset.v.x);
    s0->eyeOffset.v.w = 1.0f;

    ego_vec_init(&s0->targetOffset, &g_scene_root);
    MsCameraGetPosNow(0, &s0->targetOffset.v.x);
    s0->targetOffset.v.w = 1.0f;

    ego_cam_mat_init(&g_camera_mat, &g_scene_root, &g_root_mat, 0, 0, 0, &s0->targetOffset, &g_prop_mat, &s0->eyeOffset, &g_root_mat);
    g_camera_mat.damp = 1.0f;

    ego_screen_blur_init(&s0->blur, &g_effect_root);
    s0->blur.alpha = 1;

    ego_blur_init(&g_screen_blur, &g_effect_root, &g_anima_bone_pos.position, &g_root_mat);

    yiSetDrawMask(yiGetDrawMask() & ~4U);

    ego_bg_val_init(&g_bg_light, &g_effect_root);

    s0->elapsed = s0->phaseTime = 0.0f;
    g_camera_state = 0;
}
