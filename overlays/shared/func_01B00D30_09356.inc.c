/* One function shared by containers 09356, 09554: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(W3Task *t)
{
    int tgt = D_00313CB0.targets[0];
    int hnd;
    float ang;
    float p[4];
    float m[16];

    hnd = rcefGetChrElemNo(tgt, 6);
    if (SHARED_S1 < 20) {
        ang = func_001A3620(2, 0.0f, 3.1415927f, (float)SHARED_S1 / 20.0f);
    } else {
        ang = 3.1415927f;
    }
    p[0] = 0;
    p[1] = func_001A31D0(tgt);
    p[2] = ang;
    func_001A3C50(tgt, hnd, SHARED_S2, p);
    VEC3_ADD(SHARED_S2 + 48, SHARED_S2 + 48, SHARED_S3);
    VEC3_ADD(SHARED_S3, SHARED_S3, SHARED_S4);
    VEC3_ADD(SHARED_S4, SHARED_S4, SHARED_S5);
    func_001A3A40(tgt, (float *)SHARED_S2, 0);
    SHARED_S1++;
    if (SHARED_S1 >= 21) {
        int caster = D_00313CB0.caster;
        int ki;
        float k;

        func_001A3800(tgt, 28);
        SHARED_S3[1] -= SHARED_S6[1] * 4.0f;
        SHARED_S1 = 0;
        func_001A3848(2, 64, 30);
        func_001A2E80(caster, 0, m);
        k = -100.0f;
        __asm__("" : : "f"(k)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        __asm__("" : : "f"(k)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        VEC3_SCALEF(SHARED_S4, m + 8, k, ki);
        SHARED_S5[0] = SHARED_S5[1] = SHARED_S5[2] = SHARED_S5[3] = 0;
        func_001A4310(1);
        func_001A1D08(t, SHARED_S7);
    }
}
