#include "ego_children.h"
#include "ego_short_visit.h"
#include "ego_attach.h"

extern EgoClass g_ego_ring_class; /* EgoRing */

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
    EgoAttachRing(arg, &g_ego_ring_class);
}
