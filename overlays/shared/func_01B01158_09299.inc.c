/* One function shared by containers 09299, 09702: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (SHARED_S1 == 0) return 0;
    g_PppCurrentHeapMgr = &SHARED_S2;
    MsCopyScreenMatrix(g_pppScreenMatrix);
    MsCopyCameraMatrix(g_pppCameraMatrix);
    g_pppPacketPtr = (int)SHARED_S3;
    if (AtelGetEffectFlag(0) != 0) {
        SHARED_S4(&SHARED_S5);
    }
    if (AtelGetEffectFlag(1) != 0) {
        SHARED_S6(&SHARED_S5);
        SHARED_S7(SHARED_S8, SHARED_S9);
        MsEffectTerminate(SHARED_S10);
        return 1;
    }
    SHARED_S9 = SHARED_S9 + 1;
    return 1;
}
