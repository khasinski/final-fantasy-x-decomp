#include "ego_children.h"
#include "p6_short_visit.h"
#include "p6_attach.h"

extern EgoClass g_vtbl_fa50; /* EgoRing */

void EgoTbl_visit_children(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void EgoTbl_append_child(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoTbl_detach(EgoNode **node)
{
    EgoDetachChild(*node);
}

void EgoRing_init(EgoRingInit *arg)
{
    EgoAttachRing(arg, &g_vtbl_fa50);
}
