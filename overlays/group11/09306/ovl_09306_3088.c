#include "p6_short_visit.h"

typedef struct Ctx3088 Ctx3088;
typedef struct EgoSpinAng EgoSpinAng;

struct EgoSpinAng {
    EgoClass *klass;
    EgoSpinAng *prev;
    EgoSpinAng *next;
    EgoSpinAng *first;
    EgoSpinAng *last;
    EgoSpinAng *parent;
    u16 count;
    u8 unk1A;
    u8 unk1B;
    s32 pad1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 pad2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    float unk48;
};

struct Ctx3088 {
    EgoSpinAng *node;
    u8 unk04;
    u8 unk05;
};

void EgoSpinAng_visit(Ctx3088 *ctx) {
    EgoSpinAng *n = ctx->node;

    if (n->unk1A == ctx->unk05) {
        ctx->unk04 = 0;
    } else {
        EgoSpinAng *cur = n->last;
        while (cur != n) {
            ctx->node = cur;
            cur = cur->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)ctx);
        }
        ctx->node = n;
        n->unk1A = ctx->unk05;
        ctx->unk04 = 1;
    }

    if (ctx->unk04 & 1) {
        EgoSpinAng *v = ctx->node;
        s32 x = (s32)((float)v->unk3C * v->unk48);
        s32 y = (s32)((float)v->unk40 * v->unk48);
        s32 z = (s32)((float)v->unk44 * v->unk48);
        v->unk3C = x;
        v->unk40 = y;
        v->unk44 = z;
        v->unk20 = v->unk30 + x;
        v->unk24 = v->unk34 + y;
        v->unk28 = v->unk38 + z;
    }
}
