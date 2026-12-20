/* One function shared by containers 09474, 09644: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(void)
{
    Ovl09474Work_20f0 *s1 = SHARED_S1;
    P9Camera *s0;

    SHARED_S2(0);
    s0 = SHARED_S3(0);
    s0->useTransform = 1;
    func_002DD128(s0);
    func_002DD318(s0, s0, s1->fEC8);
    {
        u_long128 *dst = &s0->transform.q[3];
        u_long128 *src = &s1->vC60;
        __asm__ volatile("lq $7, 0(%1)\n\tsq $7, 0(%0)" : : "r"(dst), "r"(src) : "$7", "memory");
    }
}
