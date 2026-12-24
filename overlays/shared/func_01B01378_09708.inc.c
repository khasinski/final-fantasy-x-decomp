/* One function shared by containers 09708, 09709, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    SHARED_S1(SHARED_S2, SHARED_S3);
    g_PppCurrentHeapMgr = &g_particle_heap_mgr;
    _pppStartPart(p, 0x1000, PARTICLE_PART(g_particle_cfg->parts, 5), 1);
    SetPartPosition(p, 0.0f, 0.0f, 0.0f);
    SetPartAngles(p, 0, 0, 0);
    SetPartScale(p, 0.0599999987f);
    return 1;
}
