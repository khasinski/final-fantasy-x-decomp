#include "blur_node.h"
#include "p6_attach.h"

extern EgoClass BLUR_NODE_INIT_VT;

void BLUR_NODE_INIT_FUNC(BlurNodeInit *a)
{
    BlurNodeInit *ap = a;
    BlurNode *o;
    int two;
    ComponentTransformNode *transform;
    BlurPositionNode *position;

    EgoAttachNode(&ap->object->node, ap->parent, &BLUR_NODE_INIT_VT);
    o = ap->object;
    two = BLUR_NODE_INIT_FLAG;
    transform = ap->transform;
    position = ap->position;
    o->bufferOffset = 0;
    o->transform = transform;
    {
        BlurNode *o2 = ap->object;
        /* DEBT(ORDER): Keep the second object pointer live through the position store. */
        __asm__("" : : "r"(o2));
        o->position = position;
        o2->fade.flags = two;
    }
}
