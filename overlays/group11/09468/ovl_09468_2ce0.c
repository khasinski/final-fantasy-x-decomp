#include "ovl_09468_node.h"

void EgoWotPart_cleanup(MsgObj *m) {
    Ovl9468Node *o;
    Ovl9468Node *p;
    op_func_before_wot_free((u32)m->obj->callbackId);
    o = m->obj;
    p = o->parent;
    if (p != 0) {
        p->child_cnt--;
        if (o->prev == p) { p->head = o->next; } else { o->prev->next = o->next; }
        if (o->next == p) { p->tail = o->prev; } else { o->next->prev = o->prev; }
        o->next = o;
        o->prev = o;
        o->parent = 0;
    }
}
