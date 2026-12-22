#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct {
    float cur[4];
    float start[4];
    float end[4];
    int timer;
    int duration;
    u8 pad38[0x8];
} LightSlot_09524;

typedef struct {
    u8 pad00[0x14];
    void *user;
    u8 prio;
} LightTask;

typedef struct {
    LightSlot_09524 dir[3];
    LightSlot_09524 col[4];
    u8 pad1c0[0x30];
    float orig_dir[3][4];
    float orig_col[4][4];
    LightTask *task;
} LightMgr_09524;

extern s32 Sg_LightSetDir(int, void *);
extern void Sg_LightSetColor(int, void *);
extern void effect_task_free(LightTask *);
extern float angle_unwrap_signed(float, float);

void effect_light_mgr_restore(LightMgr_09524 *mgr)
{
    int i;

    for (i = 0; i < 3; i++) {
        Sg_LightSetDir(i, mgr->orig_dir[i]);
        Sg_LightSetColor(i, mgr->orig_col[i]);
    }
    Sg_LightSetColor(i, mgr->orig_col[i]);
    if (mgr->task != 0) {
        effect_task_free(mgr->task);
        mgr->task = 0;
    }
}

void effect_light_mgr_set_dir(LightMgr_09524 *mgr, int idx, float *target, int duration)
{
    LightSlot_09524 *s = &mgr->dir[idx];

    MMI_COPY_VEC_A3(s->start, s->cur);
    MMI_COPY_VEC_A3(s->end, target);
    s->duration = duration;
    s->timer = duration;
}

void effect_light_mgr_set_color(LightMgr_09524 *mgr, int idx, float *target, int duration)
{
    LightSlot_09524 *s = &mgr->col[idx];

    MMI_COPY_VEC_A3(s->start, s->cur);
    MMI_COPY_VEC_A3(s->end, target);
    s->duration = duration;
    s->timer = duration;
}

void effect_light_mgr_task(LightTask *task)
{
    float id[16];
    float rot[16];
    float base[4];
    float out[4];
    LightMgr_09524 *mgr = (LightMgr_09524 *)task->user;
    LightSlot_09524 *d = mgr->dir;
    LightSlot_09524 *c = mgr->col;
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
