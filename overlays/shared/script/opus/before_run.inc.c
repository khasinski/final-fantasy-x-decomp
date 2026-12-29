/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754: the includer defines SHARED_DEBUG_PRINTF and declares the types and externs. */
void opus_ovl_run_before(void)
{
    OpusPool *pool = g_OpusPools[1];
    u16 t0 = *(volatile u32 *)0x10000000; /* volatile: EE T0_COUNT timer register (HW MMIO) */

    if (pool->packetBase != 0) {
        pool->packetCursor = pool->packetBase;
    } else {
        pool->packetCursor = g_OpEffectPacketCursor;
    }
    opu_main_host(1, 0);
    if (pool->packetBase == 0) {
        g_OpEffectPacketCursor = pool->packetCursor;
    } else if (pool->packetBase != pool->packetCursor) {
        SHARED_DEBUG_PRINTF(g_msg_opus_packet_overflow);
        func_002EA328(1);
    }
    g_OpEffectRunBeforeTime = *(volatile u32 *)0x10000000 - t0; /* volatile: EE T0_COUNT timer register (HW MMIO) */
}
