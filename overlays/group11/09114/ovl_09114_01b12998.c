#include "p6_short_visit.h"
#include "vu0.h"
#include "ovl_resident.h"

typedef struct EgoFlash EgoFlash;
struct EgoFlash {
    EgoClass *klass;    /* 0x00 */
    EgoFlash *prev;          /* 0x04 */
    EgoFlash *next;          /* 0x08 */
    EgoFlash *tail;          /* 0x0C */
    EgoFlash *head;          /* 0x10 */
    EgoFlash *parent;        /* 0x14 */
    u16 child_count;          /* 0x18 */
    u8 visit_id;              /* 0x1A */
    u8 pad1B[5];              /* 0x1B */
    float col[4];             /* 0x20 */
    float col2[4];            /* 0x30 */
    float step[4];            /* 0x40 */
    float t[2];               /* 0x50 */
    s32 count;                /* 0x58 */
    u16 flags;                /* 0x5C */
    u8 b5E;                   /* 0x5E */
};

typedef struct Visit12998 {
    EgoFlash *node;          /* 0x00 */
    u8 visited;               /* 0x04 */
    u8 visit_id;              /* 0x05 */
} Visit12998;

extern void *g_pkt_0048;
extern void *op_flash_ot(void *, u32, unsigned char, unsigned char);
extern void EgoNode_detach(void *);

static inline void iter_children(Visit12998 *it)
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

void ovl_09114_01b12998(Visit12998 *ctx)
{
    u32 rgba[4];              /* sp+0x00 */
    void *msg[4];             /* sp+0x10 */

    iter_children(ctx);

    if (ctx->visited & 1) {
        EgoFlash *n = ctx->node;
        if (n->count != 0) {
            float *c = n->col;
            float *s = n->step;
            float *t = n->t;
            u32 p0, p1;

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
                             : "r"(s), "r"(c), "r"(t), "r"(rgba)
                             : "memory");

            p0 = rgba[0] | (rgba[3] << 24);
            p1 = (rgba[2] << 16) | (rgba[1] << 8);
            g_pkt_0048 = op_flash_ot(g_pkt_0048, p0 | p1, n->b5E, 128);
            if (n->t[0] >= 0.999f) {
                sceVu0SubVector(c, n->col2, s);
                n->t[0] = 0.0f;
                n->count--;
            }
        } else if (n->flags & 1) {
            msg[0] = n;
            EgoNode_detach(msg);
        }
    }
}
