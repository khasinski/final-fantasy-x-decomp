#include "common.h"
#include "event_camera.h"
#include "ego_objects.h"
#include "ovl_resident.h"
#include "externs.h"

extern EgoTaskTag g_sym_0b00;
extern EgoNode g_sym_0b40;

extern void anima_summon_event_camera_task(EgoTaskCall *);
extern void EgdBlur_init_zero_flag(void *);

extern void MsCameraGetPosNow(s32, float *);

static __inline__ void call_egd_blur_init_zero_flag(EgoNode *blur, EgoNode *parent) {
    struct { EgoNode *blur; EgoNode *parent; } m;
    m.blur = blur;
    m.parent = parent;
    EgdBlur_init_zero_flag(&m);
}

void anima_summon_event_camera_start(AnimaEventCamera *s0) {
    ego_task_init(&s0->task, anima_summon_event_camera_task, s0);
    ego_task_push_back(&g_sym_0b00, &s0->task);

    ego_ivec_init(&s0->rotation, &g_sym_0b20);
    s0->rotation.v.x = 0;
    s0->rotation.v.y = 0;
    s0->rotation.v.z = 0;
    ego_std_mat_init(
        &s0->eye, &g_sym_0b20, &g_sym_0de0,
        &g_sym_0860, &s0->rotation, &g_sym_0890
    );

    s0->eye.order = 1;
    ego_vec_init(&s0->eyeOffset, &g_sym_0b20);
    MsCameraGetPosNow(1, &s0->eyeOffset.v.x);
    s0->eyeOffset.v.w = 1.0f;

    ego_vec_init(&s0->targetOffset, &g_sym_0b20);
    MsCameraGetPosNow(0, &s0->targetOffset.v.x);
    s0->targetOffset.v.w = 1.0f;

    ego_cam_mat_init(&g_camera_mat, &g_sym_0b20, &g_sym_08f0, 0, 0, 0, &s0->targetOffset, &g_sym_1fc0, &s0->eyeOffset, &g_sym_08f0);
    g_camera_mat.damp = 1.0f;

    call_egd_blur_init_zero_flag(&s0->blur, &g_sym_0b40);
    s0->blurAlpha = 1;

    ego_blur_init(&g_screen_blur, &g_sym_0b40, &g_sym_22f0, &g_sym_08f0);

    yiSetDrawMask(yiGetDrawMask() & ~4U);

    ego_bg_val_init(&g_bg_light, &g_sym_0b40);

    s0->elapsed = s0->phaseTime = 0.0f;
    g_sym_0b18 = 0;
}
