/* Shared 09339-family -O0 update helper (136 B, 6 containers). */
#include "shared/ego/position_node.h"
#include "shared/battle/resident_api.h"
#include "shared/ego/api.h"


void EgoOptpos_visit(register EgoOptposVisit *visit)
{
    EgoOptpos *p;
    int dummy;

    EgoVec_visit(visit);
    if (!(visit->flag & 1)) {
        return;
    }
    p = visit->obj;
    Ch_OptposGet(p->chr, p->optIndex, p->pos);
    dummy = 0;
}
