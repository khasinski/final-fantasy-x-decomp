/* HDD.IRX - the doubly linked list of cache headers. */
#include "hdd.h"

void apaLinkCache(apa_cache_t *list, apa_cache_t *clink)
{
    apa_cache_t *next = list->next;

    clink->tail = list;
    clink->next = next;
    next->tail = clink;
    list->next = clink;
}

apa_cache_t *apaUnlinkCache(apa_cache_t *clink)
{
    clink->tail->next = clink->next;
    clink->next->tail = clink->tail;
    return clink;
}

/* Not referenced by the module. */
void apaForEachCache(apa_cache_t *list, void (*func)(apa_cache_t *))
{
    apa_cache_t *clink;

    for (clink = list->next; clink != list; clink = clink->next)
        func(clink);
}
