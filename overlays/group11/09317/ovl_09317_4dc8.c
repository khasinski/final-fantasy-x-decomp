#include "scene.h"

extern EgoClass g_egd_blur_class; /* EgdBlur */

void EgdBlur_start_fade(void *raw)
{
    struct {
        EgdBlurNode *p00;
        u8 b04;
        u8 pad05[3];
        float f08;
        u16 h0C;
        u16 h0E;
        u16 h10;
        u8 b12;
    } *a0 = raw;
    EgdBlurNode *a3 = a0->p00;
    u8 flags = a3->flags | 1;
    u16 h0C;
    u16 h10;

    a3->b2A = a0->b04;
    h0C = a0->h0C;
    a3->h26 = h0C;
    a3->f2C = a0->f08;
    h10 = a0->h10;
    a3->f1C = (float)(s16)h0C;
    a3->h28 = h10;
    a3->h24 = a0->h0E - (h0C + h10);
    a3->flags = flags;
    a3->f20 = (float)(s16)h10;
    if (a0->b12 != 0) {
        a3->flags = flags | 2;
    }
}

void EgdBlur_init(void *raw)
{
    struct {
        EgdBlurNode *node;
        EgoNode *parent;
    } *a0 = raw;
    EgdBlurNode *n = a0->node;
    EgoNode *p = a0->parent;

    n->node.klass = &g_egd_blur_class;
    n->node.mark = 0xFF;
    n->node.last = &n->node;
    n->node.first = &n->node;
    n->node.parent = p;
    n->node.b1B = 0;
    if (p != 0) {
        n->node.next = p;
        n->node.prev = p->last;
        if (p->last == p) {
            p->first = &n->node;
        } else {
            p->last->next = &n->node;
        }
        p->last = &n->node;
        p->count++;
    }
}
