#include "shared/script/opus/runtime.h"

extern HeapCfg *g_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;

void opus_ovl_part_reset_all(int unused)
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

int opus_ovl_part_free(ScriptSub *o)
{
    if (o->drawSelector == OPUS_PARTICLE_DRAW) {
        Slot80 **particle = &o->work.particle;
        Slot80 *s = *particle;
        if (s != 0) {
            HeapMgr *m = &g_particle_heap_mgr;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            g_particle_slot_keys[s->slotIndex] = 0;
            *particle = 0;
            o->drawSelector = 0;
        }
    }
    NO_RESULT;
}
