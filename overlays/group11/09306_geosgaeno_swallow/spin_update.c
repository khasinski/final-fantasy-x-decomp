#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"

typedef struct EgoSpinAng {
    EgoIVec base;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    float unk48;
} EgoSpinAng;

void EgoSpinAng_visit(EgoShortVisit *ctx) {
    EgoVisitShortChildren(ctx);

    if (ctx->done & 1) {
        EgoSpinAng *v = (EgoSpinAng *)ctx->cur;
        s32 x = (s32)((float)v->unk3C * v->unk48);
        s32 y = (s32)((float)v->unk40 * v->unk48);
        s32 z = (s32)((float)v->unk44 * v->unk48);
        v->unk3C = x;
        v->unk40 = y;
        v->unk44 = z;
        v->base.v.x = v->unk30 + x;
        v->base.v.y = v->unk34 + y;
        v->base.v.z = v->unk38 + z;
    }
}
