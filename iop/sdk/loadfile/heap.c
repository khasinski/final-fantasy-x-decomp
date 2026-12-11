#include "loadfile.h"

/* K&R style first-fit allocator over one AllocSysMemory block; sizes are in 8-byte units. */
typedef struct Header {
    struct Header *next;
    int size;
} Header;

typedef struct {
    Header *ptr;
    Header *next;
    int size;
} HeapDebug;

static Header *heap_freep = NULL;

/* state of the last heap_free(), never read */
Header *heap_last_freep;
HeapDebug heap_last_prev;
HeapDebug heap_last_block;

void *heap_create(int unused, u32 size)
{
    Header *end;

    while (size & 7)
        size--;
    CpuDisableIntr();
    heap_freep = AllocSysMemory(1, size, NULL);
    CpuEnableIntr();
    if (heap_freep == NULL) {
        printf("memory allocation failed.\n");
        return heap_freep;
    }
    end = (Header *)((u8 *)heap_freep + size) - 1;
    end->next = heap_freep;
    end->size = 0;
    heap_freep->next = end;
    heap_freep->size = (size + 7) / 8 - 1;
    return heap_freep;
}

void *heap_alloc(u32 size)
{
    Header *p, *prev;
    int nunits;

    if (size == 0)
        return NULL;
    while (size & 7)
        size++;
    nunits = (size + 7) / 8 + 1;
    prev = heap_freep;
    for (p = prev->next;; prev = p, p = p->next) {
        if (p->size >= nunits) {
            if (p->size == nunits) {
                prev->next = p->next;
            } else {
                p->size -= nunits;
                p += p->size;
                p->size = nunits;
            }
            heap_freep = prev;
            return p + 1;
        }
        if (p == heap_freep)
            return NULL;
    }
}

void heap_free(void *ptr)
{
    Header *bp, *p;

    bp = (Header *)ptr - 1;
    for (p = heap_freep; !(bp > p && bp < p->next); p = p->next) {
        if (p >= p->next && (bp > p || bp < p->next))
            break;
    }
    heap_last_block.ptr = bp;
    heap_last_block.size = bp->size;
    heap_last_block.next = bp->next;
    heap_last_prev.ptr = p;
    heap_last_prev.size = p->size;
    heap_last_prev.next = p->next;
    heap_last_freep = heap_freep;
    if (bp + bp->size == p->next && p->next->size != 0) {
        bp->size += p->next->size;
        bp->next = p->next->next;
    } else {
        bp->next = p->next;
    }
    if (p + p->size == bp) {
        p->size += bp->size;
        p->next = bp->next;
    } else {
        p->next = bp;
    }
    heap_freep = p;
}
