#include "shared/script/opus/runtime.h"

extern u8 g_overlay_header[];
extern HeapCfg *g_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;

void opus_ovl_init_no_vram_clear(OvlR6Obj *owner)
{
    Slot80 *slot;
    int i;

    if (g_OpDebugMode != 0) {
        V6DebugState *hw = &g_OpDebugControls;

        if (hw->h40 & 0x10) {
            s16 saved = hw->h40;

            hw->h40 = 0x10;
            opu_test_data_read(1);
            hw->h40 = saved;
        }
    }
    owner->vt50 = g_overlay_header;
    slot = g_particle_slots;
    for (i = 0; i < 64; i++) {
        memset(slot, 0, sizeof(Slot80));
        slot->slotIndex = i;
        slot++;
        g_particle_slot_keys[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        g_particle_cfgs[i] = 0;
    }
    memset(&g_particle_heap_mgr, 0, sizeof(HeapMgr));
    owner->p0C = (char *)owner + 0x21200;
}
