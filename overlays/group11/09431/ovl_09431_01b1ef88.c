#include "total_annihilation.h"
#include "p6_attach.h"

extern EgoClass g_ego_line_pos_class; /* EgoLinePos */

void EgoLinePos_init(EgoLinePosInit *msg)
{
    EgoLinkChild(&msg->position->position.node, msg->parent);
    msg->position->position.node.klass = &g_ego_line_pos_class;
    msg->position->emitter = msg->emitter;
    msg->position->w34 = 0;
}
