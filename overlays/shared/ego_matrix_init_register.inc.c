/* One function shared by containers 09196, 09645: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(void *a, void *b, void *c, void *d, void *e, void *f)
{
    void *m[6];
    /* DEBT(REG): use a0 for the first word before passing the message address */
    register void *a0_tmp __asm__("$4") = a;
    m[0] = a0_tmp;
    m[4] = e;
    m[1] = b;
    m[2] = c;
    m[3] = d;
    m[5] = f;
    SHARED_S1(m);
}
