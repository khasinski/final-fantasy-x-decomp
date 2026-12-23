#include "p9_overlay.h"

/* Interpolator setup (family F9, TU rank 42, file09206). */

EffectTrack *effect_camera_get_track(EffectCamera *obj, int sel);
float angle_unwrap_signed(float a, float b);

void effect_camera_track_set_table(EffectCamera *obj, int sel, float *src, int count, int n)
{
    EffectTrack *t = effect_camera_get_track(obj, sel);

    t->src = src;
    t->count = count;
    t->total = n * count;
    t->type = 3;
    t->pos = 0.0f;
    t->step = 1.0f / n;
}

void effect_camera_track_set_table_eased(EffectCamera *obj, int sel, float *src, float *arg, int count, int n)
{
    EffectTrack *t = effect_camera_get_track(obj, sel);

    t->src = src;
    t->arg = arg;
    t->count = count;
    t->total = n * count;
    t->type = 4;
    t->pos = 0.0f;
    t->step = 1.0f / t->total;
}

void effect_camera_track_set_orbit(EffectCamera *obj, int sel, float *src, int count, int n)
{
    EffectTrack *t = effect_camera_get_track(obj, sel);

    if (sel == 0) {
        t->ref = &obj->target;
    } else {
        t->ref = &obj->position;
    }
    t->src = src;
    t->count = count;
    t->total = n * count;
    t->type = 5;
    t->pos = 0.0f;
    t->step = 1.0f / n;
}

void effect_camera_track_set_orbit_eased(EffectCamera *obj, int sel, float *src, float *arg, int count, int n)
{
    EffectTrack *t = effect_camera_get_track(obj, sel);

    if (sel == 0) {
        t->ref = &obj->target;
    } else {
        t->ref = &obj->position;
    }
    t->src = src;
    t->arg = arg;
    t->count = count;
    t->total = n * count;
    t->type = 6;
    t->pos = 0.0f;
    t->step = 1.0f / t->total;
}

void effect_camera_roll_set_lerp(EffectCamera *obj, int n, float from, float to)
{
    EffectRamp *r = &obj->ramp[0];

    r->a = angle_unwrap_signed(from, to);
    r->b = from;
    r->end = to;
    r->len = n;
    r->left = n;
    r->type = 1;
}

void effect_camera_roll_set_table(EffectCamera *obj, float *table, int count, int n)
{
    EffectRamp *r = &obj->ramp[0];

    r->table = table;
    r->type = 2;
    r->len = count;
    r->left = n * count;
    r->a = 0.0f;
    r->b = 1.0f / n;
}

void effect_camera_depth_set_table(EffectCamera *obj, float *table, int count, int n)
{
    EffectRamp *r = &obj->ramp[1];

    r->table = table;
    r->type = 1;
    r->len = count;
    r->left = n * count;
    r->a = 0.0f;
    r->b = 1.0f / n;
}

void effect_camera_stop_tracks(EffectCamera *obj)
{
    obj->track[0].type = 0;
    obj->track[1].type = 0;
    obj->ramp[0].type = 0;
    obj->ramp[1].type = 0;
}

void effect_camera_shake_start(EffectCamera *obj, int a, int b, float x, float y)
{
    EffectCameraShake *p = &obj->shake;

    p->amplitude1 = x;
    p->amplitude0 = y;
    p->samples1 = a;
    p->samples0 = b;
    obj->shakeMode = 1;
}

void effect_camera_shake_stop(EffectCamera *obj)
{
    obj->shakeMode = 0;
}
