/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float s;

    sceVu0CopyVector(&p->pose.position.x, D_01B00A00);
    {
        float y = D_01B0075C;
        s = D_01B00748 * D_01B00758;
        p->pose.position.y += y;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    }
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
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B007B0->parts, 2), 1);
    }
    if (D_01B00AA4 != 0) {
        if (FadeParticleAlpha(p, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
