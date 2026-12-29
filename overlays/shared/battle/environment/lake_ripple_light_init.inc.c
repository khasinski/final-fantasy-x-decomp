/* One function shared by containers 09708, 09709, 09710: the includer defines SHARED_INIT_MESSAGE and declares the types and externs. */
int lake_ripple_light_init(Slot80 *slot)
{
    effect_debug_log(SHARED_INIT_MESSAGE, g_effect_frame);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(slot, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    SetPartPosition(slot, 0.0f, 0.0f, 0.0f);
    SetPartAngles(slot, 0, 0, 0);
    SetPartScale(slot, 0.0599999987f);
    return 1;
}
