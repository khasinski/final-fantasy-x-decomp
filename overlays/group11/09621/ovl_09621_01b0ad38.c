#include "p6_short_visit.h"
#include "vu0.h"
#include "p7_overlay.h"
#include "vu0_overlay.h"

struct EgoBgValL;
struct Ovl9621Ctx;

typedef struct EgoBgValL {
    EgoClass *klass;      /* 0x00 */
    u8 pad04[4];
    struct EgoBgValL *next; /* 0x08 */
    u8 pad0C[4];
    struct EgoBgValL *head; /* 0x10 */
    u8 pad14[6];
    u8 b1A;                 /* 0x1A */
    u8 pad1B[5];
    float v20[4];           /* 0x20 */
    float v30[4];           /* 0x30 */
    float v40[4];           /* 0x40 */
    float v50[4];           /* 0x50 */
    float v60[4];           /* 0x60 */
    float v70[4];           /* 0x70 */
    float v80[4];           /* 0x80 */
    float v90[4];           /* 0x90 */
    float vA0[4];           /* 0xA0 */
    u8 padB0[0x10];
    int iC0[4];             /* 0xC0 */
    float vD0[2];           /* 0xD0..0xD7 */
    float fD8;              /* 0xD8 */
    float fDC;              /* 0xDC */
    float fE0;              /* 0xE0 */
    float fE4;              /* 0xE4 */
    u32 flags;              /* 0xE8 */
} EgoBgValL;

typedef struct Ovl9621Ctx {
    EgoBgValL *node;      /* 0x00 */
    u8 b04;                 /* 0x04 */
    u8 b05;                 /* 0x05 */
} Ovl9621Ctx;

extern void yiSetFogColor(int *a0);
extern void EgoBgValL_cleanup(void *a0);

void EgoBgValL_visit(Ovl9621Ctx *ctx) {
    int tmp[4];
    void *p10;
    EgoBgValL *node = ctx->node;

    if (node->b1A == ctx->b05) {
        ctx->b04 = 0;
    } else {
        EgoBgValL *cur = node->head;
        while (cur != node) {
            ctx->node = cur;
            cur = cur->next;
            ctx->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)ctx);
        }
        ctx->node = node;
        node->b1A = ctx->b05;
        ctx->b04 = 1;
    }

    if (ctx->b04 & 1) {
        EgoBgValL *n = ctx->node;
        float *v20;
        float *v50;

        if (n->flags & 1) {
            float *v30;
            float *vD0;
            float *v60;
            v20 = n->v20;
            v30 = n->v30;
            vD0 = n->vD0;
            v50 = n->v50;
            v60 = n->v60;
            OVL_APPROACH_2(v20, v30, vD0, v50, v60);
        } else {
            n->vD0[1] += n->vD0[0];
            if (n->vD0[1] >= 1.0f) {
                float *v30;
                float *v60;
                n->vD0[1] = 1.0f;
                v20 = n->v20;
                v30 = n->v30;
                v50 = n->v50;
                v60 = n->v60;
                OVL_COPY_2(v20, v30, v50, v60);
            } else {
                float *v40;
                float *vD0;
                float *v70;
                v20 = n->v20;
                v40 = n->v40;
                vD0 = n->vD0;
                v50 = n->v50;
                v70 = n->v70;
                OVL_STEP_2(v20, v40, vD0, v50, v70);
            }
        }

        yiSetColorScale(v20);

        tmp[0] = (int)((float)n->iC0[0] * n->v20[0]);
        tmp[1] = (int)((float)n->iC0[1] * n->v20[1]);
        tmp[2] = (int)((float)n->iC0[2] * n->v20[2]);
        tmp[3] = (int)((float)n->iC0[3] * n->v20[3]);
        yiSetBackColor(tmp);

        OVL_MUL_FTOI0(tmp, v50, n->v80);
        yiSetFogColor(tmp);

        if (n->flags & 8) {
            float t = n->fE0 + n->fE4;
            if (t >= 1.0f) {
                t = 1.0f;
                if (n->flags & 0x10) {
                    n->flags &= ~8;
                }
            }
            n->fE0 = t;
            tmp[0] = (int)(n->v90[0] + n->vA0[0] * t);
            tmp[1] = (int)(n->v90[1] + n->vA0[1] * t);
            tmp[2] = (int)(n->v90[2] + n->vA0[2] * t);
            tmp[3] = (int)(n->v90[3] + n->vA0[3] * t);
            yiSetBackColor(tmp);
        }

        if (n->flags & 2) {
            if (n->v20[0] < n->fDC && n->v20[1] < n->fDC && n->v20[2] < n->fDC) {
                yiRenderDisable(1);
                n->flags &= ~2;
            }
        } else {
            if (n->v20[0] >= n->fDC && n->v20[1] >= n->fDC && n->v20[2] >= n->fDC) {
                yiRenderEnable(1);
                n->flags |= 2;
            }
        }

        if ((n->flags & 4) && n->vD0[1] >= n->fD8) {
            p10 = n;
            EgoBgValL_cleanup(&p10);
        }
    }
}
