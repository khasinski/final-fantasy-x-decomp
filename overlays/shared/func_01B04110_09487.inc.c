/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (!SHARED_S1) {
        return 1;
    }
    if (Sg_GetCurExecFrames()) {
        SHARED_S2 -= 1.0f / SHARED_S3;
    }
    SHARED_S2 = (SHARED_S2 < 0.0f) ? 0.0f : ((SHARED_S2 > 1.0f) ? 1.0f : SHARED_S2);
    {
        void *p = D_01B00658;
        float v = SHARED_S2;
        __asm__("" :  :  : "memory"); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
        Ch_SetTransparent(p, v, 0);
    }
    SHARED_S4(SHARED_S2);
    if (SHARED_S2 == 0.0f) {
        SHARED_S5 = 1;
        return 0;
    }
    return 1;
}
