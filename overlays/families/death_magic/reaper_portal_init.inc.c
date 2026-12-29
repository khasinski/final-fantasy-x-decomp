/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
int reaper_portal_part0_init(Slot80 *slot)
{
    HeapCfg *cfg = particle_data;
    DISC_WORD(PppPdt) *parts = DISC_PTR(DISC_WORD(PppPdt), cfg->parts);
    float s;

    SelectParticleHeap(&g_particle_heap_mgr);
    _pppStartPart(slot, 0x1000, DISC_PTR(PppPdt, parts[0]), 1);
    sceVu0CopyVector(&slot->pose.position.x, g_reaper_anchor_pos);
    {
        float y = slot->pose.position.y + 1.0f;
        float f = g_reaper_scale;
#ifdef FFX_EFFECT_JP
        slot->pose.angles[0] = 0;
        slot->pose.angles[1] = 0;
        slot->pose.angles[2] = 0;
        slot->pose.position.y = y;
        slot->pose.angles[3] = 1;
#else
        /* DEBT(REG): Keep one in $2 to avoid an extra move. */
        register int one __asm__("$2") = 1;
        slot->pose.angles[3] = one;
        slot->pose.angles[0] = 0;
        slot->pose.angles[1] = 0;
        slot->pose.position.y = y;
        slot->pose.angles[2] = 0;
#endif
        s = (float)((double)f * 0.057000000000000005);
    }
    slot->pose.scale[2] = slot->pose.scale[1] = slot->pose.scale[0] = s;
    slot->pose.scale[3] = 1.0f;
    return 1;
}
