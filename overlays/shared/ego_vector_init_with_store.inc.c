/* One function shared by containers 09196, 09645: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(void *a, void *b, s32 *dst, s32 val)
{
    void *m[2];
    /* DEBT(ORDER): materialize the first argument before writing slot 1 */
    __asm__("" : "=r"(val), "=m"(m[1]) : "0"(val), "r"(a));
    m[1] = b;
    /* DEBT(ORDER): write slot 1 before slot 0 and free a0 for the call */
    __asm__("" : "=r"(val), "=m"(m[0]) : "0"(val), "m"(m[1]) : "$4");
    m[0] = a;
    /* DEBT(ORDER): finish the message before updating the destination */
    __asm__("" : "+r"(val) : "m"(m[0]));
    *dst = val;
    SHARED_S1(m);
}
