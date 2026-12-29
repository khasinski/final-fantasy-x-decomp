/* One function shared by containers 09415, 09532: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (SHARED_S1 == 0) {
        return 0;
    }
    g_PppCurrentHeapMgr = &SHARED_S2;
    MsCopyScreenMatrix(&g_pppScreenMatrix);
    MsCopyCameraMatrix(&g_pppCameraMatrix);
    g_pppPacketPtr = SHARED_S3;
    SHARED_S4 = SHARED_S5;
    if (AtelGetEffectFlag(0) != 0) {
        SHARED_S6(0x20, 0x1A);
        SHARED_S7(SHARED_S8, SHARED_S9);
        SHARED_S10(&SHARED_S9);
    }
    if (AtelGetEffectFlag(1) != 0) {
        SHARED_S11(&SHARED_S9);
        SHARED_S12(SHARED_S13);
        MsEffectTerminate(SHARED_S14);
        return 1;
    }
    SHARED_S15++;
    return 1;
}
