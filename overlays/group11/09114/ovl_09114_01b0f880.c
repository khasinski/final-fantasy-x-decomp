#include "ego_children.h"
#include "ixion_chr_draw.h"
#include "p6_attach.h"

extern EgoClass g_vtbl_f880; /* EgoTbl */

void EgoChrDraw_visit_simple(EgoShortVisit *visit)
{
    draw_situation(visit);
}

void EgoChrDraw_append_child(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoChrDraw_detach(EgoNode **node)
{
    EgoDetachChild(*node);
}

void EgoTbl_init(EgoTblInit *arg)
{
    EgoAttachBuffer(arg, &g_vtbl_f880);
}

void ovl_09114_01b0fa48(void) {
}
