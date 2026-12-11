/* THREADMAN (IOPRP234.IMG) - Sony SDK "Multi_Thread_Manager" 2.2, "IOP Realtime Kernel Ver. 2.1":
   shared definitions of the kernel objects. */
#ifndef THCOMMON_H
#define THCOMMON_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

#define KE_OK 0
#define KE_ILLEGAL_CONTEXT (-100)
#define KE_FOUND_HANDLER (-104)
#define KE_NOTFOUND_HANDLER (-105)
#define KE_NO_MEMORY (-400)
#define KE_ILLEGAL_ATTR (-401)
#define KE_ILLEGAL_ENTRY (-402)
#define KE_ILLEGAL_PRIORITY (-403)
#define KE_ILLEGAL_STACK_SIZE (-404)
#define KE_ILLEGAL_MODE (-405)
#define KE_ILLEGAL_THID (-406)
#define KE_UNKNOWN_THID (-407)
#define KE_UNKNOWN_SEMID (-408)
#define KE_UNKNOWN_EVFID (-409)
#define KE_UNKNOWN_MBXID (-410)
#define KE_UNKNOWN_VPLID (-411)
#define KE_UNKNOWN_FPLID (-412)
#define KE_DORMANT (-413)
#define KE_NOT_DORMANT (-414)
#define KE_NOT_SUSPEND (-415)
#define KE_NOT_WAIT (-416)
#define KE_CAN_NOT_WAIT (-417)
#define KE_RELEASE_WAIT (-418)
#define KE_SEMA_ZERO (-419)
#define KE_SEMA_OVF (-420)
#define KE_EVF_COND (-421)
#define KE_EVF_MULTI (-422)
#define KE_EVF_ILPAT (-423)
#define KE_MBOX_NOMSG (-424)
#define KE_WAIT_DELETE (-425)
#define KE_ILLEGAL_MEMBLOCK (-426)
#define KE_ILLEGAL_MEMSIZE (-427)

/* object tags (heap_alloc) */
#define TAG_THREAD 0x7f01
#define TAG_SEMA 0x7f02
#define TAG_EVF 0x7f03
#define TAG_MBX 0x7f04
#define TAG_VPL 0x7f05
#define TAG_FPL 0x7f06

/* thread states */
#define THS_RUN 1
#define THS_READY 2
#define THS_WAIT 4
#define THS_SUSPEND 8
#define THS_WAITSUSPEND 12
#define THS_DORMANT 16

/* wait kinds */
#define TSW_SLEEP 1
#define TSW_DELAY 2
#define TSW_SEMA 3
#define TSW_EVENTFLAG 4
#define TSW_MBX 5
#define TSW_VPL 6
#define TSW_FPL 7

typedef struct {
    u32 lo;
    u32 hi;
} iop_sys_clock_t;

struct list_head {
    struct list_head *next, *prev;
};

/* every kernel object starts with its queue link, followed by the heap tag and a serial number */
struct object {
    struct list_head queue;
    u16 tag;
    u16 id;
};

/* register frame saved by the interrupt manager on the thread stack */
struct regctx {
    u32 unk, at, v0, v1, a0, a1, a2, a3, t0, t1, t2, t3, t4, t5, t6, t7, s0, s1, s2, s3, s4, s5, s6, s7, t8, t9,
        unk68, unk6c, gp, sp, fp, ra, hi, lo, sr, pc, I_CTRL, unk2;
};

/* stack space reserved for the frame of a new thread */
#define RESERVED_REGCTX_SIZE 184

/* common part of the objects threads can wait for */
struct event {
    u32 attr;
    int waiter_count;
    struct list_head waiters;
    u32 option;
};

struct thread {
    struct list_head queue; /* ready queue / wait queue link */
    u16 tag;
    u16 id;
    char status;
    short priority;
    struct regctx *saved_regs; /* 0x10 */
    u32 unk14;
    u32 unk18;
    short wait_type;    /* 0x1c */
    u16 wakeup_count;   /* 0x1e */
    void *wait_object;  /* 0x20: object waited for, or the delay in clocks */
    struct thread *next; /* 0x24: list of all threads */
    u32 event_bits;      /* 0x28 */
    short event_mode;    /* 0x2c */
    short init_priority; /* 0x2e */
    u32 run_clocks_hi;   /* 0x30 */
    u32 run_clocks_lo;
    void *entry;         /* 0x38 */
    void *stack_top;     /* 0x3c */
    u32 stack_size;      /* 0x40 */
    void *gp;            /* 0x44 */
    u32 attr;            /* 0x48 */
    u32 option;          /* 0x4c */
};

struct event_flag {
    struct list_head queue;
    u16 tag;
    u16 id;
    struct event event;
    u32 bits;      /* 0x20 */
    u32 init_bits; /* 0x24 */
};

struct semaphore {
    struct list_head queue;
    u16 tag;
    u16 id;
    struct event event;
    int count;         /* 0x20 */
    int max_count;     /* 0x24 */
    int initial_count; /* 0x28 */
};

typedef struct iop_message {
    struct iop_message *next;
    unsigned char priority;
    unsigned char unused[3];
} iop_message_t;

struct mbox {
    struct list_head queue;
    u16 tag;
    u16 id;
    struct event event;
    int msg_count;       /* 0x20 */
    iop_message_t *last; /* 0x24: newest message of the circular list; last->next is the oldest */
};

struct vpool {
    struct list_head queue;
    u16 tag;
    u16 id; /* never set */
    struct event event;
    void *heap; /* 0x20 */
    int size;   /* 0x24: free size of the empty heap */
};

struct fpl_block {
    struct fpl_block *next;
};

struct fpool {
    struct list_head queue;
    u16 tag;
    u16 id; /* never set */
    struct event event;
    void *memory;           /* 0x20 */
    struct fpl_block *free; /* 0x24: last block of the circular free list */
    int free_blocks;        /* 0x28 */
    int block_size;         /* 0x2c */
    int blocks;             /* 0x30 */
    int mem_size;           /* 0x34 */
};

/* object ids handed to the callers: the object address (>> 2) in bits 7.., the serial number in bits 1..6 */
#define MAKE_HANDLE(obj) (((u32)(obj) << 5) | (((obj)->id & 0x3f) << 1) | 1)
#define HANDLE_PTR(handle) ((void *)(((u32)(handle) >> 7) << 2))
#define HANDLE_VERIFY(handle, obj, t) ((obj)->tag == (t) && ((obj)->id & 0x3f) == (((handle) >> 1) & 0x3f))

#define KE_CPUDI (-102)

struct alarm {
    struct list_head queue;
    u16 tag;
    u16 id;
    u32 pad;
    u64 target;
    unsigned int (*cb)(void *);
    void *userptr;
};

struct thread_context {
    struct thread *current_thread;
    struct thread *run_next; /* 0 = reschedule at the next context switch */
    u32 queue_map[4];        /* bit set of the non-empty ready queues */
    u32 debug_flags;
    struct list_head ready_queue[128];
    int timer_id;            /* 0x41c */
    volatile u32 time_hi; /* system time: the timer overflow count and the last counter value seen */
    volatile u32 time_lo;
    u32 last_timer; /* 0x428: counter value at the last thread switch */
    struct thread *thread_list; /* 0x42c */
    struct thread *idle_thread;
    struct list_head semaphore; /* 0x434 */
    struct list_head event_flag;
    struct list_head mbox;
    struct list_head vpool;
    struct list_head fpool;
    struct list_head alarm;      /* 0x45c */
    struct list_head alarm_pool; /* 0x464 */
    u16 thread_id;               /* 0x46c */
    u16 sema_id;
    u16 evflag_id;
    u16 mbox_id;
    u16 vpool_id;
    u16 fpool_id;
    u32 alarm_id;    /* 0x478 */
    u32 alarm_count; /* 0x47c */
    struct list_head sleep_queue; /* 0x480 */
    struct list_head delay_queue;
    struct list_head dormant_queue; /* 0x490 */
    struct list_head unused_list1;
    struct list_head unused_list2;
    struct list_head delete_queue; /* 0x4a8 */
    void *heap;                    /* 0x4b0 */
    int system_status_flag;
    u32 switch_count; /* 0x4b8: calls of the context switch callback */
    u32 min_wait;    /* 0x4bc: 100 us in clocks */
    u32 unk4c0;      /* 0x4c0: twice that */
    u32 clock_mult;  /* 0x4c4 */
    u32 clock_div;   /* 0x4c8 */
};

extern struct thread_context thctx;

/* any waitable object (event flag, semaphore, message box, pool) */
struct waitobj {
    struct list_head queue;
    u16 tag;
    u16 id;
    struct event event;
};

/* $gp of the module that runs: gcc has no way to read it */
#define GetGP() ({ void *gp_; __asm__ __volatile__("move %0,$28" : "=r"(gp_)); gp_; })

typedef struct {
    u32 attr;
    u32 option;
    u32 bits;
} iop_event_t;

/* thevent.c */
int CreateEventFlag(iop_event_t *params);

/* thbase.c */
int ChangeThreadPriority(int thid, int priority);
int DelayThread(u32 usec);
int ExitThread(void);
unsigned int thread_delay_cb(void *arg);
int CancelAlarm(unsigned int (*cb)(void *), void *arg);
int iCancelAlarm(unsigned int (*cb)(void *), void *arg);
int SetAlarm(iop_sys_clock_t *clock, unsigned int (*cb)(void *), void *arg);
int SetEventFlag(int ef, u32 bits);
void readyq_insert_back(struct thread *thread);
void readyq_insert_front(struct thread *thread);
void readyq_remove(struct thread *thread, int priority);
int thread_start(struct thread *thread, int intr_state);
int thread_leave(int ret1, int ret2, int intr_state, int unused);
int check_thread_stack(void);

/* list.c */
void list_init(struct list_head *list);
int list_empty(struct list_head *list);
void list_remove(struct list_head *node);
int list_node_is_last(struct list_head *node);
void list_insert(struct list_head *list, struct list_head *node);

/* heap.c */
void *heap_alloc(int tag, u32 bytes);
int heap_free(void *obj);

/* thtime.c */
void init_timer(void);
int read_sys_time(iop_sys_clock_t *clock);
int GetSystemTime(iop_sys_clock_t *clock);
void USec2SysClock(u32 usec, iop_sys_clock_t *clock);
void SysClock2USec(iop_sys_clock_t *clock, u32 *sec, u32 *usec);
struct alarm *alarm_alloc(void);
void alarm_free(struct alarm *alarm);
void alarm_insert(struct list_head *list, struct alarm *alarm);
void update_timer_compare(int timid, u64 time, struct list_head *list);
u64 add64(u32 hi1, u32 lo1, u32 hi2, u32 lo2);
u64 as_u64(u32 hi, u32 lo);

/* imports */
extern void *AllocSysMemory(int mode, int size, void *ptr);           /* sysmem 4 */
extern int FreeSysMemory(void *ptr);                                  /* sysmem 5 */
extern void *QueryBlockTopAddress(void *addr);                        /* sysmem 9 */
extern int QueryBlockSize(void *addr);                                /* sysmem 10 */
extern int Kprintf(const char *fmt, ...);                             /* sysmem 14 */
extern int RegisterIntrHandler(int irq, int mode, int (*handler)(void *), void *arg); /* intrman 4 */
extern int EnableIntr(int irq);                                       /* intrman 6 */
extern int CpuDisableIntr(void);                                      /* intrman 8 */
extern int CpuEnableIntr(void);                                       /* intrman 9 */
extern int CpuInvokeInKmode(void *func, ...);                         /* intrman 14 */
extern int CpuSuspendIntr(int *state);                                /* intrman 17 */
extern int CpuResumeIntr(int state);                                  /* intrman 18 */
extern int QueryIntrContext(void);                                    /* intrman 23 */
extern void SetNewCtxCb(void *cb);                                    /* intrman 28 */
extern void SetShouldPreemptCb(void *cb);                             /* intrman 30 */
extern int printf(const char *fmt, ...);                              /* stdio 4 */
extern void *memcpy(void *dst, const void *src, u32 n);               /* sysclib 12 */
extern void *memset(void *dst, int c, u32 n);                         /* sysclib 14 */
extern int AllocHardTimer(int source, int size, int prescale);        /* timrman 4 */
extern void SetTimerMode(int id, int mode);                           /* timrman 7 */
extern u32 GetTimerStatus(int id);                                    /* timrman 8 */
extern void SetTimerCounter(int id, u32 count);                       /* timrman 9 */
extern u32 GetTimerCounter(int id);                                   /* timrman 10 */
extern void SetTimerCompare(int id, u32 compare);                     /* timrman 11 */
extern int GetHardTimerIntrCode(int id);                              /* timrman 16 */
extern void *CreateHeap(int size, int flag);                          /* heaplib 4 */
extern int DeleteHeap(void *heap);                                    /* heaplib 5 */
extern void *AllocHeapMemory(void *heap, u32 bytes);                  /* heaplib 6 */
extern int FreeHeapMemory(void *heap, void *mem);                     /* heaplib 7 */
extern int HeapTotalFreeSize(void *heap);                             /* heaplib 8 */
extern int RegisterLibraryEntries(void *table);                       /* loadcore 6 */
extern int RegisterNonAutoLinkEntries(void *table);                   /* loadcore 10 */
extern int *QueryBootMode(int id);                                    /* loadcore 12 */
extern int RegisterPostBootCallback(void *func, int prio, int *stat); /* loadcore 20 */
extern void *FindImageInfo(void *addr);                               /* loadcore 24 */

#endif
