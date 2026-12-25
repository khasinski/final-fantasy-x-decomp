#include "ego_screen_blur.h"

void EgdBlur_init_zero_flag(EgdBlurInit *a)
{
    EgoNode *n = &a->blur->node;
    EgoNode *p = a->parent;
    n->klass = &g_egd_blur_class;
    n->mark = 0xFF;
    n->last = n;
    n->first = n;
    n->parent = p;
    n->b1B = 0;
    if (p != 0) {
        n->next = p;
        n->prev = p->last;
        if (p->last == p) {
            p->first = n;
        } else {
            p->last->next = n;
        }
        p->last = n;
        p->count++;
    }
    a->blur->bufferOffset = 0;
}
