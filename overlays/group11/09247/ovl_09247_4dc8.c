#include "scene.h"

extern EgoClass g_ego_chr_draw_class; /* EgoChrDraw */

void EgoChrDraw_init(void *raw) {
    struct {
        EgoChrDrawNode *node;
        EgoNode *parent;
        EgoChr *caster;
        EgoTgts *group;
        s32 situation;
    } *arg = raw;
    EgoChrDrawNode *node = arg->node;
    EgoNode *parent = arg->parent;
    EgoChr *a;
    EgoTgts *b;
    s32 c;

    node->node.klass = &g_ego_chr_draw_class;
    node->node.mark = 0xFF;
    node->node.last = &node->node;
    node->node.first = &node->node;
    node->node.parent = parent;
    node->node.b1B = 0;
    if (parent != 0) {
        node->node.next = parent;
        node->node.prev = parent->last;
        if (parent->last == parent) {
            parent->first = &node->node;
        } else {
            parent->last->next = &node->node;
        }
        parent->last = &node->node;
        parent->count++;
    }
    a = arg->caster;
    b = arg->group;
    c = arg->situation;
    node->caster = a;
    node->group = b;
    node->situation = c;
}
