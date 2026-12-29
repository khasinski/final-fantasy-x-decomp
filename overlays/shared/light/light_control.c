#include "light_manager.h"
#include "shared/math/effect_interpolation.h"

#include "shared/battle/resident_api.h"

extern void Sg_LightSetDir(int, void *);
extern void Sg_LightSetColor(int, void *);
extern void effect_task_free(P8Task *);
extern float angle_unwrap_signed(float, float);

void effect_light_mgr_restore(LightMgr *mgr)
{
    int i;

    for (i = 0; i < 3; i++) {
        Sg_LightSetDir(i, mgr->originalDir[i]);
        Sg_LightSetColor(i, mgr->originalColor[i]);
    }
    Sg_LightSetColor(i, mgr->originalColor[i]);
    if (mgr->task != 0) {
        effect_task_free(mgr->task);
        mgr->task = 0;
    }
}

void effect_light_mgr_set_dir(LightMgr *mgr, int idx, float *target, int duration)
{
    LightFade *s = &mgr->dir[idx];

    copy_vec(s->start, s->cur);
    copy_vec(s->end, target);
    s->duration = duration;
    s->timer = duration;
}

void effect_light_mgr_set_color(LightMgr *mgr, int idx, float *target, int duration)
{
    LightFade *s = &mgr->color[idx];

    copy_vec(s->start, s->cur);
    copy_vec(s->end, target);
    s->duration = duration;
    s->timer = duration;
}

void effect_light_mgr_task(P8Task *task)
{
    float identity[16];
    float rot[16];
    float base[4];
    float out[4];
    LightMgr *mgr = task->arg.work;
    LightFade *d = mgr->dir;
    LightFade *c = mgr->color;
    int i;
    int j;
    float t;

    base[0] = 0.0f;
    base[1] = 0.0f;
    base[2] = 1.0f;
    base[3] = 1.0f;
    sceVu0UnitMatrix(identity);

    for (i = 0; i < 3; i++) {
        if (d->timer > 0) {
            d->timer--;
        }
        t = (float)d->timer / (float)d->duration;
        for (j = 0; j < 2; j++) {
            d->cur[j] = lerp_ang(angle_unwrap_signed(d->start[j], d->end[j]), d->start[j], t);
        }
        sceVu0RotMatrixX(rot, identity, d->cur[0]);
        sceVu0RotMatrixY(rot, rot, d->cur[1]);
        d++;
        sceVu0ApplyMatrix(out, rot, base);
        Sg_LightSetDir(i, out);

        if (c->timer > 0) {
            c->timer--;
        }
        t = (float)c->timer / (float)c->duration;
        for (j = 0; j < 3; j++) {
            c->cur[j] = c->end[j] * (1.0f - t) + c->start[j] * t;
        }
        c->cur[3] = 1.0f;
        Sg_LightSetColor(i, c->cur);
        c++;
    }

    {
        if (c->timer > 0) {
            c->timer--;
        }
        t = (float)c->timer / (float)c->duration;
        for (j = 0; j < 3; j++) {
            c->cur[j] = c->end[j] * (1.0f - t) + c->start[j] * t;
        }
        c->cur[3] = 1.0f;
        Sg_LightSetColor(i, c->cur);
    }
}
