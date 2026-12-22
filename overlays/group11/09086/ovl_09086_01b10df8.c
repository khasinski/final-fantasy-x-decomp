#include "p6_node.h"
#include "ovl_resident.h"

typedef struct Msg10DF8 Msg10DF8;
typedef struct Node10DF8 Node10DF8;

struct Node10DF8 {
    EgoClass *klass;
    u8 pad04[0x1C];
    u8 v20[0x10];
    Node10DF8 *p30;
    Node10DF8 *p34;
};

struct Msg10DF8 {
    Node10DF8 *node;
    u8 flags;
    u8 tag;
    u8 pad06[0x0A];
};

extern void func_01B110F8(Msg10DF8 *);

void EgoRtPos_visit(register Msg10DF8 *s0)
{
    func_01B110F8(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        Node10DF8 *n;
        Msg10DF8 m1;
        Msg10DF8 m2;

        n = s0->node;
        m1.node = n->p30;
        m1.tag = s0->tag;
        m1.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m1);

        m2.node = n->p34;
        m2.tag = s0->tag;
        m2.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m2);

        sceVu0ApplyMatrix(n->v20, (u8 *)n->p34 + 0xA0, (u8 *)n->p30 + 0x20);
    }
}
