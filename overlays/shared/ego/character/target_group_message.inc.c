/* One function shared by containers 09150, 09489: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
static __inline__ void SHARED_FN(void *group, void *parent, int selector, void *context, u8 flags)
{
    struct {
        void *group, *parent;
        int selector;
        void *context;
        u8 flags;
    } m;
    m.group = group;
    m.parent = parent;
    m.selector = selector;
    m.context = context;
    m.flags = flags;
    SHARED_S1(&m);
}
