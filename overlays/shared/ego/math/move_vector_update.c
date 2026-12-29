#include "shared/ego/effect_scheduler.h"
#include "shared/ego/node/short_visit.h"
#include "vu0.h"

#include "shared/battle/resident_api.h"
#include "shared/draw/vu0_overlay.h"

typedef struct EgoMoveVec EgoMoveVec;

struct EgoMoveVec {
    EgoVec base;
    float unk30[4];
    EgoMoveVec *unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
};

void EgoMoveVec_visit(EgoShortVisit *ctx) {
    float tmp[4];
    EgoShortVisit sub;

    EgoVisitShortChildren(ctx);

    if (ctx->done & 1) {
        EgoMoveVec *n = (EgoMoveVec *)ctx->cur;
        EgoMoveVec *child;
        float t;
        child = n->unk40;
        sub.mark = ctx->mark;
        sub.cur = &child->base.node;
        EgoVisitShortNode(&child->base.node, &sub);

        n->unk4C += n->unk50;
        n->unk48 += n->unk4C;
        n->unk54 += 1.0f;
        t = n->unk48 * n->unk48 * n->unk54;
        n->unk44 = t;
        if (t >= 1.0f) {
            n->unk44 = 1.0f;
        }
        sceVu0SubVector(tmp, &n->unk40->base.v, n->unk30);
        sceVu0ScaleVector(tmp, tmp, n->unk44);
        {
            float *dst = &n->base.v.x;
            OVL_VEC3_ADD_SRC_FIRST(dst, n->unk30, tmp);
        }
    }
}
