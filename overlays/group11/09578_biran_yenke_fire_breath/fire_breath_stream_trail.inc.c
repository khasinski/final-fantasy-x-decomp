/* One function shared by containers 09459, 09578; the includer declares the types and externs. */
void fire_breath_stream_trail_tick(W3Task *t)
{
    W3Task *r;

    t->frame[t->sp].arg1--;
    if (t->frame[t->sp].arg1 > 0) {
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_smoke_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_ember_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_ember_puff_anime_task);
        r->frame[r->sp].count = (sptr)t;
    } else {
        r = RcefStartTask(&g_RcefMainCtx, fire_breath_target_impact_par_task);
        r->frame[r->sp].count = t->frame[t->sp].count;
        t->flags |= 4;
    }
}
