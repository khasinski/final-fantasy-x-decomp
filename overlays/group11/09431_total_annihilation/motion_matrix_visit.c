#include "shared/ego/node/short_visit.h"

#include "shared/battle/resident_api.h"
typedef struct EgoMovMat {
    EgoClass *klass;
    u8 pad04[0x4];
    struct EgoMovMat *next;
    u8 pad0C[0x4];
    struct EgoMovMat *child;
    u8 pad14[0x6];
    u8 b1A;
    u8 pad1B[0x5];
    float v20[4];
    float v30[4];
    float v40[4];
    u8 pad50[0x50];
    float worldMatrix[12];
    float vD0[4];
    u8 padE0[0x50];
    float v130[3];
    float f13C;
    struct EgoMovMat *p140;
    struct EgoMovMat *p144;
    u8 pad148[0x8];
    float f150;
    struct EgoMovMat *p154;
} EgoMovMat;

typedef struct {
    EgoMovMat *node;
    u8 flag4;
    u8 b05;
} Traversal;

extern void sceVu0InterVector(void *, void *, void *, float);

static inline void call_dep(Traversal *tmp, EgoMovMat *dep, u8 b05)
{
    tmp->b05 = b05;
    tmp->node = dep;
    dep->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)tmp);
}

void EgoMovMat_visit(Traversal *ctx)
{
    float v00[4];
    EgoMovMat *n = ctx->node;

    if (n->b1A == ctx->b05) {
        ctx->flag4 = 0;
    } else {
        EgoMovMat *c = n->child;
        while (c != n) {
            ctx->node = c;
            c = c->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)ctx);
        }
        ctx->node = n;
        n->b1A = ctx->b05;
        ctx->flag4 = 1;
    }

    if (ctx->flag4 & 1) {
        Traversal tmp;
        call_dep(&tmp, n->p140, ctx->b05);
        call_dep(&tmp, n->p154, ctx->b05);

        sceVu0Normalize(v00, n->p154->v20);
        sceVu0ScaleVector(v00, v00, -1.0f);
        sceVu0InterVector(v00, v00, n->v40, n->f150);
        sceVu0Normalize(n->v40, v00);

        v00[0] = 0.0f;
        v00[1] = 1.0f;
        v00[2] = 0.0f;
        v00[3] = 1.0f;
        sceVu0OuterProduct(n->v20, v00, n->v40);
        sceVu0OuterProduct(n->v30, n->v40, n->v20);

        sceVu0CopyMatrix(n->worldMatrix, n->v20);
        sceVu0CopyVector(n->vD0, n->p140->v20);
    }
}
