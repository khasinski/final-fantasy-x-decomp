/* SIO2MAN.IRX - Sony SDK "sio2man" 2.4: SIO2 (controller / memory card port) transfer manager */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct {
    u32 attr;
    u32 option;
    u32 bits;
} iop_event_t;

typedef struct {
    u32 attr;
    u32 option;
    void (*thread)(void);
    u32 stacksize;
    u32 priority;
} iop_thread_t;

typedef struct {
    void *addr;
    int size;
    int count;
} sio2_dma_arg_t;

typedef struct {
    u32 stat6c;
    u32 port_ctrl1[4];
    u32 port_ctrl2[4];
    u32 stat70;
    u32 regdata[16];
    u32 stat74;
    int in_size;
    int out_size;
    u8 *in;
    u8 *out;
    sio2_dma_arg_t in_dma;
    sio2_dma_arg_t out_dma;
} sio2_transfer_data_t;

/* SIO2 registers. The register arrays and the data FIFO are not volatile in the original: gcc addresses them
   as constant + index in one instruction (gas `sw reg,const(reg)` macro) instead of loading the base first. */
#define SIO2_REG(n) (((u32 *)0xBF808200)[n])
#define SIO2_PORT_CTRL1(n) (((u32 *)0xBF808240)[(n) * 2])
#define SIO2_PORT_CTRL2(n) (((u32 *)0xBF808244)[(n) * 2])
#define SIO2_DATA_OUT (*(u8 *)0xBF808260)
#define SIO2_DATA_IN (*(u8 *)0xBF808264)
#define SIO2_CTRL (*(volatile u32 *)0xBF808268)
#define SIO2_STAT6C (*(volatile u32 *)0xBF80826C)
#define SIO2_STAT70 (*(volatile u32 *)0xBF808270)
#define SIO2_STAT74 (*(volatile u32 *)0xBF808274)
#define SIO2_UNKN78 (*(volatile u32 *)0xBF808278)
#define SIO2_UNKN7C (*(volatile u32 *)0xBF80827C)
#define SIO2_STAT (*(volatile u32 *)0xBF808280)

/* event flag bits of the transfer thread */
#define EV_PAD_INIT 0x0001
#define EV_PAD_READY 0x0002
#define EV_MC_INIT 0x0004
#define EV_MC_READY 0x0008
#define EV_MTAP_INIT 0x0010
#define EV_MTAP_READY 0x0020
#define EV_RM_INIT 0x0040
#define EV_RM_READY 0x0080
#define EV_UNK_INIT 0x0100
#define EV_UNK_READY 0x0200
#define EV_TRANSFER_START 0x0400
#define EV_TRANSFER_DONE 0x0800
#define EV_TRANSFER_RESET 0x1000
#define EV_INTR 0x2000

extern int RegisterLibraryEntries(void *);                         /* loadcore 6 */
extern int RegisterIntrHandler(int, int, int (*)(void *), void *); /* intrman 4 */
extern int ReleaseIntrHandler(int);                                /* intrman 5 */
extern int EnableIntr(int);                                        /* intrman 6 */
extern int DisableIntr(int, int *);                                /* intrman 7 */
extern int CpuSuspendIntr(int *);                                  /* intrman 17 */
extern int CpuResumeIntr(int);                                     /* intrman 18 */
extern int printf(const char *, ...);                              /* stdio 4 */
extern int dmac_request(int, void *, int, int, int);               /* dmacman 28 */
extern void dmac_transfer(int);                                    /* dmacman 32 */
extern void dmac_ch_set_dpcr(int, int);                            /* dmacman 33 */
extern void dmac_enable(int);                                      /* dmacman 34 */
extern void dmac_disable(int);                                     /* dmacman 35 */
extern int CreateThread(iop_thread_t *);                           /* thbase 4 */
extern int StartThread(int, void *);                               /* thbase 6 */
extern int GetThreadId(void);                                      /* thbase 20 */
extern int CreateEventFlag(iop_event_t *);                         /* thevent 4 */
extern int SetEventFlag(int, u32);                                 /* thevent 6 */
extern int iSetEventFlag(int, u32);                                /* thevent 7 */
extern int ClearEventFlag(int, u32);                               /* thevent 8 */
extern int WaitEventFlag(int, u32, int, u32 *);                    /* thevent 10 */
extern int look_ctype_table(int);                                  /* sysclib 8 */
extern int strncmp(const char *, const char *, int);               /* sysclib 29 */
extern int strtol(const char *, char **, int);                     /* sysclib 36 */

extern char _exp_sio2man[];

typedef struct {
    int unused;
    int evfid;
    int thid;
    int thpri;
    sio2_transfer_data_t *transfer;
    int (*mtap_change_slot)(int *);
    int (*mtap_get_slot_max)(int);
    int (*mtap_get_slot_max2)(int);
    void (*mtap_update_slots)(void);
} Sio2Ctx;

ModuleInfo Module = { "sio2man", 0x0204 };

int sio2_inited = 0;

static Sio2Ctx ctx;

/* debug output, compiled out */
static void dprintf(const char *fmt, ...)
{
}

void sio2_ctrl_set(u32 val)
{
    SIO2_CTRL = val;
}

u32 sio2_ctrl_get(void)
{
    return SIO2_CTRL;
}

u32 sio2_stat6c_get(void)
{
    return SIO2_STAT6C;
}

void sio2_portN_ctrl1_set(int n, u32 val)
{
    SIO2_PORT_CTRL1(n) = val;
}

u32 sio2_portN_ctrl1_get(int n)
{
    return SIO2_PORT_CTRL1(n);
}

void sio2_portN_ctrl2_set(int n, u32 val)
{
    SIO2_PORT_CTRL2(n) = val;
}

u32 sio2_portN_ctrl2_get(int n)
{
    return SIO2_PORT_CTRL2(n);
}

u32 sio2_stat70_get(void)
{
    return SIO2_STAT70;
}

void sio2_regN_set(int n, u32 val)
{
    SIO2_REG(n) = val;
}

u32 sio2_regN_get(int n)
{
    return SIO2_REG(n);
}

u32 sio2_stat74_get(void)
{
    return SIO2_STAT74;
}

void sio2_unkn78_set(u32 val)
{
    SIO2_UNKN78 = val;
}

u32 sio2_unkn78_get(void)
{
    return SIO2_UNKN78;
}

void sio2_unkn7c_set(u32 val)
{
    SIO2_UNKN7C = val;
}

u32 sio2_unkn7c_get(void)
{
    return SIO2_UNKN7C;
}

void sio2_data_out(u8 val)
{
    SIO2_DATA_OUT = val;
}

u8 sio2_data_in(void)
{
    return SIO2_DATA_IN;
}

void sio2_stat_set(u32 val)
{
    SIO2_STAT = val;
}

u32 sio2_stat_get(void)
{
    return SIO2_STAT;
}

static void sio2_reset(void)
{
    sio2_ctrl_set(0x3BC);
}

static void sio2_reset_queues(void)
{
    sio2_ctrl_set(sio2_ctrl_get() | 0xC);
}

static void send_td(sio2_transfer_data_t *td)
{
    int i;

    for (i = 0; i < 4; i++) {
        sio2_portN_ctrl1_set(i, td->port_ctrl1[i]);
        sio2_portN_ctrl2_set(i, td->port_ctrl2[i]);
    }
    for (i = 0; i < 16; i++)
        sio2_regN_set(i, td->regdata[i]);
    for (i = 0; i < td->in_size; i++)
        sio2_data_out(td->in[i]);
    if (td->in_dma.addr) {
        dmac_request(11, td->in_dma.addr, td->in_dma.size, td->in_dma.count, 1);
        dmac_transfer(11);
    }
    if (td->out_dma.addr) {
        dmac_request(12, td->out_dma.addr, td->out_dma.size, td->out_dma.count, 0);
        dmac_transfer(12);
    }
}

static void sio2_start(void)
{
    sio2_ctrl_set(sio2_ctrl_get() | 1);
}

static void recv_td(sio2_transfer_data_t *td)
{
    int i;

    td->stat6c = sio2_stat6c_get();
    td->stat70 = sio2_stat70_get();
    td->stat74 = sio2_stat74_get();
    for (i = 0; i < td->out_size; i++)
        td->out[i] = sio2_data_in();
}

static void main_thread(void)
{
    u32 flags;

    for (;;) {
        WaitEventFlag(ctx.evfid, EV_PAD_INIT | EV_MC_INIT | EV_MTAP_INIT | EV_RM_INIT | EV_UNK_INIT, 1, &flags);
        if (flags & EV_PAD_INIT) {
            ClearEventFlag(ctx.evfid, ~EV_PAD_INIT);
            SetEventFlag(ctx.evfid, EV_PAD_READY);
        } else if (flags & EV_RM_INIT) {
            ClearEventFlag(ctx.evfid, ~EV_RM_INIT);
            SetEventFlag(ctx.evfid, EV_RM_READY);
        } else if (flags & EV_UNK_INIT) {
            ClearEventFlag(ctx.evfid, ~EV_UNK_INIT);
            SetEventFlag(ctx.evfid, EV_UNK_READY);
        } else if (flags & EV_MC_INIT) {
            ClearEventFlag(ctx.evfid, ~EV_MC_INIT);
            SetEventFlag(ctx.evfid, EV_MC_READY);
        } else if (flags & EV_MTAP_INIT) {
            ClearEventFlag(ctx.evfid, ~EV_MTAP_INIT);
            SetEventFlag(ctx.evfid, EV_MTAP_READY);
        } else {
            dprintf("SIO2_BASIC_THREAD : why I wakeup ? %08lx\n", flags);
            return;
        }
        for (;;) {
            WaitEventFlag(ctx.evfid, EV_TRANSFER_START | EV_TRANSFER_RESET, 1, &flags);
            if (flags & EV_TRANSFER_RESET) {
                ClearEventFlag(ctx.evfid, ~EV_TRANSFER_RESET);
                break;
            }
            ClearEventFlag(ctx.evfid, ~EV_TRANSFER_START);
            sio2_reset_queues();
            send_td(ctx.transfer);
            sio2_start();
            WaitEventFlag(ctx.evfid, EV_INTR, 0, 0);
            ClearEventFlag(ctx.evfid, ~EV_INTR);
            recv_td(ctx.transfer);
            SetEventFlag(ctx.evfid, EV_TRANSFER_DONE);
        }
    }
}

static int sio2_intr(Sio2Ctx *c)
{
    sio2_stat_set(sio2_stat_get());
    iSetEventFlag(c->evfid, EV_INTR);
    return 1;
}

static int create_event(void)
{
    iop_event_t event;

    event.attr = 2;
    event.bits = 0;
    return CreateEventFlag(&event);
}

static int create_thread(void)
{
    iop_thread_t thread;

    thread.attr = 0x02000000;
    thread.thread = main_thread;
    thread.stacksize = 0x2000;
    thread.priority = ctx.thpri;
    return CreateThread(&thread);
}

int _start(int argc, char **argv)
{
    int state;
    int i;

    if (RegisterLibraryEntries(_exp_sio2man) != 0)
        return 1;
    if (sio2_inited)
        return 1;
    sio2_inited = 1;
    ctx.thpri = 16;
    for (i = 1; i < argc; i++) {
        if (strncmp("thpri=", argv[i], 6) == 0) {
            int pri = -1;
            char *p = argv[i] + 6;

            if (look_ctype_table(*p) & 4)
                pri = strtol(p, 0, 10);
            if ((unsigned int)(pri - 9) >= 115) {
                printf("SIO2MAN:invalid priority_main %d\n", pri);
                return 1;
            }
            ctx.thpri = pri;
        }
    }
    ctx.mtap_change_slot = 0;
    ctx.mtap_get_slot_max = 0;
    ctx.mtap_get_slot_max2 = 0;
    ctx.mtap_update_slots = 0;
    sio2_reset();
    ctx.evfid = create_event();
    ctx.thid = create_thread();
    CpuSuspendIntr(&state);
    RegisterIntrHandler(17, 1, (int (*)(void *))sio2_intr, &ctx);
    EnableIntr(17);
    CpuResumeIntr(state);
    dmac_ch_set_dpcr(11, 3);
    dmac_ch_set_dpcr(12, 3);
    dmac_enable(11);
    dmac_enable(12);
    StartThread(ctx.thid, 0);
    return 0;
}

void sio2man_shutdown(void)
{
    int state;

    GetThreadId();
    CpuSuspendIntr(&state);
    DisableIntr(17, 0);
    ReleaseIntrHandler(17);
    CpuResumeIntr(state);
    dmac_disable(11);
    dmac_disable(12);
}

void sio2_pad_transfer_init(void)
{
    SetEventFlag(ctx.evfid, EV_PAD_INIT);
    WaitEventFlag(ctx.evfid, EV_PAD_READY, 0, 0);
    ClearEventFlag(ctx.evfid, ~EV_PAD_READY);
}

void sio2_mc_transfer_init(void)
{
    SetEventFlag(ctx.evfid, EV_MC_INIT);
    WaitEventFlag(ctx.evfid, EV_MC_READY, 0, 0);
    ClearEventFlag(ctx.evfid, ~EV_MC_READY);
}

void sio2_mtap_transfer_init(void)
{
    SetEventFlag(ctx.evfid, EV_MTAP_INIT);
    WaitEventFlag(ctx.evfid, EV_MTAP_READY, 0, 0);
    ClearEventFlag(ctx.evfid, ~EV_MTAP_READY);
}

void sio2_rm_transfer_init(void)
{
    SetEventFlag(ctx.evfid, EV_RM_INIT);
    WaitEventFlag(ctx.evfid, EV_RM_READY, 0, 0);
    ClearEventFlag(ctx.evfid, ~EV_RM_READY);
}

void sio2_unk_transfer_init(void)
{
    SetEventFlag(ctx.evfid, EV_UNK_INIT);
    WaitEventFlag(ctx.evfid, EV_UNK_READY, 0, 0);
    ClearEventFlag(ctx.evfid, ~EV_UNK_READY);
}

int sio2_transfer(sio2_transfer_data_t *td)
{
    ctx.transfer = td;
    SetEventFlag(ctx.evfid, EV_TRANSFER_START);
    WaitEventFlag(ctx.evfid, EV_TRANSFER_DONE, 0, 0);
    ClearEventFlag(ctx.evfid, ~EV_TRANSFER_DONE);
    return 1;
}

void sio2_transfer_reset(void)
{
    SetEventFlag(ctx.evfid, EV_TRANSFER_RESET);
}

void sio2_mtap_change_slot_set(int (*cb)(int *))
{
    ctx.mtap_change_slot = cb;
}

void sio2_mtap_get_slot_max_set(int (*cb)(int))
{
    ctx.mtap_get_slot_max = cb;
}

void sio2_mtap_get_slot_max2_set(int (*cb)(int))
{
    ctx.mtap_get_slot_max2 = cb;
}

void sio2_mtap_update_slots_set(void (*cb)(void))
{
    ctx.mtap_update_slots = cb;
}

/* arg[0..3]: requested slot per port, arg[4..7]: result per port */
int sio2_mtap_change_slot(int *arg)
{
    int ret;
    int i;

    if (ctx.mtap_change_slot) {
        ret = ctx.mtap_change_slot(arg);
    } else {
        ret = 1;
        for (i = 0; i < 4; i++) {
            if ((unsigned int)(arg[i] + 1) < 2) {
                arg[i + 4] = 1;
            } else {
                arg[i + 4] = 0;
                ret = 0;
            }
        }
    }
    return ret;
}

int sio2_mtap_get_slot_max(int port)
{
    int ret;

    if (!ctx.mtap_get_slot_max)
        ret = 1;
    else
        ret = ctx.mtap_get_slot_max(port);
    return ret;
}

int sio2_mtap_get_slot_max2(int port)
{
    int ret;

    if (!ctx.mtap_get_slot_max2)
        ret = 1;
    else
        ret = ctx.mtap_get_slot_max2(port);
    return ret;
}

void sio2_mtap_update_slots(void)
{
    if (ctx.mtap_update_slots)
        ctx.mtap_update_slots();
}
