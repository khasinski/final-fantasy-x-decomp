/* THREADMAN: message boxes (thmsgbx) */
#include "thcommon.h"

#define MBA_THPRI 1
#define MBA_MSPRI 4

typedef struct {
    u32 attr;
    u32 option;
} iop_mbx_t;

typedef struct {
    u32 attr;
    u32 option;
    int numWaitThreads;
    int numMessage;
    iop_message_t *topPacket;
} iop_mbx_status_t;

static void mbx_send(struct mbox *mbx, iop_message_t *msg);
static void mbx_get_status(struct mbox *mbx, iop_mbx_status_t *info);

int CreateMbx(iop_mbx_t *params)
{
    int state;
    struct mbox *mbx;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (params->attr & ~(MBA_THPRI | MBA_MSPRI))
        return KE_ILLEGAL_ATTR;
    CpuSuspendIntr(&state);
    mbx = heap_alloc(TAG_MBX, sizeof(struct mbox));
    if (mbx == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    mbx->id = ++thctx.mbox_id;
    mbx->event.attr = params->attr;
    mbx->event.option = params->option;
    list_init(&mbx->event.waiters);
    list_insert(&thctx.mbox, &mbx->queue);
    CpuResumeIntr(state);
    return MAKE_HANDLE(mbx);
}

int DeleteMbx(int mbxid)
{
    int state;
    struct mbox *mbx;
    struct thread *thread, *next;
    int waiters;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_MBXID;
    }
    for (next = (struct thread *)mbx->event.waiters.next; &next->queue != &mbx->event.waiters;) {
        thread = next;
        next = (struct thread *)next->queue.next;
        thread->saved_regs->v0 = KE_WAIT_DELETE;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        readyq_insert_back(thread);
    }
    waiters = mbx->event.waiter_count;
    list_remove(&mbx->queue);
    heap_free(mbx);
    if (waiters != 0) {
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return KE_OK;
}

/* queue a message: at the end, or (MBA_MSPRI) behind the last message of the same or a higher priority */
static void mbx_send(struct mbox *mbx, iop_message_t *msg)
{
    iop_message_t *prev;

    mbx->msg_count++;
    if (mbx->last == 0) {
        mbx->last = msg;
        msg->next = msg;
        return;
    }
    if (!(mbx->event.attr & MBA_MSPRI)) {
        msg->next = mbx->last->next;
        mbx->last->next = msg;
        mbx->last = msg;
        return;
    }
    prev = mbx->last;
    while (!(msg->priority < prev->next->priority)) {
        prev = prev->next;
        if (prev == mbx->last) {
            mbx->last = msg;
            break;
        }
    }
    msg->next = prev->next;
    prev->next = msg;
}

int SendMbx(int mbxid, iop_message_t *msg)
{
    int state;
    struct mbox *mbx;
    struct thread *thread;
    iop_message_t **result;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_MBXID;
    }
    if (mbx->event.waiter_count > 0) {
        thread = (struct thread *)mbx->event.waiters.next;
        mbx->event.waiter_count--;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        /* the saved v0 holds the result pointer of ReceiveMbx */
        result = (iop_message_t **)thread->saved_regs->v0;
        thread->saved_regs->v0 = KE_OK;
        if (result)
            *result = msg;
        return thread_start(thread, state);
    }
    mbx_send(mbx, msg);
    CpuResumeIntr(state);
    return KE_OK;
}

int iSendMbx(int mbxid, iop_message_t *msg)
{
    struct mbox *mbx;
    struct thread *thread;
    iop_message_t **result;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX))
        return KE_UNKNOWN_MBXID;
    if (mbx->event.waiter_count > 0) {
        thread = (struct thread *)mbx->event.waiters.next;
        mbx->event.waiter_count--;
        list_remove(&thread->queue);
        thread->status = THS_READY;
        result = (iop_message_t **)thread->saved_regs->v0;
        thread->saved_regs->v0 = KE_OK;
        if (result)
            *result = msg;
        readyq_insert_back(thread);
        thctx.run_next = 0;
        return KE_OK;
    }
    mbx_send(mbx, msg);
    return KE_OK;
}

int ReceiveMbx(iop_message_t **msgvar, int mbxid)
{
    int state;
    struct mbox *mbx;
    struct thread *thread, *i;
    iop_message_t *last, *first;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8))
        Kprintf("WARNING: ReceiveMbx:KE_CAN_NOT_WAIT\n");
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_MBXID;
    }
    if (mbx->msg_count > 0) {
        mbx->msg_count--;
        last = mbx->last;
        first = last->next;
        if (first == first->next)
            mbx->last = 0;
        else
            last->next = first->next;
        *msgvar = first;
        CpuResumeIntr(state);
        return KE_OK;
    }
    thread = thctx.current_thread;
    thread->status = THS_WAIT;
    thread->wait_type = TSW_MBX;
    thread->wait_object = mbx;
    thctx.run_next = 0;
    mbx->event.waiter_count++;
    if (mbx->event.attr & MBA_THPRI) {
        for (i = (struct thread *)mbx->event.waiters.next; &i->queue != &mbx->event.waiters;
             i = (struct thread *)i->queue.next) {
            if (thread->priority < i->priority)
                break;
        }
        list_insert(&i->queue, &thread->queue);
    } else {
        list_insert(&mbx->event.waiters, &thread->queue);
    }
    /* the result pointer travels in the saved v0 until SendMbx picks it up */
    return thread_leave((int)msgvar, 0, state, 0);
}

int PollMbx(iop_message_t **msgvar, int mbxid)
{
    int state;
    struct mbox *mbx;
    iop_message_t *last, *first;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_MBXID;
    }
    if (mbx->msg_count > 0) {
        mbx->msg_count--;
        last = mbx->last;
        first = last->next;
        if (first == first->next)
            mbx->last = 0;
        else
            last->next = first->next;
        *msgvar = first;
        CpuResumeIntr(state);
        return KE_OK;
    }
    CpuResumeIntr(state);
    return KE_MBOX_NOMSG;
}

static void mbx_get_status(struct mbox *mbx, iop_mbx_status_t *info)
{
    info->attr = mbx->event.attr;
    info->option = mbx->event.option;
    info->numWaitThreads = mbx->event.waiter_count;
    info->numMessage = mbx->msg_count;
    info->topPacket = mbx->last->next;
}

int ReferMbxStatus(int mbxid, iop_mbx_status_t *info)
{
    int state;
    struct mbox *mbx;

    if (QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    CpuSuspendIntr(&state);
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_MBXID;
    }
    mbx_get_status(mbx, info);
    CpuResumeIntr(state);
    return KE_OK;
}

int iReferMbxStatus(int mbxid, iop_mbx_status_t *info)
{
    struct mbox *mbx;

    if (!QueryIntrContext())
        return KE_ILLEGAL_CONTEXT;
    mbx = HANDLE_PTR(mbxid);
    if (!HANDLE_VERIFY(mbxid, mbx, TAG_MBX))
        return KE_UNKNOWN_MBXID;
    mbx_get_status(mbx, info);
    return KE_OK;
}
