#ifndef FFX_COLOR_TRANSITION_UPDATE_H
#define FFX_COLOR_TRANSITION_UPDATE_H

#include "color_transition.h"
#include "p6_visit.h"
#include "vu0.h"

extern void *D_01B00048;
extern void *func_002B2F30(u8 *, u32, u8, u8);
extern void func_002DD038(EffectColor *, EffectColor *, EffectColor *);

extern void CLEAR_COLOR(ColorTransition **);

static inline void UpdateColorTransition(EgoIter *it)
{
    ColorTransition *o;
    u32 col[4];
    ColorTransition *msg;

    EgoVisitChildren(it);

    if (it->done & 1) {
        o = (ColorTransition *)it->cur;
        if (o->remaining != 0) {
            EffectColor *color = &o->current;
            EffectColor *delta = &o->delta;
            float *progress = &o->phase;
            __asm__ volatile("lqc2     $vf30, 0(%0)\n"
                             "lqc2     $vf31, 0x0(%1)\n"
                             "lqc2     $vf29, 0x0(%2)\n"
                             "vmuly.xyzw $vf30, $vf30, $vf29y\n"
                             "vadd.xyzw $vf31, $vf31, $vf30\n"
                             "sqc2     $vf31, 0x0(%1)\n"
                             "vftoi0.xyzw $vf31, $vf31\n"
                             "sqc2     $vf31, 0x0(%3)\n"
                             "vaddy.x  $vf29, $vf29, $vf29y\n"
                             "sqc2     $vf29, 0x0(%2)"
                             :
                             : "r"(delta), "r"(color), "r"(progress), "r"(col)
                             : "memory");
            D_01B00048 = func_002B2F30(
                D_01B00048,
                (col[0] | (col[2] << 16)) | ((col[3] << 24) | (col[1] << 8)),
                o->drawMode,
                0x80
            );
            if (o->phase >= 0.999f) {
                func_002DD038(color, &o->target, delta);
                o->phase = 0.0f;
                o->remaining--;
            }
        } else if (o->flags & 1) {
            msg = o;
            CLEAR_COLOR(&msg);
        }
    }
}

#endif
