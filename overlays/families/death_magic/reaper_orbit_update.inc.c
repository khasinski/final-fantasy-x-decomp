/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
int reaper_orbit_part3_update(Slot80 *slot)
{
    float v[4];

    func_01B05610(g_reaper_part3_local_pos, 0, 0, 0, 0.1000000015f, 0.0f);
    sceVu0ApplyMatrix(v, &g_reaper_anchor_mtx, g_reaper_part3_local_pos);
    sceVu0CopyVector(&slot->pose.position.x, v);
    pppSetMatrix(slot);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &g_particle_heap_mgr;
        g_PppCurrentHeapMgr = h;
    }
    if (_pppRunPart(slot, PARTICLE_STEP_CALLBACKS) != 0) {
        {
            HeapMgr *h = &g_particle_heap_mgr;
            g_PppCurrentHeapMgr = h;
        }
        _pppAllFreePObject(slot);
        {
            HeapMgr *h = &g_particle_heap_mgr;
            g_PppCurrentHeapMgr = h;
        }
        _pppStartPart(slot, 0x1000, PARTICLE_PART(particle_data->parts, 3), 1);
    }
    if (g_hits_done != 0) {
        if (FadeParticleAlpha(slot, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
