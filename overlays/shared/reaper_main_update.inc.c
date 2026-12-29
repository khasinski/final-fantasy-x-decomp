/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (SHARED_S1 == 0) {
        return 0;
    }
    g_pppUpdatePaused = 0;
    if (Sg_GetCurExecFrames() == 0) {
        g_pppUpdatePaused = 1;
    }
    g_PppCurrentHeapMgr = &SHARED_S2;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = SHARED_S3;
    if (SHARED_S4(&SHARED_S5) == 0) {
        MsEffectTerminate(SHARED_S6);
        return 1;
    }
    if (SHARED_S5 == 5) {
        op_oef2_se_3d_on(SHARED_S7, SHARED_S8, 0x100);
    }
    SHARED_S9++;
    return 1;
}
