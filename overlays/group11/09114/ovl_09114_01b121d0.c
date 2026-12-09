#include "blur_node.h"

extern P6NodeVt g_vtable_21d0;

void func_01B121D0(BlurNodeInit *message)
{
    P6Node *node = &message->object->node;
    P6Node *parent = message->parent;

    node->vt = &g_vtable_21d0;
    node->mark = 0xff;
    node->last = node;
    node->first = node;
    node->parent = parent;
    node->b1B = 0;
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
    {
        BlurNode *blur = message->object;
        int flags = 2;
        /* DEBT(REG): Reuse the message register a0 for its transform before linking the position. */
        register ComponentTransformNode *transform __asm__("$4") = message->transform;
        BlurPositionNode *position = message->position;
        blur->bufferOffset = 0;
        /* DEBT(ORDER): Clear the buffer selector before publishing the transform. */
        __asm__("" : : "m"(blur->bufferOffset));
        blur->transform = transform;
        /* DEBT(ORDER): Store the transform before the position node. */
        __asm__("" : : "m"(blur->transform));
        blur->position = position;
        message->object->fade.flags = flags;
    }
}
