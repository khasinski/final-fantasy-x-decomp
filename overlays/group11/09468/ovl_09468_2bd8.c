#include "particle_step.h"
#include "ovl_09468_node.h"

extern HeapMgr *g_PppCurrentHeapMgr;

void ovl_09468_2bd8(MsgSet *m) {
    Ovl9468Node *o = m->obj;
    if (!(o->flags & 4)) {
        g_PppCurrentHeapMgr = o->mgr;
        func_00267530(&o->particle);
        /* DEBT(ORDER): prevent sibling-call tail optimization on func_00267530 */
        __asm__("");
    }
}
