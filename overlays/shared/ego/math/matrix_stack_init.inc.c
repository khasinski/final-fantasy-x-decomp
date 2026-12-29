/* One function shared by containers 09196, 09645: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(void *a, void *b, void *c, void *d, void *e, void *f)
{
    void *m[6];
    /* DEBT(REG): form the stack message address in a0 */
    register void **a0_sp __asm__("$4") = m;
    /* DEBT(ORDER): form the stack argument before filling the message */
    __asm__("" : "+r"(a0_sp));
    m[3] = d;
    m[4] = e;
    m[0] = a;
    m[1] = b;
    m[2] = c;
    m[5] = f;
    SHARED_S1(a0_sp);
}
