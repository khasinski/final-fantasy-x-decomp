#include "ovl_09468_node.h"

void EgoWotPart_set_visible(EgoWotPartControl *m) {
    EgoWotPart *o = m->part;
    if (m->value != 0) { o->flags &= ~2U; } else { o->flags |= 2U; }
}
