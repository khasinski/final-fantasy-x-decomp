#include "common.h"

#include "ovl_resident.h"
#include "../../ego.h"

typedef struct Obj36E0 {
    float v00[4];             /* 0x00 */
    float pad10[4];           /* 0x10 */
    float v20[4];             /* 0x20 (32) */
    float v30[4];             /* 0x30 (48) */
    float v40[4];             /* 0x40 (64) */
    float v50[4];             /* 0x50 (80) */
    float v60[4];             /* 0x60 (96) */
    float v70[4];             /* 0x70 (112) */
    float v80[4];             /* 0x80 (128) */
    float v90[4];             /* 0x90 (144) */
    float vA0[4];             /* 0xA0 (160) */
    float fB0;                /* 0xB0 (176) */
    float fB4;                /* 0xB4 (180) */
    u8 padB8[0x18];           /* 0xB8 */
    u32 state;                /* 0xD0 (208) */
    s32 timer;                /* 0xD4 (212) */
    s32 count;                /* 0xD8 (216) */
} Obj36E0;

typedef struct Ctx36E0 {
    EgoTask *task;
    Obj36E0 *obj;
} Ctx36E0;

extern void EgoListItm_unlink(void *);
extern void Sg_LightSetColor(s32, float *);
extern void sceVu0InterVector(float *, float *, float *, float);
extern s32 Sg_LightSetDir(s32, float *);

/* The runtime takes the address of a block that holds the task. */
static __inline__ void unlink_task(EgoTask *task)
{
    struct { EgoTask *task; } m;
    m.task = task;
    EgoListItm_unlink(&m);
}

void draws_sword_light_pulse_task(Ctx36E0 *ctx)
{
    float tmp[4];
    Obj36E0 *o = ctx->obj;

retry:
    switch (o->state) {
    case 0:
        o->count = 2;
        o->state++;
    case 1:
        o->fB0 += 0.2f;
        if (o->fB0 >= 1.0f) {
            o->fB0 = 1.0f;
            o->state++;
        }
        break;
    case 2:
        o->fB0 -= 0.05f;
        if (o->fB0 <= 0.0f) {
            o->fB0 = 0.0f;
            if (o->count-- != 0) {
                o->state = 1;
            } else {
                o->state = 50;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 50:
        o->state = 51;
    case 51:
        {
            float d = 0.02f;
            o->fB4 += d;
            o->fB0 += d;
            if (o->fB4 >= 1.0f) {
                o->fB0 = 1.0f;
                o->fB4 = 1.0f;
                o->state = 10;
                goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
        }
        break;
    case 10:
        o->timer = 240;
        o->state = 11;
    case 11:
        if (o->timer <= 0) {
            o->state = 10000;
            goto retry; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 10000:
        {
            float d = 0.02f;
            o->fB4 -= d;
            o->fB0 -= d;
            if (o->fB4 <= 0.0f) {
                o->fB4 = o->fB0 = 0.0f;
                unlink_task(ctx->task);
                o->state = 20000;
            }
        }
        break;
    }

    sceVu0ScaleVector(tmp, o->v20, o->fB0);
    sceVu0AddVector(tmp, o->v00, tmp);
    Sg_LightSetColor(3, tmp);

    sceVu0ScaleVector(tmp, o->v40, o->fB4);
    sceVu0AddVector(tmp, o->v30, tmp);
    Sg_LightSetColor(2, tmp);

    sceVu0ScaleVector(tmp, o->vA0, o->fB4);
    sceVu0AddVector(tmp, o->v90, tmp);
    Sg_LightSetColor(1, tmp);

    sceVu0ScaleVector(tmp, o->v80, o->fB4);
    sceVu0AddVector(tmp, o->v70, tmp);
    Sg_LightSetColor(0, tmp);

    sceVu0InterVector(tmp, o->v60, o->v50, o->fB4);
    sceVu0Normalize(tmp, tmp);
    Sg_LightSetDir(2, tmp);

    o->timer--;
}
