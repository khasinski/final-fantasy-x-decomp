/* THREADMAN: module start, the scheduler and the thread functions (thbase) */
#include "thcommon.h"

typedef struct {
    u32 attr;
    u32 option;
    void *entry;
    u32 stacksize;
    int priority;
} iop_thread_t;

typedef struct {
    u32 attr;
    u32 option;
    int status;
    void *entry;
    void *stack;
    int stackSize;
    void *gpReg;
    int initPriority;
    int currentPriority;
    int waitType;
    int waitId;
    int wakeupCount;
    struct regctx *regContext;
    u32 runClocksHi; /* the two words of thread.run_clocks, in the order they are stored there */
    u32 runClocksLo;
    u32 reserved[2];
} iop_thread_info_t;

struct image_info {
    void *next;
    char *name;
};

ModuleInfo Module = {"Multi_Thread_Manager", 0x0202};

struct thread_context thctx;

extern char _exp_thrdman[], _exp_thbase[], _exp_thevent[], _exp_thsemap[], _exp_thmsgbx[], _exp_thfpool[],
    _exp_thvpool[];
extern int ntz(u32 bits);

static int post_boot_callback_1(void *arg);
static int post_boot_callback_2(int *arg);
static void idle_thread(void);
static int readyq_highest(void);
static void schedule_next(void);
static void report_stack_overflow(struct thread *thread);
static struct regctx *new_context_cb(struct regctx *ctx);
static int preempt_cb(void);
static void do_delete_thread(void);
static void refer_thread_status(struct thread *thread, iop_thread_info_t *info);

/* the first frame of a thread: it starts at its entry and returns into ExitThread */
#define INIT_REGS(thread) \
    (thread)->saved_regs->unk = -2; \
    (thread)->saved_regs->sp = (u32)(thread)->saved_regs + 152; \
    (thread)->saved_regs->fp = (thread)->saved_regs->sp; \
    (thread)->saved_regs->ra = (u32)ExitThread; \
    (thread)->saved_regs->gp = (u32)(thread)->gp; \
    (thread)->saved_regs->sr = ((thread)->attr & 0xf0000000) | 0x404; \
    (thread)->saved_regs->sr |= (thread)->attr & 8; \
    (thread)->saved_regs->pc = (u32)(thread)->entry; \
    (thread)->saved_regs->I_CTRL = 1

/* take a thread out of the list of all threads (a plain block: gcc treats do { } while (0) as a loop and moves
   the branches that leave it) */
#define UNLINK_THREAD(thread) \
    { \
        struct thread *p_; \
        if (thctx.thread_list == (thread)) { \
            thctx.thread_list = (thread)->next; \
        } else { \
            for (p_ = thctx.thread_list; p_->next; p_ = p_->next) { \
                if (p_->next == (thread)) { \
                    p_->next = (thread)->next; \
                    break; \
                } \
            } \
        } \
    }

struct thread_context *GetThreadCtx(void)
{
    return &thctx;
}

int _start(int argc, char **argv)
{
    iop_event_t flag;
    int state;
    int i;
    struct thread *idle, *cur;
    int *bootmode;

    if (RegisterNonAutoLinkEntries(_exp_thrdman)) {
        return 1;
    }
    if (RegisterLibraryEntries(_exp_thbase)) {
        return 1;
    }
    CpuSuspendIntr(&state);
    RegisterLibraryEntries(_exp_thevent);
    RegisterLibraryEntries(_exp_thsemap);
    RegisterLibraryEntries(_exp_thmsgbx);
    RegisterLibraryEntries(_exp_thfpool);
    RegisterLibraryEntries(_exp_thvpool);
    memset(&thctx, 0, sizeof(thctx));
    thctx.debug_flags = 8;
    thctx.thread_list = 0;
    list_init(&thctx.semaphore);
    list_init(&thctx.event_flag);
    list_init(&thctx.mbox);
    list_init(&thctx.vpool);
    list_init(&thctx.fpool);
    list_init(&thctx.sleep_queue);
    list_init(&thctx.delay_queue);
    list_init(&thctx.unused_list1);
    list_init(&thctx.unused_list2);
    list_init(&thctx.dormant_queue);
    list_init(&thctx.delete_queue);
    for (i = 0; i < 128; i++) {
        list_init(&thctx.ready_queue[i]);
    }
    thctx.heap = CreateHeap(2048, 1);

    idle = heap_alloc(TAG_THREAD, sizeof(struct thread));
    idle->id = ++thctx.thread_id;
    idle->stack_size = 512;
    idle->stack_top = AllocSysMemory(1, 512, 0);
    idle->init_priority = 127;
    idle->priority = 127;
    idle->attr = 0x2000000;
    idle->status = THS_READY;
    idle->gp = GetGP();
    idle->entry = idle_thread;
    idle->saved_regs = (struct regctx *)((u8 *)idle->stack_top + (((idle->stack_size >> 2) << 2) - RESERVED_REGCTX_SIZE));
    memset(idle->saved_regs, 0, RESERVED_REGCTX_SIZE);
    INIT_REGS(idle);
    thctx.thread_list = idle;
    thctx.idle_thread = idle;
    readyq_insert_back(idle);

    /* the caller becomes the first thread; its stack is the block this frame lives in */
    cur = heap_alloc(TAG_THREAD, sizeof(struct thread));
    cur->id = ++thctx.thread_id;
    cur->stack_size = QueryBlockSize(&i);
    cur->stack_top = QueryBlockTopAddress(&i);
    cur->init_priority = 8;
    cur->priority = 1;
    cur->attr = 0x2000000;
    cur->status = THS_RUN;
    cur->gp = GetGP();
    cur->next = thctx.thread_list;
    thctx.thread_list = cur;
    thctx.current_thread = cur;
    thctx.run_next = cur;
    cur->queue.next = 0;
    cur->queue.prev = 0;
    SetNewCtxCb(new_context_cb);
    SetShouldPreemptCb(preempt_cb);
    init_timer();

    flag.attr = 2;
    flag.bits = 0;
    flag.option = 0;
    thctx.system_status_flag = CreateEventFlag(&flag);
    bootmode = QueryBootMode(4);
    if (bootmode) {
        SetEventFlag(thctx.system_status_flag, 1 << (*(u16 *)bootmode & 3));
    }
    RegisterPostBootCallback(post_boot_callback_1, 2, 0);
    RegisterPostBootCallback(post_boot_callback_2, 3, 0);
    CpuEnableIntr();
    return 0;
}

static int post_boot_callback_1(void *arg)
{
    CpuEnableIntr();
    printf("\r\nIOP Realtime Kernel Ver. 2.1\r\n    Copyright 1999-2001 (C) Sony Computer Entertainment Inc. \r\n");
    return 0;
}

static int post_boot_callback_2(int *arg)
{
    CpuEnableIntr();
    ChangeThreadPriority(0, 126);
    if (*arg == 0) {
        for (;;) {
            DelayThread(1000000);
        }
    }
    return 0;
}

static void idle_thread(void)
{
    for (;;) {
    }
}

/* Leave the running thread: system call 32 of the interrupt manager saves the context and calls the context
   switch callback; the call returns when the thread is resumed, with the value its waker stored in the frame. */
int thread_leave(int ret1, int ret2, int intr_state, int unused)
{
    /* C has no system call; $v0 is the result when the function returns */
    __asm__("li $2,32\n\tsyscall");
}

void readyq_insert_back(struct thread *thread)
{
    u32 prio = thread->priority;

    thctx.queue_map[prio >> 5] |= 1 << (prio & 31);
    list_insert(&thctx.ready_queue[prio], &thread->queue);
}

void readyq_insert_front(struct thread *thread)
{
    u32 prio = thread->priority;

    thctx.queue_map[prio >> 5] |= 1 << (prio & 31);
    list_insert(thctx.ready_queue[prio].next, &thread->queue);
}

void readyq_remove(struct thread *thread, int priority)
{
    if (list_node_is_last(&thread->queue)) {
        thctx.queue_map[(u32)priority >> 5] &= ~(1 << (priority & 31));
    }
    list_remove(&thread->queue);
}

/* make a thread ready; it preempts the running one when its priority is higher */
int thread_start(struct thread *thread, int intr_state)
{
    struct thread *cur = thctx.current_thread;

    if (thread->priority < cur->priority) {
        cur->status = THS_READY;
        readyq_insert_front(cur);
        thread->status = THS_RUN;
        thctx.run_next = thread;
        return thread_leave(0, 0, intr_state, 0);
    }
    thread->status = THS_READY;
    readyq_insert_back(thread);
    CpuResumeIntr(intr_state);
    return 0;
}

static int readyq_highest(void)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        if (thctx.queue_map[i]) {
            return ntz(thctx.queue_map[i]) + i * 32;
        }
    }
    return 128;
}

static void schedule_next(void)
{
    struct thread *cur, *next;
    struct list_head *queue;
    int prio;

    cur = thctx.current_thread;
    thctx.run_next = cur;
    if (cur->status != THS_RUN) {
        if (thctx.debug_flags & 4) {
            Kprintf("    not THS_RUN ");
        }
        prio = readyq_highest();
        if (prio < 128) {
            queue = &thctx.ready_queue[prio];
            next = (struct thread *)queue->next;
            if (thctx.debug_flags & 4) {
                Kprintf(" readyq = %x, newrun = %x:%d, prio = %d", queue, next, next->id, prio);
            }
            readyq_remove(next, prio);
            next->status = THS_RUN;
            thctx.run_next = next;
        } else {
            Kprintf("Panic: not found executable Thread\n");
        }
    } else {
        prio = readyq_highest();
        if (prio < 128) {
            queue = &thctx.ready_queue[prio];
            if (thctx.debug_flags & 4) {
                Kprintf("    THS_RUN cp=%d : hp=%d ", cur->priority, prio);
            }
            if (prio < cur->priority) {
                next = (struct thread *)queue->next;
                if (thctx.debug_flags & 4) {
                    Kprintf("  readyq = %x, newrun = %x:%d, prio = %d", queue, next, next->id, prio);
                }
                readyq_remove(next, prio);
                next->status = THS_RUN;
                thctx.run_next = next;
                cur->status = THS_READY;
                readyq_insert_front(cur);
            }
        } else {
            Kprintf("Panic: not found ready Thread\n");
        }
    }
    if (thctx.debug_flags & 4) {
        Kprintf("\n");
    }
}

static void report_stack_overflow(struct thread *thread)
{
    struct image_info *image;

    Kprintf("\nThread (thid=%x, #%d) stack overflow\n Stack = %x, Stack size = %x, SP=%x\n", MAKE_HANDLE(thread),
            thread->id, thread->stack_top, thread->stack_size, thread->saved_regs);
    image = FindImageInfo(thread->entry);
    if (image && image->name) {
        Kprintf(" Module Name = %s\n", image->name);
    }
    __asm__("break 1"); /* stops in the debugger; C has no trap statement */
}

/* called by the interrupt manager with the saved frame when a thread may have to be switched: returns the frame
   to continue with */
static struct regctx *new_context_cb(struct regctx *ctx)
{
    thctx.switch_count++;
    if (thctx.debug_flags & 3) {
        if ((thctx.debug_flags & 3) == 1) {
            Kprintf("[%3d->", thctx.current_thread->id);
        }
        if ((thctx.debug_flags & 3) == 2) {
            Kprintf("switch_context(%x:%x,pc=%x,ei=%x =>%x:%d)\n", ctx, ctx->unk, ctx->pc, ctx->I_CTRL,
                    thctx.current_thread, thctx.current_thread->id);
        }
    }
    thctx.current_thread->saved_regs = ctx;
    if ((u32)ctx < (u32)thctx.current_thread->stack_top) {
        report_stack_overflow(thctx.current_thread);
    }
    if (thctx.run_next == 0) {
        if (!list_empty(&thctx.delete_queue)) {
            do_delete_thread();
        }
        schedule_next();
    }
    if (thctx.current_thread != thctx.run_next) {
        u32 now = GetTimerCounter(thctx.timer_id);
        s64 clocks = add64(0, now - thctx.last_timer, thctx.current_thread->run_clocks_hi,
                           thctx.current_thread->run_clocks_lo);

        thctx.last_timer = now;
        thctx.current_thread->run_clocks_lo = clocks;
        thctx.current_thread->run_clocks_hi = clocks >> 32;
    }
    thctx.current_thread = thctx.run_next;
    if (thctx.debug_flags & 3) {
        if ((thctx.debug_flags & 3) == 1) {
            Kprintf("%3d]", thctx.run_next->id);
        }
        if ((thctx.debug_flags & 3) == 2) {
            Kprintf("   switch_context --> %x:%x,pc=%x,ei=%x =>%x:%d\n", thctx.run_next->saved_regs,
                    thctx.run_next->saved_regs->unk, thctx.run_next->saved_regs->pc, thctx.run_next->saved_regs->I_CTRL,
                    thctx.run_next, thctx.run_next->id);
        }
    }
    if (thctx.debug_flags & 0x20) {
        *(volatile u8 *)0xbf802070 = ~(1 << ((thctx.run_next->id - 1) & 7));
    }
    return thctx.run_next->saved_regs;
}

static int preempt_cb(void)
{
    return thctx.run_next != thctx.current_thread;
}

/* queue a thread at an object in the order of the priorities */
static void waitlist_insert(struct thread *thread, struct waitobj *obj, int priority)
{
    struct list_head *pos;

    list_remove(&thread->queue);
    for (pos = obj->event.waiters.next; pos != &obj->event.waiters; pos = pos->next) {
        if (priority < ((struct thread *)pos)->priority) {
            break;
        }
    }
    list_insert(pos, &thread->queue);
}

int CreateThread(iop_thread_t *param)
{
    struct thread *thread;
    void *stack;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (param->attr & 0x1cfffff7) {
        return KE_ILLEGAL_ATTR;
    }
    if ((u32)(param->priority - 1) >= 126) {
        return KE_ILLEGAL_PRIORITY;
    }
    if ((u32)param->entry & 3) {
        return KE_ILLEGAL_ENTRY;
    }
    if (param->stacksize < 304) {
        return KE_ILLEGAL_STACK_SIZE;
    }
    CpuSuspendIntr(&state);
    thread = heap_alloc(TAG_THREAD, sizeof(struct thread));
    if (thread == 0) {
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    param->stacksize = (param->stacksize + 255) & ~255;
    stack = AllocSysMemory(1, param->stacksize, 0);
    if (stack == 0) {
        heap_free(thread);
        CpuResumeIntr(state);
        return KE_NO_MEMORY;
    }
    thread->id = ++thctx.thread_id;
    thread->entry = param->entry;
    thread->stack_size = param->stacksize;
    thread->stack_top = stack;
    thread->init_priority = param->priority;
    thread->attr = param->attr;
    thread->option = param->option;
    thread->status = THS_DORMANT;
    thread->gp = GetGP();
    thread->next = thctx.thread_list;
    thctx.thread_list = thread;
    list_insert(&thctx.dormant_queue, &thread->queue);
    if (!(thread->attr & 0x100000)) {
        memset(thread->stack_top, 0xff, thread->stack_size - 48);
    }
    CpuResumeIntr(state);
    return MAKE_HANDLE(thread);
}

int DeleteThread(int thid)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    CpuSuspendIntr(&state);
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD) || thread == thctx.idle_thread) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_THID;
    }
    if (thread->status != THS_DORMANT) {
        CpuResumeIntr(state);
        return KE_NOT_DORMANT;
    }
    FreeSysMemory(thread->stack_top);
    list_remove(&thread->queue);
    UNLINK_THREAD(thread)
    heap_free(thread);
    CpuResumeIntr(state);
    return KE_OK;
}

static int thread_init_and_start(struct thread *thread, int intr_state)
{
    thread->wait_type = 0;
    thread->wait_object = 0;
    thread->wakeup_count = 0;
    thread->priority = thread->init_priority;
    INIT_REGS(thread);
    list_remove(&thread->queue);
    return thread_start(thread, intr_state);
}

int StartThread(int thid, void *arg)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    CpuSuspendIntr(&state);
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_THID;
    }
    if (thread->status != THS_DORMANT) {
        CpuResumeIntr(state);
        return KE_NOT_DORMANT;
    }
    thread->saved_regs =
        (struct regctx *)((u8 *)thread->stack_top + (((thread->stack_size >> 2) << 2) - RESERVED_REGCTX_SIZE));
    memset(thread->saved_regs, 0, RESERVED_REGCTX_SIZE);
    thread->saved_regs->a0 = (u32)arg;
    return thread_init_and_start(thread, state);
}

int StartThreadArgs(int thid, int args, void *argp)
{
    struct thread *thread;
    u8 *sp;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    CpuSuspendIntr(&state);
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_THID;
    }
    if (thread->status != THS_DORMANT) {
        CpuResumeIntr(state);
        return KE_NOT_DORMANT;
    }
    /* the arguments are copied to the top of the stack */
    sp = (u8 *)thread->stack_top + (((thread->stack_size >> 2) - ((u32)(args + 3) >> 2)) << 2);
    if (args > 0 && argp) {
        memcpy(sp, argp, args);
    }
    /* (clears the frame of the previous run, not the new one) */
    memset(thread->saved_regs, 0, RESERVED_REGCTX_SIZE);
    thread->saved_regs = (struct regctx *)(sp - RESERVED_REGCTX_SIZE);
    thread->saved_regs->a0 = args;
    thread->saved_regs->a1 = (u32)sp;
    return thread_init_and_start(thread, state);
}

int ExitThread(void)
{
    struct thread *thread = thctx.current_thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    thread->status = THS_DORMANT;
    list_insert(&thctx.dormant_queue, &thread->queue);
    for (;;) {
        thctx.run_next = 0;
        thread_leave(0, 0, state, 0);
        Kprintf("panic ! Thread DORMANT !\n");
        __asm__("break 1");
    }
}

int ExitDeleteThread(void)
{
    struct thread *thread = thctx.current_thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    thread->status = THS_DORMANT;
    list_insert(&thctx.delete_queue, &thread->queue);
    for (;;) {
        thctx.run_next = 0;
        thread_leave(0, 0, state, 0);
        Kprintf("panic ! Thread ExitDeleted !\n");
        __asm__("break 1");
    }
}

/* free the threads that left with ExitDeleteThread (runs at the next context switch) */
static void do_delete_thread(void)
{
    struct thread *thread;

    while (!list_empty(&thctx.delete_queue)) {
        thread = (struct thread *)thctx.delete_queue.next;
        FreeSysMemory(thread->stack_top);
        list_remove(&thread->queue);
        UNLINK_THREAD(thread)
        heap_free(thread);
    }
}

int TerminateThread(int thid)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    thread = HANDLE_PTR(thid);
    if (thid == 0 || thread == thctx.current_thread) {
        CpuResumeIntr(state);
        return KE_ILLEGAL_THID;
    }
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_THID;
    }
    if (thread->status == THS_DORMANT) {
        CpuResumeIntr(state);
        return KE_DORMANT;
    }
    if (thread->status == THS_READY) {
        readyq_remove(thread, thread->priority);
    } else {
        list_remove(&thread->queue);
        if (thread->status == THS_WAIT) {
            switch (thread->wait_type) {
            case TSW_DELAY:
                CancelAlarm(thread_delay_cb, thread);
                break;
            case TSW_SEMA:
            case TSW_EVENTFLAG:
            case TSW_MBX:
            case TSW_VPL:
            case TSW_FPL:
                ((struct waitobj *)thread->wait_object)->event.waiter_count--;
                break;
            }
        }
    }
    thread->status = THS_DORMANT;
    list_insert(&thctx.dormant_queue, &thread->queue);
    CpuResumeIntr(state);
    return KE_OK;
}

int iTerminateThread(int thid)
{
    struct thread *thread;

    if (!QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        return KE_UNKNOWN_THID;
    }
    if (thread->status == THS_DORMANT) {
        return KE_DORMANT;
    }
    if (thread == thctx.current_thread) {
        thctx.run_next = 0;
    } else if (thread->status == THS_READY) {
        readyq_remove(thread, thread->priority);
    } else {
        list_remove(&thread->queue);
        if (thread->status == THS_WAIT) {
            switch (thread->wait_type) {
            case TSW_DELAY:
                iCancelAlarm(thread_delay_cb, thread);
                break;
            case TSW_SEMA:
            case TSW_EVENTFLAG:
            case TSW_MBX:
            case TSW_VPL:
            case TSW_FPL:
                ((struct waitobj *)thread->wait_object)->event.waiter_count--;
                break;
            }
        }
    }
    thread->status = THS_DORMANT;
    list_insert(&thctx.dormant_queue, &thread->queue);
    return KE_OK;
}

int DisableDispatchThread(void)
{
    return -1;
}

int EnableDispatchThread(void)
{
    return -1;
}

int ChangeThreadPriority(int thid, int priority)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    if (thid == 0) {
        thread = thctx.current_thread;
    } else {
        thread = HANDLE_PTR(thid);
        if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
            CpuResumeIntr(state);
            return KE_UNKNOWN_THID;
        }
        if (thread->status == THS_DORMANT) {
            CpuResumeIntr(state);
            return KE_DORMANT;
        }
    }
    if (priority == 0) {
        priority = thctx.current_thread->priority;
    } else if ((u32)(priority - 1) >= 126) {
        CpuResumeIntr(state);
        return KE_ILLEGAL_PRIORITY;
    }
    if (thread == thctx.current_thread) {
        if (priority < readyq_highest()) {
            thread->priority = priority;
            CpuResumeIntr(state);
            return KE_OK;
        }
        thread->status = THS_READY;
        thread->priority = priority;
        readyq_insert_back(thread);
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    } else if (thread->status == THS_READY) {
        readyq_remove(thread, thread->priority);
        thread->priority = priority;
        return thread_start(thread, state);
    } else {
        thread->priority = priority;
        if (thread->status == THS_WAIT && (((struct waitobj *)thread->wait_object)->event.attr & 1)) {
            waitlist_insert(thread, thread->wait_object, priority);
        }
    }
    CpuResumeIntr(state);
    return KE_OK;
}

int iChangeThreadPriority(int thid, int priority)
{
    struct thread *thread;

    if (!QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        return KE_UNKNOWN_THID;
    }
    if (thread->status == THS_DORMANT) {
        return KE_DORMANT;
    }
    if (priority == 0) {
        priority = thctx.current_thread->priority;
    } else if ((u32)(priority - 1) >= 126) {
        return KE_ILLEGAL_PRIORITY;
    }
    if (thread == thctx.current_thread) {
        thread->status = THS_READY;
        thread->priority = priority;
        readyq_insert_back(thread);
        thctx.run_next = 0;
    } else if (thread->status == THS_READY) {
        readyq_remove(thread, thread->priority);
        thread->priority = priority;
        readyq_insert_back(thread);
        thctx.run_next = 0;
    } else {
        thread->priority = priority;
        if (thread->status == THS_WAIT && (((struct waitobj *)thread->wait_object)->event.attr & 1)) {
            waitlist_insert(thread, thread->wait_object, priority);
        }
    }
    return KE_OK;
}

int RotateThreadReadyQueue(int priority)
{
    struct thread *thread;
    struct list_head *queue;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if ((u32)priority >= 127) {
        return KE_ILLEGAL_PRIORITY;
    }
    CpuSuspendIntr(&state);
    thread = thctx.current_thread;
    if (priority == 0) {
        priority = thread->priority;
    }
    queue = &thctx.ready_queue[priority];
    if (list_empty(queue)) {
        CpuResumeIntr(state);
        return KE_OK;
    }
    if (priority == thread->priority) {
        thread->status = THS_READY;
        readyq_insert_back(thread);
        thctx.run_next = 0;
        return thread_leave(0, 0, state, 0);
    }
    thread = (struct thread *)thctx.ready_queue[priority].next;
    list_remove(&thread->queue);
    list_insert(queue, &thread->queue);
    CpuResumeIntr(state);
    return KE_OK;
}

int iRotateThreadReadyQueue(int priority)
{
    struct thread *thread;
    struct list_head *queue;

    if (!QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    thread = thctx.current_thread;
    if (priority == 0) {
        priority = readyq_highest();
        if (thread->priority < priority) {
            priority = thread->priority;
        }
    } else if ((u32)(priority - 1) >= 126) {
        return KE_ILLEGAL_PRIORITY;
    }
    queue = &thctx.ready_queue[priority];
    if (!list_empty(queue)) {
        if (priority == thread->priority) {
            thread->status = THS_READY;
            readyq_insert_back(thread);
            thctx.run_next = 0;
        } else {
            thread = (struct thread *)thctx.ready_queue[priority].next;
            list_remove(&thread->queue);
            list_insert(queue, &thread->queue);
        }
    }
    return KE_OK;
}

int ReleaseWaitThread(int thid)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    thread = HANDLE_PTR(thid);
    if (thid == 0 || thread == thctx.current_thread) {
        CpuResumeIntr(state);
        return KE_ILLEGAL_THID;
    }
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_THID;
    }
    if (thread->status != THS_WAIT) {
        CpuResumeIntr(state);
        return KE_NOT_WAIT;
    }
    thread->saved_regs->v0 = KE_RELEASE_WAIT;
    list_remove(&thread->queue);
    thread->status = THS_READY;
    switch (thread->wait_type) {
    case TSW_DELAY:
        CancelAlarm(thread_delay_cb, thread);
        break;
    case TSW_SEMA:
    case TSW_EVENTFLAG:
    case TSW_MBX:
    case TSW_VPL:
    case TSW_FPL:
        ((struct waitobj *)thread->wait_object)->event.waiter_count--;
        break;
    }
    return thread_start(thread, state);
}

int iReleaseWaitThread(int thid)
{
    struct thread *thread;

    if (!QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        return KE_UNKNOWN_THID;
    }
    if (thread->status != THS_WAIT) {
        return KE_NOT_WAIT;
    }
    thread->saved_regs->v0 = KE_RELEASE_WAIT;
    list_remove(&thread->queue);
    thread->status = THS_READY;
    switch (thread->wait_type) {
    case TSW_DELAY:
        iCancelAlarm(thread_delay_cb, thread);
        break;
    case TSW_SEMA:
    case TSW_EVENTFLAG:
    case TSW_MBX:
    case TSW_VPL:
    case TSW_FPL:
        ((struct waitobj *)thread->wait_object)->event.waiter_count--;
        break;
    }
    readyq_insert_back(thread);
    thctx.run_next = 0;
    return KE_OK;
}

int GetThreadId(void)
{
    struct thread *thread = thctx.current_thread;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    return MAKE_HANDLE(thread);
}

/* returns the free stack of the running thread; the thread is stopped when there is too little */
int check_thread_stack(void)
{
    int stack_remaining;

    stack_remaining = (u32)&stack_remaining - (u32)thctx.current_thread->stack_top;
    if (stack_remaining < 168) {
        CpuDisableIntr();
        Kprintf("CheckThreadStack()\n");
        /* the original moves the stack pointer down by 32 before it gives up (and has a frame pointer for it) */
        __builtin_alloca(32);
        thread_leave(0, 0, 0, 0);
    }
    return stack_remaining;
}

int CheckThreadStack(void)
{
    if (QueryIntrContext()) {
        return 0;
    }
    return check_thread_stack();
}

static void refer_thread_status(struct thread *thread, iop_thread_info_t *info)
{
    memset(info, 0, sizeof(*info));
    info->status = thread->status;
    info->currentPriority = thread->priority;
    info->initPriority = thread->init_priority;
    info->entry = thread->entry;
    info->stack = thread->stack_top;
    info->stackSize = thread->stack_size;
    info->gpReg = thread->gp;
    info->attr = thread->attr;
    info->option = thread->option;
    if (info->status == THS_WAIT) {
        info->waitType = thread->wait_type;
        if (thread->wait_type == TSW_DELAY) {
            info->waitId = (int)thread->wait_object;
        } else if (thread->wait_object) {
            info->waitId = MAKE_HANDLE((struct object *)thread->wait_object);
        }
    }
    info->wakeupCount = thread->wakeup_count;
    if (info->status != THS_DORMANT) {
        info->runClocksHi = thread->run_clocks_hi;
        info->runClocksLo = thread->run_clocks_lo;
    }
    if (info->status != THS_DORMANT && info->status != THS_RUN) {
        info->regContext = thread->saved_regs;
    } else {
        info->regContext = 0;
    }
}

int ReferThreadStatus(int thid, iop_thread_info_t *info)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    if (thid == 0) {
        thread = thctx.current_thread;
    } else {
        thread = HANDLE_PTR(thid);
        if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
            CpuResumeIntr(state);
            return KE_UNKNOWN_THID;
        }
    }
    refer_thread_status(thread, info);
    CpuResumeIntr(state);
    return KE_OK;
}

int iReferThreadStatus(int thid, iop_thread_info_t *info)
{
    struct thread *thread;

    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        return KE_UNKNOWN_THID;
    }
    refer_thread_status(thread, info);
    return KE_OK;
}

int SleepThread(void)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8)) {
        Kprintf("WARNING: SleepThread KE_CAN_NOT_WAIT\n");
    }
    check_thread_stack();
    thread = thctx.current_thread;
    if (thread->wakeup_count != 0) {
        thread->wakeup_count--;
        CpuResumeIntr(state);
        return KE_OK;
    }
    thread->status = THS_WAIT;
    thread->wait_type = TSW_SLEEP;
    thread->wait_object = 0;
    thctx.run_next = 0;
    list_insert(&thctx.sleep_queue, &thread->queue);
    return thread_leave(0, 0, state, 0);
}

int WakeupThread(int thid)
{
    struct thread *thread;
    int state;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    CpuSuspendIntr(&state);
    thread = HANDLE_PTR(thid);
    if (thread == thctx.current_thread) {
        CpuResumeIntr(state);
        return KE_ILLEGAL_THID;
    }
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        CpuResumeIntr(state);
        return KE_UNKNOWN_THID;
    }
    if (thread->status == THS_DORMANT) {
        CpuResumeIntr(state);
        return KE_DORMANT;
    }
    if (thread->status == THS_WAIT && thread->wait_type == TSW_SLEEP) {
        list_remove(&thread->queue);
        thread->status = THS_READY;
        return thread_start(thread, state);
    }
    thread->wakeup_count++;
    CpuResumeIntr(state);
    return KE_OK;
}

int iWakeupThread(int thid)
{
    struct thread *thread;

    if (!QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        return KE_UNKNOWN_THID;
    }
    if (thread->status == THS_DORMANT) {
        return KE_DORMANT;
    }
    if (thread->status == THS_WAIT && thread->wait_type == TSW_SLEEP) {
        list_remove(&thread->queue);
        thread->status = THS_READY;
        readyq_insert_back(thread);
        thctx.run_next = 0;
    } else {
        thread->wakeup_count++;
    }
    return KE_OK;
}

int CancelWakeupThread(int thid)
{
    struct thread *thread;
    int state;
    int count;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    CpuSuspendIntr(&state);
    if (thid == 0) {
        thread = thctx.current_thread;
    } else {
        thread = HANDLE_PTR(thid);
        if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
            CpuResumeIntr(state);
            return KE_UNKNOWN_THID;
        }
    }
    count = thread->wakeup_count;
    thread->wakeup_count = 0;
    CpuResumeIntr(state);
    return count;
}

int iCancelWakeupThread(int thid)
{
    struct thread *thread;
    int count;

    if (!QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    if (thid == 0) {
        return KE_ILLEGAL_THID;
    }
    thread = HANDLE_PTR(thid);
    if (!HANDLE_VERIFY(thid, thread, TAG_THREAD)) {
        return KE_UNKNOWN_THID;
    }
    count = thread->wakeup_count;
    thread->wakeup_count = 0;
    return count;
}

int SuspendThread(int thid)
{
    return -1;
}

int iSuspendThread(int thid)
{
    return -1;
}

int ResumeThread(int thid)
{
    return -1;
}

int iResumeThread(int thid)
{
    return -1;
}

/* alarm of DelayThread */
unsigned int thread_delay_cb(void *arg)
{
    struct thread *thread = arg;

    list_remove(&thread->queue);
    thread->status = THS_READY;
    readyq_insert_back(thread);
    thctx.run_next = 0;
    return 0;
}

int DelayThread(u32 usec)
{
    iop_sys_clock_t clock;
    struct thread *thread;
    int state;
    int ret;

    if (QueryIntrContext()) {
        return KE_ILLEGAL_CONTEXT;
    }
    USec2SysClock(usec, &clock);
    if (CpuSuspendIntr(&state) == KE_CPUDI && (thctx.debug_flags & 8)) {
        Kprintf("WARNING: DelayThread KE_CAN_NOT_WAIT\n");
    }
    check_thread_stack();
    thread = thctx.current_thread;
    ret = SetAlarm(&clock, thread_delay_cb, thread);
    if (ret == 0) {
        thread->status = THS_WAIT;
        thread->wait_type = TSW_DELAY;
        thread->wait_object = (void *)usec;
        thctx.run_next = 0;
        list_insert(&thctx.delay_queue, &thread->queue);
        return thread_leave(0, 0, state, 0);
    }
    CpuResumeIntr(state);
    return ret;
}

int GetSystemStatusFlag(void)
{
    return thctx.system_status_flag;
}
