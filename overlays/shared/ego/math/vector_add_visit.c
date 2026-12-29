#include "common.h"
#include "shared/battle/resident_api.h"

typedef struct VecNode VecNode;
struct VecNode {
    u8 pad00[0x14];
    VecNode *parent;
    u8 pad18[0x08];
    u8 value[0x10];
};

typedef struct {
    VecNode *node;
    u8 flags;
} VecVisit;

extern void EgoVec_visit(VecVisit *);

void EgoAddVec_visit(register VecVisit *s0)
{
    EgoVec_visit(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        VecNode *p;
        int dummy;

        p = s0->node->parent;
        sceVu0AddVector(p->value, p->value, s0->node->value);
        dummy = 0;
    }
}
