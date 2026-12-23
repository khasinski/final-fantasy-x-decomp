/* Shared 09217/09190 scene node update A (264 B; 09217 @ 0x01B0A3A8). */

#include "p6_node.h"

typedef struct EgoThTgt EgoThTgt;

struct EgoThTgt {
    EgoClass *klass;
    EgoThTgt *prev;
    EgoThTgt *next;
    EgoThTgt *tail;
    EgoThTgt *head;
    EgoThTgt *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
    u32 pad1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    u8 pad30[0x0C];
    void *p3C;
    EgoThTgt *p40;
    EgoThTgt *p44;
};

typedef struct {
    EgoThTgt *node;
    u8 dirty;
    u8 seq;
    u16 pad06;
    u8 pad08[0x08];
} UpdateCtx;

void EgoThTgt_visit_with_aux(UpdateCtx *ctx)
{
    EgoThTgt *self = ctx->node;

    if (self->flag1A == ctx->seq) {
        ctx->dirty = 0;
    } else {
        EgoThTgt *child = self->head;
        while (child != self) {
            ctx->node = child;
            child = child->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = self;
        self->flag1A = ctx->seq;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        EgoThTgt *n = ctx->node;
        UpdateCtx sub0;
        UpdateCtx sub1;

        sub0.node = n->p40;
        sub0.seq = ctx->seq;
        sub0.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub0);

        if (n->p3C != 0) {
            sub1.node = n->p44;
            sub1.seq = ctx->seq;
            sub1.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub1);
        }

        n->f20 = n->p40->f20;
        n->f24 = n->p40->f24;
        n->f28 = n->p40->f28;
    }
}
