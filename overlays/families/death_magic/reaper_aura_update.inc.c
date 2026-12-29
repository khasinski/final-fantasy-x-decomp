/* One function shared by containers 09487, 09730; the includer declares the types and externs. */
int reaper_aura_part2_update(Slot80 *slot)
{
    float s;

    sceVu0CopyVector(&slot->pose.position.x, g_reaper_anchor_pos);
    {
        float y = g_aura_offset_y;
        s = g_reaper_scale * g_aura_scale;
        slot->pose.position.y += y;
        slot->pose.scale[2] = slot->pose.scale[1] = slot->pose.scale[0] = s;
        slot->pose.scale[3] = 1.0f;
    }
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
        _pppStartPart(slot, 0x1000, PARTICLE_PART(particle_data->parts, 2), 1);
    }
    if (g_hits_done != 0) {
        if (FadeParticleAlpha(slot, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
