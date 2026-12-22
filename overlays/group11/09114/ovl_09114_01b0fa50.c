#include "ego_children.h"
#include "p6_short_visit.h"
#include "p6_attach.h"

extern EgoClass g_vtbl_fa50; /* EgoRing */

void ovl_09114_01b0fa50(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void ovl_09114_01b0fae0(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void ovl_09114_01b0fb18(EgoNode **node)
{
    EgoDetachChild(*node);
}

void ovl_09114_01b0fb80(EgoRingInit *arg)
{
    EgoAttachRing(arg, &g_vtbl_fa50);
}
