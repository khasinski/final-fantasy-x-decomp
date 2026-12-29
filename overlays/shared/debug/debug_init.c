#include "shared/script/opus/runtime.h"

extern u8 g_overlay_header[];
extern HeapCfg *g_particle_cfgs[64];
extern int g_particle_slot_keys[64];
extern Slot80 g_particle_slots[64];
extern HeapMgr g_particle_heap_mgr;
extern OvlR6Obj *g_OpusOverlayPool;

/* 0x01B00438: overlay init */
void opus_ovl_init_debug_direct(OvlR6Obj *th)
{
    Slot80 *slot;
    int *cnt;
    int i;
    s16 h;

    op_vram_clear(0x3400, 0x800);
    if (g_OpDebugMode != 0) {
        h = g_OpDebugControls.h40;
        g_OpDebugControls.h40 = 0x10;
        opu_test_data_read(1);
        g_OpDebugControls.h40 = h;
    }
    th->vt50 = g_overlay_header;
    slot = g_particle_slots;
    cnt = g_particle_slot_keys;
    for (i = 0; i < 0x40; i++) {
        memset(slot, 0, sizeof(*slot));
        slot->slotIndex = i;
        *cnt = 0;
        slot++;
        cnt += 1;
    }
    for (i = 0x3F; i >= 0; i--) {
        g_particle_cfgs[i] = 0;
    }
    memset(&g_particle_heap_mgr, 0, sizeof(HeapMgr));
    th->p0C = (u8 *)th + 0x21200;
}

/* 0x01B00550 */
void opus_ovl_shutdown(void)
{
    g_OpusOverlayPool = 0;
    g_OpRuntimeState.b11 = 0;
    if (g_OpRuntimeState.mirror == 0) {
        return;
    }
    opd_heap_display_set(1);
    opd_heap_display_set(2);
    opd_heap_display_set(0x8003);
}

/* 0x01B005A0 */
void opus_ovl_callback08_stub(void)
{
}
