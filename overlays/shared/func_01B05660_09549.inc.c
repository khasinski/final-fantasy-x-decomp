/* One function shared by containers 09549, 09549: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    g_PppCurrentHeapMgr = &D_01B004C0;
    BindParticleResources(&D_01B004C0, D_01B004BC);
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    SHARED_S1.pose.position.x = SHARED_S2[0];
    SHARED_S1.pose.position.y = SHARED_S2[1];
    SHARED_S1.pose.position.z = SHARED_S2[2];
    func_002675B0(&SHARED_S1);
    sceVu0MulMatrix(&g_pppWorldViewMatrix, &g_pppCameraMatrix, &g_pppWorldMatrix);
    sceVu0MulMatrix(&g_pppWorldScreenMatrix, &g_pppScreenMatrix, &g_pppWorldViewMatrix);
    g_PppCurrentHeapMgr = &D_01B004C0;
    func_00267FA0(&SHARED_S1, PARTICLE_STEP_CALLBACKS);
    return 1;
}
