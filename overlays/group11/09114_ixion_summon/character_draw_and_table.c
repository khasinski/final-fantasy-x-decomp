#include "shared/ego/node/children.h"
#include "character_draw.h"
#include "shared/ego/node/attach.h"

extern EgoClass g_ego_tbl_class; /* EgoTbl */

void EgoChrDraw_visit_simple(EgoShortVisit *visit)
{
    draw_situation(visit);
}

void EgoChrDraw_append_child(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoChrDraw_detach(void *message)
{
    EgoNode **node = message;

    EgoDetachChild(*node);
}

void EgoTbl_init(EgoTblInit *arg)
{
    EgoAttachBuffer(arg, &g_ego_tbl_class);
}

void EgoTbl_free(void) {
}
