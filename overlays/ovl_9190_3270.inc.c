#include "p6_node.h"

typedef struct EgoThCst EgoThCst;

struct EgoThCst {
    EgoClass *klass;
    EgoThCst *prev;
    EgoThCst *next;
    EgoThCst *tail;
    EgoThCst *head;
    EgoThCst *parent;
    u16 child_count;
    u8 flag1A;
    u8 flag1B;
    u32 pad1C;
    float f20[4];
    u8 data30[0x10];
    void *p40;
    EgoThCst *p44;
    EgoThCst *p48;
    EgoThCst *p4C;
    void *p50;
    u8 flag54;
};

typedef struct {
    EgoThCst *node;
    u8 dirty;
    u8 seq;
    u16 pad06;
    u8 pad08[0x08];
} UpdateCtx;

typedef struct {
    void *a0;
    void *a1;
    void *a2;
    void *a3;
    void *a4;
    void *a5;
    void *a6;
    void *a7;
} DrawParams;

typedef struct {
    EgoThCst *node;
    float *pos;
    float *dir;
    u32 pad0C;
} HelperArg;

extern void (*OVL_9190_ROT_FN)(void *, void *);
extern u8 OVL_9190_DATA0[];
extern u8 OVL_9190_DATA1[];
extern void OVL_9190_HELPER(HelperArg *);
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void KeThCp_Update(DrawParams *);
extern void KeThCp_Draw(void *, void *, void *, void *, void *, unsigned long, unsigned long, void *);

typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4A16;

void OVL_9190_FUNC(UpdateCtx *ctx)
{
    float mat[4][4];
    Vec4A16 dir = { { OVL_9190_DIR_INIT } };
    DrawParams dp;
    float pair[2] = { 1.0f, 1.0833333730697632f };
    EgoThCst *self = ctx->node;

    if (self->flag1A == ctx->seq) {
        ctx->dirty = 0;
    } else {
        EgoThCst *child = self->head;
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
        EgoThCst *n = ctx->node;
        UpdateCtx sub0;
        UpdateCtx sub1;
        UpdateCtx sub2;
        HelperArg h;

        sub0.node = n->p44;
        sub0.seq = ctx->seq;
        sub0.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub0);

        sub1.node = n->p48;
        sub1.seq = ctx->seq;
        sub1.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub1);

        sub2.node = n->p4C;
        sub2.seq = ctx->seq;
        sub2.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub2);

#define OVL_9190_DO_ROT() \
        OVL_9190_ROT_FN(mat, n->p48->f20); \
        { \
            register u8 *mptr __asm__("$29") = (u8 *)mat; /* DEBT(REG): pin to match ee-gcc allocation */ \
            __asm__("" : "+r"(mptr)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */ \
            sceVu0ApplyMatrix(mptr + 0x40, mptr, mptr + 0x40); \
        }

#ifndef OVL_9190_ROT_AFTER_HELPER
        OVL_9190_DO_ROT();
#endif

        if (n->flag54 & 1) {
            HelperArg *hp = &h;
            EgoThCst *p44;
            float *pos;
            p44 = n->p44;
            h.node = n;
            pos = p44->f20;
            {
                HelperArg *a0 = hp;
                h.pos = pos;
                hp->dir = dir.v;
                OVL_9190_HELPER(a0);
            }
            n->flag54 &= ~1;
        }

#ifdef OVL_9190_ROT_AFTER_HELPER
        OVL_9190_DO_ROT();
#endif

        {
            void *a1 = n->p4C->f20;
            void *a4 = n->p44->f20;
            void *a3 = n->p50;
            void *a2 = n->p40;
            dp.a1 = a1;
            dp.a3 = a3;
            dp.a2 = a2;
            dp.a4 = a4;
            dp.a5 = dir.v;
            dp.a0 = n->data30;
        }
        KeThCp_Update(&dp);

        KeThCp_Draw(n->data30, OVL_9190_DATA0, pair, n->p40, OVL_9190_DATA1, 0x48, 0x51801UL, n->f20);
    }
}
