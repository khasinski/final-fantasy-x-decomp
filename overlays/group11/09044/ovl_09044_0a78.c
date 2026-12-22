#include "v6_runtime.h"

extern HeapCfg *D_01B09BB0[64];
extern int D_01B09DB0[64];
extern Slot80 D_01B09EB0[64];
extern HeapMgr D_01B0BEB0;

void opus_ovl_part_reset_all(int a)
{
    int i;
    int j;

    g_PppCurrentHeapMgr = &D_01B0BEB0;
    for (i = 63; i >= 0; i--) {
        D_01B09BB0[i] = 0;
    }
    for (j = 0; j < 64; j++) {
        if (D_01B09DB0[j] != 0) {
            D_01B09DB0[j] = 0;
            g_PppCurrentHeapMgr = &D_01B0BEB0;
            _pppAllFreePObject(&D_01B09EB0[j]);
        }
    }
}

int opus_ovl_part_free(V6HeapOwner *o)
{
    Slot80 *s;

    if (o->state == 3) {
        s = o->slot;
        if (s != 0) {
            HeapMgr *m = &D_01B0BEB0;

            g_PppCurrentHeapMgr = m;
            _pppAllFreePObject(s);
            D_01B09DB0[s->slotIndex] = 0;
            o->slot = 0;
            o->state = 0;
        }
    }
}
