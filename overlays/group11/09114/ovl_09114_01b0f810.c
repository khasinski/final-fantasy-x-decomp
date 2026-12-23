#include "ixion_chr_draw.h"
#include "p6_attach.h"

typedef struct {
    EgoChrDraw *draw;
    EgoNode *parent;
    int situation;
} EgoChrDrawInit;

extern EgoClass g_vt_f810; /* EgoChrDraw */

void EgoChrDraw_init_simple(EgoChrDrawInit *arg)
{
    EgoChrDraw *draw = arg->draw;

    EgoAttachNode(&draw->node, arg->parent, &g_vt_f810);
    draw->situation = arg->situation;
}

void func_01B0F878(void)
{
}

void EgoChrDraw_visit_simple(EgoShortVisit *visit)
{
    draw_situation(visit);
}
