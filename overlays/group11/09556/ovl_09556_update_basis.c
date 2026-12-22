#include "p6_node.h"
#include "vu0.h"

#include "ovl_resident.h"
typedef struct EgoMovMat EgoMovMat;
typedef struct Update_09556_update_basis Update_09556_update_basis;
struct EgoMovMat {
    EgoClass *klass;
    u8 pad4[4];
    EgoMovMat *next;
    u8 padC[4];
    EgoMovMat *child;
    u8 pad14[6];
    u8 tick;
    u8 pad1B[5];
    float right[4], up[4], forward[4];
    u8 pad50[0x50];
    float matrix[16];
    u8 padE0[0x50];
    float scale[4];
    EgoMovMat *start, *width;
    u8 pad148[8];
    float blend;
    int horizontal;
    EgoMovMat *end;
};
struct Update_09556_update_basis {
    EgoMovMat *node;
    u8 dirty, tick;
    u8 pad[10];
};

extern void sceVu0InterVector(float *, float *, float *, float);

static inline void update_child(EgoMovMat *child, Update_09556_update_basis *ctx)
{
    Update_09556_update_basis msg;
    msg.node = child;
    msg.tick = ctx->tick;
    child->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&msg);
}

static inline float horizontal_length(float *v)
{
    float len;
    __asm__ volatile("lqc2     $vf31, 0(%1)\n"
                     "vmul.xz  $vf31, $vf31, $vf31\n"
                     "vaddz.x  $vf31, $vf31, $vf31\n"
                     "vsqrt    Q, $vf31x\n"
                     "vwaitq\n"
                     "vaddq.x  $vf31, $vf0, Q\n"
                     "qmfc2    $2, $vf31\n"
                     "mtc1     $2, %0"
                     : "=f"(len)
                     : "r"(v)
                     : "$2", "memory");
    return len;
}

void func_01B06468(Update_09556_update_basis *ctx)
{
    EgoMovMat *n = ctx->node;
    if (n->tick == ctx->tick) {
        ctx->dirty = 0;
    } else {
        EgoMovMat *c = n->child;
        while (c != n) {
            ctx->node = c;
            c = c->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)ctx);
        }
        ctx->node = n;
        n->tick = ctx->tick;
        ctx->dirty = 1;
    }
    if (ctx->dirty & 1) {
        float v[4];
        float length;
        update_child(n->start, ctx);
        update_child(n->end, ctx);
        update_child(n->width, ctx);
        sceVu0SubVector(v, n->end->right, n->start->right);
        length = VU0_KE_LENGTH_XYZ(v);
        sceVu0Normalize(v, v);
        if (n->horizontal) {
            length *= horizontal_length(v);
            v[1] = 0;
            sceVu0Normalize(v, v);
        }
        sceVu0ScaleVector(v, v,-1.0f);
        sceVu0InterVector(v, v, n->forward, n->blend);
        sceVu0Normalize(n->forward, v);
        v[0] = 0;
        v[1] = 1;
        v[2] = 0;
        v[3] = 1;
        sceVu0OuterProduct(n->right, v, n->forward);
        sceVu0OuterProduct(n->up, n->forward, n->right);
        sceVu0CopyVector(n->scale, n->width->right);
        sceVu0ScaleVector(v, n->scale, n->scale[3]);
        sceVu0ScaleVector(n->right, n->right, v[0]);
        sceVu0ScaleVector(n->up, n->up, v[1]);
        sceVu0ScaleVector(n->forward, n->forward, v[2] * length * 0.05f);
        sceVu0CopyMatrix(n->matrix, n->right);
        sceVu0CopyVector(n->matrix + 12, n->start->right);
    }
}
