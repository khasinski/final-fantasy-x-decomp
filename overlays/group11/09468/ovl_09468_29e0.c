#include "ovl_09468_node.h"

void EgoWotPart_set_visible(MsgSet *m) {
    Ovl9468Node *o = m->obj;
    if (m->val != 0) { o->flags &= ~2U; } else { o->flags |= 2U; }
}
