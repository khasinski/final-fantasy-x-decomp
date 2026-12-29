#include "shared/task/scene_translation.h"

extern void EgoNode_attach(EgoRtPosInit *init);

void EgoRtPos_init_base(register EgoRtPosInit *init)   /* compiled without optimization */
{
    EgoNode_attach(init);
    init->object->local = init->local;
    init->object->source = init->source;
}
