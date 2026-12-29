#include "blur_node.h"
#include "shared/ego/node/attach.h"

extern EgoClass BLUR_NODE_INIT_VT;

void BLUR_NODE_INIT_FUNC(BlurNodeInit *a)
{
    EgoAttachNode(&a->object->node, a->parent, &BLUR_NODE_INIT_VT);
    a->object->transform = a->transform;
    a->object->position = a->position;
    a->object->bufferOffset = 0;
    a->object->fade.flags = BLUR_NODE_INIT_FLAG;
}
