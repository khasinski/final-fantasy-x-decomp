/* One function shared by containers 09150, 09247, 09489: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(void *node, void *parent, void *data, void *position, void *rotation, void *scale)
{
    void *m[6];
    m[0] = node;
    m[1] = parent;
    m[2] = data;
    m[3] = position;
    m[4] = rotation;
    m[5] = scale;
    SHARED_S1(m);
}
