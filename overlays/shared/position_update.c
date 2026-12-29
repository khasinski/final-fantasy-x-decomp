/* Shared 09339-family -O0 update helper (136 B, 6 containers). */
#include "position_node.h"
#include "resident_api.h"
#include "ego_api.h"


void EgoOptpos_visit(register EgoOptposVisit *a0)
{
    EgoOptpos *p;
    int dummy;

    EgoVec_visit(a0);
    if (!(a0->flag & 1)) {
        return;
    }
    p = a0->obj;
    Ch_OptposGet(p->chr, p->optIndex, p->pos);
    dummy = 0;
}
