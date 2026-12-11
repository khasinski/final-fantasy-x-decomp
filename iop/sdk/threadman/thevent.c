/* THREADMAN: event flags (thevent) */
#include "thcommon.h"

#define EA_MULTI 2
#define WEF_OR 1
#define WEF_CLEAR 0x10

typedef struct {
    u32 attr;
    u32 option;
    u32 initBits;
    u32 currBits;
    int numThreads;
} iop_event_info_t;

static void event_get_status(struct event_flag *evt, iop_event_info_t *info);

int CreateEventFlag(iop_event_t *params)
{
    int state;
    struct event_flag *evt;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (params->attr & ~EA_MULTI)
        return KE_ILLEGAL_ATTR;
    CpuSuspendIntr(&state);
    evt = heap_alloc(TAG_EVF, sizeof(struct event_flag));
    if (evt == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    evt->id = ++thctx.evflag_id;
    evt->event.attr = params->attr;
    evt->event.option = params->option;
    evt->bits = params->bits;
    evt->init_bits = params->bits;
    list_init(&evt->event.waiters);
    list_insert(&thctx.event_flag, &evt->queue);
    CpuResumeIntr(state);
    return MAKE_HANDLE(evt);
}

int DeleteEventFlag(int ef)
{
    int state;
    struct event_flag *evt;
    struct thread *thread, *next;
    int waiters;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_EVFID;
    }
    for (next = (struct thread *)evt->event.waiters.next; &next->queue != &evt->event.waiters;) {
        thread = next;
        next = (struct thread *)next->queue.next;
        thread->saved_regs->v0 = KE_WAIT_DELETE;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        readyq_insert_back(thread);
    }
    waiters = evt->event.waiter_count;
    list_remove(&evt->queue);
    heap_free(evt);
    if (waiters != 0) {
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return KE_OK;
}

int SetEventFlag(int ef, u32 bits)
{
    int state;
    struct event_flag *evt;
    struct thread *thread, *next;
    /* DEBT(REG): the original keeps the waiter in $a1 and copies it to $a0 (the list_remove argument) before the
       WEF_CLEAR test, and to `thread` after it. gcc gives an unpinned `cur` $a0 and drops the copy (LEV 7: the same
       code with $a0 for $a1), whatever the order of the statements; a plain second variable is merged by cse. Both
       pins only name registers, the statements are the ones of the original. */
    register struct thread *cur __asm__("$5");
    register struct thread *arg __asm__("$4");
    int wakeups;
    u32 shared, *resbits;

    thread = 0;
    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_EVFID;
    }
    if (bits == 0) {
        CpuResumeIntr(state);
        return KE_OK;
    }
    evt->bits |= bits;
    wakeups = 0;
    for (next = (struct thread *)evt->event.waiters.next; &next->queue != &evt->event.waiters;) {
        if (evt->bits == 0)
            break;
        cur = next;
        next = (struct thread *)next->queue.next;
        bits = cur->event_bits;
        if (cur->event_mode & WEF_OR)
            shared = evt->bits & bits;
        else
            shared = (evt->bits & bits) == bits;
        if (shared) {
            /* the saved v0 holds the result pointer of WaitEventFlag */
            resbits = (u32 *)cur->saved_regs->v0;
            cur->saved_regs->v0 = 0;
            if (resbits)
                *resbits = evt->bits;
            arg = cur;
            if (cur->event_mode & WEF_CLEAR)
                evt->bits = 0;
            wakeups++;
            evt->event.waiter_count--;
            thread = cur;
            list_remove(&arg->queue);
            thread->status = THS_READY;
            readyq_insert_back(thread);
        }
    }
    if (wakeups == 1) {
        readyq_remove(thread, thread->priority);
        return thread_start(thread, state);
    }
    if (wakeups > 0) {
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return KE_OK;
}

int iSetEventFlag(int ef, u32 bits)
{
    struct event_flag *evt;
    struct thread *cur, *next;
    u32 shared, *resbits;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF))
        return KE_UNKNOWN_EVFID;
    if (bits == 0)
        return KE_OK;
    evt->bits |= bits;
    for (next = (struct thread *)evt->event.waiters.next; &next->queue != &evt->event.waiters;) {
        if (evt->bits == 0)
            break;
        cur = next;
        next = (struct thread *)next->queue.next;
        bits = cur->event_bits;
        if (cur->event_mode & WEF_OR)
            shared = evt->bits & bits;
        else
            shared = (evt->bits & bits) == bits;
        if (shared) {
            resbits = (u32 *)cur->saved_regs->v0;
            cur->saved_regs->v0 = 0;
            if (resbits)
                *resbits = evt->bits;
            if (cur->event_mode & WEF_CLEAR)
                evt->bits = 0;
            evt->event.waiter_count--;
            list_remove(&cur->queue);
            cur->status = THS_READY;
            readyq_insert_back(cur);
            thctx.run_next = 0;
        }
    }
    return KE_OK;
}

int ClearEventFlag(int ef, u32 bits)
{
    int state;
    struct event_flag *evt;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_EVFID;
    }
    evt->bits &= bits;
    CpuResumeIntr(state);
    return KE_OK;
}

int iClearEventFlag(int ef, u32 bits)
{
    struct event_flag *evt;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF))
        return KE_UNKNOWN_EVFID;
    evt->bits &= bits;
    return KE_OK;
}

int WaitEventFlag(int ef, u32 bits, int mode, u32 *resbits)
{
    int state;
    struct event_flag *evt;
    struct thread *thread;
    u32 shared;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (mode & ~(WEF_OR | WEF_CLEAR))
        return KE_ILLEGAL_MODE;
    if (bits == 0)
        return KE_EVF_ILPAT;
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8))
        Kprintf("WARNING: WaitEventFlag KE_CAN_NOT_WAIT\n");
    check_thread_stack();
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_EVFID;
    }
    if (!(evt->event.attr & EA_MULTI) && evt->event.waiter_count > 0) {
        CpuResumeIntr(state);
        return KE_EVF_MULTI;
    }
    if (mode & WEF_OR)
        shared = evt->bits & bits;
    else
        shared = (evt->bits & bits) == bits;
    if (shared) {
        if (resbits)
            *resbits = evt->bits;
        if (mode & WEF_CLEAR)
            evt->bits = 0;
        CpuResumeIntr(state);
        return KE_OK;
    }
    thread = thctx.current_thread;
    thread->status = THS_WAIT;
    thread->wait_type = TSW_EVENTFLAG;
    thread->wait_object = evt;
    thread->event_bits = bits;
    thread->event_mode = mode;
    thctx.run_next = 0;
    evt->event.waiter_count++;
    list_insert(&evt->event.waiters, &thread->queue);
    /* the result pointer travels in the saved v0 until SetEventFlag picks it up */
    return thread_leave((int)resbits, 0, state, 0);
}

int PollEventFlag(int ef, u32 bits, int mode, u32 *resbits)
{
    int state;
    struct event_flag *evt;
    u32 shared;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (mode & ~(WEF_OR | WEF_CLEAR))
        return KE_ILLEGAL_MODE;
    if (bits == 0)
        return KE_EVF_ILPAT;
    CpuSuspendIntr(&state);
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_EVFID;
    }
    if (!(evt->event.attr & EA_MULTI) && evt->event.waiter_count > 0) {
        CpuResumeIntr(state);
        return KE_EVF_MULTI;
    }
    if (mode & WEF_OR)
        shared = evt->bits & bits;
    else
        shared = (evt->bits & bits) == bits;
    if (shared) {
        if (resbits)
            *resbits = evt->bits;
        if (mode & WEF_CLEAR)
            evt->bits = 0;
        CpuResumeIntr(state);
        return KE_OK;
    }
    CpuResumeIntr(state);
    return KE_EVF_COND;
}

static void event_get_status(struct event_flag *evt, iop_event_info_t *info)
{
    info->attr = evt->event.attr;
    info->currBits = evt->bits;
    info->initBits = evt->init_bits;
    info->numThreads = evt->event.waiter_count;
    info->option = evt->event.option;
}

int ReferEventFlagStatus(int ef, iop_event_info_t *info)
{
    int state;
    struct event_flag *evt;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_EVFID;
    }
    event_get_status(evt, info);
    CpuResumeIntr(state);
    return KE_OK;
}

int iReferEventFlagStatus(int ef, iop_event_info_t *info)
{
    struct event_flag *evt;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    evt = HANDLE_PTR(ef);
    if (!HANDLE_VERIFY(ef, evt, TAG_EVF))
        return KE_UNKNOWN_EVFID;
    event_get_status(evt, info);
    return KE_OK;
}
