/* One function shared by containers 09428, 09465, 09579: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(W3Task *t)
{
    int i = t->frame[t->sp].count;
    W3Task *r;
    if (SHARED_S1[i] != 0) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
        r = RcefStartTask(&g_RcefMainCtx, SHARED_S2);
        r->frame[r->sp].count = i;
        t->flags |= 4;
    }
    if (SHARED_S3 != 0) {
        t->flags |= 4;
    }
}
