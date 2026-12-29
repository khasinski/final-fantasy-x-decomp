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

void EgoAddVec_visit(register VecVisit *visit)
{
    EgoVec_visit(visit);
    if (!(visit->flags & 1)) {
        return;
    }
    {
        VecNode *parent;
        int dummy;

        parent = visit->node->parent;
        sceVu0AddVector(parent->value, parent->value, visit->node->value);
        dummy = 0;
    }
}
