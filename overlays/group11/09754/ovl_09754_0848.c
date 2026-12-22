#include "v6_runtime.h"

extern u8 D_01B00000[];
extern HeapCfg *D_01B0A580[64];
extern int D_01B0A780[64];
extern Slot80 D_01B0A880[64];
extern HeapMgr D_01B0C880;

void opus_ovl_init_no_vram_clear(OvlR6Obj *o)
{
    Slot80 *s;
    int i;

    if (g_OpDebugMode != 0) {
        V6DebugState *hw = &D_2008250;

        if (hw->h40 & 0x10) {
            s16 saved = hw->h40;

            hw->h40 = 0x10;
            opu_test_data_read(1);
            hw->h40 = saved;
        }
    }
    o->vt50 = D_01B00000;
    s = D_01B0A880;
    for (i = 0; i < 64; i++) {
        func_002EF0D0(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        D_01B0A780[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        D_01B0A580[i] = 0;
    }
    func_002EF0D0(&D_01B0C880, 0, sizeof(HeapMgr));
    o->p0C = (char *)o + 0x21200;
}
