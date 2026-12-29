/* One function shared by containers 09089, 09250, 09299, 09336, 09337, 09412, 09414, 09415, 09416, 09419, 09420, 09521, 09528, 09530, 09531, 09532, 09533, 09534, 09540, 09541, 09542, 09549, 09567, 09571, 09580, 09581, 09583, 09584, 09605, 09660, 09661, 09685, 09702, 09705, 09708, 09709, 09710, 09713: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(TtRing *r, TtEnt *tbl, int n)
{
    int i;

    SHARED_S1(SHARED_S2);
    if (n > 32) {
        SHARED_S3(SHARED_S2);
    }
    memset(r, 0, sizeof(*r));
    r->entries = tbl;
    r->count = n;
    r->active = n;
    for (i = 0; i < n; i++) {
        r->slot[i].enabled = 1;
    }
}
