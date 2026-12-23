#include "common.h"
#include "vu0.h"
#include "vu0_overlay.h"

typedef struct {
    u8 pad00[0x20];
    float v20[4];  /* 0x20 */
    float v30[4];  /* 0x30 */
    float v40[4];  /* 0x40 */
    float f50;     /* 0x50 */
    float f54;     /* 0x54 */
    float f58;     /* 0x58 */
    float f5C;     /* 0x5C */
    float f60;     /* 0x60 */
    float f64;     /* 0x64 */
    float f68;     /* 0x68 */
    s32 w6C;       /* 0x6C */
} ObjB8B8;

typedef struct {
    ObjB8B8 *obj;  /* 0x00 */
    s32 flag;      /* 0x04 */
    float f08;     /* 0x08 */
    float f0C;     /* 0x0C */
} ArgsB8B8;

void ego_color_scalar_fade_start(ArgsB8B8 *a)
{
    ObjB8B8 *o = a->obj;

    o->f50 = a->f08;
    o->f58 = a->f0C;
    if (a->flag != 0) {
        o->w6C = 1;
        return;
    }

    o->w6C = 0;
    {
        float *v40 = o->v40;
        float *v30 = o->v30;
        float *v20 = o->v20;
        OVL_SUB_XYZW_DST_SECOND(v40, v30, v20);
    }

    o->f54 = o->f5C = 0.0f;
    o->f68 = o->f64 - o->f60;
}
