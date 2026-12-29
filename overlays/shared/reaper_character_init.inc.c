/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    SHARED_S1 = 0;
    if (g_reaper_chr == 0) {
        g_reaper_chr = Ch_Allocate(0x3015);
        ChN_ReadSystemMGRP(0x3015, 1);
        Ch_SetMotionType(g_reaper_chr, 1);
        Ch_SetFieldMode(g_reaper_chr, 1);
        Ch_SetGravMode(g_reaper_chr, 0);
    }
    SHARED_S2[2] = SHARED_S2[1] = SHARED_S2[0] = SHARED_S3;
    SHARED_S2[3] = 1.0f;
    SHARED_S4[0] = 0.0f;
    SHARED_S4[1] = 0.0f;
    SHARED_S4[2] = 0.0f;
    SHARED_S4[3] = 0.0f;
    SHARED_S5(&SHARED_S6, &SHARED_S7, g_reaper_chr);
    return 1;
}
