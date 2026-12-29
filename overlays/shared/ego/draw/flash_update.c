#include "shared/ego/node/short_visit.h"
#include "vu0.h"
#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"
#include "shared/color/color_transition.h"

extern void *g_ego_packet_ptr;
extern void *op_flash_ot(void *, u32, unsigned char, unsigned char);
extern void EgoNode_detach(void *);

void EgoFlash_visit(EgoShortVisit *ctx)
{
    u32 rgba[4];              /* sp+0x00 */
    void *msg[4];             /* sp+0x10 */

    EgoVisitShortChildren(ctx);

    if (ctx->done & 1) {
        void *obj = ctx->cur;
        ColorTransition *n = obj;
        if (n->remaining != 0) {
            float *c = &n->current.r;
            float *s = &n->delta.r;
            float *t = &n->phase;
            u32 p0, p1;

            OVL_STEP_Y_FTOI0(c, s, t, rgba);

            p0 = rgba[0] | (rgba[3] << 24);
            p1 = (rgba[2] << 16) | (rgba[1] << 8);
            g_ego_packet_ptr = op_flash_ot(g_ego_packet_ptr, p0 | p1, n->drawMode, 128);
            if (n->phase >= 0.999f) {
                sceVu0SubVector(c, &n->target, s);
                n->phase = 0.0f;
                n->remaining--;
            }
        } else if (n->flags & 1) {
            msg[0] = n;
            EgoNode_detach(msg);
        }
    }
}
