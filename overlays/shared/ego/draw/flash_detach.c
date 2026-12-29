#include "shared/color/color_transition.h"
#include "shared/ego/node/children.h"

typedef struct {
    ColorTransition *flash;
    float rate;
    int detach;
} FlashFadeArg;

extern void EgoFlash_start_fade(FlashFadeArg *);

void EgoFlash_start_fade_and_detach(FlashFadeArg *args) {
    EgoFlash_start_fade(args);
    args->flash->flags |= 1;
}

void EgoNode_push_front(EgoAppendChildArg *args) {
    EgoNode *parent = args->parent;
    EgoNode *child = args->child;
    child->next = parent;
    parent->count++;
    child->prev = parent->last;
    parent->last->next = child;
    parent->last = child;
    child->parent = parent;
}

void EgoNode_detach(EgoAttachArg *args) {
    EgoNode *node = args->node;
    EgoNode *parent = node->parent;
    if (parent != 0) {
        parent->count--;
        if (node->next == parent) {
            parent->last = node->prev;
        } else {
            node->next->prev = node->prev;
        }
        if (node->prev == parent) {
            node->prev->first = node->next;
        } else {
            node->prev->next = node->next;
        }
        node->prev = node;
        node->next = node;
        node->parent = 0;
    }
}
