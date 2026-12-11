/* HDD.IRX - walking the partition list and counting the installable space. */
#include "hdd.h"

apa_cache_t *apaGetNextHeader(apa_cache_t *clink, int *err)
{
    u32 start = clink->header->start;

    apaCacheFree(clink);
    if (clink->header->next != 0
        && (clink = apaCacheGetHeader(clink->device, clink->header->next, 0, err)) != NULL) {
        if (start != clink->header->prev) {
            printf("hdd: warning: Invalid partition information. start != prev\n");
            clink->header->prev = start;
            clink->flags |= APA_CACHE_DIRTY;
            apaCacheFlushAllDirty(clink->device);
        }
        return clink;
    }
    return NULL;
}

static void apaAddFree(u32 *free, u32 size)
{
    if (size > 0x1fffff) {
        *free += size;
        return;
    }
    if ((*free & size) == 0) {
        *free |= size;
        return;
    }
    for (size /= 2; size > 0x3ffff; size /= 2)
        *free |= size;
}

int apaGetFreeSectors(int device, u32 *free, hdd_device_t *deviceinfo)
{
    u32 sectors;
    u32 partMax;
    int rv;
    apa_cache_t *clink;
    apa_header_t *header;

    sectors = 0;
    clink = apaCacheGetHeader(device, 0, 0, &rv);
    *free = 0;
    if (clink != NULL) {
        do {
            header = clink->header;
            if (header->type == 0)
                apaAddFree(free, header->length);
            sectors += header->length;
        } while ((clink = apaGetNextHeader(clink, &rv)) != NULL);
    }
    if (rv == 0) {
        do {
            for (partMax = deviceinfo[device].partitionMaxSize; 0x3ffff < partMax; partMax /= 2) {
                if (sectors % partMax == 0 && sectors + partMax < deviceinfo[device].totalLBA) {
                    apaAddFree(free, partMax);
                    sectors += partMax;
                    break;
                }
            }
        } while (0x3ffff < partMax);
        printf("hdd: total = %08x sectors, installable = %08x sectors.\n", sectors, *free);
    }
    return rv;
}
