#include "common.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct Ctx2E20 Ctx2E20;
typedef struct Node2E20 Node2E20;

typedef struct {
    u8 pad00[0x1C];
    void (*unk1C)(Ctx2E20 *);
} Vtbl2E20;

struct Node2E20 {
    Vtbl2E20 *vtable;
    Node2E20 *prev;
    Node2E20 *next;
    Node2E20 *first;
    Node2E20 *last;
    Node2E20 *parent;
    u16 count;
    u8 unk1A;
    u8 unk1B;
    s32 pad1C;
    float unk20[4];
    float unk30[4];
    Node2E20 *unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
};

struct Ctx2E20 {
    Node2E20 *node;
    u8 unk04;
    u8 unk05;
};

void func_01B02E20(Ctx2E20 *ctx) {
    float tmp[4];
    Ctx2E20 sub;
    Node2E20 *n = ctx->node;

    if (n->unk1A == ctx->unk05) {
        ctx->unk04 = 0;
    } else {
        Node2E20 *cur = n->last;
        while (cur != n) {
            ctx->node = cur;
            cur = cur->next;
            ctx->node->vtable->unk1C(ctx);
        }
        ctx->node = n;
        n->unk1A = ctx->unk05;
        ctx->unk04 = 1;
    }

    if (ctx->unk04 & 1) {
        Node2E20 *child;
        float t;
        n = ctx->node;
        child = n->unk40;
        sub.unk05 = ctx->unk05;
        sub.node = child;
        child->vtable->unk1C(&sub);

        n->unk4C += n->unk50;
        n->unk48 += n->unk4C;
        n->unk54 += 1.0f;
        t = n->unk48 * n->unk48 * n->unk54;
        n->unk44 = t;
        if (t >= 1.0f) {
            n->unk44 = 1.0f;
        }
        func_002DD038(tmp, n->unk40->unk20, n->unk30);
        func_002DD068(tmp, tmp, n->unk44);
        {
            float *dst = n->unk20;
            __asm__ volatile("lqc2     $vf1, 0(%0)\n"
                             "lqc2     $vf2, 0(%1)\n"
                             "lqc2     $vf3, 0(%2)\n"
                             "vadd.xyz $vf3, $vf1, $vf2\n"
                             "sqc2     $vf3, 0(%2)"
                             :
                             : "r"(n->unk30), "r"(tmp), "r"(dst)
                             : "memory");
        }
    }
}
