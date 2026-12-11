/* CDVDFSV (IOPRP234.IMG) - Sony SDK "cdvd_ee_driver" 2.22: the RPC servers that expose CDVDMAN to the EE
   (sceCdInit, disk-ready, S commands, sceCdSearchFile, N commands with the EE read paths and the stream reader). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct {
    u32 attr;
    u32 option;
    void *entry;
    u32 stacksize;
    u32 priority;
} ThreadParam;

typedef struct {
    u32 w[18];
} ThreadInfo;

typedef struct {
    u32 lo;
    u32 hi;
} SysClock;

typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

typedef struct {
    u32 w[6];
} SifRpcDataQueue_t;

typedef struct {
    u32 w[17];
} SifRpcServerData_t;

typedef struct {
    u8 trycount;
    u8 spindlctrl;
    u8 datapattern;
    u8 pad;
} sceCdRMode;

/* N command 1 / 13: sceCdRead to EE memory / sceCdReadIOPm */
typedef struct {
    u32 lbn;
    u32 sectors;
    u32 buf;            /* EE address (IOP address for sceCdReadIOPm) */
    sceCdRMode mode;
    u32 eeremaindest;   /* EE address of the ReadAlign block */
    u32 eedest;         /* EE address of the read position */
} ReadPkt;

/* the unaligned head and tail of an EE read: sent to the EE, which copies them in place */
typedef struct {
    u32 b1len;
    u32 b2len;
    u32 b1dst;
    u32 b2dst;
    u8 pbuf1[64];
    u8 pbuf2[64];
} ReadAlign;

/* N command 15: sceCdReadChain */
typedef struct {
    u32 lbn;
    u32 sectors;
    u32 buf;            /* bit 0 set: IOP address */
} ChainEnt;

typedef struct {
    ChainEnt ent[65];
    sceCdRMode mode;
    u32 eedest;
} ChainPkt;

/* N command 9: sceCdStInit, sceCdStRead, ... */
typedef struct {
    u32 lbn;
    u32 sectors;
    u32 buf;
    int cmd;
    sceCdRMode mode;
} StreamPkt;

typedef struct {
    int result;
    int fsvver;
    int manver;
    int debug;
} InitRes;

extern int Kprintf(const char *, ...);                      /* sysmem 14 */
extern void FlushDcache(void);                              /* loadcore 5 */
extern int RegisterLibraryEntries(void *);                  /* loadcore 6 */
extern int ReleaseLibraryEntries(void *);                   /* loadcore 7 */
extern int *QueryBootMode(int);                             /* loadcore 12 */
extern int CpuEnableIntr(void);                             /* intrman 9 */
extern int CpuSuspendIntr(int *);                           /* intrman 17 */
extern int CpuResumeIntr(int);                              /* intrman 18 */
extern int printf(const char *, ...);                       /* stdio 4 */
extern int CreateThread(ThreadParam *);                     /* thbase 4 */
extern int DeleteThread(int);                               /* thbase 5 */
extern int StartThread(int, void *);                        /* thbase 6 */
extern int ExitDeleteThread(void);                          /* thbase 9 */
extern int TerminateThread(int);                            /* thbase 10 */
extern int ChangeThreadPriority(int, int);                  /* thbase 14 */
extern int GetThreadId(void);                               /* thbase 20 */
extern int ReferThreadStatus(int, ThreadInfo *);            /* thbase 22 */
extern int DelayThread(int);                                /* thbase 33 */
extern int SetAlarm(SysClock *, unsigned int (*)(void *), void *);  /* thbase 35 */
extern int iSetAlarm(SysClock *, unsigned int (*)(void *), void *); /* thbase 36 */
extern int CancelAlarm(unsigned int (*)(void *), void *);   /* thbase 37 */
extern int iCancelAlarm(unsigned int (*)(void *), void *);  /* thbase 38 */
extern int ClearEventFlag(int, u32);                        /* thevent 8 */
extern int WaitEventFlag(int, u32, int, u32 *);             /* thevent 10 */
extern int sceSifSendCmd(u32, void *, int, void *, void *, int);    /* sifcmd 12 */
extern void sceSifInitRpc(int);                             /* sifcmd 14 */
extern void sceSifRegisterRpc(SifRpcServerData_t *, u32, void *(*)(int, void *, int), void *, void *, void *,
                              SifRpcDataQueue_t *);         /* sifcmd 17 */
extern void sceSifSetRpcQueue(SifRpcDataQueue_t *, int);    /* sifcmd 19 */
extern void sceSifRpcLoop(SifRpcDataQueue_t *);             /* sifcmd 22 */
extern void sceSifRemoveRpc(SifRpcServerData_t *, SifRpcDataQueue_t *);     /* sifcmd 24 */
extern void sceSifRemoveRpcQueue(SifRpcDataQueue_t *);      /* sifcmd 25 */
extern void sceSifInit(void);                               /* sifman 5 */
extern int sceSifSetDma(SifDmaTransfer_t *, int);           /* sifman 7 */
extern int sceSifDmaStat(int);                              /* sifman 8 */
extern int sceSifCheckInit(void);                           /* sifman 29 */
extern int strncmp(const char *, const char *, unsigned int);   /* sysclib 29 */
extern long strtol(const char *, char **, int);             /* sysclib 36 */
extern void *memcpy(void *, const void *, unsigned int);    /* always expanded inline here */
extern int sceCdInit(int);                                  /* cdvdman 4 */
extern int sceCdStandby(void);                              /* cdvdman 5 */
extern int sceCdRead(u32, u32, void *, sceCdRMode *);       /* cdvdman 6 */
extern int sceCdSeek(u32);                                  /* cdvdman 7 */
extern int sceCdGetError(void);                             /* cdvdman 8 */
extern int sceCdGetToc(u8 *);                               /* cdvdman 9 */
extern int sceCdSearchFile(void *, const char *);           /* cdvdman 10 */
extern int sceCdSync(int);                                  /* cdvdman 11 */
extern int sceCdGetDiskType(void);                          /* cdvdman 12 */
extern int sceCdTrayReq(int, u32 *);                        /* cdvdman 14 */
extern int sceCdStop(void);                                 /* cdvdman 15 */
extern u32 sceCdPosToInt(u8 *);                             /* cdvdman 16 */
extern int sceCdCheckCmd(void);                             /* cdvdman 21 */
extern int sceCdRI(u8 *, u32 *);                            /* cdvdman 22 */
extern int sceCdReadClock(void *);                          /* cdvdman 24 */
extern int sceCdStatus(void);                               /* cdvdman 28 */
extern int sceCdApplySCmd(u8, void *, u16, void *);         /* cdvdman 29 */
extern int sceCdPause(void);                                /* cdvdman 38 */
extern int sceCdBreak(void);                                /* cdvdman 39 */
extern u32 sceCdGetReadPos(void);                           /* cdvdman 44 */
extern int sceCdNop(void);                                  /* cdvdman 46 */
extern char *sceGetFsvRbuf(void);                           /* cdvdman 47 */
extern int sceCdstm0Cb(unsigned int (*)(void *));           /* cdvdman 49 */
extern int sceCdSC(int, int *);                             /* cdvdman 50 */
extern int sceCdApplyNCmd(u8, void *, u16);                 /* cdvdman 54 */
extern int sceCdRead0(u32, u32, void *, sceCdRMode *);      /* cdvdman 62 */
extern int sceCdRV(u32, u32, void *, sceCdRMode *);         /* cdvdman 63 */
extern int sceCdRM(u8 *, u32 *);                            /* cdvdman 64 */
extern int sceCdPowerOff(u32 *);                            /* cdvdman 74 */
extern int sceCdMmode(int);                                 /* cdvdman 75 */
extern int sceCdSetTimeout(int, int);                       /* cdvdman 81 */

extern u32 optimized_memcpy(void *, const void *, u32);     /* memcpy.S */
extern char _exp_cdvdfsv[];

ModuleInfo Module = { "cdvd_ee_driver", 0x0216 };

/* the CD/DVD drive registers; +0x05 N command status, +0x0A S status, +0x0F disc type */
volatile u8 *const cdvd_regs = (volatile u8 *)0xBF402000;

static int cdvdfsv_init(void);
static int cdvdfsv_main_th(void *arg);
static void cdvdfsv_parseargs(int ac, char **av);
static void cdvdfsv_poffloop(void);
static int cdvdfsv_rpc1_th(void *arg);
static int cdvdfsv_rpc2_th(void *arg);
static unsigned int read_timeout_alarm_cb(void *userdata);
static unsigned int stm_intr_cb(void *userdata);
int sceCdChangeThreadPriority(int priority);

static int g_cdvdfsv_def_pri = 81;
static int g_verbose_level = 0;
static int g_cdvdfsv_spinctl = -1;
static int g_cdvdfsv_nopocm = 0;
static int g_cdvdfsv_plbreak = 0;
static int g_cdvdfsv_rpc5flg = 0;
static int g_cdvdfsv_rpc3flg = 0;
static int g_cdvdfsv_r2retry = 0;
static int g_cdvdfsv_r2count = 0;
static volatile u32 g_stm_bufmax = 0;
static volatile u32 g_stm_banksize = 0;
static volatile u32 g_stm_bankcnt = 0;
static volatile u32 g_stm_buf = 0;
static volatile u32 g_stm_banksecs = 0;
static int g_stm_err = 0;
static volatile int g_stm_err2 = 0;
static int g_stm_retry = 0;

char *g_cdvdfsv_fsvrbuf[2];
/* An unreferenced 4-byte common after g_cdvdfsv_fsvrbuf in .sbss.
   DEBT(ORDER): modern ld lays small commons out in hash order of their names, not in definition order as
   Sony's linker did; this name happens to sort after g_cdvdfsv_fsvrbuf (g_cdvdfsv_unused sorts before). */
int g_cdvdfsv_spare;
char g_cdvdfsv_rbuf[17 * 2340];

static SysClock g_cdvdfsv_read_timeout;
static int g_cdvdman_intr_evfid;
static int g_cdvdfsv_thids[3];
static InitRes g_cdvdfsv_initres;
static ReadAlign g_cdvdfsv_eereadx;
static SifRpcDataQueue_t g_rpc_qdata2;
static SifRpcDataQueue_t g_rpc_qdata1;
static SifRpcServerData_t g_rpc_sdata1;
static SifRpcServerData_t g_rpc_sdata4;
static SifRpcServerData_t g_rpc_sdata5;
static SifRpcServerData_t g_rpc_sdata2;
static SifRpcServerData_t g_rpc_sdata3;
static int g_cdvdfsv_srchres[4];
static u32 g_cdvdfsv_readpos;
static int g_cdvdfsv_rderror;
static volatile u8 g_stm_used[512];
static volatile u32 g_stm_lbn;
static volatile u32 g_stm_pp;
static volatile u32 g_stm_gp;
static volatile u32 g_stm_off;
static volatile sceCdRMode g_stm_rmode;
static volatile int g_stm_state;
static int g_diskready_res[4];
static int g_crr[16];
static int g_outbuf[258];
static int g_rpc_buffer3[260];
static int g_rpc_buffer5[256];
static int g_rpc_buffer1[4];
static int g_rpc_buffer4[74];
static int g_rpc_buffer2[4];

/* no do { } while (0) wrapper: its loop notes change the code (the first test stays apart from the prologue) */
#define VERBOSE_PRINTF(args) if (g_verbose_level > 0) printf args
#define VERBOSE_KPRINTF(args) if (g_verbose_level > 0) Kprintf args

static int cdvdfsv_cleanuprpc(void)
{
    int i;

    sceSifRemoveRpc(&g_rpc_sdata1, &g_rpc_qdata1);
    sceSifRemoveRpc(&g_rpc_sdata2, &g_rpc_qdata1);
    sceSifRemoveRpc(&g_rpc_sdata3, &g_rpc_qdata1);
    sceSifRemoveRpc(&g_rpc_sdata4, &g_rpc_qdata2);
    sceSifRemoveRpc(&g_rpc_sdata5, &g_rpc_qdata2);
    sceSifRemoveRpcQueue(&g_rpc_qdata1);
    sceSifRemoveRpcQueue(&g_rpc_qdata2);
    g_cdvdfsv_plbreak = 1;
    g_cdvdfsv_nopocm = 1;
    for (i = 0; i < 3; i++) {
        TerminateThread(g_cdvdfsv_thids[i]);
        DeleteThread(g_cdvdfsv_thids[i]);
    }
    return 1;
}

int _start(int ac, char **av)
{
    int state;
    int ret;

    if (ac >= 0) {
        if (RegisterLibraryEntries(_exp_cdvdfsv) != 0)
            return 1;
        g_cdvdfsv_fsvrbuf[0] = sceGetFsvRbuf();
        g_cdvdfsv_fsvrbuf[1] = g_cdvdfsv_rbuf;
        cdvdfsv_parseargs(ac, av);
        cdvdfsv_init();
        return 2;
    }
    if (g_cdvdfsv_rpc5flg != 0 || g_cdvdfsv_rpc3flg != 0 || !cdvdfsv_cleanuprpc())
        return 2;
    CpuSuspendIntr(&state);
    ret = ReleaseLibraryEntries(_exp_cdvdfsv);
    CpuResumeIntr(state);
    if (ret == 0 || ret == -213)
        return 1;
    Kprintf("ReleaseLibraryEntries Error code %d\n", ret);
    return 2;
}

static int cdvdfsv_init(void)
{
    ThreadParam th;
    int *bm;

    FlushDcache();
    bm = QueryBootMode(3);
    if (bm != 0 && (bm[1] & 2) != 0) {
        printf(" No cdvd driver \n");
        return 1;
    }
    CpuEnableIntr();
    th.attr = 0x02000000;
    th.entry = cdvdfsv_main_th;
    th.stacksize = 0x800;
    th.option = 0;
    th.priority = g_cdvdfsv_def_pri - 1;
    g_cdvdfsv_thids[0] = CreateThread(&th);
    if (g_cdvdfsv_thids[0] > 0) {
        StartThread(g_cdvdfsv_thids[0], 0);
        return 0;
    }
    return 1;
}

static int cdvdfsv_main_th(void *arg)
{
    ThreadParam th2;
    ThreadParam th1;
    int id1;
    int id2;

    if (!sceSifCheckInit())
        sceSifInit();
    sceSifInitRpc(0);
    printf("cdvd driver module version 0.1.1 (C)SCEI\n");
    th1.attr = 0x02000000;
    th1.entry = cdvdfsv_rpc1_th;
    th1.stacksize = 6400;
    th1.option = 0;
    th1.priority = g_cdvdfsv_def_pri;
    id1 = CreateThread(&th1);
    StartThread(id1, 0);
    g_cdvdfsv_thids[1] = id1;
    th2.attr = 0x02000000;
    th2.entry = cdvdfsv_rpc2_th;
    th2.stacksize = 6400;
    th2.option = 0;
    th2.priority = g_cdvdfsv_def_pri;
    id2 = CreateThread(&th2);
    StartThread(id2, 0);
    g_cdvdfsv_thids[2] = id2;
    cdvdfsv_poffloop();
    ExitDeleteThread();
    return 0;
}

void cdvdfsv_dummyentry(void)
{
    VERBOSE_PRINTF(("Dummy Entry Called\n"));
}

static void cdvdfsv_parseargs(int ac, char **av)
{
    int i;

    g_cdvdfsv_def_pri = 81;
    for (i = 1; i < ac; i++) {
        if (!strncmp(av[i], "thpri=", 6)) {
            int pri = strtol(av[i] + 6, 0, 10);

            if ((u32)(pri - 9) >= 115) {
                printf("Cdvdfsv:thpri=%d Illegal priority\n", pri);
                pri = 81;
            }
            if (pri == 9)
                pri = 10;
            g_cdvdfsv_def_pri = pri;
        }
    }
}

int sceCdChangeThreadPriority(int priority)
{
    ThreadInfo info;

    if ((u32)(priority - 9) >= 115)
        return -403;
    if (priority == 9)
        priority = 10;
    ReferThreadStatus(0, &info);
    ChangeThreadPriority(0, 8);
    ChangeThreadPriority(g_cdvdfsv_thids[0], priority - 1);
    ChangeThreadPriority(g_cdvdfsv_thids[2], priority);
    ChangeThreadPriority(g_cdvdfsv_thids[1], priority);
    return 0;
}

static void *cbrpc_rpc1_cdinit(int fno, void *buffer, int length)
{
    int scres;

    VERBOSE_PRINTF(("sceCdInit call\n"));
    sceCdInit(*(int *)buffer);
    g_cdvdfsv_spinctl = -1;
    if (g_verbose_level != 0)
        g_cdvdfsv_initres.debug = 254;
    else
        g_cdvdfsv_initres.debug = 0;
    g_cdvdfsv_initres.fsvver = Module.version;
    g_cdvdfsv_initres.manver = sceCdSC(-9, &scres);
    VERBOSE_PRINTF(("sceCdInit end\n"));
    g_cdvdfsv_initres.result = 1;
    return &g_cdvdfsv_initres;
}

static void cdvdfsv_rpc3_16_break(void *inbuf, int buflen, int *outbuf)
{
    VERBOSE_PRINTF(("sceCdAbort call\n"));
    sceCdBreak();
    outbuf[0] = 1;
}

static void *cbrpc_rpc4_fscall(int fno, void *buffer, int length)
{
    static SifDmaTransfer_t g_cdvdfsv_fssdd;
    int state;
    int r;

    VERBOSE_PRINTF(("search file name %s call struct_siz %d\n", (char *)buffer + 36, length));
    if (length == 296) {
        r = sceCdSearchFile(buffer, (char *)buffer + 36);
        g_cdvdfsv_fssdd.src = buffer;
        g_cdvdfsv_fssdd.dest = *(void **)((char *)buffer + 292);
        g_cdvdfsv_fssdd.size = 36;
    } else {
        printf("Warning sceCdSearchFile: Called from Old liblary.\n");
        r = sceCdSearchFile(buffer, (char *)buffer + 32);
        g_cdvdfsv_fssdd.src = buffer;
        g_cdvdfsv_fssdd.dest = *(void **)((char *)buffer + 288);
        g_cdvdfsv_fssdd.size = 32;
    }
    g_cdvdfsv_fssdd.attr = 0;
    CpuSuspendIntr(&state);
    sceSifSetDma(&g_cdvdfsv_fssdd, 1);
    CpuResumeIntr(state);
    g_cdvdfsv_srchres[0] = r;
    return g_cdvdfsv_srchres;
}

static unsigned int read_timeout_alarm_cb(void *userdata)
{
    SysClock *clock = userdata;

    Kprintf("Read Time Out %d(msec)\n", clock->lo / 0x9000);
    return !sceCdBreak();
}

static void cdvdfsv_rpc5_0D_iopmread(const ReadPkt *inbuf, int buflen, void *outbuf)
{
    static SifDmaTransfer_t g_cdvdfsv_iomrsdd;
    int scres;
    int state;
    int cmd_error;
    int trid;
    const ReadPkt *pkt;

    pkt = inbuf;
    g_cdvdfsv_rderror = 254;
    g_cdvdfsv_read_timeout.hi = 0;
    g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-15, &scres);
    g_cdvdfsv_iomrsdd.src = &g_cdvdfsv_readpos;
    g_cdvdfsv_iomrsdd.dest = (void *)inbuf->eedest;
    g_cdvdfsv_iomrsdd.size = 4;
    g_cdvdfsv_iomrsdd.attr = 0;
    VERBOSE_PRINTF(("sceCdReadIOPm addr= 0x%08x sector= %d\n", inbuf->buf, inbuf->sectors));
    cmd_error = sceCdRead(pkt->lbn, pkt->sectors, (void *)pkt->buf, (sceCdRMode *)&pkt->mode);
    while (sceCdSync(1)) {
        g_cdvdfsv_readpos = sceCdGetReadPos();
        do {
            CpuSuspendIntr(&state);
            trid = sceSifSetDma(&g_cdvdfsv_iomrsdd, 1);
            CpuResumeIntr(state);
        } while (!trid);
        DelayThread(8000);
        while (sceSifDmaStat(trid) >= 0)
            ;
    }
    if (sceCdGetError() != 0 || !cmd_error) {
        if (!cmd_error)
            sceCdSC(-2, &g_cdvdfsv_rderror);
        VERBOSE_PRINTF(("Read error return code %d error code %x cmd error %d\n", sceCdCheckCmd(), sceCdGetError(),
                        cmd_error));
    }
}

#define SEND_DMA(sdd, n, extra)                 \
    do {                                        \
        CpuSuspendIntr(&state);                 \
        trid = sceSifSetDma(sdd, n);            \
        extra;                                  \
        CpuResumeIntr(state);                   \
    } while (!trid)

/* N command 1 for CDs: the middle part is read 16 sectors at a time into two alternating buffers; while one
   read is running, the previous buffer is sent to the EE */
static void cdvdfsv_rpc5_01_readee(const ReadPkt *inbuf, int buflen, void *outbuf)
{
    static SifDmaTransfer_t g_cdvdfsv_rdp2sdd;
    static SifDmaTransfer_t g_cdvdfsv_eerpsdd;
    int scres;
    int state;
    u32 buf_offs;
    u32 addr, all, n;
    u32 secsize;
    u32 bsize;
    u32 daddr;
    u32 nsec;
    u32 sectors;
    u32 cur;
    u32 secoff;
    u32 size, prevsize;
    u32 i;
    int bank;
    int obank;
    int cmd_error;
    int trid;
    u32 psize, ssize;
    u32 paddr, saddr;
    int first;
    u32 lbn, endlbn;
    const ReadPkt *pkt;
    sceCdRMode *rmode;

    pkt = inbuf;
    g_cdvdfsv_read_timeout.hi = 0;
    g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-15, &scres);
    g_cdvdfsv_rderror = 254;
    addr = pkt->buf;
    nsec = pkt->sectors;
    lbn = pkt->lbn;
    rmode = (sceCdRMode *)&pkt->mode;
    g_cdvdfsv_eerpsdd.src = &g_cdvdfsv_readpos;
    g_cdvdfsv_eerpsdd.dest = (void *)pkt->eedest;
    g_cdvdfsv_eerpsdd.size = 4;
    g_cdvdfsv_eerpsdd.attr = 0;
    switch (rmode->datapattern) {
    case 1:
        secsize = 2328;
        break;
    case 2:
        secsize = 2340;
        break;
    case 0:
    default:
        secsize = 2048;
        break;
    }
    if (g_cdvdfsv_spinctl != -1) {
        VERBOSE_PRINTF(("spin chg= %d\n", g_cdvdfsv_spinctl));
        rmode->spindlctrl = g_cdvdfsv_spinctl;
    }
    all = secsize * nsec;
    endlbn = pkt->lbn + pkt->sectors;
    buf_offs = 0;
    if ((addr & 0x3f) != 0)
        psize = ((addr & ~0x3f) + 0x40) - addr;
    else
        psize = 0;
    paddr = addr;
    daddr = addr + psize;
    bsize = ((addr + all) & ~0x3f) - daddr;
    saddr = daddr + bsize;
    ssize = addr + all - saddr;
    secoff = 0;
    if (psize != 0) {
        sectors = 2;
        if (endlbn < lbn + buf_offs / secsize + 2)
            sectors = 1;
        VERBOSE_PRINTF(("0 CD_READ LBN= %d sectors= %d all= %d\n", lbn + buf_offs / secsize, sectors, nsec));
        cmd_error = sceCdRead0(lbn + buf_offs / secsize, sectors, g_cdvdfsv_fsvrbuf[0], rmode);
        sceCdSync(3);
        if (sceCdGetError() != 0 || !cmd_error) {
            if (!cmd_error)
                sceCdSC(-2, &g_cdvdfsv_rderror);
            VERBOSE_PRINTF(("Read error return code %d error code %x cmd error %d\n", sceCdCheckCmd(),
                            sceCdGetError(), cmd_error));
            psize = 0;
            goto end;
        }
        for (i = 0; i < psize; i++)
            g_cdvdfsv_eereadx.pbuf1[i] = g_cdvdfsv_fsvrbuf[0][i];
        buf_offs += psize;
    }
    bank = 0;
    first = 0;
    prevsize = 0;
    while (bsize != 0) {
        if (g_cdvdfsv_spinctl != -1) {
            VERBOSE_PRINTF(("spin chg= %d\n", g_cdvdfsv_spinctl));
            rmode->spindlctrl = g_cdvdfsv_spinctl;
        }
        secoff = buf_offs % secsize;
        cur = lbn + buf_offs / secsize;
        if (secsize * 16 < bsize) {
            if ((cur & 0xf) != 0) {
                sectors = 16 - (cur & 0xf);
                size = secsize * sectors;
                if (secoff != 0)
                    sectors++;
            } else {
                size = secsize * 16;
                sectors = 16;
                if (secoff != 0)
                    sectors++;
            }
        } else {
            n = bsize / secsize;
            size = bsize;
            if (bsize % secsize != 0)
                n++;
            sectors = n + (secoff != 0);
        }
        if (endlbn < cur + sectors)
            sectors = endlbn - (lbn + buf_offs / secsize);
        cmd_error = sceCdRead0(cur, sectors, g_cdvdfsv_fsvrbuf[bank], rmode);
        if (cmd_error)
            SetAlarm(&g_cdvdfsv_read_timeout, read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        if (first) {
            obank = bank ^ 1;
            if ((secoff & 3) != 0) {
                optimized_memcpy(g_cdvdfsv_fsvrbuf[obank], g_cdvdfsv_fsvrbuf[obank] + secoff, prevsize);
                g_cdvdfsv_rdp2sdd.src = g_cdvdfsv_fsvrbuf[obank];
            } else {
                g_cdvdfsv_rdp2sdd.src = g_cdvdfsv_fsvrbuf[obank] + secoff;
            }
            g_cdvdfsv_rdp2sdd.dest = (void *)daddr;
            g_cdvdfsv_rdp2sdd.size = prevsize;
            g_cdvdfsv_rdp2sdd.attr = 0;
            g_cdvdfsv_readpos = buf_offs - prevsize;
            SEND_DMA(&g_cdvdfsv_rdp2sdd, 1, sceSifSetDma(&g_cdvdfsv_eerpsdd, 1));
            daddr += prevsize;
        }
        if (first) {
            while (sceSifDmaStat(trid) >= 0)
                ;
        }
        sceCdSync(0);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        if (sceCdGetError() != 0 || !cmd_error) {
            if (!cmd_error)
                sceCdSC(-2, &g_cdvdfsv_rderror);
            VERBOSE_PRINTF(("Read error return code %d error code %x cmd error %d\n", sceCdCheckCmd(),
                            sceCdGetError(), cmd_error));
            goto end;
        }
        prevsize = size;
        bsize -= size;
        bank ^= 1;
        first = 1;
        buf_offs += prevsize;
    }
    obank = bank ^ 1;
    if ((secoff & 3) != 0) {
        optimized_memcpy(g_cdvdfsv_fsvrbuf[obank], g_cdvdfsv_fsvrbuf[obank] + secoff, prevsize);
        g_cdvdfsv_rdp2sdd.src = g_cdvdfsv_fsvrbuf[obank];
    } else {
        g_cdvdfsv_rdp2sdd.src = g_cdvdfsv_fsvrbuf[obank] + secoff;
    }
    g_cdvdfsv_rdp2sdd.dest = (void *)daddr;
    g_cdvdfsv_rdp2sdd.size = prevsize;
    g_cdvdfsv_rdp2sdd.attr = 0;
    g_cdvdfsv_readpos = buf_offs - prevsize;
    SEND_DMA(&g_cdvdfsv_rdp2sdd, 1, sceSifSetDma(&g_cdvdfsv_eerpsdd, 1));
    while (sceSifDmaStat(trid) >= 0)
        ;
    if (ssize != 0) {
        sectors = 2;
        secoff = buf_offs % secsize;
        if (endlbn < lbn + buf_offs / secsize + 2)
            sectors = 1;
        VERBOSE_PRINTF(("2 CD_READ LBN= %d sectors= %d\n", lbn + buf_offs / secsize, sectors));
        cmd_error = sceCdRead0(lbn + buf_offs / secsize, sectors, g_cdvdfsv_fsvrbuf[0], rmode);
        sceCdSync(3);
        if (sceCdGetError() != 0 || !cmd_error) {
            if (!cmd_error)
                sceCdSC(-2, &g_cdvdfsv_rderror);
            ssize = 0;
            VERBOSE_PRINTF(("Read error return code %d error code %x cmd error %d\n", sceCdCheckCmd(),
                            sceCdGetError(), cmd_error));
        }
        for (i = 0; i < ssize; i++)
            g_cdvdfsv_eereadx.pbuf2[i] = g_cdvdfsv_fsvrbuf[0][secoff + i];
        buf_offs += ssize;
    }
end:
    g_cdvdfsv_eereadx.b1len = psize;
    g_cdvdfsv_eereadx.b2len = ssize;
    g_cdvdfsv_eereadx.b1dst = paddr;
    g_cdvdfsv_eereadx.b2dst = saddr;
    g_cdvdfsv_rdp2sdd.src = &g_cdvdfsv_eereadx;
    g_cdvdfsv_readpos = buf_offs;
    g_cdvdfsv_rdp2sdd.dest = (void *)pkt->eeremaindest;
    g_cdvdfsv_rdp2sdd.size = sizeof(g_cdvdfsv_eereadx);
    g_cdvdfsv_rdp2sdd.attr = 0;
    SEND_DMA(&g_cdvdfsv_rdp2sdd, 1, sceSifSetDma(&g_cdvdfsv_eerpsdd, 1));
    while (sceSifDmaStat(trid) >= 0)
        ;
    g_cdvdfsv_spinctl = -1;
    VERBOSE_PRINTF(("read end\n"));
    memcpy(outbuf, &buf_offs, 4);
}

/* one read for the DVD paths, with the sector IDs checked: on a mismatch the read is retried 16, 32 and 48
   sectors away (up to 5 rounds) */
static int readproc1(u32 lsn, u32 nsec, void *buf, sceCdRMode *rmode, int ps2dvd)
{
    static int g_cdvdfsv_dvdlayer;
    u8 pos[4];
    int scres;
    int cmd_error;
    u32 i;

    g_cdvdfsv_read_timeout.hi = 0;
    g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-15, &scres);
    g_cdvdfsv_rderror = 253;
    g_cdvdfsv_r2retry = 0;
    g_cdvdfsv_r2count = 0;
    for (;;) {
        if (lsn < 48) {
            if (!ps2dvd)
                cmd_error = sceCdRead0(lsn + g_cdvdfsv_r2retry * 16, nsec, buf, rmode);
            else
                cmd_error = sceCdRV(lsn + g_cdvdfsv_r2retry * 16, nsec, buf, rmode);
        } else {
            if (!ps2dvd)
                cmd_error = sceCdRead0(lsn - g_cdvdfsv_r2retry * 16, nsec, buf, rmode);
            else
                cmd_error = sceCdRV(lsn - g_cdvdfsv_r2retry * 16, nsec, buf, rmode);
        }
        if (cmd_error)
            SetAlarm(&g_cdvdfsv_read_timeout, read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        sceCdSync(5);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        if (sceCdGetError() != 0 || !cmd_error || g_cdvdfsv_r2count >= 5) {
            VERBOSE_PRINTF(("Read error return code %d error code %x cmd error %d\n", sceCdCheckCmd(),
                            sceCdGetError(), cmd_error));
            if ((!cmd_error || g_cdvdfsv_r2count >= 5) && sceCdGetError() == 0)
                sceCdSC(-2, &g_cdvdfsv_rderror);
            return 0;
        }
        for (i = 0; i < nsec; i++) {
            u32 id;

            if (!ps2dvd) {
                u8 *p = (u8 *)buf + i * 2340;

                pos[0] = p[0];
                pos[1] = p[1];
                pos[2] = p[2];
                id = sceCdPosToInt(pos);
            } else {
                u8 *p = (u8 *)buf + i * 2064;

                id = p[3];
                id += p[2] << 8;
                id += p[1] << 16;
                id -= 0x30000;
                g_cdvdfsv_dvdlayer = p[0] & 1;
            }
            if (id != lsn + i)
                break;
        }
        if (g_cdvdfsv_dvdlayer && ps2dvd)
            rmode->spindlctrl = 0;
        if (i == nsec)
            return 1;
        if (g_cdvdfsv_dvdlayer && ps2dvd)
            return 1;
        if (g_cdvdfsv_r2retry == 0) {
            g_cdvdfsv_r2retry = 3;
            g_cdvdfsv_r2count++;
        }
        g_cdvdfsv_r2retry--;
    }
}

/* N command 1 for DVDs (ps2dvd: DVD sectors of 2064 bytes, read with sceCdRV) and for discs whose ID check
   is on: one buffer, each read is sent before the next one starts */
static void cdvdfsv_rpc5_01_readee_dvd(const ReadPkt *inbuf, int buflen, void *outbuf, int ps2dvd)
{
    static sceCdRMode g_cdvdfsv_rmodeee;
    static SifDmaTransfer_t g_cdvdfsv_datasdd;
    static SifDmaTransfer_t g_cdvdfsv_eerpsdd2;
    static SifDmaTransfer_t g_cdvdfsv_multi_dmat[17];
    int sector_sizes[2];
    int scres;
    int state;
    u32 buf_offs;
    u32 addr, all, n;
    u32 secsize;
    u32 bsize;
    u32 nsec;
    u32 sectors;
    u32 cur;
    u32 secoff;
    u32 size, dsize;
    u32 i, j, cnt;
    u32 rest;
    char *src, *dst;
    int trid;
    u32 psize, ssize;
    u32 paddr, daddr, saddr;
    int datapattern;
    u32 lbn, endlbn;
    const ReadPkt *pkt;

    /* DEBT(FAKE): the setup is wrapped in do { } while (0). The loop notes it leaves keep the scheduler from
       moving these insns above the register saves and end the CSE path before the datapattern switch, as in
       the original (the datapattern is reloaded from its stack slot there); the original construct is unknown. */
    do {
        pkt = inbuf;
        sector_sizes[0] = 2340;
        sector_sizes[1] = 2064;
        g_cdvdfsv_read_timeout.hi = 0;
        g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-15, &scres);
        addr = pkt->buf;
        nsec = pkt->sectors;
        lbn = pkt->lbn;
        g_cdvdfsv_rmodeee = pkt->mode;
        g_cdvdfsv_eerpsdd2.src = &g_cdvdfsv_readpos;
        g_cdvdfsv_eerpsdd2.dest = (void *)pkt->eedest;
        g_cdvdfsv_eerpsdd2.size = 4;
        g_cdvdfsv_eerpsdd2.attr = 0;
        secsize = 2048;
    } while (0);
    if (!ps2dvd) {
        datapattern = g_cdvdfsv_rmodeee.datapattern;
        switch (datapattern) {
        case 1:
            secsize = 2328;
            break;
        case 2:
            secsize = 2340;
            break;
        case 0:
            secsize = 2048;
            break;
        }
        g_cdvdfsv_rmodeee.datapattern = 2;
    } else {
        secsize = 2048;
        g_cdvdfsv_rmodeee.datapattern = 0;
        datapattern = 0;
    }
    if (g_cdvdfsv_spinctl != -1)
        g_cdvdfsv_rmodeee.spindlctrl = g_cdvdfsv_spinctl;
    all = secsize * nsec;
    endlbn = pkt->lbn + pkt->sectors;
    buf_offs = 0;
    if ((addr & 0x3f) != 0)
        psize = ((addr & ~0x3f) + 0x40) - addr;
    else
        psize = 0;
    paddr = addr;
    daddr = addr + psize;
    bsize = ((addr + all) & ~0x3f) - daddr;
    saddr = daddr + bsize;
    ssize = addr + all - saddr;
    VERBOSE_PRINTF(("Read_dvd-rom lsn= %d\n", lbn));
    VERBOSE_PRINTF(("f psize= %d bsize= %d ssize= %d\n", psize, bsize, ssize));
    if (psize != 0) {
        sectors = 2;
        if (endlbn < lbn + buf_offs / secsize + 2)
            sectors = 1;
        VERBOSE_PRINTF(("0 CD_READ LBN= %d sectors= %d all= %d\n", lbn + buf_offs / secsize, sectors, nsec));
        if (!readproc1(lbn + buf_offs / secsize, sectors, g_cdvdfsv_fsvrbuf[0], &g_cdvdfsv_rmodeee, ps2dvd)) {
            psize = 0;
            bsize = 0;
            goto end;
        }
        if (datapattern == 2 && !ps2dvd) {
            for (i = 0; i < psize; i++)
                g_cdvdfsv_eereadx.pbuf1[i] = g_cdvdfsv_fsvrbuf[0][i];
        } else {
            int idx = 12;

            for (i = 0; i < psize; i++) {
                if (i != 0 && i % secsize == 0)
                    idx += sector_sizes[ps2dvd] - secsize;
                g_cdvdfsv_eereadx.pbuf1[i] = g_cdvdfsv_fsvrbuf[0][idx];
                idx++;
            }
        }
        buf_offs += psize;
    }
    while (bsize != 0) {
        if (g_cdvdfsv_spinctl != -1)
            g_cdvdfsv_rmodeee.spindlctrl = g_cdvdfsv_spinctl;
        secoff = buf_offs % secsize;
        cur = lbn + buf_offs / secsize;
        if (secsize * 16 < bsize) {
            if ((cur & 0xf) != 0) {
                sectors = 16 - (cur & 0xf);
                size = secsize * sectors;
                dsize = size;
                if (secoff != 0)
                    sectors++;
            } else {
                size = secsize * 16;
                sectors = 16;
                dsize = size;
                if (secoff != 0)
                    sectors++;
            }
        } else {
            n = bsize / secsize;
            size = bsize;
            dsize = bsize;
            if (bsize % secsize != 0)
                n++;
            sectors = n + (secoff != 0);
        }
        if (endlbn < cur + sectors)
            sectors = endlbn - (lbn + buf_offs / secsize);
        if (!readproc1(cur, sectors, g_cdvdfsv_fsvrbuf[0], &g_cdvdfsv_rmodeee, ps2dvd))
            goto fail;
        g_cdvdfsv_readpos = buf_offs;
        if (datapattern == 2 && !ps2dvd) {
            if ((secoff & 3) != 0) {
                optimized_memcpy(g_cdvdfsv_fsvrbuf[0], g_cdvdfsv_fsvrbuf[0] + secoff, dsize);
                g_cdvdfsv_datasdd.src = g_cdvdfsv_fsvrbuf[0];
            } else {
                g_cdvdfsv_datasdd.src = g_cdvdfsv_fsvrbuf[0] + secoff;
            }
            g_cdvdfsv_datasdd.dest = (void *)daddr;
            g_cdvdfsv_datasdd.size = dsize;
            g_cdvdfsv_datasdd.attr = 0;
            g_cdvdfsv_readpos = buf_offs - dsize;
            SEND_DMA(&g_cdvdfsv_datasdd, 1, sceSifSetDma(&g_cdvdfsv_eerpsdd2, 1));
        } else if (secoff == 0) {
            cnt = dsize / secsize;
            for (i = 0; i < cnt; i++) {
                g_cdvdfsv_multi_dmat[i].size = secsize;
                g_cdvdfsv_multi_dmat[i].attr = 0;
                g_cdvdfsv_multi_dmat[i].src = g_cdvdfsv_fsvrbuf[0] + (i * sector_sizes[ps2dvd] + 12);
                g_cdvdfsv_multi_dmat[i].dest = (void *)(daddr + i * secsize);
            }
            SEND_DMA(g_cdvdfsv_multi_dmat, cnt, sceSifSetDma(&g_cdvdfsv_eerpsdd2, 1));
        } else {
            rest = secsize - secoff;
            dst = g_cdvdfsv_fsvrbuf[0];
            src = dst + (secoff + 12);
            optimized_memcpy(dst, src, rest);
            dst += rest;
            src += rest;
            src += sector_sizes[ps2dvd] - secsize;
            for (rest = 0; rest < 15; rest++) {
                optimized_memcpy(dst, src, secsize);
                src += secsize;
                src += sector_sizes[ps2dvd] - secsize;
                dst += secsize;
            }
            optimized_memcpy(dst, src, secoff);
            g_cdvdfsv_datasdd.src = g_cdvdfsv_fsvrbuf[0];
            g_cdvdfsv_datasdd.dest = (void *)daddr;
            g_cdvdfsv_datasdd.size = dsize;
            g_cdvdfsv_datasdd.attr = 0;
            SEND_DMA(&g_cdvdfsv_datasdd, 1, sceSifSetDma(&g_cdvdfsv_eerpsdd2, 1));
        }
        while (sceSifDmaStat(trid) >= 0)
            ;
        bsize -= size;
        daddr += dsize;
        buf_offs += size;
    }
    if (ssize != 0) {
        sectors = 2;
        secoff = buf_offs % secsize;
        if (endlbn < lbn + buf_offs / secsize + 2)
            sectors = 1;
        VERBOSE_PRINTF(("2 CD_READ LBN= %d sectors= %d\n", lbn + buf_offs / secsize, sectors));
        if (!readproc1(lbn + buf_offs / secsize, sectors, g_cdvdfsv_fsvrbuf[0], &g_cdvdfsv_rmodeee, ps2dvd)) {
fail:
            bsize = 0;
            goto end;
        }
        if (datapattern == 2 && !ps2dvd) {
            for (i = 0; i < ssize; i++)
                g_cdvdfsv_eereadx.pbuf2[i] = g_cdvdfsv_fsvrbuf[0][secoff + i];
        } else if (secoff == 0) {
            int idx = 12;

            for (i = 0; i < ssize; i++) {
                if (i != 0) {
                    if (i % secsize == 0)
                        idx += sector_sizes[ps2dvd] - secsize;
                    if ((i & 0x7ff) == 0)
                        idx += 16;
                }
                g_cdvdfsv_eereadx.pbuf2[i] = g_cdvdfsv_fsvrbuf[0][idx];
                idx++;
            }
        } else {
            rest = secsize - secoff;
            dst = (char *)g_cdvdfsv_eereadx.pbuf2;
            src = g_cdvdfsv_fsvrbuf[0] + (secoff + 12);
            for (i = 0; i < ssize;) {
                if (i % secsize == rest)
                    src += sector_sizes[ps2dvd] - secsize;
                i++;
                *dst++ = *src++;
            }
        }
        buf_offs += ssize;
    }
end:
    g_cdvdfsv_eereadx.b1len = psize;
    g_cdvdfsv_eereadx.b2len = ssize;
    g_cdvdfsv_eereadx.b1dst = paddr;
    g_cdvdfsv_eereadx.b2dst = saddr;
    VERBOSE_PRINTF(("b psize= %d bsize= %d ssize= %d\n", psize, bsize, ssize));
    g_cdvdfsv_datasdd.src = &g_cdvdfsv_eereadx;
    g_cdvdfsv_readpos = buf_offs;
    g_cdvdfsv_datasdd.dest = (void *)pkt->eeremaindest;
    g_cdvdfsv_datasdd.size = sizeof(g_cdvdfsv_eereadx);
    g_cdvdfsv_datasdd.attr = 0;
    SEND_DMA(&g_cdvdfsv_datasdd, 1, sceSifSetDma(&g_cdvdfsv_eerpsdd2, 1));
    while (sceSifDmaStat(trid) >= 0)
        ;
    g_cdvdfsv_spinctl = -1;
    VERBOSE_PRINTF(("read end\n"));
    memcpy(outbuf, &buf_offs, 4);
}

/* one sceCdReadChain entry to EE memory, CD path (two alternating buffers) */
static int cdvdfsv_chreadee(u32 lsn, u32 nsec, u32 eeaddr, sceCdRMode *rmode)
{
    static SifDmaTransfer_t g_cdvdfsv_chrdsdd;
    int scres;
    int state;
    int result;
    int first;
    u32 secsize;
    int cmd_error;
    u32 left;
    u32 offs;
    u32 sectors;
    u32 cur;
    u32 size, prevsize;
    int bank;
    int trid;
    u32 daddr;

    result = 1;
    g_cdvdfsv_read_timeout.hi = 0;
    g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-15, &scres);
    g_cdvdfsv_rderror = 254;
    switch (rmode->datapattern) {
    case 1:
        secsize = 2328;
        break;
    case 2:
        secsize = 2340;
        break;
    case 0:
        secsize = 2048;
        break;
    default:
        secsize = 2048;
        break;
    }
    left = secsize * nsec;
    offs = 0;
    daddr = eeaddr;
    bank = 0;
    first = 0;
    prevsize = 0;
    while (left != 0) {
        cur = lsn + offs / secsize;
        if (secsize * 16 < left) {
            if ((cur & 0xf) != 0) {
                sectors = 16 - (cur & 0xf);
                size = secsize * sectors;
            } else {
                size = secsize * 16;
                sectors = 16;
            }
        } else {
            sectors = left / secsize;
            size = left;
            if (left % secsize != 0)
                sectors++;
        }
        cmd_error = sceCdRead0(cur, sectors, g_cdvdfsv_fsvrbuf[bank], rmode);
        if (cmd_error)
            SetAlarm(&g_cdvdfsv_read_timeout, read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        if (first) {
            g_cdvdfsv_chrdsdd.src = g_cdvdfsv_fsvrbuf[bank ^ 1];
            g_cdvdfsv_chrdsdd.dest = (void *)daddr;
            g_cdvdfsv_chrdsdd.size = prevsize;
            g_cdvdfsv_chrdsdd.attr = 0;
            SEND_DMA(&g_cdvdfsv_chrdsdd, 1, (void)0);
            daddr += prevsize;
        }
        if (first) {
            while (sceSifDmaStat(trid) >= 0)
                ;
        }
        sceCdSync(0);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        if (sceCdGetError() != 0 || !cmd_error) {
            if (!cmd_error)
                sceCdSC(-2, &g_cdvdfsv_rderror);
            VERBOSE_PRINTF(("Read error return code %d error code %x cmd error %d\n", sceCdCheckCmd(),
                            sceCdGetError(), cmd_error));
            result = 0;
            goto end;
        }
        prevsize = size;
        offs += size;
        left -= prevsize;
        bank ^= 1;
        first = 1;
    }
    g_cdvdfsv_chrdsdd.src = g_cdvdfsv_fsvrbuf[bank ^ 1];
    g_cdvdfsv_chrdsdd.dest = (void *)daddr;
    g_cdvdfsv_chrdsdd.size = prevsize;
    g_cdvdfsv_chrdsdd.attr = 0;
    SEND_DMA(&g_cdvdfsv_chrdsdd, 1, (void)0);
    while (sceSifDmaStat(trid) >= 0)
        ;
end:
    return result;
}

/* one sceCdReadChain entry to EE memory, DVD / ID-checked path */
static int cdvdfsv_chreadee_dvd(u32 lsn, u32 nsec, u32 eeaddr, sceCdRMode *in_rmode, int ps2dvd)
{
    static SifDmaTransfer_t g_cdvdfsv_chmulti_dmat[17];
    sceCdRMode rmode;
    int scres;
    int state;
    int result;
    u32 secsize;
    u32 left;
    u32 offs;
    u32 sectors;
    u32 cur;
    u32 size, dsize;
    u32 n;
    u32 i;
    int trid;

    result = 1;
    g_cdvdfsv_read_timeout.hi = 0;
    g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-15, &scres);
    rmode = *in_rmode;
    if (!ps2dvd) {
        switch (rmode.datapattern) {
        case 1:
            secsize = 2328;
            break;
        case 2:
            secsize = 2340;
            break;
        case 0:
        default:
            secsize = 2048;
            break;
        }
        rmode.datapattern = 2;
    } else {
        secsize = 2048;
        rmode.datapattern = 0;
    }
    left = secsize * nsec;
    offs = 0;
    while (left != 0) {
        cur = lsn + offs / secsize;
        if (secsize * 16 < left) {
            if ((cur & 0xf) != 0) {
                sectors = 16 - (cur & 0xf);
                size = secsize * sectors;
                dsize = size;
            } else {
                size = secsize * 16;
                dsize = size;
                sectors = 16;
            }
        } else {
            sectors = left / secsize;
            size = left;
            dsize = left;
            if (left % secsize != 0)
                sectors++;
        }
        if (!readproc1(cur, sectors, g_cdvdfsv_fsvrbuf[0], &rmode, ps2dvd)) {
            result = 0;
            break;
        }
        n = dsize / secsize;
        for (i = 0; i < n; i++) {
            g_cdvdfsv_chmulti_dmat[i].size = secsize;
            g_cdvdfsv_chmulti_dmat[i].attr = 0;
            if (!ps2dvd)
                g_cdvdfsv_chmulti_dmat[i].src = g_cdvdfsv_fsvrbuf[0] + (i * 2340 + 12);
            else
                g_cdvdfsv_chmulti_dmat[i].src = g_cdvdfsv_fsvrbuf[0] + (i * 2064 + 12);
            g_cdvdfsv_chmulti_dmat[i].dest = (void *)(eeaddr + i * secsize);
        }
        SEND_DMA(g_cdvdfsv_chmulti_dmat, n, (void)0);
        while (sceSifDmaStat(trid) >= 0)
            ;
        eeaddr += dsize;
        left -= size;
        offs += size;
    }
    return result;
}

static void cdvdfsv_rpc5_0F_readchain(ChainPkt *inbuf, int buflen, void *outbuf)
{
    static SifDmaTransfer_t g_cdvdfsv_chrpsdd;
    int scres;
    int state;
    sceCdRMode *rmode;
    ChainPkt *pkt;
    u32 secsize;
    u32 i;
    int trid;

    g_cdvdfsv_rderror = 254;
    pkt = inbuf;
    g_cdvdfsv_chrpsdd.src = &g_cdvdfsv_readpos;
    g_cdvdfsv_chrpsdd.dest = (void *)pkt->eedest;
    rmode = &pkt->mode;
    g_cdvdfsv_readpos = 0;
    g_cdvdfsv_chrpsdd.size = 4;
    g_cdvdfsv_chrpsdd.attr = 0;
    switch (rmode->datapattern) {
    case 1:
        secsize = 2328;
        break;
    case 2:
        secsize = 2340;
        break;
    case 0:
    default:
        secsize = 2048;
        break;
    }
    for (i = 0; i < 64; i++) {
        u32 buf = pkt->ent[i].buf;
        u32 lsn = pkt->ent[i].lbn;
        u32 nsec = pkt->ent[i].sectors;

        if (lsn == (u32)-1 || nsec == (u32)-1 || buf == (u32)-1)
            break;
        if ((buf & 1) != 0) {
            buf &= ~1;
            VERBOSE_PRINTF(("ReadChain lsn= %d nsec= %d buf= %08x secsize= %d\n", lsn, nsec, buf,
                            rmode->datapattern));
            buf = sceCdRead(lsn, nsec, (void *)buf, rmode);
            if (buf == 1) {
                sceCdSync(0);
                buf = sceCdGetError() == 0;
            } else {
                sceCdSC(-2, &g_cdvdfsv_rderror);
            }
        } else {
            VERBOSE_PRINTF(("ReadChain EE  Memory addr= 0x%08x sector= %d\n", lsn, nsec));
            if (cdvd_regs[0x0f] == 0x14) {
                if (rmode->spindlctrl == 1) {
                    if (!sceCdSC(-4, &scres)) {
                        buf = cdvdfsv_chreadee_dvd(lsn, nsec, buf, rmode, 1);
                    } else {
                        if (rmode->spindlctrl == 1)
                            rmode->spindlctrl = 0;
                        buf = cdvdfsv_chreadee(lsn, nsec, buf, rmode);
                    }
                } else {
                    buf = cdvdfsv_chreadee(lsn, nsec, buf, rmode);
                }
            } else {
                if (!sceCdSC(-4, &scres)) {
                    buf = cdvdfsv_chreadee_dvd(lsn, nsec, buf, rmode, 0);
                } else {
                    if (rmode->spindlctrl == 1)
                        rmode->spindlctrl = 0;
                    buf = cdvdfsv_chreadee(lsn, nsec, buf, rmode);
                }
            }
        }
        if (!buf) {
            VERBOSE_PRINTF(("ReadChain error code= 0x%02x\n", sceCdGetError()));
            break;
        }
        g_cdvdfsv_readpos += nsec * secsize;
        SEND_DMA(&g_cdvdfsv_chrpsdd, 1, (void)0);
        while (sceSifDmaStat(trid) >= 0)
            ;
    }
}

/* N command 9: the stream reader. The stream buffer (in EE-less IOP memory given by sceCdStInit) is a ring of
   banks; stm_intr_cb fills them from the read-end callback / alarm, sceCdStRead empties them to the EE. */
static void cdvdfsv_rpc5_09_stream(const StreamPkt *inbuf, int buflen, void *outbuf)
{
    static SifDmaTransfer_t g_cdvdfsv_stmsdd;
    int retval;
    int state;
    u32 i;
    u32 buf;
    u32 nbytes;
    int cmd;
    u32 lbn;
    int trid;
    int started;
    u32 left;
    u32 size;
    u32 avail;
    u32 prev;

    trid = 0;
    started = 0;
    buf = inbuf->buf;
    nbytes = inbuf->sectors;
    cmd = inbuf->cmd;
    lbn = inbuf->lbn;
    nbytes <<= 11;
    if (g_stm_state == 2) {
        retval = 0;
        memcpy(outbuf, &retval, 4);
        return;
    }
    if (cmd == 8) {
        sceCdSC(2, &g_stm_err);
        if (sceCdNop()) {
            retval = 1;
        } else {
            sceCdSC(0, &g_stm_err);
            retval = 0;
        }
        memcpy(outbuf, &retval, 4);
        return;
    }
    if (cmd == 7) {
        CpuSuspendIntr(&state);
        iCancelAlarm(stm_intr_cb, &g_cdvdfsv_read_timeout);
        sceCdSC(0, &g_stm_err);
        CpuResumeIntr(state);
        sceCdSync(0);
        retval = 1;
        memcpy(outbuf, &retval, 4);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        return;
    }
    if (cmd == 6) {
        u32 gp = g_stm_gp;
        u32 pp = g_stm_pp;

        if (!g_stm_used[gp]) {
            prev = gp;
            gp = prev + 1;
            if (gp >= g_stm_bankcnt)
                gp = 0;
            if (!g_stm_used[gp])
                gp = prev;
        }
        for (i = 0; i < g_stm_bankcnt; i++) {
            if (!g_stm_used[gp] || pp == gp)
                break;
            gp++;
            if (gp >= g_stm_bankcnt)
                gp = 0;
        }
        i *= g_stm_banksize >> 11;
        memcpy(outbuf, &i, 4);
        return;
    }
    if (cmd == 5) {
        u32 secs;

        sceCdstm0Cb(stm_intr_cb);
        g_stm_bufmax = lbn;
        secs = lbn / (nbytes >> 11);
        g_stm_banksecs = secs;
        g_stm_banksize = secs << 11;
        g_stm_buf = buf;
        g_stm_bankcnt = nbytes >> 11;
        printf("Stream Buffer 1Bank %dbyte %dbanks %dbyte used\n", g_stm_banksize, g_stm_bankcnt,
               g_stm_banksize * g_stm_bankcnt);
        goto ok;
    }
    if (cmd == 3) {
        CpuSuspendIntr(&state);
        iCancelAlarm(stm_intr_cb, &g_cdvdfsv_read_timeout);
        sceCdSC(0, &g_stm_err);
        CpuResumeIntr(state);
        sceCdBreak();
        for (i = 0; i < g_stm_bankcnt; i++)
            g_stm_used[i] = 0;
        g_stm_off = 0;
        g_stm_gp = 0;
        g_stm_pp = 0;
        retval = 1;
        memcpy(outbuf, &retval, 4);
        sceCdSync(0);
        g_stm_err = 0;
        sceCdSC(-2, &g_stm_err);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        return;
    }
    if (cmd == 1) {
        g_stm_rmode.datapattern = inbuf->mode.datapattern;
        g_stm_rmode.trycount = inbuf->mode.trycount;
        g_stm_rmode.spindlctrl = inbuf->mode.spindlctrl;
        g_stm_err2 = 0;
    }
    if (cmd == 9) {
        CpuSuspendIntr(&state);
        g_stm_lbn = lbn;
        for (i = 0; i < g_stm_bankcnt; i++)
            g_stm_used[i] = 0;
        g_stm_state = 2;
        CpuResumeIntr(state);
ok:
        retval = 1;
        memcpy(outbuf, &retval, 4);
        return;
    }
    if (cmd == 4) {
        CpuSuspendIntr(&state);
        iCancelAlarm(stm_intr_cb, &g_cdvdfsv_read_timeout);
        sceCdSC(0, &g_stm_err);
        started = 1;
        nbytes = 0;
        CpuResumeIntr(state);
        cmd = 1;
        g_stm_lbn = lbn;
        g_stm_off = 0;
        g_stm_gp = 0;
        g_stm_pp = 0;
        sceCdSync(0);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
    }
    if (cmd == 1) {
        u32 banks;

        CpuSuspendIntr(&state);
        iCancelAlarm(stm_intr_cb, &g_cdvdfsv_read_timeout);
        sceCdSC(0, &g_stm_err);
        CpuResumeIntr(state);
        started = 1;
        for (i = 0; i < g_stm_bankcnt; i++)
            g_stm_used[i] = 0;
        g_stm_lbn = lbn;
        g_stm_off = 0;
        g_stm_gp = 0;
        sceCdSync(0);
        CancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        banks = nbytes / g_stm_banksize;
        if (nbytes % g_stm_banksize != 0)
            banks++;
        for (g_stm_pp = 0; (int)g_stm_pp < (int)banks; g_stm_pp++) {
            retval = sceCdRead0(g_stm_lbn, g_stm_banksecs, (void *)g_stm_buf, (sceCdRMode *)&g_stm_rmode);
            sceCdSync(3);
            sceCdSC(-1, &g_stm_err);
            if (g_stm_err != 0 || !retval) {
                sceCdSC(0, &g_stm_err);
                retval = 0;
                memcpy(outbuf, &retval, 4);
                return;
            }
            g_stm_lbn += g_stm_banksecs;
            g_stm_used[g_stm_pp] = 1;
        }
        g_stm_state = 1;
        sceCdSC(2, &g_stm_err);
        if (!sceCdNop()) {
            sceCdSC(0, &g_stm_err);
            retval = 0;
            memcpy(outbuf, &retval, 4);
            return;
        }
    }
    retval = -1;
    for (left = nbytes; left != 0; left -= size, buf += size) {
        if (!g_stm_used[g_stm_gp]) {
            VERBOSE_KPRINTF(("CD read buffer over run %d %d %d %d %d gp %d pp %d\n", g_stm_used[0], g_stm_used[1],
                             g_stm_used[2], g_stm_used[3], g_stm_used[4], g_stm_pp, g_stm_gp));
            CpuSuspendIntr(&state);
            prev = g_stm_gp;
            g_stm_gp++;
            if (g_stm_gp >= g_stm_bankcnt)
                g_stm_gp = 0;
            if (!g_stm_used[g_stm_gp])
                g_stm_gp = prev;
            retval = nbytes - left;
            CpuResumeIntr(state);
            break;
        }
        avail = g_stm_banksize - g_stm_off;
        size = left;
        if (avail < left)
            size = avail;
        g_cdvdfsv_stmsdd.src = (void *)(g_stm_buf + g_stm_gp * g_stm_banksize + g_stm_off);
        g_cdvdfsv_stmsdd.dest = (void *)buf;
        g_cdvdfsv_stmsdd.size = size;
        g_cdvdfsv_stmsdd.attr = 0;
        if (size != 0) {
            do {
                CpuSuspendIntr(&state);
                trid = sceSifSetDma(&g_cdvdfsv_stmsdd, 1);
                CpuResumeIntr(state);
                DelayThread(500);
            } while (!trid);
            g_stm_off += size;
            while (sceSifDmaStat(trid) >= 0)
                ;
        }
        if (g_stm_off >= g_stm_banksize) {
            CpuSuspendIntr(&state);
            g_stm_off = 0;
            g_stm_used[g_stm_gp] = 0;
            prev = g_stm_gp;
            g_stm_gp++;
            if (g_stm_gp >= g_stm_bankcnt)
                g_stm_gp = 0;
            if (!g_stm_used[g_stm_gp] || g_stm_pp == g_stm_gp) {
                g_stm_gp = prev;
                CpuResumeIntr(state);
                VERBOSE_KPRINTF(("CD read buffer over run %d %d %d %d %d gp %d pp %d\n", g_stm_used[0],
                                 g_stm_used[1], g_stm_used[2], g_stm_used[3], g_stm_used[4], g_stm_pp, g_stm_gp));
                left -= size;
                retval = nbytes - left;
                break;
            }
            CpuResumeIntr(state);
        }
    }
    if (retval == -1)
        retval = nbytes;
    retval /= 2048;
    if (started) {
        retval = 1;
    } else {
        if (sceCdSC(-1, &g_stm_err) != 2 && retval == 0 && g_stm_err2 == 0)
            g_stm_err2 = 273;
        if (g_stm_err2 != 0) {
            retval &= 0xffff;
            retval |= g_stm_err2 << 16;
            g_stm_err2 = 0;
        }
    }
    memcpy(outbuf, &retval, 4);
}

/* read-end callback of the stream reads (also an alarm handler: retry / buffer full / seek) */
static unsigned int stm_intr_cb(void *userdata)
{
    static u32 g_stm_readlbn;
    int type;
    u32 i;

    VERBOSE_KPRINTF(("Intr Read call\n"));
    iCancelAlarm(read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
    iCancelAlarm(stm_intr_cb, &g_cdvdfsv_read_timeout);
    sceCdSC(-1, &g_stm_err);
    type = sceCdGetDiskType();
    if (g_stm_err == 0 && type != 20 && type != 18 && type != 19 && type != 16 && type != 17)
        g_stm_err = 253;
    g_cdvdfsv_read_timeout.hi = 0;
    if (g_stm_state != 0)
        g_stm_retry = 0;
    if (g_stm_state != 0 || g_stm_err != 0 || g_stm_retry != 0)
        g_cdvdfsv_read_timeout.lo = 0x20f58000;
    else
        g_cdvdfsv_read_timeout.lo = 0x9000 * sceCdSC(-17, &g_stm_err);
    if (g_stm_err != 0) {
        VERBOSE_KPRINTF(("EE Stream read LBN= %d Error code= 0x%02x retry= %d\n", g_stm_readlbn, g_stm_err,
                         g_stm_retry));
        if (g_stm_err == 48 || g_stm_err == 1) {
            if (g_stm_retry != 0) {
                VERBOSE_KPRINTF(("On Retry retry %d err %08x\n", g_stm_retry, g_stm_err));
                g_stm_err2 = g_stm_err;
            }
            g_stm_retry = 3;
        } else {
            g_stm_err2 = g_stm_err;
            g_stm_retry = 1;
        }
    }
    if (g_stm_retry != 0) {
        u32 lsn;

        g_stm_retry--;
        lsn = g_stm_readlbn - g_stm_retry * 16;
        if (lsn < 16)
            lsn = g_stm_readlbn + 48;
        VERBOSE_KPRINTF(("Stm Rtry Start Tgt=%d Cur= %d adr= %08x\n", g_stm_readlbn, lsn,
                         g_stm_buf + g_stm_pp * g_stm_banksize));
        if (sceCdRead0(lsn, g_stm_banksecs, (void *)(g_stm_buf + g_stm_pp * g_stm_banksize), (sceCdRMode *)&g_stm_rmode)) {
            iSetAlarm(&g_cdvdfsv_read_timeout, read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
        } else {
            VERBOSE_KPRINTF(("Stm Read Call fail\n"));
            g_cdvdfsv_read_timeout.lo = 0x708000;
            if (iSetAlarm(&g_cdvdfsv_read_timeout, stm_intr_cb, &g_cdvdfsv_read_timeout) && !sceCdNop())
                sceCdSC(0, &g_stm_err);
            g_stm_retry++;
        }
        return 0;
    }
    if (g_stm_state == 0) {
        u32 prev;

        g_stm_used[g_stm_pp] = 1;
        prev = g_stm_pp;
        g_stm_pp++;
        if (g_stm_pp >= g_stm_bankcnt)
            g_stm_pp = 0;
        if (g_stm_used[g_stm_pp] || g_stm_gp == g_stm_pp) {
            g_stm_pp = prev;
            g_stm_used[g_stm_pp] = 0;
            VERBOSE_KPRINTF(("read Full %d %d %d %d %d gp %d pp %d spn %d\n", g_stm_used[0], g_stm_used[1],
                             g_stm_used[2], g_stm_used[3], g_stm_used[4], g_stm_pp, g_stm_gp,
                             g_stm_rmode.spindlctrl));
            g_cdvdfsv_read_timeout.lo = 0x48000;
            if (iSetAlarm(&g_cdvdfsv_read_timeout, stm_intr_cb, &g_cdvdfsv_read_timeout) && !sceCdNop())
                sceCdSC(0, &g_stm_err);
            return 0;
        }
    }
    if (g_stm_state == 2) {
        g_stm_off = 0;
        g_stm_gp = 0;
        g_stm_pp = 0;
        for (i = 0; i < g_stm_bankcnt; i++)
            g_stm_used[i] = 0;
    }
    g_stm_state = 0;
    g_stm_readlbn = g_stm_lbn;
    if (sceCdRead0(g_stm_lbn, g_stm_banksecs, (void *)(g_stm_buf + g_stm_pp * g_stm_banksize), (sceCdRMode *)&g_stm_rmode)) {
        iSetAlarm(&g_cdvdfsv_read_timeout, read_timeout_alarm_cb, &g_cdvdfsv_read_timeout);
    } else {
        VERBOSE_KPRINTF(("Stm Read Call1 fail\n"));
        g_cdvdfsv_read_timeout.lo = 0x708000;
        if (iSetAlarm(&g_cdvdfsv_read_timeout, stm_intr_cb, &g_cdvdfsv_read_timeout) && !sceCdNop())
            sceCdSC(0, &g_stm_err);
        g_stm_retry = 1;
    }
    g_stm_lbn += g_stm_banksecs;
    return 0;
}

static void *cbrpc_rpc2_diskready(int fno, void *buffer, int length)
{
    int scres;
    u32 efbits;
    int mode;
    int res;

    mode = *(int *)buffer;
    VERBOSE_PRINTF(("DISK READY call 0x%02x\n", cdvd_regs[0x0a]));
    switch (mode) {
    case 0:
        VERBOSE_PRINTF(("Wait Drive Ready %x\n", cdvd_regs[0x05]));
        g_cdvdman_intr_evfid = sceCdSC(-11, &scres);
        while ((cdvd_regs[0x05] & 0xc0) != 0x40 || sceCdSC(-3, &scres)) {
            if (g_verbose_level > 1)
                printf("Wait Drive Ready %x\n", cdvd_regs[0x05]);
            DelayThread(2000);
            WaitEventFlag(g_cdvdman_intr_evfid, 1, 0, &efbits);
        }
        res = 2;
        break;
    case 8:
        g_diskready_res[0] = cdvd_regs[0x05];
        return g_diskready_res;
    default:
        if ((cdvd_regs[0x05] & 0xc0) == 0x40 && !sceCdSC(-3, &scres)) {
            res = 2;
        } else {
            VERBOSE_PRINTF(("Drive Not Ready\n"));
            res = 6;
        }
        break;
    }
    g_diskready_res[0] = res;
    return g_diskready_res;
}

static void cdvdfsv_rpc5_04_gettoc(void **inbuf, int buflen, int *outbuf)
{
    static SifDmaTransfer_t g_cdvdfsv_rtocsdd;
    int state;
    int r;
    int trid;
    int isdvd;

    VERBOSE_PRINTF(("GET TOC call 0x%08x\n", inbuf));
    r = sceCdGetToc((u8 *)g_cdvdfsv_fsvrbuf[0]);
    VERBOSE_PRINTF(("GET TOC called\n"));
    g_cdvdfsv_rtocsdd.src = g_cdvdfsv_fsvrbuf[0];
    g_cdvdfsv_rtocsdd.dest = inbuf[0];
    g_cdvdfsv_rtocsdd.size = 2064;
    g_cdvdfsv_rtocsdd.attr = 0;
    SEND_DMA(&g_cdvdfsv_rtocsdd, 1, (void)0);
    while (sceSifDmaStat(trid) >= 0)
        ;
    switch (cdvd_regs[0x0f]) {
    case 0x14:
    case 0xfe:
        isdvd = 1;
        break;
    case 0xfd:
        isdvd = 0;
        break;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    default:
        isdvd = 0;
        break;
    }
    outbuf[0] = r;
    outbuf[1] = isdvd;
}

static void cdvdfsv_rpc3_03_disktype(void *inbuf, int buflen, void *outbuf)
{
    int r;

    r = sceCdGetDiskType();
    memcpy(outbuf, &r, 4);
}

static void cdvdfsv_rpc3_0C_cdstatus(void *inbuf, int buflen, void *outbuf)
{
    int r;

    r = sceCdStatus();
    memcpy(outbuf, &r, 4);
}

static void cdvdfsv_rpc3_06_ri(void *inbuf, int buflen, u32 *outbuf)
{
    VERBOSE_PRINTF(("READ ILinkID call \n"));
    outbuf[0] = sceCdRI((u8 *)&outbuf[2], &outbuf[1]);
}

static void cdvdfsv_rpc3_1A_rm(void *inbuf, int buflen, u32 *outbuf)
{
    VERBOSE_PRINTF(("READ ILinkMN call \n"));
    outbuf[0] = sceCdRM((u8 *)&outbuf[2], &outbuf[1]);
}

static void cdvdfsv_rpc3_22_mmode(int *inbuf, int buflen, int *outbuf)
{
    VERBOSE_PRINTF(("Media_Mode\n"));
    outbuf[0] = sceCdMmode(inbuf[0]);
}

static void cdvdfsv_rpc3_23_changethreadpriority(int *inbuf, int buflen, int *outbuf)
{
    VERBOSE_PRINTF(("Set Priority\n"));
    outbuf[0] = sceCdChangeThreadPriority(inbuf[0]);
}

static void cdvdfsv_rpc3_21_poweroff(void *inbuf, int buflen, u32 *outbuf)
{
    VERBOSE_PRINTF(("PowerOff\n"));
    outbuf[0] = sceCdPowerOff(&outbuf[1]);
}

static void cdvdfsv_rpc3_01_readclock(void *inbuf, int buflen, u32 *outbuf)
{
    VERBOSE_PRINTF(("READ RTC call \n"));
    outbuf[0] = sceCdReadClock(&outbuf[1]);
}

static void cdvdfsv_rpc3_0B_applyscmd(u8 *inbuf, int buflen, void *outbuf)
{
    u8 out[16];

    VERBOSE_PRINTF(("DEC SET call 0x%08x\n", inbuf));
    sceCdApplySCmd(inbuf[0], inbuf + 4, *(u16 *)(inbuf + 2), out);
    memcpy(outbuf, out, 16);
}

static void cdvdfsv_rpc5_0C_applyncmd(u8 *inbuf, int buflen, void *outbuf)
{
    int r;

    r = sceCdApplyNCmd(inbuf[0], inbuf + 4, *(u16 *)(inbuf + 2));
    memcpy(outbuf, &r, 4);
    sceCdSync(2);
}

static void cdvdfsv_rpc3_04_geterror(void *inbuf, int buflen, int *outbuf)
{
    outbuf[0] = sceCdGetError();
}

static void cdvdfsv_rpc3_05_trayreq(int *inbuf, int buflen, u32 *outbuf)
{
    VERBOSE_PRINTF(("Tray req call \n"));
    outbuf[0] = sceCdTrayReq(inbuf[0], &outbuf[1]);
}

static void cdvdfsv_rpc3_25_settimeout(int *inbuf, int buflen, int *outbuf)
{
    VERBOSE_PRINTF(("Set Timeout from ee\n"));
    outbuf[0] = sceCdSetTimeout(inbuf[0], inbuf[1]);
}

static int cdvdfsv_rpc5_0E_diskready(void)
{
    int scres;

    if ((cdvd_regs[0x05] & 0xc0) == 0x40 && !sceCdSC(-3, &scres) && sceCdSC(-12, &scres))
        return 2;
    VERBOSE_PRINTF(("Drive Not Ready\n"));
    return 6;
}

static void *cbrpc_rpc5_cdvdncmds(int fno, void *buffer, int length)
{
    int scres;

    scres = 1;
    g_cdvdfsv_rpc5flg = 1;
    sceCdSC(-10, &scres);
    switch (fno) {
    case 1:
        if (cdvd_regs[0x0f] == 0x14) {
            if (((ReadPkt *)buffer)->mode.spindlctrl == 1) {
                if (!sceCdSC(-4, &scres)) {
                    cdvdfsv_rpc5_01_readee_dvd(buffer, length, g_crr, 1);
                    break;
                }
                if (((ReadPkt *)buffer)->mode.spindlctrl == 1)
                    ((ReadPkt *)buffer)->mode.spindlctrl = 0;
            }
        } else {
            if (!sceCdSC(-4, &scres)) {
                cdvdfsv_rpc5_01_readee_dvd(buffer, length, g_crr, 0);
                break;
            }
            if (((ReadPkt *)buffer)->mode.spindlctrl == 1)
                ((ReadPkt *)buffer)->mode.spindlctrl = 0;
        }
        cdvdfsv_rpc5_01_readee(buffer, length, g_crr);
        break;
    case 15:
        cdvdfsv_rpc5_0F_readchain(buffer, length, g_crr);
        break;
    case 4:
        cdvdfsv_rpc5_04_gettoc(buffer, length, g_crr);
        break;
    case 5:
        VERBOSE_PRINTF(("Call Seek lsn= %d\n", *(int *)buffer));
        g_crr[0] = sceCdSeek(*(u32 *)buffer);
        VERBOSE_PRINTF(("Call Seek end\n"));
        sceCdSync(6);
        break;
    case 6:
        VERBOSE_PRINTF(("Call Standby\n"));
        g_crr[0] = sceCdStandby();
        sceCdSync(4);
        VERBOSE_PRINTF(("Call Standby called\n"));
        break;
    case 7:
        VERBOSE_PRINTF(("Call Stop\n"));
        g_crr[0] = sceCdStop();
        sceCdSync(4);
        break;
    case 8:
        VERBOSE_PRINTF(("Call Pause\n"));
        g_crr[0] = sceCdPause();
        sceCdSync(6);
        break;
    case 12:
        cdvdfsv_rpc5_0C_applyncmd(buffer, length, g_crr);
        break;
    case 13:
        cdvdfsv_rpc5_0D_iopmread(buffer, length, g_crr);
        break;
    case 9:
        cdvdfsv_rpc5_09_stream(buffer, length, g_crr);
        break;
    case 14:
        g_crr[0] = cdvdfsv_rpc5_0E_diskready();
        break;
    default:
        VERBOSE_PRINTF(("sce_cdvd no block IO :unrecognized code %x\n", fno));
        g_crr[0] = 0;
        break;
    }
    scres = 0;
    sceCdSC(-10, &scres);
    g_cdvdfsv_rpc5flg = 0;
    return g_crr;
}

static void *cbrpc_rpc3_cdvdscmds(int fno, void *buffer, int length)
{
    VERBOSE_PRINTF(("sce_cdvd S cmd start %d\n", fno));
    g_cdvdfsv_rpc3flg = 1;
    switch (fno) {
    case 3:
        cdvdfsv_rpc3_03_disktype(buffer, length, g_outbuf);
        break;
    case 1:
        cdvdfsv_rpc3_01_readclock(buffer, length, (u32 *)g_outbuf);
        break;
    case 4:
        cdvdfsv_rpc3_04_geterror(buffer, length, g_outbuf);
        break;
    case 5:
        cdvdfsv_rpc3_05_trayreq(buffer, length, (u32 *)g_outbuf);
        break;
    case 6:
        cdvdfsv_rpc3_06_ri(buffer, length, (u32 *)g_outbuf);
        break;
    case 26:
        cdvdfsv_rpc3_1A_rm(buffer, length, (u32 *)g_outbuf);
        break;
    case 11:
        cdvdfsv_rpc3_0B_applyscmd(buffer, length, g_outbuf);
        break;
    case 12:
        cdvdfsv_rpc3_0C_cdstatus(buffer, length, g_outbuf);
        break;
    case 22:
        cdvdfsv_rpc3_16_break(buffer, length, g_outbuf);
        break;
    case 34:
        cdvdfsv_rpc3_22_mmode(buffer, length, g_outbuf);
        break;
    case 35:
        cdvdfsv_rpc3_23_changethreadpriority(buffer, length, g_outbuf);
        break;
    case 33:
        cdvdfsv_rpc3_21_poweroff(buffer, length, (u32 *)g_outbuf);
        break;
    case 37:
        cdvdfsv_rpc3_25_settimeout(buffer, length, g_outbuf);
        break;
    default:
        VERBOSE_PRINTF(("sce_cdvd block IO :unrecognized code 0x%02x\n", fno));
        g_outbuf[0] = 0;
        break;
    }
    VERBOSE_PRINTF(("sce_cdvd S cmd end\n"));
    g_cdvdfsv_rpc3flg = 0;
    return g_outbuf;
}

/* waits for the power-off interrupt of CDVDMAN and forwards it to the EE */
static void cdvdfsv_poffloop(void)
{
    u8 cmdpkt[16];
    int scres;
    u32 efbits;
    int trid;

    g_cdvdman_intr_evfid = sceCdSC(-11, &scres);
    for (;;) {
        ClearEventFlag(g_cdvdman_intr_evfid, ~4);
        WaitEventFlag(g_cdvdman_intr_evfid, 4, 0, &efbits);
        if (g_cdvdfsv_plbreak)
            break;
        if (g_cdvdfsv_nopocm)
            continue;
        trid = sceSifSendCmd(0x80000012, cmdpkt, sizeof(cmdpkt), 0, 0, 0);
        while (sceSifDmaStat(trid) >= 0)
            ;
    }
}

static int cdvdfsv_rpc1_th(void *arg)
{
    sceSifSetRpcQueue(&g_rpc_qdata1, GetThreadId());
    sceSifRegisterRpc(&g_rpc_sdata1, 0x80000592, cbrpc_rpc1_cdinit, g_rpc_buffer1, 0, 0, &g_rpc_qdata1);
    sceSifRegisterRpc(&g_rpc_sdata2, 0x8000059A, cbrpc_rpc2_diskready, g_rpc_buffer2, 0, 0, &g_rpc_qdata1);
    sceSifRegisterRpc(&g_rpc_sdata3, 0x80000593, cbrpc_rpc3_cdvdscmds, g_rpc_buffer3, 0, 0, &g_rpc_qdata1);
    sceSifRpcLoop(&g_rpc_qdata1);
    ExitDeleteThread();
    return 0;
}

static int cdvdfsv_rpc2_th(void *arg)
{
    sceSifSetRpcQueue(&g_rpc_qdata2, GetThreadId());
    sceSifRegisterRpc(&g_rpc_sdata4, 0x80000597, cbrpc_rpc4_fscall, g_rpc_buffer4, 0, 0, &g_rpc_qdata2);
    sceSifRegisterRpc(&g_rpc_sdata5, 0x80000595, cbrpc_rpc5_cdvdncmds, g_rpc_buffer5, 0, 0, &g_rpc_qdata2);
    sceSifRpcLoop(&g_rpc_qdata2);
    ExitDeleteThread();
    return 0;
}
