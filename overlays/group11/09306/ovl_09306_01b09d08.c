#include "ego_ofs_ivec.h"

extern void EgoIVec_visit(EgoOfsIVecVisit *);
extern void ego_ivec_visit(EgoIVec *, u8);

void EgoOfsIVec_visit(register EgoOfsIVecVisit *s0)
{
    EgoIVec_visit(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        EgoOfsIVec *n = s0->node;
        EgoIVec *p = n->source;

        ego_ivec_visit(n->source, s0->tag);
        n->rotation.v.x = p->v.x + n->offset[0];
        n->rotation.v.y = p->v.y + n->offset[1];
        n->rotation.v.z = p->v.z + n->offset[2];
    }
}
