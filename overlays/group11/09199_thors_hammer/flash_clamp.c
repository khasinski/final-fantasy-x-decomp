#include "shared/ego/node/short_visit.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

#include "shared/color/color_transition.h"

extern void *g_ego_packet_ptr;
extern void *op_flash_ot(void *buffer, u32 color, unsigned char blend, unsigned char fix);
extern void EgoNode_detach(void *msg);

void EgoFlash_visit_clamp(EgoShortVisit *ctx)
{
    s32 col[4];
    ColorTransition *msg[4];

    EgoVisitShortChildren(ctx);

    if (ctx->done & 1) {
        void *object = ctx->cur;
        ColorTransition *n = object;
        EffectColor *color = &n->current;
        if (n->remaining != 0) {
            OVL_STEP_Y_FTOI0(color, &n->delta, &n->phase, col);

            if (n->phase >= 0.999f) {
                sceVu0CopyVector(color, &n->target);
                n->phase = 0.0f;
                n->remaining--;
            }

            g_ego_packet_ptr = op_flash_ot(
                g_ego_packet_ptr,
                (u32)(col[0] | (col[1] << 8) | (col[2] << 16) | (col[3] << 24)),
                n->drawMode,
                0x80
            );
        } else if (n->flags & 1) {
            msg[0] = n;
            EgoNode_detach(msg);
        }
    }
}
