/* One function shared by containers 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09466, 09613, 09651, 09652, 09750; the includer declares the types and externs. */
void opus_ovl_init(OpusPool *pool)
{
    Slot80 *s;
    int i;

    op_vram_clear(0x3400, 0x800);
    if (g_OpDebugMode != 0) {
        OpDebugControls *hw = &g_OpDebugControls;

        if (hw->resourceMask & OP_TEST_EXTRA) {
            s16 saved = hw->resourceMask;

            hw->resourceMask = OP_TEST_EXTRA;
            opu_test_data_read(1);
            hw->resourceMask = saved;
        }
    }
    pool->callbacks = (OpusCallbacks *)g_overlay_header;
    s = g_particle_slots;
    for (i = 0; i < 64; i++) {
        memset(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        g_particle_slot_keys[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        g_particle_cfgs[i] = 0;
    }
    memset(&g_particle_heap_mgr, 0, sizeof(HeapMgr));
    pool->slots.memory = (u8 *)pool + 0x21200;
}
