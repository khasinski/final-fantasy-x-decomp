#include "total_annihilation.h"
#include "p6_attach.h"

extern EgoClass D_01B19A00; /* EgoLzr */

void func_01B20038(EgoLzrInit *msg)
{
    EgoLzr *beam = msg->beam;

    EgoLinkChild(&beam->node, msg->parent);
    beam->emitter = msg->emitter;
    beam->f3E4 = 1.0f;
    beam->opacity = 1.0f;
    beam->center = 0;
    beam->edge = 0;
    beam->placedCount = 0;
    beam->spriteCount = 0;
    beam->sprite = msg->sprite;
    msg->beam->node.klass = &D_01B19A00;
}
