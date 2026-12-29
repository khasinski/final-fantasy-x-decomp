#ifndef FFX_COLOR_TRANSITION_UPDATE_H
#define FFX_COLOR_TRANSITION_UPDATE_H

#include "color_transition.h"
#include "shared/ego/node/node_visit.h"
#include "vu0.h"
#include "shared/draw/vu0_overlay.h"

extern void *g_ego_packet_ptr;
extern void *op_flash_ot(u8 *, u32, u8, u8);
extern void sceVu0SubVector(EffectColor *, EffectColor *, EffectColor *);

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
            OVL_STEP_Y_FTOI0(color, delta, progress, col);
            g_ego_packet_ptr = op_flash_ot(
                g_ego_packet_ptr,
                (col[0] | (col[2] << 16)) | ((col[3] << 24) | (col[1] << 8)),
                o->drawMode,
                0x80
            );
            if (o->phase >= 0.999f) {
                sceVu0SubVector(color, &o->target, delta);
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
