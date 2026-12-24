#include "light_mgr.h"
#include "vu0.h"

#include "ovl_resident.h"

extern s32 Sg_LightSetDir(int, void *);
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

    MMI_COPY_VEC_A3(s->start, s->cur);
    MMI_COPY_VEC_A3(s->end, target);
    s->duration = duration;
    s->timer = duration;
}

void effect_light_mgr_set_color(LightMgr *mgr, int idx, float *target, int duration)
{
    LightFade *s = &mgr->color[idx];

    MMI_COPY_VEC_A3(s->start, s->cur);
    MMI_COPY_VEC_A3(s->end, target);
    s->duration = duration;
    s->timer = duration;
}

void effect_light_mgr_task(P8Task *task)
{
    float id[16];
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
    sceVu0UnitMatrix(id);

    for (i = 0; i < 3; i++) {
        if (d->timer > 0) {
            d->timer--;
        }
        t = (float)d->timer / (float)d->duration;
        for (j = 0; j < 2; j++) {
            float a = angle_unwrap_signed(d->start[j], d->end[j]) * (1.0f - t) + d->start[j] * t;
            if (a > 3.1415927f) {
                a -= 6.2831855f;
            } else if (a < -3.1415927f) {
                a += 6.2831855f;
            }
            d->cur[j] = a;
        }
        sceVu0RotMatrixX(rot, id, d->cur[0]);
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
