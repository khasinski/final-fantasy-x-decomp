#include "ego_children.h"
#include "p6_short_visit.h"

void ovl_09114_01b0fdc8(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void ovl_09114_01b0fe58(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void ovl_09114_01b0fe90(EgoNode **node)
{
    EgoDetachChild(*node);
}
