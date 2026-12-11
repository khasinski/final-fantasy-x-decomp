/* HDD.IRX - the partition header cache. */
#include "hdd.h"

static apa_cache_t *cacheBuf;
static u32 cacheSize;

static int apaCacheTransfer(apa_cache_t *clink, int write)
{
    static int rv = 0;

    if (write)
        rv = apaWriteHeader(clink->device, clink->header, clink->sector);
    else
        rv = apaReadHeader(clink->device, clink->header, clink->sector);
    /* DEBT(FAKE): the message is in the module, the code that printed it is not. */
    if (0)
        printf("hdd: error: disk err %d on device %d, sector %d\n", rv, clink->device, clink->sector);
    clink->flags &= ~APA_CACHE_DIRTY;
    return rv;
}

void apaCacheFlushDirty(apa_cache_t *clink)
{
    if (clink->flags & APA_CACHE_DIRTY)
        apaCacheTransfer(clink, 1);
}

void apaCacheFlushAllDirty(int device)
{
    u32 i;

    for (i = 1; i < cacheSize + 1; i++) {
        if ((cacheBuf[i].flags & APA_CACHE_DIRTY) && cacheBuf[i].device == device)
            apaJournalWrite(&cacheBuf[i]);
    }
    apaJournalFlush(device);
    for (i = 1; i < cacheSize + 1; i++) {
        if ((cacheBuf[i].flags & APA_CACHE_DIRTY) && cacheBuf[i].device == device)
            apaCacheTransfer(&cacheBuf[i], 1);
    }
    apaJournalReset(device);
}

static inline apa_cache_t *apaCacheFind(int device, u32 sector)
{
    u32 i;

    for (i = 1; i < cacheSize + 1; i++) {
        if (cacheBuf[i].sector == sector && cacheBuf[i].device == device)
            return &cacheBuf[i];
    }
    return NULL;
}

static inline apa_cache_t *apaCacheGetFree(int device, u32 sector)
{
    apa_cache_t *clink;

    if (cacheBuf->tail == cacheBuf && cacheBuf->next == cacheBuf) {
        printf("hdd: error: free buffer empty\n");
        return NULL;
    }
    clink = cacheBuf->next;
    if (clink->flags & APA_CACHE_DIRTY)
        printf("hdd: error: dirty buffer allocated\n");
    clink->flags = 0;
    clink->nused = 1;
    clink->device = device;
    clink->sector = sector;
    return apaUnlinkCache(clink);
}

apa_cache_t *apaCacheGetHeader(int device, u32 sector, int mode, int *err)
{
    apa_cache_t *clink;

    *err = 0;
    if ((clink = apaCacheFind(device, sector)) != NULL) {
        if (clink->nused == 0)
            clink = apaUnlinkCache(clink);
        clink->nused++;
    } else if ((clink = apaCacheGetFree(device, sector)) == NULL) {
        *err = -ENOMEM;
    } else {
        if (mode != 0)
            return clink;
        if ((*err = apaCacheTransfer(clink, 0)) < 0) {
            clink->nused = 0;
            clink->device = -1;
            apaLinkCache(cacheBuf, clink);
            clink = NULL;
        }
    }
    return clink;
}

void apaCacheFree(apa_cache_t *clink)
{
    if (clink == NULL) {
        printf("hdd: error: null buffer returned\n");
        return;
    }
    if (clink->nused == 0) {
        printf("hdd: error: unused cache returned\n");
        return;
    }
    if (clink->flags & APA_CACHE_DIRTY)
        printf("hdd: error: dirty buffer returned\n");
    clink->nused--;
    if (clink->nused == 0)
        apaLinkCache(cacheBuf->tail, clink);
}

apa_cache_t *apaCacheAlloc(void)
{
    return apaCacheGetFree(-1, -1);
}

int apaCacheInit(u32 size)
{
    apa_header_t *header;
    u32 i;

    cacheSize = size;
    if ((header = apaAllocMem(size * sizeof(apa_header_t))) == NULL
        || (cacheBuf = apaAllocMem((size + 1) * sizeof(apa_cache_t))) == NULL)
        return -ENOMEM;
    memset(cacheBuf, 0, (size + 1) * sizeof(apa_cache_t));
    cacheBuf->next = cacheBuf;
    cacheBuf->tail = cacheBuf;
    for (i = 1; i < size + 1; i++) {
        cacheBuf[i].header = header++;
        cacheBuf[i].device = -1;
        apaLinkCache(cacheBuf->tail, &cacheBuf[i]);
    }
    return 0;
}
