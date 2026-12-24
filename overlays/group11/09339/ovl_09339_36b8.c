/* Shared 09339-family -O0 update helper (136 B, 6 containers). */
#include "common.h"

struct Chr;

typedef struct {
    u8 pad00[0x20];
    u8 pos20[0x10];
    struct Chr *w30;
    u32 w34;
} Ovl09339Obj_36b8;

typedef struct {
    Ovl09339Obj_36b8 *obj;
    u8 flag04;
} Ovl09339Args;

extern void EgoVec_visit(Ovl09339Args *);
struct Chr;
extern void Ch_OptposGet(struct Chr *chr, int index, void *dst);

void EgoOptpos_visit(register Ovl09339Args *a0)
{
    Ovl09339Obj_36b8 *p;
    int dummy;

    EgoVec_visit(a0);
    if (!(a0->flag04 & 1)) {
        return;
    }
    p = a0->obj;
    Ch_OptposGet(p->w30, p->w34, p->pos20);
    dummy = 0;
}
