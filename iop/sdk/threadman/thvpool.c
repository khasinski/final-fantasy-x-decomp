/* THREADMAN: variable-length memory pools (thvpool) */
#include "thcommon.h"

#define VA_THPRI 1
#define VA_MEMBTM 0x200

typedef struct {
    u32 attr;
    u32 option;
    int size;
} iop_vpl_param;

typedef struct {
    u32 attr;
    u32 option;
    int size;
    int freeSize;
    int numWaitThreads;
} iop_vpl_info_t;

static void vpl_get_status(struct vpool *vpl, iop_vpl_info_t *info);

int CreateVpl(iop_vpl_param *params)
{
    int state;
    struct vpool *vpl;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (params->attr & ~(VA_THPRI | VA_MEMBTM))
        return KE_ILLEGAL_ATTR;
    if (params->size == 0)
        return KE_ILLEGAL_MEMSIZE;
    CpuSuspendIntr(&state);
    vpl = heap_alloc(TAG_VPL, sizeof(struct vpool));
    if (vpl == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    vpl->heap = CreateHeap(params->size, ((params->attr & VA_MEMBTM) != 0) << 1);
    vpl->size = HeapTotalFreeSize(vpl->heap);
    vpl->event.attr = params->attr;
    vpl->event.option = params->option;
    list_init(&vpl->event.waiters);
    list_insert(&thctx.vpool, &vpl->queue);
    CpuResumeIntr(state);
    return MAKE_HANDLE(vpl);
}

int DeleteVpl(int vplid)
{
    int state;
    struct vpool *vpl;
    struct thread *thread, *next;
    int waiters;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_VPLID;
    }
    for (next = (struct thread *)vpl->event.waiters.next; &next->queue != &vpl->event.waiters;) {
        thread = next;
        next = (struct thread *)next->queue.next;
        thread->saved_regs->v0 = KE_WAIT_DELETE;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        readyq_insert_back(thread);
    }
    waiters = vpl->event.waiter_count;
    DeleteHeap(vpl->heap);
    list_remove(&vpl->queue);
    heap_free(vpl);
    if (waiters != 0) {
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return KE_OK;
}

void *AllocateVpl(int vplid, int size)
{
    int state;
    struct vpool *vpl;
    struct thread *thread, *i;
    void *mem;

    if (QueryIntrContext())
        return (void *)KE_ILLEGAL_CONTEXT;
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8))
        Kprintf("WARNING: AllocateVpl KE_CAN_NOT_WAIT\n");
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL)) {
        CpuResumeIntr(state);
        return (void *)KE_UNKNOWN_VPLID;
    }
    if (size == 0 || vpl->size < size) {
        CpuResumeIntr(state);
        return (void *)KE_ILLEGAL_MEMSIZE;
    }
    mem = AllocHeapMemory(vpl->heap, size);
    if (mem != 0) {
        CpuResumeIntr(state);
        return mem;
    }
    thread = thctx.current_thread;
    thread->status = THS_WAIT;
    thread->wait_type = TSW_VPL;
    thread->wait_object = vpl;
    thctx.run_next = 0;
    vpl->event.waiter_count++;
    if (vpl->event.attr & VA_THPRI) {
        for (i = (struct thread *)vpl->event.waiters.next; &i->queue != &vpl->event.waiters;
             i = (struct thread *)i->queue.next) {
            if (thread->priority < i->priority)
                break;
        }
        list_insert(&i->queue, &thread->queue);
    } else {
        list_insert(&vpl->event.waiters, &thread->queue);
    }
    /* the requested size travels in the saved v0 until FreeVpl can satisfy it */
    return (void *)thread_leave(size, 0, state, 0);
}

void *pAllocateVpl(int vplid, int size)
{
    int state;
    struct vpool *vpl;
    void *mem;

    if (QueryIntrContext())
        return (void *)KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL)) {
        CpuResumeIntr(state);
        return (void *)KE_UNKNOWN_VPLID;
    }
    if (size == 0 || vpl->size < size) {
        CpuResumeIntr(state);
        return (void *)KE_ILLEGAL_MEMSIZE;
    }
    mem = AllocHeapMemory(vpl->heap, size);
    if (mem != 0) {
        CpuResumeIntr(state);
        return mem;
    }
    CpuResumeIntr(state);
    return (void *)KE_NO_MEMORY;
}

void *ipAllocateVpl(int vplid, int size)
{
    struct vpool *vpl;
    void *mem;

    if (!QueryIntrContext())
        return (void *)KE_ILLEGAL_CONTEXT;
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL))
        return (void *)KE_UNKNOWN_VPLID;
    mem = AllocHeapMemory(vpl->heap, size);
    if (mem != 0)
        return mem;
    return (void *)KE_NO_MEMORY;
}

int FreeVpl(int vplid, void *memory)
{
    int state;
    struct vpool *vpl;
    struct thread *thread;
    void *mem;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_FPLID; /* sic */
    }
    if (FreeHeapMemory(vpl->heap, memory) < 0) {
        CpuResumeIntr(state);
        return -1;
    }
    if (vpl->event.waiter_count > 0) {
        /* retry the request of the first waiter (its size is in the saved v0) */
        thread = (struct thread *)vpl->event.waiters.next;
        mem = AllocHeapMemory(vpl->heap, thread->saved_regs->v0);
        if (mem != 0) {
            vpl->event.waiter_count--;
            list_remove(&thread->queue);
            thread->status = THS_READY;
            thread->saved_regs->v0 = (u32)mem;
            return thread_start(thread, state);
        }
    }
    CpuResumeIntr(state);
    return KE_OK;
}

static void vpl_get_status(struct vpool *vpl, iop_vpl_info_t *info)
{
    info->attr = vpl->event.attr;
    info->option = vpl->event.option;
    info->size = vpl->size;
    info->freeSize = HeapTotalFreeSize(vpl->heap);
    info->numWaitThreads = vpl->event.waiter_count;
}

int ReferVplStatus(int vplid, iop_vpl_info_t *info)
{
    int state;
    struct vpool *vpl;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_VPLID;
    }
    vpl_get_status(vpl, info);
    CpuResumeIntr(state);
    return KE_OK;
}

int iReferVplStatus(int vplid, iop_vpl_info_t *info)
{
    struct vpool *vpl;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    vpl = HANDLE_PTR(vplid);
    if (!HANDLE_VERIFY(vplid, vpl, TAG_VPL))
        return KE_UNKNOWN_VPLID;
    vpl_get_status(vpl, info);
    return KE_OK;
}
