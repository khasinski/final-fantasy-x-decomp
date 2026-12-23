#include "p6_node.h"
#include "ovl_resident.h"

typedef struct MsgF000 MsgF000;
typedef struct EgoLinePos EgoLinePos;

struct EgoLinePos {
    EgoClass *klass;   /* 0x00 */
    u8 pad04[0x04];  /* 0x04 */
    EgoLinePos *next;  /* 0x08 */
    u8 pad0C[0x04];  /* 0x0C */
    EgoLinePos *first; /* 0x10 */
    u8 pad14[0x06];  /* 0x14 */
    u8 tag;          /* 0x1A */
    u8 pad1B[0x05];  /* 0x1B */
    float v20[3];    /* 0x20 */
    float f2C;       /* 0x2C */
    EgoLinePos *p30;   /* 0x30 */
};

struct MsgF000 {
    EgoLinePos *node;
    u8 flags;
    u8 tag;
    u8 pad[10];
};

typedef struct {
    void *p0;
    u16 h4;
    u16 h6;
    u8 pad8[4];
    u8 *pC;
} QueryF000;

extern void EgoRing_get_spans(void *);
extern void EgoLzrMv_get_ground_point(void *);

void EgoLinePos_visit(MsgF000 *a0)
{
    EgoLinePos *node = a0->node;

    if (node->tag == a0->tag) {
        a0->flags = 0;
    } else {
        EgoLinePos *c = node->first;
        while (c != node) {
            a0->node = c;
            c = c->next;
            a0->node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)a0);
        }
        a0->node = node;
        node->tag = a0->tag;
        a0->flags = 1;
    }

    if (a0->flags & 1) {
        QueryF000 m0;
        MsgF000 m1;
        void *m2[4];
        EgoLinePos *s0 = a0->node;

        m1.node = s0->p30;
        m1.tag = a0->tag;
        m1.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m1);

        m0.p0 = s0->p30;
        EgoRing_get_spans(&m0);
        if (m0.h4 == 0) {
            m2[0] = s0->p30;
            m2[1] = s0->v20;
            EgoLzrMv_get_ground_point(m2);
        } else {
            sceVu0CopyVector(s0->v20, m0.pC + (m0.h6 * 0x10 - 0x10));
            s0->f2C = 1.0f;
        }
    }
}
