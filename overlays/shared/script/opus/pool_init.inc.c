/* One function shared by containers 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09466, 09613, 09651, 09652, 09750; the includer declares the types and externs. */
void opus_ovl_init(OvlR6Obj *o)
{
    Slot80 *s;
    int i;

    op_vram_clear(0x3400, 0x800);
    if (g_OpDebugMode != 0) {
        V6DebugState *hw = &g_OpDebugControls;

        if (hw->h40 & 0x10) {
            s16 saved = hw->h40;

            hw->h40 = 0x10;
            opu_test_data_read(1);
            hw->h40 = saved;
        }
    }
    o->vt50 = g_overlay_header;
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
    o->p0C = (char *)o + 0x21200;
}
