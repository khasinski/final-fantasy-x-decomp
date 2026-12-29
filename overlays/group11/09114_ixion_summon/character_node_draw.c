#include "character_draw.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

void EgoChrDraw_init_simple(void *message)
{
    EgoChrDrawInit *arg = message;
    EgoChrDraw *draw = arg->draw;

    EgoAttachNode(&draw->node, arg->parent, &g_ego_chr_draw_class);
    draw->situation = arg->situation;
}

void EgoChrDraw_free(void *message)
{
}

void EgoChrDraw_visit_simple(EgoShortVisit *visit)
{
    draw_situation(visit);
}
