/* One function shared by containers 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09466, 09613, 09651, 09652, 09750, 09754; the includer declares the types and externs. */
void opus_ovl_run_after(void)
{
    OpusPool *pool = g_OpusPools[1];
    u16 t0 = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT timer register (HW MMIO) */

    if (pool->packetBase != 0) {
        pool->packetCursor = pool->packetBase;
    } else {
        pool->packetCursor = g_OpEffectPacketCursor;
    }
    MsCopyCameraMatrix(g_OpCameraMatrix);
    MsCopyScreenMatrix(g_OpScreenMatrix);
    opu_main_host(1, 1);
    opp_main(1);
    if (pool->packetBase == 0) {
        g_OpEffectPacketCursor = pool->packetCursor;
    }
    if (g_OpDebugMode != 0) {
        g_OpEffectRunAfterTime = *(volatile u32 *)0x10000000 - t0; /* volatile: EE T0_COUNT timer register (HW MMIO) */
        if (pool->buffer != 0) {
            opd_heap_display_set_par(pool->packetCursor - pool->packetBase, pool->packetSize, 1);
            opd_heap_display_set_par(opd_heap_seg_size_sum(pool->heap), pool->heapSize, 2);
        }
    }
}
