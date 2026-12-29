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

void EgoAddIVec_visit(register IVecVisit *visit)
{
    EgoIVec_visit(visit);
    if (!(visit->flags & 1)) {
        return;
    }
    {
        IVecNode *node = visit->node;
        IVecNode *parent = node->parent;
        parent->v[0] += node->v[0];
        parent->v[1] += node->v[1];
        parent->v[2] += node->v[2];
        parent->v[3] += node->v[3];
    }
}
