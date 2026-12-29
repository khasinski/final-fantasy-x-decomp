/* One function shared by containers 09150, 09247: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(void *node, void *parent, void *transform, void *resource, void *data, int index)
{
    Word_09150 m[6];
    m[0].p = node;
    m[1].p = parent;
    m[2].p = transform;
    m[3].p = resource;
    m[4].p = data;
    m[5].i = index;
    SHARED_S1(m);
}
