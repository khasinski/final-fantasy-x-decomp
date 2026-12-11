/* THREADMAN: fixed-length memory pools (thfpool) */
#include "thcommon.h"

#define FA_THPRI 1
#define FA_MEMBTM 0x200

typedef struct {
    u32 attr;
    u32 option;
    int block_size;
    int blocks;
} iop_fpl_param;

typedef struct {
    u32 attr;
    u32 option;
    int blockSize;
    int numBlocks;
    int freeBlocks;
    int numWaitThreads;
} iop_fpl_info_t;

static void fpl_get_status(struct fpool *fpl, iop_fpl_info_t *info);
static void fpl_free(struct fpool *fpl, struct fpl_block *block);
static struct fpl_block *fpl_alloc(struct fpool *fpl);

int CreateFpl(iop_fpl_param *params)
{
    int state;
    struct fpool *fpl;
    char *mem;
    int block_size;
    int i;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (params->attr & ~(FA_THPRI | FA_MEMBTM))
        return KE_ILLEGAL_ATTR;
    if (params->block_size == 0)
        return KE_ILLEGAL_MEMSIZE;
    if (params->blocks == 0)
        return KE_ILLEGAL_MEMSIZE;
    block_size = ((params->block_size + 3) >> 2) << 2;
    CpuSuspendIntr(&state);
    mem = AllocSysMemory((params->attr >> 9) & 1, params->blocks * block_size, 0);
    if (mem == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    fpl = heap_alloc(TAG_FPL, sizeof(struct fpool));
    if (fpl == 0) {
        FreeSysMemory(mem);
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    fpl->memory = mem;
    fpl->block_size = params->block_size;
    fpl->blocks = params->blocks;
    fpl->mem_size = params->blocks * block_size;
    fpl->event.attr = params->attr;
    fpl->event.option = params->option;
    list_init(&fpl->event.waiters);
    list_insert(&thctx.fpool, &fpl->queue);
    fpl->free = 0;
    for (i = 0; i < params->blocks; i++) {
        fpl_free(fpl, (struct fpl_block *)mem);
        mem += block_size;
    }
    CpuResumeIntr(state);
    return MAKE_HANDLE(fpl);
}

int DeleteFpl(int fplid)
{
    int state;
    struct fpool *fpl;
    struct thread *thread, *next;
    int waiters;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_FPLID;
    }
    for (next = (struct thread *)fpl->event.waiters.next; &next->queue != &fpl->event.waiters;) {
        thread = next;
        next = (struct thread *)next->queue.next;
        thread->saved_regs->v0 = KE_WAIT_DELETE;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        readyq_insert_back(thread);
    }
    waiters = fpl->event.waiter_count;
    FreeSysMemory(fpl->memory);
    list_remove(&fpl->queue);
    heap_free(fpl);
    if (waiters != 0) {
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return KE_OK;
}

void *AllocateFpl(int fplid)
{
    int state;
    struct fpool *fpl;
    struct thread *thread, *i;
    void *mem;

    if (QueryIntrContext())
        return (void *)KE_ILLEGAL_CONTEXT;
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8))
        Kprintf("WARNING: AllocateFpl KE_CAN_NOT_WAIT\n");
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL)) {
        CpuResumeIntr(state);
        return (void *)KE_UNKNOWN_FPLID;
    }
    if (fpl->free != 0) {
        mem = fpl_alloc(fpl);
        CpuResumeIntr(state);
        return mem;
    }
    thread = thctx.current_thread;
    thread->status = THS_WAIT;
    thread->wait_type = TSW_FPL;
    thread->wait_object = fpl;
    thctx.run_next = 0;
    fpl->event.waiter_count++;
    if (fpl->event.attr & FA_THPRI) {
        for (i = (struct thread *)fpl->event.waiters.next; &i->queue != &fpl->event.waiters;
             i = (struct thread *)i->queue.next) {
            if (thread->priority < i->priority)
                break;
        }
        list_insert(&i->queue, &thread->queue);
    } else {
        list_insert(&fpl->event.waiters, &thread->queue);
    }
    return (void *)thread_leave(0, 0, state, 0);
}

void *pAllocateFpl(int fplid)
{
    int state;
    struct fpool *fpl;
    void *mem;

    if (QueryIntrContext())
        return (void *)KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL)) {
        CpuResumeIntr(state);
        return (void *)KE_UNKNOWN_FPLID;
    }
    if (fpl->free != 0) {
        mem = fpl_alloc(fpl);
        CpuResumeIntr(state);
        return mem;
    }
    CpuResumeIntr(state);
    return (void *)KE_NO_MEMORY;
}

void *ipAllocateFpl(int fplid)
{
    struct fpool *fpl;

    if (!QueryIntrContext())
        return (void *)KE_ILLEGAL_CONTEXT;
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL))
        return (void *)KE_UNKNOWN_FPLID;
    if (fpl->free == 0)
        return (void *)KE_NO_MEMORY;
    return fpl_alloc(fpl);
}

int FreeFpl(int fplid, void *memory)
{
    int state;
    struct fpool *fpl;
    struct thread *thread;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_FPLID;
    }
    if ((char *)memory < (char *)fpl->memory || (char *)memory >= (char *)fpl->memory + fpl->mem_size) {
        CpuResumeIntr(state);
        return KE_ILLEGAL_MEMBLOCK;
    }
    if (fpl->event.waiter_count > 0) {
        /* hand the block to the first waiter */
        thread = (struct thread *)fpl->event.waiters.next;
        fpl->event.waiter_count--;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        thread->saved_regs->v0 = (u32)memory;
        return thread_start(thread, state);
    }
    fpl_free(fpl, memory);
    CpuResumeIntr(state);
    return KE_OK;
}

static void fpl_get_status(struct fpool *fpl, iop_fpl_info_t *info)
{
    info->attr = fpl->event.attr;
    info->option = fpl->event.option;
    info->blockSize = fpl->block_size;
    info->numBlocks = fpl->blocks;
    info->freeBlocks = fpl->free_blocks;
    info->numWaitThreads = fpl->event.waiter_count;
}

int ReferFplStatus(int fplid, iop_fpl_info_t *info)
{
    int state;
    struct fpool *fpl;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_FPLID;
    }
    fpl_get_status(fpl, info);
    CpuResumeIntr(state);
    return KE_OK;
}

int iReferFplStatus(int fplid, iop_fpl_info_t *info)
{
    struct fpool *fpl;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    fpl = HANDLE_PTR(fplid);
    if (!HANDLE_VERIFY(fplid, fpl, TAG_FPL))
        return KE_UNKNOWN_FPLID;
    fpl_get_status(fpl, info);
    return KE_OK;
}

/* put a block at the end of the circular free list */
static void fpl_free(struct fpool *fpl, struct fpl_block *block)
{
    struct fpl_block *last;

    last = fpl->free;
    fpl->free_blocks++;
    if (last == 0) {
        fpl->free = block;
        block->next = block;
        return;
    }
    block->next = last->next;
    last->next = block;
    fpl->free = block;
}

/* take the oldest block of the free list */
static struct fpl_block *fpl_alloc(struct fpool *fpl)
{
    struct fpl_block *last, *block;

    if (fpl->free == 0)
        return 0;
    fpl->free_blocks--;
    last = fpl->free;
    block = last->next;
    if (last == block)
        last = 0;
    else
        last->next = block->next;
    fpl->free = last;
    return block;
}
