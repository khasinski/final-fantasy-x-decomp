#include "ffx/model_work.h"
#include "common.h"

#include "ovl_resident.h"
typedef struct {
    u8 pad00[0x58];
    struct Chr *p58;
} OvlSub_09341_28b0;

typedef struct {
    u8 pad00[0x80];
    u32 w80;
    u32 w84;
    OvlSub_09341_28b0 *p88;
    u32 w8C;
    void *w90;
    u8 pad94[0x20];
    u16 hB4;
    u16 hB6;
} OvlObj_09341_28b0;

typedef struct {
    OvlObj_09341_28b0 *obj;
    void *w04;
    u32 w08;
    u32 w0C;
    s32 w10;
    u32 w14;
    s32 w18;
    s32 w1C;
} Arg28B0;

typedef struct {
    OvlObj_09341_28b0 *obj;
    s32 w04;
    u32 *p08;
} Arg2960;

static __inline__ void *make_mdc_delhide(void *buf, struct Chr *chr, s32 mode, void *work)
{
    op_mdc_all_make_delhide(buf, chr, mode, work);
    return buf;
}

static __inline__ void *make_mdc(void *buf, struct Chr *chr, s32 mode, void *work)
{
    op_mdc_all_make(buf, chr, mode, work);
    return buf;
}

void EgoChrOvr_build_mdc(Arg28B0 *s0)
{
    OvlObj_09341_28b0 *v1 = s0->obj;
    void *a0 = s0->w04;
    OvlSub_09341_28b0 *v0 = v1->p88;
    struct Chr *s1;

    v1->w90 = a0;
    s1 = v0->p58;
    s0->w1C = op_mdc_size_get(s1, s0->w10, s0->w18);
    Ch_TextureSetImageBase(s1, -1, s0->w08 >> 6);
    Ch_TextureSetClutBase(s1, -1, s0->w0C >> 6);
    if (s0->w18 != 0) {
        make_mdc_delhide(s0->w04, s1, s0->w10, 0);
    } else {
        make_mdc(s0->w04, s1, s0->w10, 0);
    }
}

void EgoChrOvr_set_tex_mode(Arg2960 *a)
{
    OvlObj_09341_28b0 *a1 = a->obj;

    a1->hB4 &= ~2;
    switch (a->w04) {
    case 2:
        a1->hB4 |= 2;
    case 1:
        a1->w80 = a->p08[0];
        a1->w84 = a->p08[1];
        break;
    }
    a1->hB6 = a->w04;
}
