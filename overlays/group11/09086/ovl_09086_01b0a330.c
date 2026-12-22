#include "p6_node.h"
#include "p9_overlay.h"
#include "vu0.h"

struct EgoCamMat;
struct Ovl09086Ctx_09086;

typedef struct Ovl09086VecNode {
    EgoClass *klass;
    u8 pad4[0x1C];
    union {
        float f[4];
        int i[4];
        u_long128 q;
    } vec20;
} Ovl09086VecNode;

typedef struct Ovl09086MtxNode {
    EgoClass *klass;
    u8 pad4[0x9C];
    float mtxA0[4][4];
} Ovl09086MtxNode;

typedef struct EgoCamMat {
    EgoClass *klass;         /* 0x00 */
    u8 pad4[4];
    struct EgoCamMat *next;   /* 0x08 */
    u8 padC[4];
    struct EgoCamMat *child;  /* 0x10 */
    u8 pad14[6];
    u8 tick;                    /* 0x1A */
    u8 pad1B[5];
    float mtx20[4][4];          /* 0x20 */
    float mtx60[4][4];          /* 0x60 */
    float mtxA0[4][4];          /* 0xA0 */
    float mtxE0[4][4];          /* 0xE0 */
    int unk120[3];              /* 0x120 */
    struct EgoCamMat *parent; /* 0x12C */
    float unk130[4];            /* 0x130 */
    Ovl09086VecNode *unk140;    /* 0x140 */
    Ovl09086VecNode *unk144;    /* 0x144 */
    Ovl09086VecNode *unk148;    /* 0x148 */
    u8 unk14C;                  /* 0x14C */
    u8 pad14D[3];
    float unk150[4];            /* 0x150 */
    Ovl09086MtxNode *unk160;    /* 0x160 */
    Ovl09086MtxNode *unk164;    /* 0x164 */
    Ovl09086VecNode *unk168;    /* 0x168 */
    Ovl09086VecNode *unk16C;    /* 0x16C */
    float unk170;               /* 0x170 */
    void *unk174;               /* 0x174 */
    float unk178;               /* 0x178 */
    u8 unk17C;                  /* 0x17C */
} EgoCamMat;

typedef struct Ovl09086Ctx_09086 {
    void *node;
    u8 dirty;
    u8 tick;
    u8 pad[10];
} Ovl09086Ctx_09086;

extern void (*D_01B059B0[])(float (*)[4], float *);

void sceVu0SubVector(float dst[4], float a[4], float b[4]);
void sceVu0MulVector(float dst[4], float a[4], float b[4]);
void sceVu0ScaleVector(float dst[4], float src[4], float s);
void sceVu0CopyVector(float dst[4], float src[4]);
void sceVu0CopyMatrix(float dst[4][4], float src[4][4]);
void MsCameraSetRect(void *cam, int idx, float v[4]);

static inline void call_update(Ovl09086Ctx_09086 *sub, void *node, u8 tick)
{
    sub->tick = tick;
    sub->node = node;
    ((EgoCamMat *)node)->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)sub);
}

static inline void update_base(Ovl09086Ctx_09086 *ctx)
{
    EgoCamMat *node = (EgoCamMat *)ctx->node;
    EgoCamMat *parent = node->parent;

    if (node->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        EgoCamMat *child = node->child;
        while (child != node) {
            ctx->node = child;
            child = child->next;
            ((EgoCamMat *)ctx->node)->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = node;
        node->tick = ctx->tick;
        ctx->dirty = 1;
    }

    if (ctx->dirty & 1) {
        float tmp20[4];
        Ovl09086Ctx_09086 sub30;
        Ovl09086Ctx_09086 sub40;
        Ovl09086Ctx_09086 sub50;
        Ovl09086Ctx_09086 sub60;

        call_update(&sub30, node->unk140, ctx->tick);
        call_update(&sub40, node->unk148, ctx->tick);
        call_update(&sub50, node->unk144, ctx->tick);
        if (node->parent != 0) {
            call_update(&sub60, node->parent, ctx->tick);
        }

        D_01B059B0[node->unk14C](node->mtx60, node->unk148->vec20.f);
        sceVu0ScaleVector(tmp20, node->unk144->vec20.f, node->unk144->vec20.f[3]);
        sceVu0ScaleVector(node->mtx20[0], node->mtx60[0], tmp20[0]);
        sceVu0ScaleVector(node->mtx20[1], node->mtx60[1], tmp20[1]);
        sceVu0ScaleVector(node->mtx20[2], node->mtx60[2], tmp20[2]);
        sceVu0CopyVector(node->mtx20[3], node->unk140->vec20.f);

        if (parent == 0) {
            *(u_long128 *)node->unk120 = node->unk148->vec20.q;
            sceVu0CopyVector(node->unk130, node->unk144->vec20.f);
            sceVu0CopyMatrix(node->mtxE0, node->mtx60);
            sceVu0CopyMatrix(node->mtxA0, node->mtx20);
        } else {
            node->unk120[0] = parent->unk120[0] + node->unk148->vec20.i[0];
            node->unk120[1] = parent->unk120[1] + node->unk148->vec20.i[1];
            node->unk120[2] = parent->unk120[2] + node->unk148->vec20.i[2];
            sceVu0MulVector(node->unk130, parent->unk130, node->unk144->vec20.f);
            sceVu0MulMatrix(node->mtxE0, parent->mtxE0, node->mtx60);
            sceVu0MulMatrix(node->mtxA0, parent->mtxA0, node->mtx20);
            sceVu0ApplyMatrix(node->mtxA0[3], parent->mtxE0, node->mtx20[3]);
            __asm__ volatile("lqc2 $vf1, 0(%0)" : : "r"(node->mtxA0[3]), "r"(parent->mtxA0[3]), "r"(node->mtxA0[3]) : "memory"); /* DEBT(ORDER) */
            __asm__ volatile("lqc2 $vf2, 0(%0)" : : "r"(parent->mtxA0[3]) : "memory");
            __asm__ volatile("lqc2 $vf3, 0(%0)" : : "r"(node->mtxA0[3]) : "memory");
            __asm__ volatile("vadd.xyz $vf3, $vf1, $vf2");
            __asm__ volatile("sqc2 $vf3, 0(%0)" : : "r"(node->mtxA0[3]) : "memory");
        }
    }
}

void func_01B0A330(Ovl09086Ctx_09086 *ctx)
{
    float v0[4];
    float v10[4];

    update_base(ctx);

    if (ctx->dirty & 1) {
        Ovl09086Ctx_09086 sub20;
        Ovl09086Ctx_09086 sub30;
        EgoCamMat *n = (EgoCamMat *)ctx->node;

        sub20.tick = ctx->tick;
        sub20.node = n->unk168;
        n->unk168->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub20);
        sub20.node = n->unk16C;
        n->unk16C->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub20);

        sub30.tick = ctx->tick;
        sub30.node = n->unk160;
        n->unk160->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub30);
        sub30.node = n->unk164;
        n->unk164->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&sub30);

        sceVu0ApplyMatrix(v10, n->unk164->mtxA0, n->unk16C->vec20.f);
        MsCameraSetRect(n->unk174, 1, v10);

        if (n->unk17C & 1) {
            v0[0] = 0.0f;
            v0[1] = 0.0f;
            v0[2] = n->unk178;
            v0[3] = 1.0f;
            sceVu0ApplyMatrix(v0, n->mtxA0, v0);
            sceVu0AddVector(v0, v10, v0);
        } else {
            sceVu0ApplyMatrix(v0, n->unk160->mtxA0, n->unk168->vec20.f);
        }
        sceVu0SubVector(v0, v0, n->unk150);
        sceVu0ScaleVector(v0, v0, n->unk170);
        sceVu0AddVector(n->unk150, n->unk150, v0);
        MsCameraSetRect(n->unk174, 0, n->unk150);
    }
}
