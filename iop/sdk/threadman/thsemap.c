/* THREADMAN: semaphores (thsemap) */
#include "thcommon.h"

#define SA_THPRI 1
#define SA_IHTHPRI 0x100

typedef struct {
    u32 attr;
    u32 option;
    int initial;
    int max;
} iop_sema_t;

typedef struct {
    u32 attr;
    u32 option;
    int initial;
    int max;
    int current;
    int numWaitThreads;
} iop_sema_info_t;

static void sema_get_status(struct semaphore *sema, iop_sema_info_t *info);

int CreateSema(iop_sema_t *params)
{
    int state;
    struct semaphore *sema;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (params->attr & ~(SA_THPRI | SA_IHTHPRI))
        return KE_ILLEGAL_ATTR;
    CpuSuspendIntr(&state);
    sema = heap_alloc(TAG_SEMA, sizeof(struct semaphore));
    if (sema == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    sema->id = ++thctx.sema_id;
    sema->event.attr = params->attr;
    sema->event.option = params->option;
    sema->initial_count = sema->count = params->initial;
    sema->max_count = params->max;
    list_init(&sema->event.waiters);
    list_insert(&thctx.semaphore, &sema->queue);
    CpuResumeIntr(state);
    return MAKE_HANDLE(sema);
}

int DeleteSema(int semid)
{
    int state;
    struct semaphore *sema;
    struct thread *thread, *next;
    int waiters;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_SEMID;
    }
    for (next = (struct thread *)sema->event.waiters.next; &next->queue != &sema->event.waiters;) {
        thread = next;
        next = (struct thread *)next->queue.next;
        thread->saved_regs->v0 = KE_WAIT_DELETE;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        readyq_insert_back(thread);
    }
    waiters = sema->event.waiter_count;
    list_remove(&sema->queue);
    heap_free(sema);
    if (waiters != 0) {
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return KE_OK;
}

int SignalSema(int semid)
{
    int state;
    struct semaphore *sema;
    struct thread *thread;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_SEMID;
    }
    if (sema->event.waiter_count == 0) {
        if (sema->count < sema->max_count) {
            sema->count++;
            CpuResumeIntr(state);
            return KE_OK;
        }
        CpuResumeIntr(state);
        return KE_SEMA_OVF;
    }
    thread = (struct thread *)sema->event.waiters.next;
    sema->event.waiter_count--;
    list_remove(&thread->queue);
    thread->status = THS_READY;
    return thread_start(thread, state);
}

int iSignalSema(int semid)
{
    struct semaphore *sema;
    struct thread *thread;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA))
        return KE_UNKNOWN_SEMID;
    if (sema->event.waiter_count == 0) {
        if (sema->count < sema->max_count) {
            sema->count++;
            return KE_OK;
        }
        return KE_SEMA_OVF;
    }
    thread = (struct thread *)sema->event.waiters.next;
    sema->event.waiter_count--;
    list_remove(&thread->queue);
    thread->status = THS_READY;
    thread->saved_regs->v0 = KE_OK;
    readyq_insert_back(thread);
    thctx.run_next = 0;
    return KE_OK;
}

int WaitSema(int semid)
{
    int state;
    struct semaphore *sema;
    struct thread *thread, *i;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8))
        Kprintf("WARNING: WaitSema KE_CAN_NOT_WAIT\n");
    check_thread_stack();
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_SEMID;
    }
    if (sema->count > 0) {
        sema->count--;
        CpuResumeIntr(state);
        return KE_OK;
    }
    thread = thctx.current_thread;
    thread->status = THS_WAIT;
    thread->wait_type = TSW_SEMA;
    thread->wait_object = sema;
    thctx.run_next = 0;
    sema->event.waiter_count++;
    if (sema->event.attr & SA_THPRI) {
        for (i = (struct thread *)sema->event.waiters.next; &i->queue != &sema->event.waiters;
             i = (struct thread *)i->queue.next) {
            if (thread->priority < i->priority)
                break;
        }
        list_insert(&i->queue, &thread->queue);
    } else {
        list_insert(&sema->event.waiters, &thread->queue);
    }
    return thread_leave(0, 0, state, 0);
}

int PollSema(int semid)
{
    int state;
    struct semaphore *sema;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_SEMID;
    }
    if (sema->count > 0) {
        sema->count--;
        CpuResumeIntr(state);
        return KE_OK;
    }
    CpuResumeIntr(state);
    return KE_SEMA_ZERO;
}

static void sema_get_status(struct semaphore *sema, iop_sema_info_t *info)
{
    info->attr = sema->event.attr;
    info->current = sema->count;
    info->max = sema->max_count;
    info->initial = sema->initial_count;
    info->numWaitThreads = sema->event.waiter_count;
    info->option = sema->event.option;
}

int ReferSemaStatus(int semid, iop_sema_info_t *info)
{
    int state;
    struct semaphore *sema;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_SEMID;
    }
    sema_get_status(sema, info);
    CpuResumeIntr(state);
    return KE_OK;
}

int iReferSemaStatus(int semid, iop_sema_info_t *info)
{
    struct semaphore *sema;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    sema = HANDLE_PTR(semid);
    if (!HANDLE_VERIFY(semid, sema, TAG_SEMA))
        return KE_UNKNOWN_SEMID;
    sema_get_status(sema, info);
    return KE_OK;
}
