#include "ffx/model_work.h"
#include "common.h"

#include "../../types/OvlSub.h"

#include "../../types/Ovl09341Obj_28b0.h"

typedef struct {
    Ovl09341Obj_28b0 *obj;
    void *w04;
    s32 w08;
    u32 w0C;
    u32 w10;
    u32 w14;
    u32 w18;
    u32 w1C;
} Arg48E0;

typedef struct {
    Ovl09341Obj_28b0 *obj;
    s32 w04;
    u32 *p08;
} Arg49A8;

struct Chr;
extern s32 op_mdc_size_get(void *chr, u32 mode, u32 flag);

void EgoChrOvr_build_mdc(Arg48E0 *s0)
{
    Ovl09341Obj_28b0 *s2 = s0->obj;
    void *s1 = s2->p88->p58;
    s32 v1 = op_mdc_size_get(s1, s0->w14, s0->w1C);

    if (s0->w08 < v1) {
        return;
    }
    s2->w90 = s0->w04;
    s0->w08 = v1;
    Ch_TextureSetImageBase(s1, -1, s0->w0C >> 6);
    Ch_TextureSetClutBase(s1, -1, s0->w10 >> 6);
    if (s0->w1C != 0) {
        op_mdc_all_make_delhide(s0->w04, s1, s0->w14, 0);
    } else {
        op_mdc_all_make(s0->w04, s1, s0->w14, 0);
    }
}

void EgoChrOvr_set_tex_mode(Arg49A8 *a)
{
    Ovl09341Obj_28b0 *a1 = a->obj;

    a1->hB4 &= ~2;
    switch (a->w04) {
    case 0:
        a1->hB4 |= 2;
        break;
    case 2:
        a1->hB4 |= 2;
    case 1:
        a1->w80 = a->p08[0];
        a1->w84 = a->p08[1];
        break;
    }
    a1->hB6 = a->w04;
}
