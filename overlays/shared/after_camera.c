#include "opus_runtime.h"

extern OvlR6Obj *g_OpusOverlayPool;

/* 0x01B00658 */
void opus_ovl_run_after(void)
{
    OvlR6Obj *o = g_OpusOverlayPool;
    int mask = *(volatile u32 *)0x10000000 & 0xFFFF; /* volatile: EE T0_COUNT (HW MMIO) */
    int w58;

    if (o->w58 != 0) {
        o->w54 = o->w58;
    } else {
        o->w54 = g_OpEffectPacketCursor;
    }
    MsCopyCameraMatrix(g_OpCameraMatrix);
    MsCopyScreenMatrix(g_OpScreenMatrix);
    opu_main_host(1, 1);
    opp_main(1);
    w58 = o->w58;
    if (w58 == 0) {
        g_OpEffectPacketCursor = o->w54;
    }
    if (g_OpDebugMode != 0) {
        g_OpEffectRunAfterTime = *(volatile u32 *)0x10000000 - mask; /* volatile: EE T0_COUNT (HW MMIO) */
        if (o->heapBuffer != 0) {
            opd_heap_display_set_par(o->w54 - w58, o->wB0, 1);
            opd_heap_display_set_par(opd_heap_seg_size_sum(o->pA8), o->wAC, 2);
        }
    }
}

/* 0x01B00758 */
void opus_ovl_callback3c_stub(void)
{
}
