/* One function shared by containers 09089, 09250, 09299, 09414, 09541, 09542, 09549, 09580, 09584, 09605, 09660, 09661, 09685, 09702, 09705, 09708, 09709, 09710, 09713: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

    SHARED_S1(SHARED_S2);

    if (r->active == 0) {
        return 0;
    }
    sl = r->slot;
    e = r->entries;
    for (i = 0; i < r->count; i++, sl++, e++) {
        if (sl->enabled != 0) {
            if (e->on_end != 0) {
                e->on_end(e->arg);
            }
            sl->enabled = 0;
            r->active = r->active - 1;
        }
    }
    if (r->active != 0) {
        SHARED_S3(SHARED_S2);
    }
}
