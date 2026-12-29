#include "shared/task/scene_translation.h"

extern void EgoNode_attach(EgoRtPosInit *);

void EgoRtPos_init_base(register EgoRtPosInit *s0)
{
    EgoNode_attach(s0);
    s0->object->local = s0->local;
    s0->object->source = s0->source;
}
