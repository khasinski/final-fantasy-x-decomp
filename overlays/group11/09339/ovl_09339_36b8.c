/* Shared 09339-family -O0 update helper (136 B, 6 containers). */
#include "ego_optpos.h"

extern void EgoVec_visit(EgoOptposVisit *);
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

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
