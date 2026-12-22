    pppSetMatrix(p);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B007E8;
    if (_pppRunPart(p, PARTICLE_STEP_CALLBACKS) != 0) {
        return 0;
    }
    return AtelGetEffectFlag(1) == 0;
