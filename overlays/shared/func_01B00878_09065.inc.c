/* One function shared by containers 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09466, 09613, 09651, 09652, 09750: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(OvlR6Obj *o)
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
    s = SHARED_S1;
    for (i = 0; i < 64; i++) {
        memset(s, 0, sizeof(Slot80));
        s->slotIndex = i;
        s++;
        SHARED_S2[i] = 0;
    }
    for (i = 63; i >= 0; i--) {
        SHARED_S3[i] = 0;
    }
    memset(&SHARED_S4, 0, sizeof(HeapMgr));
    o->p0C = (char *)o + 0x21200;
}
