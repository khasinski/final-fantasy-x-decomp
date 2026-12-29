#include "vu0.h"
#include "scene_work.h"
#include "shared/battle/resident_api.h"

#define VEC_COPY(dst, src) MMI_COPY_VEC_A3(dst, src)

extern u8 g_particle_mgr[];

extern void *particle_mgr_start(void *, void *, int, float, int, int, int);
extern void effect_screen_blur_start(BlurTrack *, int);
extern void effect_screen_shake_start(ParticleShake *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);
extern void effect_zoom_blur_start(void *, int);

void rock_swirl_darken_and_focus(void)
{
    RockSwirlScene *work = g_scene_work;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(&work->darken, 20, 0, 1.0f, 0.5f);
}

void rock_swirl_burst_and_zoom_blur(void)
{
    RockSwirlScene *work = g_scene_work;
    P8PObj *burst = &work->burst;
    BlurTrack *blur;
    ParticleShake *shake;
    ScreenProjection *zoom_blur;
    float ground;
    float y;

    particle_mgr_start(g_particle_mgr, burst, 2, 0.3f, 21, 0, 0);
    VEC_COPY(&work->burst.trans, &work->targetStart);
    y = burst->trans.v.y - 2.0f;
    burst->rot.v.y = work->targetYaw;
    blur = &work->blur;
    shake = &work->shake;
    work->blur.onFinish = 0;
    burst->trans.v.y = y;
    blur->start = 40;
    blur->end = 0;
    blur->delay = 50;
    ground = work->targetStart.y;
    work->casterPosition.y = ground;
    work->targetPosition.y = ground - 9.0f;
    work->targetMatrix[3].y = ground - 9.0f;
    effect_screen_blur_start(blur, 1);

    effect_screen_shake_start(shake, 25);
    shake->flags |= 3;
    shake->delay = 22;
    shake->curve[0][0] = 1.0f;
    shake->curve[0][1] = 1.0f;
    shake->curve[1][0] = 4.0f;
    shake->curve[1][2] = 0.0f;
    shake->curve[1][1] = 4.0f;
    shake->curve[0][2] = 0.0f;

    zoom_blur = &work->zoomBlur;
    zoom_blur->rgba[0] = 128;
    zoom_blur->rgba[1] = 128;
    zoom_blur->rgba[2] = 128;
    zoom_blur->rgba[3] = 64;
    zoom_blur->mode = 2;
    zoom_blur->actor = -1;
    zoom_blur->target = 92;
    zoom_blur->startDelay = 118;
    zoom_blur->params[1] = 0.05f;
    zoom_blur->params[0] = 0;
    zoom_blur->params[2] = 0;
    effect_zoom_blur_start(zoom_blur, 48);
    effect_screen_fade_gray_start(&work->brighten, 16, 180, 0.5f, 1.0f);
}

void rock_swirl_sync_anchor_y(void)
{
    RockSwirlScene *work = g_scene_work;
    float y = work->targetStart.y;

    work->targetPosition.y = y;
    work->targetMatrix[3].y = y;
}
