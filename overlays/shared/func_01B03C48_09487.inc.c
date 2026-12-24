/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float s;

    sceVu0CopyVector(&p->pose.position.x, g_reaper_anchor_pos);
    {
        float y = g_aura_offset_y;
        s = g_reaper_scale * g_aura_scale;
        p->pose.position.y += y;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    }
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &g_particle_heap_mgr;
        g_PppCurrentHeapMgr = h;
    }
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        {
            HeapMgr *h = &g_particle_heap_mgr;
            g_PppCurrentHeapMgr = h;
        }
        _pppAllFreePObject(p);
        {
            HeapMgr *h = &g_particle_heap_mgr;
            g_PppCurrentHeapMgr = h;
        }
        _pppStartPart(p, 0x1000, PARTICLE_PART(particle_data->parts, 2), 1);
    }
    if (g_hits_done != 0) {
        if (FadeParticleAlpha(p, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
