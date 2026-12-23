/* One function shared by containers 09710, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float m[4][4];

    if (p - SHARED_S1 == 0) {
        lake_build_surface_mtx_bone3(m, D_01B012C8, D_01B007B8, p->pose.scale[0]);
    } else {
        lake_build_surface_mtx_bone3(m, D_01B012C4, D_01B007BC, p->pose.scale[0]);
    }
    sceVu0CopyMatrix(&g_pppWorldMatrix, m);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B00808;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        g_PppCurrentHeapMgr = &D_01B00808;
        _pppAllFreePObject(p);
        g_PppCurrentHeapMgr = &D_01B00808;
        _pppStartPart(p, 0x1000, PARTICLE_PART(D_01B00800->parts, 13), 1);
    }
    return 1;
}
