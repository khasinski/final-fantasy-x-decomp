/* tu_289 0x26a9a8-0x26ac38: low; ~ppp (config/tu_map.tsv) */
/* Heap of the ppp particle system: a linked list of blocks inside a given buffer, with create, allocate, free and
 * dump. pppMain.c uses it for all particle objects. The file also has the flag that pauses all particle updates,
 * set by a field script command, and the property callback that calls a function from the slot callback table by the
 * class index of the object. */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_prog_ext.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/particle_work_ext.h"
#include "ffx/particle_light.h"

void pppSetUpdatePaused(int paused)
{
    g_pppUpdatePaused = paused;
}

void pppDumpHeap(HHead *h) {
    HBlk *b = h->first;

    do {
        printf(g_pppDumpHeapBlockFmt, b->used, b, b->next, b->prev, (int)((sptr)b->next - (sptr)b));
        b = b->next;
    } while (b != 0);
}

void pppCreateHeap(HHead *h, HBlk *buf, int size)
{
    HBlk *end = (HBlk *)((char *)buf + size) - 1;

    buf->next = end;
    h->first = buf;
    buf->prev = 0;
    buf->used = 0;
    end->prev = buf;
    h->last = end;
    h->cur = 0;
    end->next = 0;
    end->used = 1;
    h->used = 0;
}

void *pppAlloc(HHead *h, int size)
{
    HBlk *b;
    HBlk *n;
    HBlk *nb;

    size = ((size + 15) & 0xFFFFFFF0) + sizeof(HBlk);
    if (h->cur != 0) {
        b = h->cur->next;
    } else {
        b = h->first->next;
        h->cur = h->first;
    }
retry:
    for (;;) {
        if (b->prev == 0) {
            if (h->cur != 0) {
                b = h->last;
                h->cur = 0;
                goto retry; /* DEBT(GOTO): search once more from the end (a nested loop is 54 instructions off) */
            }
            return 0;
        }
        b = b->prev;
        if (b->used == 0) {
            n = b->next;
            if ((char *)n - (char *)b >= size) {
                h->used += size;
                nb = (HBlk *)((char *)n - size);
                if (nb != b && (u32)((char *)nb - (char *)b) >= 16) {
                    nb->prev = b;
                    nb->next = n;
                    n->prev = nb;
                    h->cur = b;
                    b->next = nb;
                    b = nb;
                } else {
                    h->cur = 0;
                }
                b->used = 1;
                return b + 1;
            }
        }
    }
}

void pppFree(HHead *h, HBlk *p)
{
    HBlk *b = p - 1;
    HBlk *prev;
    HBlk *next;

    b->used = 0;
    h->used -= (char *)b->next - (char *)b;
    h->cur = b;
    prev = b->prev;
    if (prev != 0 && prev->used == 0) {
        prev->next = b->next;
        next = b->next;
        next->prev = prev;
        b = prev;
    }
    next = b->next;
    if (next->used == 0) {
        b->next = next->next;
        next = next->next;
        next->prev = b;
    }
}

void pppEmptyProg1_Step(void) {
}

void pppEmptyProg1_Con(void) {
}

void pppEmptyProg1_Des(void) {
}

void pppEmptyProg2_Step(void) {
}

void pppEmptyProg2_Con(void) {
}

void pppEmptyProg2_Des(void) {
}

void pppEmptyProg3_Step(void) {
}

void pppEmptyProg4_Step(void) {
}

void pppEmptyProg4_Con(void) {
}

void pppCallSlotCallback(ScriptWork *base, ParticleCallbackKey *ev, T6_PrEnt *ctx)
{
    ScriptSlotCallback *tbl = g_pppSlotCallbackTable;
    ScriptSlotCallback fn;

    *SLOT_WORK(int, base, ctx, 0) = ev->argument;
    if (tbl != 0) {
        fn = tbl[base->cls->callbackIndex];
        if (fn != 0) {
            fn(base, ev->argument);
        }
    }
}
