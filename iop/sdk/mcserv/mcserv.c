/* MCSERV.IRX - Sony SDK "mcserv" 2.14: the RPC server that exposes MCMAN (memory card) to the EE */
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
    void (*entry)(void *);
    u32 stacksize;
    u32 priority;
} ThreadParam;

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
    long *regContext;
    u32 reserved[4];
} ThreadInfo;

typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} SifDmaTransfer_t;

typedef struct {
    u32 hdr[4];
    void *src;
    void *dest;
    int size;
} SifRpcReceiveData_t;

typedef struct {
    u32 w[6];
} SifRpcDataQueue_t;

typedef struct {
    u32 w[17];
} SifRpcServerData_t;

/* request packet; the meaning of the fields depends on the function */
typedef struct {
    int fd;             /* file descriptor or port */
    int slot;
    int flags;
    int size;
    int offset;         /* seek offset or EE address */
    union {
        struct {
            int origin; /* seek origin, size of the inline data, priority, ... */
            void *buffer;       /* EE data buffer */
            void *param;        /* EE address of the McEndParam */
            u8 data[1032];      /* inline head of a write (the unaligned part) */
        } v;
        char name[1044];
    } u;
} McRpc;

/* reply that is sent to the EE by DMA next to the data */
typedef struct {
    int size1;          /* read: bytes in buf1, to be copied to dest1 by the EE; getinfo: card type */
    int size2;          /* read: bytes in buf2 (dest2); getinfo: free clusters */
    void *dest1;
    void *dest2;
    u8 buf1[64];
    u8 buf2[64];
    int formatted;
    int pad[11];
} McEndParam;

extern int RegisterLibraryEntries(void *);      /* loadcore 6 */
extern int ReleaseLibraryEntries(void *);       /* loadcore 7 */
extern int CpuEnableIntr(void);                 /* intrman 9 */
extern int CpuSuspendIntr(int *);               /* intrman 17 */
extern int CpuResumeIntr(int);                  /* intrman 18 */
extern void *memcpy(void *, const void *, u32); /* sysclib 12 */
extern int strncmp(const char *, const char *, u32);    /* sysclib 29 */
extern long strtol(const char *, char **, int); /* sysclib 36 */
extern int printf(const char *, ...);           /* stdio 4 */
extern void sceSifInit(void);                   /* sifman 5 */
extern u32 sceSifSetDma(SifDmaTransfer_t *, int);       /* sifman 7 */
extern int sceSifDmaStat(u32);                  /* sifman 8 */
extern int sceSifCheckInit(void);               /* sifman 29 */
extern void sceSifInitRpc(int);                 /* sifcmd 14 */
extern void sceSifRegisterRpc(SifRpcServerData_t *, int, void *(*)(u32, void *, int), void *, void *, void *,
                              SifRpcDataQueue_t *);     /* sifcmd 17 */
extern void sceSifSetRpcQueue(SifRpcDataQueue_t *, int);        /* sifcmd 19 */
extern void sceSifRpcLoop(SifRpcDataQueue_t *); /* sifcmd 22 */
extern int sceSifGetOtherData(SifRpcReceiveData_t *, void *, void *, int, int); /* sifcmd 23 */
extern void sceSifRemoveRpc(SifRpcServerData_t *, SifRpcDataQueue_t *); /* sifcmd 24 */
extern void sceSifRemoveRpcQueue(SifRpcDataQueue_t *);  /* sifcmd 25 */
extern int CreateThread(ThreadParam *);         /* thbase 4 */
extern int DeleteThread(int);                   /* thbase 5 */
extern int StartThread(int, void *);            /* thbase 6 */
extern int TerminateThread(int);                /* thbase 10 */
extern int ChangeThreadPriority(int, int);      /* thbase 14 */
extern int GetThreadId(void);                   /* thbase 20 */
extern int ReferThreadStatus(int, ThreadInfo *);        /* thbase 22 */
extern int DelayThread(int);                    /* thbase 33 */
extern int SignalSema(int);                     /* thsemap 6 */
extern int WaitSema(int);                       /* thsemap 8 */
extern int McOpen(int, int, char *, int);       /* mcman 6 */
extern int McClose(int);                        /* mcman 7 */
extern int McRead(int, void *, int);            /* mcman 8 */
extern int McWrite(int, void *, int);           /* mcman 9 */
extern int McSeek(int, int, int);               /* mcman 10 */
extern int McFormat(int, int);                  /* mcman 11 */
extern int McGetDir(int, int, char *, int, int, void *);        /* mcman 12 */
extern int McDelete(int, int, char *, int);     /* mcman 13 */
extern int McFlush(int);                        /* mcman 14 */
extern int McChDir(int, int, char *, char *);   /* mcman 15 */
extern int McSetFileInfo(int, int, char *, void *, int);        /* mcman 16 */
extern int McDetectCard2(int, int);             /* mcman 21 */
extern int McGetFormat(int, int);               /* mcman 22 */
extern int McGetEntSpace(int, int, char *);     /* mcman 23 */
extern int McReplaceBadBlock(void);             /* mcman 24 */
extern int McCloseAll(int);                     /* mcman 26 */
extern int McUnformat(int, int);                /* mcman 36 */
extern int McRetOnly(int);                      /* mcman 37 */
extern int McGetFreeClusters(int, int);         /* mcman 38 */
extern int McGetMcType(int, int);               /* mcman 39 */
extern ModuleInfo *McGetModuleInfo(void);       /* mcman 42 */
extern int McCheckBlock(int, int, int);         /* mcman 45 */
extern int McGetSemaId(void);                   /* mcman 53 */

extern char _exp_mcserv[];

ModuleInfo Module = { "mcserv", 0x020E };

static int result[3];
static u8 iobuf[8192];
static McRpc rpc_buf;
static int thread_id;
static SifRpcDataQueue_t rpc_queue;
static SifRpcServerData_t rpc_server;
static int busy;

static int mcserv_stop(int arg);
static void mcserv_thread(void *arg);
static void *mcserv_rpc(u32 fno, void *buf, int size);

int _start(int argc, char **argv)
{
    ThreadParam param;
    int i;
    int prio;

    if (argc < 0)
        return mcserv_stop(-argc);
    if (RegisterLibraryEntries(_exp_mcserv))
        return 1;
    CpuEnableIntr();
    prio = 104;
    for (i = 0; i < argc; i++) {
        if (!strncmp("thpri=", argv[i], 6)) {
            prio = strtol(argv[i] + 6, 0, 10);
            if (prio < 9 || prio > 123) {
                printf("mcserv.irx: thread prority definition ignored.\n");
                prio = 104;
            }
        }
    }
    param.attr = 0x02000000;
    param.priority = prio;
    param.stacksize = 0x1000;
    param.option = 0;
    param.entry = mcserv_thread;
    thread_id = CreateThread(&param);
    StartThread(thread_id, 0);
    return 2;
}

static int mcserv_stop(int arg)
{
    int state;
    int ret;

    if (!busy) {
        CpuSuspendIntr(&state);
        ret = ReleaseLibraryEntries(_exp_mcserv);
        CpuResumeIntr(state);
        if (ret == 0 || ret == -213) {
            TerminateThread(thread_id);
            DeleteThread(thread_id);
            sceSifRemoveRpc(&rpc_server, &rpc_queue);
            sceSifRemoveRpcQueue(&rpc_queue);
            return 1;
        }
    }
    return 2;
}

/* export 5 */
int McServChangeThreadPriority(int prio)
{
    ThreadInfo info;
    int ret;

    if ((u32)(prio - 9) >= 115)
        return -403;
    ReferThreadStatus(0, &info);
    ChangeThreadPriority(0, 8);
    if (thread_id > 0) {
        ret = ChangeThreadPriority(thread_id, prio);
        if (ret < 0)
            return ret;
    }
    ChangeThreadPriority(0, info.currentPriority);
    return 0;
}

static void mcserv_thread(void *arg)
{
    WaitSema(McGetSemaId());
    if (!sceSifCheckInit())
        sceSifInit();
    sceSifInitRpc(0);
    sceSifSetRpcQueue(&rpc_queue, GetThreadId());
    sceSifRegisterRpc(&rpc_server, 0x80000400, mcserv_rpc, &rpc_buf, 0, 0, &rpc_queue);
    sceSifRpcLoop(&rpc_queue);
}

static int mc_init(McRpc *rpc);
static int mc_change_priority(McRpc *rpc);
static int mc_close_all(McRpc *rpc);
static int mc_open(McRpc *rpc);
static int mc_close(McRpc *rpc);
static int mc_seek(McRpc *rpc);
static int mc_read(McRpc *rpc);
static int mc_write(McRpc *rpc);
static int mc_get_dir(McRpc *rpc);
static int mc_ch_dir(McRpc *rpc);
static int mc_format(McRpc *rpc);
static int mc_unformat(McRpc *rpc);
static int mc_get_info(McRpc *rpc);
static int mc_get_ent_space(McRpc *rpc);
static int mc_delete(McRpc *rpc);
static int mc_flush(McRpc *rpc);
static int mc_set_file_info(McRpc *rpc);
static int mc_check_block(McRpc *rpc);

static void *mcserv_rpc(u32 fno, void *buf, int size)
{
    busy = 1;
    switch (fno) {
    case 0xFE:
        result[0] = mc_init(&rpc_buf);
        result[1] = Module.version;
        result[2] = McGetModuleInfo()->version;
        break;
    case 2:
        result[0] = mc_open(&rpc_buf);
        break;
    case 3:
        result[0] = mc_close(&rpc_buf);
        break;
    case 5:
        result[0] = mc_read(&rpc_buf);
        break;
    case 6:
        result[0] = mc_write(&rpc_buf);
        break;
    case 4:
        result[0] = mc_seek(&rpc_buf);
        break;
    case 13:
        result[0] = mc_get_dir(&rpc_buf);
        break;
    case 16:
        result[0] = mc_format(&rpc_buf);
        break;
    case 17:
        result[0] = mc_unformat(&rpc_buf);
        break;
    case 1:
        result[0] = mc_get_info(&rpc_buf);
        break;
    case 15:
        result[0] = mc_delete(&rpc_buf);
        break;
    case 10:
        result[0] = mc_flush(&rpc_buf);
        break;
    case 12:
        result[0] = mc_ch_dir(&rpc_buf);
        break;
    case 14:
        result[0] = mc_set_file_info(&rpc_buf);
        break;
    case 18:
        result[0] = mc_get_ent_space(&rpc_buf);
        break;
    case 51:
        result[0] = mc_check_block(&rpc_buf);
        break;
    case 20:
        result[0] = mc_change_priority(&rpc_buf);
        break;
    case 21:
        result[0] = mc_close_all(&rpc_buf);
        break;
    }
    McReplaceBadBlock();
    SignalSema(McGetSemaId());
    busy = 0;
    return result;
}

static int mc_init(McRpc *rpc)
{
    return McRetOnly(rpc->fd);
}

static int mc_change_priority(McRpc *rpc)
{
    int prio = rpc->u.v.origin;

    if ((u32)(prio - 9) >= 115)
        return -403;
    ChangeThreadPriority(0, prio);
    return 0;
}

static int mc_close_all(McRpc *rpc)
{
    return McCloseAll(rpc->slot);
}

static int mc_open(McRpc *rpc)
{
    return McOpen(rpc->fd, rpc->slot, rpc->u.name, rpc->flags);
}

static int mc_close(McRpc *rpc)
{
    return McClose(rpc->fd);
}

static int mc_seek(McRpc *rpc)
{
    return McSeek(rpc->fd, rpc->offset, rpc->u.v.origin);
}

static int mc_read(McRpc *rpc)
{
    McEndParam ep;
    SifDmaTransfer_t dmat;
    int state;
    u8 *dest;
    int total;
    int size;
    int ret;
    int n;
    u32 id;

    dest = rpc->u.v.buffer;
    total = 0;
    ep.dest1 = 0;
    ep.dest2 = 0;
    ep.size2 = 0;
    ep.size1 = 0;
    size = rpc->size;
    ret = 0;
    if (size <= 64)
        ep.size1 = size;
    else
        ep.size1 = (((u32)dest - 1) & ~63) + 64 - (u32)dest;
    size -= ep.size1;
    ep.size2 = size & 63;
    size -= ep.size2;
    if (ep.size2)
        ep.dest2 = dest + ep.size1 + size;
    if (ep.size1) {
        ret = McRead(rpc->fd, ep.buf1, ep.size1);
        if (ret < 0) {
            ep.size1 = 0;
            ep.size2 = 0;
            goto end;
        }
        total = ret;
        ep.dest1 = dest;
        dest += total;
        if (ep.size1 != total) {
            ret = 0;
            ep.size1 = total;
            ep.size2 = 0;
            goto end;
        }
        ret = 0;
    }
    while (size) {
        n = size;
        if (n > 8192)
            n = 8192;
        ret = McRead(rpc->fd, iobuf, n);
        if (ret < 0) {
            ep.size2 = 0;
            goto end;
        }
        if (ret != n) {
            ep.size2 = ret & 63;
            if (ep.size2) {
                ep.dest2 = dest + (ret & ~63);
                memcpy(ep.buf2, iobuf + (ret & ~63), ep.size2);
            }
            if (ret != ep.size2) {
                dmat.src = iobuf;
                dmat.dest = dest;
                dmat.size = ret - ep.size2;
                dmat.attr = 0;
                CpuSuspendIntr(&state);
                sceSifSetDma(&dmat, 1);
                CpuResumeIntr(state);
            }
        } else {
            dmat.src = iobuf;
            dmat.dest = dest;
            dmat.size = ret;
            dmat.attr = 0;
            CpuSuspendIntr(&state);
            sceSifSetDma(&dmat, 1);
            CpuResumeIntr(state);
        }
        total += ret;
        size -= ret;
        dest += ret;
        if (ret != n) {
            ret = 0;
            goto end;
        }
        ret = 0;
    }
    if (ep.size2) {
        ret = McRead(rpc->fd, ep.buf2, ep.size2);
        if (ret < 0) {
            ep.size2 = 0;
            goto end;
        }
        total += ret;
        ep.size2 = ret;
        ret = 0;
    }
end:
    dmat.src = &ep;
    dmat.dest = rpc->u.v.param;
    dmat.size = sizeof(McEndParam);
    dmat.attr = 0;
    CpuSuspendIntr(&state);
    id = sceSifSetDma(&dmat, 1);
    CpuResumeIntr(state);
    while (sceSifDmaStat(id) >= 0)
        DelayThread(100);
    if (ret)
        return ret;
    return total;
}

static int mc_write(McRpc *rpc)
{
    SifRpcReceiveData_t rdata;
    int total;
    int ret;
    int n;

    total = 0;
    if (rpc->u.v.origin) {
        ret = McWrite(rpc->fd, rpc->u.v.data, rpc->u.v.origin);
        if (ret != rpc->u.v.origin)
            return ret;
        total = ret;
    }
    while (rpc->size) {
        if (rpc->size <= 8192)
            n = rpc->size;
        else
            n = 8192;
        sceSifGetOtherData(&rdata, rpc->u.v.buffer, iobuf, n, 0);
        ret = McWrite(rpc->fd, iobuf, n);
        if (ret != n) {
            if (ret >= 0)
                return ret + total;
            return ret;
        }
        rpc->size -= n;
        total += n;
        rpc->u.v.buffer = (u8 *)rpc->u.v.buffer + n;
    }
    return total;
}

static int mc_get_dir(McRpc *rpc)
{
    SifDmaTransfer_t dmat;
    int state;
    int count;
    u32 id;
    int flags;
    int ret;

    count = 0;
    id = 0;
    flags = rpc->flags;
    if (rpc->size < 0)
        return McGetDir(rpc->fd, rpc->slot, rpc->u.name, flags & 0xFFFF, -1, 0);
    while (rpc->size--) {
        ret = McGetDir(rpc->fd, rpc->slot, rpc->u.name, flags & 0xFFFF, 1, iobuf);
        if (ret < 0)
            return ret;
        if (ret == 0)
            break;
        dmat.src = iobuf;
        dmat.dest = (void *)rpc->offset;
        dmat.size = 64;
        dmat.attr = 0;
        CpuSuspendIntr(&state);
        count++;
        id = sceSifSetDma(&dmat, 1);
        CpuResumeIntr(state);
        flags = 1;
        rpc->offset += 64;
    }
    if (id == 0)
        return count;
    while (sceSifDmaStat(id) >= 0)
        DelayThread(100);
    return count;
}

static int mc_ch_dir(McRpc *rpc)
{
    SifDmaTransfer_t dmat;
    int state;
    int ret;
    u32 id;

    ret = McChDir(rpc->fd, rpc->slot, rpc->u.name, (char *)iobuf);
    dmat.src = iobuf;
    dmat.dest = (void *)rpc->offset;
    dmat.size = 1024;
    dmat.attr = 0;
    CpuSuspendIntr(&state);
    id = sceSifSetDma(&dmat, 1);
    CpuResumeIntr(state);
    while (sceSifDmaStat(id) >= 0)
        DelayThread(100);
    return ret;
}

static int mc_format(McRpc *rpc)
{
    return McFormat(rpc->slot, rpc->flags);
}

static int mc_unformat(McRpc *rpc)
{
    return McUnformat(rpc->slot, rpc->flags);
}

static int mc_get_info(McRpc *rpc)
{
    McEndParam ep;
    SifDmaTransfer_t dmat;
    int state;
    int ret;
    int free;
    u32 id;

    free = 0;
    ret = McDetectCard2(rpc->slot, rpc->flags);
    if (rpc->u.v.origin)
        ep.size1 = McGetMcType(rpc->slot, rpc->flags);
    if (ret < -1) {
        ep.size2 = 0;
        ep.formatted = 0;
        goto send;
    }
    if (rpc->offset) {
        free = McGetFreeClusters(rpc->slot, rpc->flags);
        if (free < 0) {
            free = -11;
            ep.size2 = 0;
            ep.size1 = 0;
            ep.formatted = 0;
        } else {
            ep.size2 = free;
        }
    }
    if (rpc->size && free >= 0)
        ep.formatted = McGetFormat(rpc->slot, rpc->flags) > 0;
send:
    dmat.src = &ep;
    dmat.dest = rpc->u.v.param;
    dmat.size = sizeof(McEndParam);
    dmat.attr = 0;
    CpuSuspendIntr(&state);
    id = sceSifSetDma(&dmat, 1);
    CpuResumeIntr(state);
    while (sceSifDmaStat(id) >= 0)
        DelayThread(100);
    if (free < 0)
        return free;
    return ret;
}

static int mc_get_ent_space(McRpc *rpc)
{
    return McGetEntSpace(rpc->fd, rpc->slot, rpc->u.name);
}

static int mc_delete(McRpc *rpc)
{
    return McDelete(rpc->fd, rpc->slot, rpc->u.name, rpc->flags);
}

static int mc_flush(McRpc *rpc)
{
    return McFlush(rpc->fd);
}

static int mc_set_file_info(McRpc *rpc)
{
    SifRpcReceiveData_t rdata;

    sceSifGetOtherData(&rdata, (void *)rpc->offset, iobuf, 64, 0);
    return McSetFileInfo(rpc->fd, rpc->slot, rpc->u.name, iobuf, rpc->flags);
}

static int mc_check_block(McRpc *rpc)
{
    return McCheckBlock(rpc->slot, rpc->flags, rpc->offset);
}
