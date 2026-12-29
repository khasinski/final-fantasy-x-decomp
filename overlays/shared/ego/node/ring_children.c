#include "children.h"
#include "short_visit.h"

void EgoRing_visit_children(EgoShortVisit *visit)
{
    EgoVisitShortChildren(visit);
}

void EgoRing_append_child(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoRing_detach(EgoNode **node)
{
    EgoDetachChild(*node);
}
