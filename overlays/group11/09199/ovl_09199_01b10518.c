#include "p6_short_visit.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct EgoFlash {
    EgoClass *klass;              /* 0x00 */
    struct EgoFlash *prev;   /* 0x04 */
    struct EgoFlash *next;   /* 0x08 */
    struct EgoFlash *tail;   /* 0x0C */
    struct EgoFlash *head;   /* 0x10 */
    struct EgoFlash *parent; /* 0x14 */
    u16 child_count;          /* 0x18 */
    u8 visit_id;              /* 0x1A */
    u8 pad1B[5];              /* 0x1B */
    float v20[4];             /* 0x20 */
    float v30[4];             /* 0x30 */
    float v40[4];             /* 0x40 */
    float v50[2];             /* 0x50 */
    s32 w58;                  /* 0x58 */
    u16 h5C;                  /* 0x5C */
    u8 b5E;                   /* 0x5E */
} EgoFlash;

typedef struct VisitCtx10518 {
    EgoFlash *node;          /* 0x00 */
    u8 visited;               /* 0x04 */
    u8 visit_id;              /* 0x05 */
} VisitCtx10518;

extern void *g_ptr_0048;
extern void *op_flash_ot(void *a0, u32 a1, unsigned char a2, unsigned char a3);
extern void EgoNode_detach(void *msg);

static inline void iter_children(VisitCtx10518 *it)
{
    EgoFlash *root = it->node;
    EgoFlash *n;

    if (root->visit_id == it->visit_id) {
        it->visited = 0;
        return;
    }
    n = root->head;
    while (n != root) {
        it->node = n;
        n = n->next;
        it->node->klass->methods[EGO_NODE_VISIT].visitShort((EgoShortVisit *)it);
    }
    it->node = root;
    root->visit_id = it->visit_id;
    it->visited = 1;
}

void EgoFlash_visit_clamp(VisitCtx10518 *ctx)
{
    s32 col[4];
    EgoFlash *msg[4];

    iter_children(ctx);

    if (ctx->visited & 1) {
        EgoFlash *n = ctx->node;
        float *v20 = n->v20;
        if (n->w58 != 0) {
            __asm__ volatile("lqc2     $vf30, 0(%0)\n"
                             "lqc2     $vf31, 0(%1)\n"
                             "lqc2     $vf29, 0(%2)\n"
                             "vmuly.xyzw $vf30xyzw, $vf30xyzw, $vf29y\n"
                             "vadd.xyzw $vf31xyzw, $vf31xyzw, $vf30xyzw\n"
                             "sqc2     $vf31, 0(%1)\n"
                             "vftoi0.xyzw $vf31xyzw, $vf31xyzw\n"
                             "sqc2     $vf31, 0(%3)\n"
                             "vaddy.x  $vf29x, $vf29x, $vf29y\n"
                             "sqc2     $vf29, 0(%2)"
                             :
                             : "r"(n->v40), "r"(v20), "r"(n->v50), "r"(col)
                             : "memory");

            if (n->v50[0] >= 0.999f) {
                sceVu0CopyVector(v20, n->v30);
                n->v50[0] = 0.0f;
                n->w58--;
            }

            g_ptr_0048 = op_flash_ot(
                g_ptr_0048,
                (u32)(col[0] | (col[1] << 8) | (col[2] << 16) | (col[3] << 24)),
                n->b5E,
                0x80
            );
        } else if (n->h5C & 1) {
            msg[0] = n;
            EgoNode_detach(msg);
        }
    }
}
