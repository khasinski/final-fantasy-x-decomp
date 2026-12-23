#include "total_annihilation.h"
#include "p6_attach.h"

extern EgoClass D_01B199C0; /* EgoLinePos */

void EgoLinePos_init(EgoLinePosInit *msg)
{
    EgoLinkChild(&msg->position->position.node, msg->parent);
    msg->position->position.node.klass = &D_01B199C0;
    msg->position->emitter = msg->emitter;
    msg->position->w34 = 0;
}
