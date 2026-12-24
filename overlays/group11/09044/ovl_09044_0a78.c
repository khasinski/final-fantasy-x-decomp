#include "v6_runtime.h"

extern HeapCfg *g_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;

void opus_ovl_part_reset_all(int a)
{
    int i;
    int j;

    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    for (i = 63; i >= 0; i--) {
        g_particle_cfgs[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (g_particle_slot_keys[j] != 0) {
            g_particle_slot_keys[j] = 0;
            g_PppCurrentHeapMgr = &g_particle_heap_mgr;
            _pppAllFreePObject(&g_particle_slots[j]);
        }
    }
}

int opus_ovl_part_free(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &g_particle_heap_mgr;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            g_particle_slot_keys[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}
