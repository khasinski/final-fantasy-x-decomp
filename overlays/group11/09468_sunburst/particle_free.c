#include "shared/particle/particle_step.h"
#include "particle_node.h"

extern HeapMgr *g_PppCurrentHeapMgr;

/* Name guessed. The unused result is what keeps the call below from becoming a jump. */
static __inline__ int free_particles(HeapMgr *heap, Slot80 *slot)
{
    g_PppCurrentHeapMgr = heap;
    _pppAllFreePObject(slot);
    return 0;
}

void EgoWotPart_cleanup(EgoWotPartRef *m) {
    EgoWotPart *o = m->part;
    if (!(o->flags & 4)) {
        free_particles(o->heap, &o->particle);
    }
}
