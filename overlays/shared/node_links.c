#include "ego_children.h"

void EgoNode_push_front(EgoAppendChildArg *arg)
{
    EgoAppendChild(arg);
}

void EgoNode_detach(EgoNode **node)
{
    EgoDetachChild(*node);
}
