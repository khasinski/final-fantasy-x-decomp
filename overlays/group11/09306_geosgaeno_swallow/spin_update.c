#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"

#include "shared/ego/math/spin_angle.h"

void EgoSpinAng_visit(EgoShortVisit *ctx) {
    EgoVisitShortChildren(ctx);

    if (ctx->done & 1) {
        EgoSpinAng *spin = (EgoSpinAng *)ctx->cur;
        s32 x = (s32)((float)spin->offset[0] * spin->damping);
        s32 y = (s32)((float)spin->offset[1] * spin->damping);
        s32 z = (s32)((float)spin->offset[2] * spin->damping);
        spin->offset[0] = x;
        spin->offset[1] = y;
        spin->offset[2] = z;
        spin->base.v.x = spin->angle[0] + x;
        spin->base.v.y = spin->angle[1] + y;
        spin->base.v.z = spin->angle[2] + z;
    }
}
