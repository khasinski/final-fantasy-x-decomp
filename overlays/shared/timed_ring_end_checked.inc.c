/* One function shared by containers 09336, 09337, 09412, 09415, 09416, 09419, 09420, 09521, 09528, 09530, 09531, 09532, 09533, 09534, 09540, 09567, 09571, 09581, 09583: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(TtRing *r)
{
    int i;
    TtEnt *e;
    TtSlot *sl;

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
        SHARED_S1(SHARED_S2);
    }
}
