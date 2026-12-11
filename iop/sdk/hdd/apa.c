/* HDD.IRX - deleting partitions: empty headers and merging of free neighbours. */
#include "hdd.h"

apa_cache_t *apaFillHeader(int device, u32 start, u32 next, u32 prev, u32 length)
{
    apa_cache_t *clink;
    int rv;

    if ((clink = apaCacheGetHeader(device, start, 1, &rv)) == NULL)
        return NULL;
    memset(clink->header, 0, sizeof(apa_header_t));
    clink->header->magic = APA_MAGIC;
    clink->header->start = start;
    clink->header->next = next;
    clink->header->prev = prev;
    clink->header->length = length;
    strcpy(clink->header->id.str, "__empty");
    apaGetTime(&clink->header->created.t);
    clink->flags |= APA_CACHE_DIRTY;
    return clink;
}

void apaMakeEmpty(apa_cache_t *clink)
{
    u32 start = clink->header->start;
    u32 next = clink->header->next;
    u32 prev = clink->header->prev;
    u32 length = clink->header->length;

    memset(clink->header, 0, sizeof(apa_header_t));
    clink->header->magic = APA_MAGIC;
    clink->header->start = start;
    clink->header->next = next;
    clink->header->prev = prev;
    clink->header->length = length;
    apaGetTime(&clink->header->created.t);
    strcpy(clink->header->id.str, "__empty");
    clink->flags |= APA_CACHE_DIRTY;
}

static apa_cache_t *apaDeleteFixPrev(apa_cache_t *clink, int *err)
{
    apa_cache_t *clink2;
    int device = clink->device;
    u32 length = clink->header->length;
    u32 saved_next = clink->header->next;
    u32 saved_length = length;
    u32 start;
    u32 tmp;

    while (clink->header->start != 0) {
        if ((clink2 = apaCacheGetHeader(device, clink->header->prev, 0, err)) == NULL) {
            apaCacheFree(clink);
            return NULL;
        }
        tmp = clink2->header->length + length;
        if (clink2->header->type != 0 || clink2->header->start % tmp != 0 || ((tmp - 1) & tmp) != 0) {
            apaCacheFree(clink2);
            break;
        }
        length = tmp;
        apaCacheFree(clink);
        clink = clink2;
    }
    if (length != saved_length) {
        if ((clink2 = apaCacheGetHeader(device, saved_next, 0, err)) == NULL) {
            apaCacheFree(clink);
            return NULL;
        }
        clink->header->length = length;
        clink->header->next = clink->header->start + length;
        /* DEBT(ORDER): the temporaries make gcc load the source before the destination header. */
        start = clink->header->start;
        clink2->header->prev = start;
        clink2->flags |= APA_CACHE_DIRTY;
        clink->flags |= APA_CACHE_DIRTY;
        apaCacheFlushAllDirty(device);
        apaCacheFree(clink2);
    }
    return clink;
}

static apa_cache_t *apaDeleteFixNext(apa_cache_t *clink, int *err)
{
    apa_cache_t *clink2;
    apa_header_t *header;
    int device = clink->device;
    u32 length = clink->header->length;
    u32 next = clink->header->next;
    u32 saved_length = length;
    u32 start;
    u32 tmp;

    while (next != 0) {
        if ((clink2 = apaCacheGetHeader(device, next, 0, err)) == NULL) {
            apaCacheFree(clink);
            return NULL;
        }
        header = clink2->header;
        tmp = header->length + length;
        if (header->type != 0 || clink->header->start % tmp != 0 || ((tmp - 1) & tmp) != 0) {
            apaCacheFree(clink2);
            break;
        }
        length = tmp;
        next = header->next;
        apaCacheFree(clink2);
    }
    if (length != saved_length) {
        if ((clink2 = apaCacheGetHeader(device, next, 0, err)) == NULL) {
            apaCacheFree(clink);
            return NULL;
        }
        clink->header->length = length;
        clink->header->next = next;
        apaMakeEmpty(clink);
        start = clink->header->start;
        clink2->header->prev = start;
        clink2->flags |= APA_CACHE_DIRTY;
        apaCacheFlushAllDirty(device);
        apaCacheFree(clink2);
    }
    return clink;
}

int apaDelete(apa_cache_t *clink)
{
    int rv = 0;
    apa_cache_t *clink_mbr;
    int device = clink->device;
    u32 start;
    u32 length;
    u32 tmp;
    int i;

    if (clink->header->start == 0) {
        apaCacheFree(clink);
        return -EACCES;
    }
    start = clink->header->start;
    if (clink->header->next == 0) {
        if ((clink_mbr = apaCacheGetHeader(device, 0, 0, &rv)) == NULL) {
            apaCacheFree(clink);
            return rv;
        }
        do {
            apaCacheFree(clink);
            if ((clink = apaCacheGetHeader(device, clink->header->prev, 0, &rv)) == NULL)
                return rv;
            clink->header->next = 0;
            clink->flags |= APA_CACHE_DIRTY;
            tmp = clink->header->start;
            clink_mbr->header->prev = tmp;
            clink_mbr->flags |= APA_CACHE_DIRTY;
            apaCacheFlushAllDirty(device);
        } while (clink->header->type == 0);
        apaCacheFree(clink_mbr);
    } else {
        length = clink->header->length;
        for (i = 0; i < 2; i++) {
            if ((clink = apaDeleteFixPrev(clink, &rv)) == NULL)
                return rv;
            if ((clink = apaDeleteFixNext(clink, &rv)) == NULL)
                return rv;
        }
        if (start == clink->header->start && length == clink->header->length) {
            apaMakeEmpty(clink);
            apaCacheFlushAllDirty(device);
        }
    }
    apaCacheFree(clink);
    return rv;
}
