/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float v[4];

    func_01B05610(D_01B00AB0, 0, 0, 0, 0.1000000015f, 0.0f);
    sceVu0ApplyMatrix(v, &D_01B00A30, D_01B00AB0);
    sceVu0CopyVector(&p->pose.position.x, v);
    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    {
        HeapMgr *h = &D_01B007B8;
        g_PppCurrentHeapMgr = h;
    }
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        {
            HeapMgr *h = &D_01B007B8;
            g_PppCurrentHeapMgr = h;
        }
        _pppAllFreePObject(p);
        {
            HeapMgr *h = &D_01B007B8;
            g_PppCurrentHeapMgr = h;
        }
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007B0->parts, 3), 1);
    }
    if (D_01B00AA4 != 0) {
        if (FadeParticleAlpha(p, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
