#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
typedef struct {
    float v00[4];             /* 0x00 (0) */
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
    s32 wB0;                  /* 0xB0 (176) */
    s32 wB4;                  /* 0xB4 (180) */
    u8 subB8[0x18];           /* 0xB8 (184) */
    s32 wD0;                  /* 0xD0 (208) */
} Obj3A28;

extern u8 draws_sword_light_pulse_task[];

extern void Sg_LightGetColor(s32 idx, float *out);
extern void Sg_LightGetDir(s32 idx, float *out);

void draws_sword_light_pulse_start(Obj3A28 *o)
{
    float tmp[4];             /* sp+0x00 */
    void *msg[3];             /* sp+0x10 */
    void **p = msg;

    p[1] = draws_sword_light_pulse_task;
    msg[0] = o->subB8;
    msg[2] = o;
    EgoTask_init(p);

    msg[0] = g_sym_0a20;
    msg[1] = o->subB8;
    EgoTaskTag_push_back(p);

    Sg_LightGetColor(3, o->v00);
    tmp[0] = 0.3f;
    tmp[1] = 0.3f;
    tmp[2] = 0.3f;
    tmp[3] = 0.3f;
    sceVu0SubVector(o->v20, tmp, o->v00);

    Sg_LightGetColor(2, o->v30);
    tmp[0] = 0.45f;
    tmp[1] = 0.15f;
    tmp[2] = 0.1f;
    tmp[3] = 1.0f;
    sceVu0SubVector(o->v40, tmp, o->v30);

    Sg_LightGetColor(1, o->v90);
    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[2] = 0.0f;
    tmp[3] = 1.0f;
    sceVu0SubVector(o->vA0, tmp, o->v90);

    Sg_LightGetColor(0, o->v70);
    tmp[0] = 0.0f;
    tmp[1] = 0.0f;
    tmp[2] = 0.0f;
    tmp[3] = 1.0f;
    sceVu0SubVector(o->v80, tmp, o->v70);

    Sg_LightGetDir(2, o->v50);
    sceVu0Normalize(o->v50, o->v50);

    o->v60[0] = 0.5f;
    o->v60[1] = -1.0f;
    o->v60[2] = 0.0f;
    o->v60[3] = 1.0f;
    sceVu0Normalize(o->v60, o->v60);

    o->wB0 = 0;
    o->wB4 = 0;
    o->wD0 = 0;
}
