/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (SHARED_S1 == 0) {
        return 0;
    }
    D_006A3BC4 = 0;
    if (func_00116068() == 0) {
        D_006A3BC4 = 1;
    }
    D_006A3924 = &SHARED_S2;
    func_001AACA0(&D_006A3A70);
    func_001A9EE0(&D_006A3970);
    D_006A3BCC = SHARED_S3;
    if (SHARED_S4(&SHARED_S5) == 0) {
        MsEffectTerminate(SHARED_S6);
        return 1;
    }
    if (SHARED_S5 == 5) {
        func_00294968(SHARED_S7, &SHARED_S8, 0x100);
    }
    SHARED_S9++;
    return 1;
}
