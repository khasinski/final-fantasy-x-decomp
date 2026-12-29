/* One function shared by containers 09428, 09465, 09579; the includer declares the types and externs. */
void aqua_breath_target_hit_wait_seq(W3Task *t)
{
    int i = t->frame[t->sp].count;
    W3Task *r;
    if (g_target_hit_flags[i] != 0) {
        rcefSetDamage(g_RcefMainCtx.targets[i], 0);
        r = RcefStartTask(&g_RcefMainCtx, aqua_breath_target_splash_seq);
        r->frame[r->sp].count = i;
        t->flags |= 4;
    }
    if (g_cast_done != 0) {
        t->flags |= 4;
    }
}
