/* Shared P6 -O0 helper: position node init (hash 6c451b, 140B). */
#include "chr_pos2.h"

extern void EgoNode_attach(void *);

void EgoChrPos2_init_base(register EgoChrPos2Init *msg)
{
#ifdef FFX_EFFECT_JP_060
    EgoNode *node = &msg->obj->base.node;
    EgoNode *parent = msg->parent;

    node->mark = 255;
    node->first = node->last = node;
    node->parent = parent;
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->last;
        parent->last->next = node;
        parent->last = node;
        parent->count++;
    }
#else
    EgoNode_attach(msg);
#endif
    msg->obj->base.v.w = 1.0f;
    msg->obj->chr = msg->chr;
    msg->obj->mode = 1;
    msg->obj->bone = 6;
    msg->obj->offX = 0.0f;
    msg->obj->offY = 0.0f;
    msg->obj->offZ = 0.0f;
}
