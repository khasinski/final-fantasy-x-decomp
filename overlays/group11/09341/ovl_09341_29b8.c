#include "common.h"

typedef struct {
    u8 pad00[0xA4];
    float fA4;
    float fA8;
    u32 wAC;
    u16 hB0;
    u16 hB2;
    u16 hB4;
    u16 hB6;
    u16 hB8;
    u16 hBA;
    u8 bBC;
} Ovl09341Obj_29b8;

typedef struct {
    u16 h00;
    u16 h02;
    u32 w04;
    u8 b08;
} Sub29B8;

typedef struct {
    Ovl09341Obj_29b8 *obj;
    Sub29B8 *sub;
} Arg29B8;

typedef struct {
    Ovl09341Obj_29b8 *obj;
    s32 w04;
    u16 h08;
} Arg29E8_09341;

typedef struct {
    Ovl09341Obj_29b8 *obj;
} Arg2A28;

void EgoChrOvr_set_blend_params(Arg29B8 *a)
{
    Sub29B8 *a1 = a->sub;
    Ovl09341Obj_29b8 *a2 = a->obj;

    a2->hB0 = a1->h00;
    a2->wAC = a1->w04;
    a2->hB2 = a1->h02;
    a2->bBC = a1->b08;
}

void EgoChrOvr_start_alpha_fade(Arg29E8_09341 *a)
{
    Ovl09341Obj_29b8 *v1 = a->obj;
    float d = (float)a->w04;
    float f0;
    u16 h08;
    u16 v0;
    s16 h08_s;

    f0 = 1.0f;
    v1->fA4 = f0;
    h08_s = a->h08;
    v0 = v1->hB4 | 8;
    f0 = f0 / d;
    h08 = h08_s;
    v1->hB4 = v0;
    v1->hB8 = h08;
    v1->fA8 = f0;
}

void EgoChrOvr_enable(Arg2A28 *a)
{
    a->obj->hB4 |= 1;
}
