/* One function shared by containers 09337, 09412, 09534, 09542, 09567, 09605, 09661: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (SHARED_S1 == 0) {
        return 0;
    }
    D_006A3924 = &SHARED_S2;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = SHARED_S3;
    if (func_0014AA50(0) != 0) {
        SHARED_S4(0x20, 0x1A);
        SHARED_S5(SHARED_S6, SHARED_S7.frame);
        SHARED_S8(&SHARED_S7);
    }
    if (func_0014AA50(1) != 0) {
        SHARED_S9(&SHARED_S7);
        SHARED_S10(SHARED_S11, SHARED_S12);
        MsEffectTerminate(SHARED_S13);
        return 1;
    }
    SHARED_S12 = SHARED_S12 + 1;
    return 1;
}
