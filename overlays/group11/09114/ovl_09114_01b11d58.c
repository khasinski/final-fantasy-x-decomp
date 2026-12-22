#include "p6_node.h"

struct EgoThTgt;
struct SNodeCtx;

typedef struct EgoThTgt {
    EgoClass *klass;
    struct EgoThTgt *prev;
    struct EgoThTgt *next;
    struct EgoThTgt *last;
    struct EgoThTgt *first;
    struct EgoThTgt *parent;
    u16 child_cnt;
    u8 b1A;
    u8 b1B;
    u8 pad1C[4];
    float v20[4];
    u8 pad30[0xC];
    void *p3C;
    struct EgoThTgt *p40;
    struct EgoThTgt *p44;
} EgoThTgt;

typedef struct SNodeCtx {
    EgoThTgt *node;
    u8 b04;
    u8 b05;
    u8 pad06[10];
} SNodeCtx; /* size 0x10 */

static inline void update_children(SNodeCtx *ctx)
{
    EgoThTgt *self = ctx->node;
    if (self->b1A == ctx->b05) {
        ctx->b04 = 0;
    } else {
        EgoThTgt *it = self->first;
        while (it != self) {
            SNodeCtx *arg;
            ctx->node = it;
            arg = ctx;
            it = it->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)arg);
        }
        ctx->node = self;
        self->b1A = ctx->b05;
        ctx->b04 = 1;
    }
}

void EgoThTgt_visit(SNodeCtx *a0)
{
    SNodeCtx c0;
    SNodeCtx c1;
    EgoThTgt *obj;

    update_children(a0);
    if (!(a0->b04 & 1)) {
        return;
    }

    obj = a0->node;
    c0.node = obj->p40;
    c0.b05 = a0->b05;
    c0.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c0);

    if (obj->p44 != 0) {
        c1.node = obj->p44;
        c1.b05 = a0->b05;
        c1.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&c1);
        obj->p3C = obj->p44->v20;
    } else {
        obj->p3C = 0;
    }

    obj->v20[0] = obj->p40->v20[0];
    obj->v20[1] = obj->p40->v20[1];
    obj->v20[2] = obj->p40->v20[2];
}
