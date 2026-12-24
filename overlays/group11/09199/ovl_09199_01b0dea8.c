#include "p6_node.h"

typedef struct MsgDEA8 MsgDEA8;
typedef struct EgoGrpPos EgoGrpPos;

struct EgoGrpPos {
    EgoClass *klass;   /* 0x00 */
    u8 pad04[0x04];  /* 0x04 */
    EgoGrpPos *next;  /* 0x08 */
    u8 pad0C[0x04];  /* 0x0C */
    EgoGrpPos *first; /* 0x10 */
    u8 pad14[0x06];  /* 0x14 */
    u8 tag;          /* 0x1A */
    u8 pad1B[0x05];  /* 0x1B */
    u8 v20[0x0C];    /* 0x20 */
    float f2C;       /* 0x2C */
    EgoGrpPos *p30;   /* 0x30 */
};

struct MsgDEA8 {
    EgoGrpPos *node;
    u8 flags;
    u8 tag;
    u8 pad06[0x0A];
};

typedef struct {
    void *p0;
    void *p4;
    void *p8;
} ArgDEA8;

extern u8 g_root_pos_vec[];
extern void EgoTgts_get_center(ArgDEA8 *);

void EgoGrpPos_visit(MsgDEA8 *a0)
{
    EgoGrpPos *node = a0->node;

    if (node->tag == a0->tag) {
        a0->flags = 0;
    } else {
        EgoGrpPos *c = node->first;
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
        EgoGrpPos *s0 = a0->node;
        if (s0->p30 != 0) {
            MsgDEA8 m;
            ArgDEA8 arg;
            m.node = s0->p30;
            m.tag = a0->tag;
            m.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m);
            arg.p0 = s0->p30;
            arg.p4 = s0->v20;
            arg.p8 = g_root_pos_vec;
            EgoTgts_get_center(&arg);
            s0->f2C = 1.0f;
        }
    }
}
