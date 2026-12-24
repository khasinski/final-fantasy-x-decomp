/* One function shared by containers 09459, 09578: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(W3Task *t)
{
    W3Task *r;

    t->frame[t->sp].arg1--;
    if (t->frame[t->sp].arg1 > 0) {
        r = RcefStartTask(&g_RcefMainCtx, SHARED_S1);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&g_RcefMainCtx, SHARED_S2);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&g_RcefMainCtx, SHARED_S2);
        r->frame[r->sp].count = (sptr)t;
    } else {
        r = RcefStartTask(&g_RcefMainCtx, SHARED_S3);
        r->frame[r->sp].count = t->frame[t->sp].count;
        t->flags |= 4;
    }
}
