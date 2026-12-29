#include "runtime.h"

extern OpusPool *g_OpusOverlayPool;

/* 0x01B00658 */
void opus_ovl_run_after(void)
{
    OpusPool *pool = g_OpusOverlayPool;
    int mask = *(volatile u32 *)0x10000000 & 0xFFFF; /* volatile: EE T0_COUNT (HW MMIO) */
    u8 *packetBase;

    if (pool->packetBase != 0) {
        pool->packetCursor = pool->packetBase;
    } else {
        pool->packetCursor = g_OpEffectPacketCursor;
    }
    MsCopyCameraMatrix(g_OpCameraMatrix);
    MsCopyScreenMatrix(g_OpScreenMatrix);
    opu_main_host(1, 1);
    opp_main(1);
    packetBase = pool->packetBase;
    if (packetBase == 0) {
        g_OpEffectPacketCursor = pool->packetCursor;
    }
    if (g_OpDebugMode != 0) {
        g_OpEffectRunAfterTime = *(volatile u32 *)0x10000000 - mask; /* volatile: EE T0_COUNT (HW MMIO) */
        if (pool->buffer != 0) {
            opd_heap_display_set_par(pool->packetCursor - packetBase, pool->packetSize, 1);
            opd_heap_display_set_par(opd_heap_seg_size_sum(pool->heap), pool->heapSize, 2);
        }
    }
}

/* 0x01B00758 */
void opus_ovl_callback3c_stub(void)
{
}
