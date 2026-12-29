#include "common.h"
#include "shared/battle/resident_api.h"

typedef struct Node102D8 Node102D8;
struct Node102D8 {
    u8 pad00[0x14];
    Node102D8 *parent;
    u8 pad18[0x08];
    u8 v20[0x10];
};

typedef struct {
    Node102D8 *node;
    u8 flags;
} Msg102D8;

extern void EgoVec_visit(Msg102D8 *);

void EgoAddVec_visit(register Msg102D8 *s0)
{
    EgoVec_visit(s0);
    if (!(s0->flags & 1)) {
        return;
    }
    {
        Node102D8 *p;
        int dummy;

        p = s0->node->parent;
        sceVu0AddVector(p->v20, p->v20, s0->node->v20);
        dummy = 0;
    }
}
