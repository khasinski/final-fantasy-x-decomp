#include "common.h"

typedef struct IVecNode IVecNode;
struct IVecNode {
    u8 pad00[0x14];
    IVecNode *parent;
    u8 pad18[0x08];
    int v[4];
};

typedef struct {
    IVecNode *node;
    u8 flags;
} IVecVisit;

extern void EgoIVec_visit(IVecVisit *);

void EgoAddIVec_visit(register IVecVisit *s0)
{
    EgoIVec_visit(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        IVecNode *n = s0->node;
        IVecNode *p = n->parent;
        p->v[0] += n->v[0];
        p->v[1] += n->v[1];
        p->v[2] += n->v[2];
        p->v[3] += n->v[3];
    }
}
