#include "common.h"

#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

extern void effect_copy_screen_camera_mtx(void *, void *);
extern float effect_camera_get_depth_scale(void);

void blitz_ace_speedlines_update(P8PObj *o)
{
    float screen_mtx[4][4];
    float camera_mtx[4][4];
    float v[4];
    float sc;
    s32 f;

    effect_copy_screen_camera_mtx(screen_mtx, camera_mtx);
    sceVu0InversMatrix(o->basis.matrix, camera_mtx);
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 5.0f;
    v[3] = 1.0f;
    sceVu0ApplyMatrix(&o->trans, o->basis.matrix, v);
    o->trans.f[3] = 1.0f;
    sc = effect_camera_get_depth_scale() * 0.001f;
    o->scale.f[3] = sc;
    o->scale.f[2] = sc;
    o->scale.f[1] = sc;
    o->scale.f[0] = sc;
    f = o->frame;
    if (f < 9) {
        s32 d = 8;
        s32 c = (f << 12) / d;
        o->channels[3] = c;
        o->channels[2] = c;
        o->channels[1] = c;
        o->channels[0] = c;
    }
    if (f >= 0x1C) {
        s32 n = o->param.countdown;
        s32 c;
        if (n > 0) {
            n--;
            o->param.countdown = n;
        }
        c = (n << 12) / 6;
        o->channels[3] = c;
        o->channels[2] = c;
        o->channels[1] = c;
        o->channels[0] = c;
    }
}
