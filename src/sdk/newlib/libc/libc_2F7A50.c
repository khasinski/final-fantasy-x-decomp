/* tu_368 0x2f7a50-0x2f8000: newlib _realloc_r and the trailing syscall stubs; split from libc_2F3A70_2F5CB8 because
   _realloc_r needs the default (type-based) aliasing that the Bigint helpers there must not use */
#include "common.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"

#define V7_CHUNKSIZE(p) ((p)->size & ~3)
#define V7_AT(p, off) ((V7MChunk *)((char *)(p) + (off)))
#define V7_MALLOC_COPY(dest, src, nbytes) \
    do { \
        u32 mcsz = (nbytes); \
        if (mcsz <= 9 * sizeof(mcsz)) { \
            u32 *mcsrc = (u32 *)(src); \
            u32 *mcdst = (u32 *)(dest); \
            if (mcsz >= 5 * sizeof(mcsz)) { \
                *mcdst++ = *mcsrc++; \
                *mcdst++ = *mcsrc++; \
                if (mcsz >= 7 * sizeof(mcsz)) { \
                    *mcdst++ = *mcsrc++; \
                    *mcdst++ = *mcsrc++; \
                    if (mcsz >= 9 * sizeof(mcsz)) { \
                        *mcdst++ = *mcsrc++; \
                        *mcdst++ = *mcsrc++; \
                    } \
                } \
            } \
            *mcdst++ = *mcsrc++; \
            *mcdst++ = *mcsrc++; \
            *mcdst = *mcsrc; \
        } else { \
            func_002EEF1C(dest, src, mcsz); \
        } \
    } while (0)

/* _realloc_r (newlib dlmalloc 2.6 rEALLOc) */
void *func_002F7A50(W11Reent *ptr, void *oldmem, int bytes)
{
    u32 nb;
    V7MChunk *oldp;
    u32 oldsize;
    V7MChunk *newp;
    u32 newsize;
    void *newmem;
    V7MChunk *next;
    u32 nextsize;
    V7MChunk *prev;
    u32 prevsize;
    V7MChunk *remainder;
    u32 remainder_size;
    V7MChunk *bck;
    V7MChunk *fwd;

    if (oldmem == 0) {
        return func_002EE630(ptr, bytes);
    }
    func_002EF190(ptr);

    newp = oldp = V7_AT(oldmem, -8);
    newsize = oldsize = V7_CHUNKSIZE(oldp);

    nb = ((u32)bytes + 4 + 15) < (16 + 15) ? 16 : (((u32)bytes + 4 + 15) & ~15);

    if (oldsize < nb) {
        /* Try expanding forward */
        next = V7_AT(oldp, oldsize);
        if (next == V7_TOP || !(V7_AT(next, next->size & ~1)->size & 1)) {
            nextsize = V7_CHUNKSIZE(next);

            /* Forward into top only if a remainder */
            if (next == V7_TOP) {
                if (nextsize + newsize >= nb + 16) {
                    newsize += nextsize;
                    V7_TOP = V7_AT(oldp, nb);
                    V7_TOP->size = (newsize - nb) | 1;
                    oldp->size = (oldp->size & 1) | nb;
                    func_002EF198(ptr);
                    return (char *)oldp + 8;
                }
            } else if (nextsize + newsize >= nb) {
                /* Forward into next chunk */
                V7_UNLINK(next, bck, fwd);
                newsize += nextsize;
                goto split; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        } else {
            next = 0;
            nextsize = 0;
        }

        /* Try shifting backwards. */
        if (!(oldp->size & 1)) {
            prev = V7_AT(oldp, -(int)oldp->prev_size);
            prevsize = V7_CHUNKSIZE(prev);

            /* try forward + backward first to save a later consolidation */
            if (next != 0) {
                /* into top */
                if (next == V7_TOP) {
                    if (nextsize + prevsize + newsize >= nb + 16) {
                        V7_UNLINK(prev, bck, fwd);
                        newp = prev;
                        newsize += prevsize + nextsize;
                        newmem = (char *)newp + 8;
                        V7_MALLOC_COPY(newmem, oldmem, oldsize - 4);
                        V7_TOP = V7_AT(newp, nb);
                        V7_TOP->size = (newsize - nb) | 1;
                        newp->size = (newp->size & 1) | nb;
                        func_002EF198(ptr);
                        return newmem;
                    }
                } else if (nextsize + prevsize + newsize >= nb) {
                    /* into next chunk */
                    V7_UNLINK(next, bck, fwd);
                    V7_UNLINK(prev, bck, fwd);
                    newp = prev;
                    newsize += nextsize + prevsize;
                    newmem = (char *)newp + 8;
                    V7_MALLOC_COPY(newmem, oldmem, oldsize - 4);
                    goto split; /* DEBT(GOTO): preserve ee-gcc CFG */
                }
            }

            /* backward only */
            if (prev != 0 && prevsize + newsize >= nb) {
                V7_UNLINK(prev, bck, fwd);
                newp = prev;
                newsize += prevsize;
                newmem = (char *)newp + 8;
                V7_MALLOC_COPY(newmem, oldmem, oldsize - 4);
                goto split; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }

        /* Must allocate */
        newmem = func_002EE630(ptr, bytes);
        if (newmem == 0) {
            func_002EF198(ptr);
            return 0;
        }

        /* Avoid copy if newp is next chunk after oldp. */
        if ((newp = V7_AT(newmem, -8)) == V7_AT(oldp, oldp->size & ~1)) {
            newsize += V7_CHUNKSIZE(newp);
            newp = oldp;
            goto split; /* DEBT(GOTO): preserve ee-gcc CFG */
        }

        /* Otherwise copy, free, and exit */
        V7_MALLOC_COPY(newmem, oldmem, oldsize - 4);
        func_002ED6D8(ptr, oldmem);
        func_002EF198(ptr);
        return newmem;
    }

split: /* DEBT(GOTO): dlmalloc's own control flow */
    remainder_size = newsize - nb;
    if (remainder_size >= 16) {
        remainder = V7_AT(newp, nb);
        newp->size = (newp->size & 1) | nb;
        remainder->size = remainder_size | 1;
        V7_AT(remainder, remainder_size)->size |= 1;
        func_002ED6D8(ptr, (char *)remainder + 8);
    } else {
        newp->size = (newp->size & 1) | newsize;
        V7_AT(newp, newsize)->size |= 1;
    }
    func_002EF198(ptr);
    return (char *)newp + 8;
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

void func_002F7FC0(void);
INCLUDE_HASM("sdk/newlib/libc/libc_2F3A70_2F5CB8", func_002F7FC0);

void func_002F7FD0(void);
INCLUDE_HASM("sdk/newlib/libc/libc_2F3A70_2F5CB8", func_002F7FD0);

void func_002F7FE0(void);
INCLUDE_HASM("sdk/newlib/libc/libc_2F3A70_2F5CB8", func_002F7FE0);

void RFU003(void);
INCLUDE_HASM("sdk/newlib/libc/libc_2F3A70_2F5CB8", RFU003);
