#include "shared/draw/blur/blur_node.h"

extern EgoClass g_egd_blur2_class; /* EgdBlur2 */

void EgdBlur2_init(BlurNodeInit *message)
{
    EgoNode *node = &message->object->node;
    EgoNode *parent = message->parent;

    node->klass = &g_egd_blur2_class;
    node->mark = 0xff;
    node->last = node;
    node->first = node;
    node->parent = parent;
    node->pausable = 0;
    if (parent) {
        node->next = parent;
        node->prev = parent->last;
        if (parent->last == parent) {
            parent->first = node;
        } else {
            parent->last->next = node;
        }
        parent->last = node;
        parent->count++;
    }
    message->object->transform = message->transform;
    message->object->position = message->position;
    message->object->bufferOffset = 0;
    message->object->fade.flags = 2;
}
