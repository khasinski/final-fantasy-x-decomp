#include "particle_step.h"
#include "ovl_09468_node.h"

extern HeapMgr *g_PppCurrentHeapMgr;

void EgoWotPart_cleanup(MsgSet *m) {
    Ovl9468Node *o = m->obj;
    if (!(o->flags & 4)) {
        g_PppCurrentHeapMgr = o->mgr;
        _pppAllFreePObject(&o->particle);
        /* DEBT(ORDER): prevent sibling-call tail optimization on _pppAllFreePObject */
        __asm__("");
    }
}
