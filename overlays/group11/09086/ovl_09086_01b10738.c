#include "p6_node.h"
#include "ovl_resident.h"

typedef struct Msg10738 Msg10738;
typedef struct Node10738 Node10738;

struct Node10738 {
    EgoClass *klass;
    u8 pad04[0x1C];
    u8 v20[0x10];
    Node10738 *p30;
    Node10738 *p34;
};

struct Msg10738 {
    Node10738 *node;
    u8 flags;
    u8 tag;
    u8 pad06[0x0A];
};

extern void func_01B10A30(Msg10738 *);

void EgoSumVec_visit(register Msg10738 *s0)
{
    func_01B10A30(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        Node10738 *n;
        Msg10738 m;

        n = s0->node;
        m.tag = s0->tag;
        m.node = n->p30;
        m.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m);

        m.node = n->p34;
        m.node->klass->methods[EGO_NODE_VISIT].visit((EgoIter *)&m);

        sceVu0AddVector(n->v20, (u8 *)n->p30 + 0x20, (u8 *)n->p34 + 0x20);
    }
}
