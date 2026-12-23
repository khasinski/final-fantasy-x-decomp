#include "ixion_chr_draw.h"
#include "p6_attach.h"

typedef struct {
    EgoChrDraw *draw;
    EgoNode *parent;
    int situation;
} EgoChrDrawInit;

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

void EgoChrDraw_init_simple(EgoChrDrawInit *arg)
{
    EgoChrDraw *draw = arg->draw;

    EgoAttachNode(&draw->node, arg->parent, &g_ego_chr_draw_class);
    draw->situation = arg->situation;
}

void EgoChrDraw_free(void)
{
}

void EgoChrDraw_visit_simple(EgoShortVisit *visit)
{
    draw_situation(visit);
}
