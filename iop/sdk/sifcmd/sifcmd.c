#include "sifcmd.h"

typedef struct {
    const char *name;
    unsigned short version;
} ModuleInfo;

typedef struct {
    void *pktbuf;                          /* 0x00 command packets from the EE arrive here */
    void *unused;                          /* 0x04 */
    void *sif_send_eebuf;                  /* 0x08 where the EE receives command packets */
    SifCmdHandlerData_t *sys_cmd_handlers; /* 0x0c */
    int nr_sys_handlers;                   /* 0x10 */
    SifCmdHandlerData_t *usr_cmd_handlers; /* 0x14 */
    int nr_usr_handlers;                   /* 0x18 */
    int *sregs;                            /* 0x1c */
    int ef;                                /* 0x20 system status event flag */
    void (*sif_1_callback)(void *);        /* 0x24 */
    void *sif_1_callback_userdata;         /* 0x28 */
} sif_cmd_data_t;

typedef struct {
    SifCmdHeader_t header;
    void *newaddr;
} SifCmdCSData_t;

typedef struct {
    SifCmdHeader_t header;
    int index;
    int value;
} SifCmdSRegData_t;

ModuleInfo Module = { "IOP_SIF_rpc_interface", 0x0207 };

static u8 sif_iop_recvbuf[0x80];
static u8 sif_unused[0x40];
static sif_cmd_data_t sif_cmd_data;
static SifCmdHandlerData_t sif_cmd_sys_handlers[32];
static int sregs[32];

static int sif_cmd_int_handler(sif_cmd_data_t *sci);

static void sif_sys_cmd_handler_set_sreg(const SifCmdSRegData_t *pkt, sif_cmd_data_t *sci)
{
    sci->sregs[pkt->index] = pkt->value;
}

static void sif_sys_cmd_handler_change_addr(const SifCmdCSData_t *pkt, sif_cmd_data_t *sci)
{
    sci->sif_send_eebuf = pkt->newaddr;
}

int sceSifGetSreg(int index)
{
    return sregs[index];
}

int sceSifSetSreg(int index, int value)
{
    return sregs[index] = value;
}

sif_cmd_data_t *sif_cmd_get_data(void)
{
    return &sif_cmd_data;
}

static void sif_sys_cmd_handler_init_from_ee(const SifCmdCSData_t *pkt, sif_cmd_data_t *sci)
{
    if (pkt->header.opt == 0) {
        iSetEventFlag(sci->ef, 0x100);
        sceSifSetMSFlag(0x20000);
        sci->sif_send_eebuf = pkt->newaddr;
    } else {
        iSetEventFlag(sci->ef, 0x800);
    }
}

int _start(void)
{
    int *bm;
    int i;

    bm = QueryBootMode(3);
    if (bm != NULL) {
        int mode = bm[1];

        if (mode & 1) {
            printf(" No SIF service(sifcmd)\n");
            return 1;
        }
        if (mode & 2) {
            printf(" No SIFCMD/RPC service\n");
            return 1;
        }
    }
    if (!sceSifCheckInit())
        sceSifInit();
    if (RegisterLibraryEntries(_exp_sifcmd))
        return 1;
    sif_cmd_data.pktbuf = sif_iop_recvbuf;
    sif_cmd_data.unused = sif_unused;
    sif_cmd_data.sys_cmd_handlers = sif_cmd_sys_handlers;
    sif_cmd_data.nr_sys_handlers = 32;
    sif_cmd_data.sif_send_eebuf = NULL;
    sif_cmd_data.usr_cmd_handlers = NULL;
    sif_cmd_data.nr_usr_handlers = 0;
    sif_cmd_data.sregs = sregs;
    sif_cmd_data.sif_1_callback = NULL;
    sif_cmd_data.sif_1_callback_userdata = NULL;
    for (i = 0; i < 32; i++) {
        sif_cmd_sys_handlers[i].handler = NULL;
        sif_cmd_sys_handlers[i].harg = NULL;
    }
    for (i = 0; i < 32; i++)
        sregs[i] = 0;
    sif_cmd_sys_handlers[0].handler = (SifCmdHandler_t)sif_sys_cmd_handler_change_addr;
    sif_cmd_sys_handlers[0].harg = &sif_cmd_data;
    sif_cmd_sys_handlers[1].handler = (SifCmdHandler_t)sif_sys_cmd_handler_set_sreg;
    sif_cmd_sys_handlers[1].harg = &sif_cmd_data;
    sif_cmd_data.ef = GetSystemStatusFlag();
    sif_cmd_sys_handlers[2].handler = (SifCmdHandler_t)sif_sys_cmd_handler_init_from_ee;
    sif_cmd_sys_handlers[2].harg = &sif_cmd_data;
    RegisterIntrHandler(43, 1, (int (*)(void *))sif_cmd_int_handler, &sif_cmd_data);
    EnableIntr(43 | 0x200);
    sceSifSetSubAddr(sif_iop_recvbuf);
    return 0;
}

int sifcmdDeinit(void)
{
    int state;

    DisableIntr(43, &state);
    ReleaseIntrHandler(43);
    sceSifDeinit();
    return 0;
}

void sceSifInitCmd(void)
{
    sceSifSetSMFlag(0x20000);
    WaitEventFlag(sif_cmd_data.ef, 0x100, 0, NULL);
}

void sceSifExitCmd(void)
{
    int state;

    DisableIntr(43, &state);
    ReleaseIntrHandler(43);
}

SifCmdHandlerData_t *sceSifSetCmdBuffer(SifCmdHandlerData_t *buf, int len)
{
    SifCmdHandlerData_t *old = sif_cmd_data.usr_cmd_handlers;

    sif_cmd_data.usr_cmd_handlers = buf;
    sif_cmd_data.nr_usr_handlers = len;
    return old;
}

SifCmdHandlerData_t *sceSifSetSysCmdBuffer(SifCmdHandlerData_t *buf, int len)
{
    SifCmdHandlerData_t *old = sif_cmd_data.sys_cmd_handlers;

    sif_cmd_data.sys_cmd_handlers = buf;
    sif_cmd_data.nr_sys_handlers = len;
    return old;
}

void sceSifAddCmdHandler(int cid, SifCmdHandler_t handler, void *harg)
{
    if (cid < 0) {
        sif_cmd_data.sys_cmd_handlers[cid & ~SIF_CMD_ID_SYSTEM].handler = handler;
        sif_cmd_data.sys_cmd_handlers[cid & ~SIF_CMD_ID_SYSTEM].harg = harg;
    } else {
        sif_cmd_data.usr_cmd_handlers[cid].handler = handler;
        sif_cmd_data.usr_cmd_handlers[cid].harg = harg;
    }
}

void sceSifRemoveCmdHandler(int cid)
{
    if (cid < 0)
        sif_cmd_data.sys_cmd_handlers[cid & ~SIF_CMD_ID_SYSTEM].handler = NULL;
    else
        sif_cmd_data.usr_cmd_handlers[cid].handler = NULL;
}

static u32 sif_send_cmd_common(int cid, int flags, void *pkt, int pktlen, void *src, void *dest, int size,
                               void (*cb)(void *), void *cbarg)
{
    SifDmaTransfer_t dmat[2];
    int state;
    SifCmdHeader_t *header;
    int count;
    u32 id;

    if (pktlen < 16 || pktlen > 112)
        return 0;
    count = 0;
    header = pkt;
    if (size > 0) {
        count = 1;
        dmat[0].src = src;
        dmat[0].dest = dest;
        dmat[0].size = size;
        dmat[0].attr = 0;
        header->dsize = size;
        header->dest = dest;
    } else {
        header->dsize = 0;
        header->dest = NULL;
    }
    header->psize = pktlen;
    header->cid = cid;
    dmat[count].src = pkt;
    dmat[count].dest = sif_cmd_data.sif_send_eebuf;
    dmat[count].size = pktlen;
    dmat[count].attr = 4;
    count++;
    if (flags & 1) {
        if (flags & 8)
            id = sceSifSetDmaIntr(dmat, count, cb, cbarg);
        else
            id = sceSifSetDma(dmat, count);
    } else {
        CpuSuspendIntr(&state);
        if (flags & 8)
            id = sceSifSetDmaIntr(dmat, count, cb, cbarg);
        else
            id = sceSifSetDma(dmat, count);
        CpuResumeIntr(state);
    }
    return id;
}

u32 sceSifSendCmd(int cid, void *pkt, int pktlen, void *src, void *dest, int size)
{
    return sif_send_cmd_common(cid, 0, pkt, pktlen, src, dest, size, NULL, NULL);
}

u32 sceSifSendCmdIntr(int cid, void *pkt, int pktlen, void *src, void *dest, int size, void (*cb)(void *), void *cbarg)
{
    return sif_send_cmd_common(cid, 8, pkt, pktlen, src, dest, size, cb, cbarg);
}

u32 isceSifSendCmd(int cid, void *pkt, int pktlen, void *src, void *dest, int size)
{
    return sif_send_cmd_common(cid, 1, pkt, pktlen, src, dest, size, NULL, NULL);
}

u32 isceSifSendCmdIntr(int cid, void *pkt, int pktlen, void *src, void *dest, int size, void (*cb)(void *), void *cbarg)
{
    return sif_send_cmd_common(cid, 9, pkt, pktlen, src, dest, size, cb, cbarg);
}

void sceSifSetSif1CB(void (*func)(void *), void *arg)
{
    sif_cmd_data.sif_1_callback = func;
    sif_cmd_data.sif_1_callback_userdata = arg;
}

void sceSifClearSif1CB(void)
{
    sif_cmd_data.sif_1_callback = NULL;
    sif_cmd_data.sif_1_callback_userdata = NULL;
}

static int sif_cmd_int_handler(sif_cmd_data_t *sci)
{
    u32 buf[28];
    volatile SifCmdHeader_t *header;
    u32 *src;
    int size, i;

    if (sci->sif_1_callback != NULL)
        sci->sif_1_callback(sci->sif_1_callback_userdata);
    header = sci->pktbuf;
    size = header->psize;
    if (size == 0) {
        sceSifSetDChain();
        return 1;
    }
    header->psize = 0;
    src = (u32 *)header;
    size = (size + 3) / 4;
    for (i = 0; i < size; i++)
        buf[i] = *src++;
    sceSifSetDChain();
    header = (SifCmdHeader_t *)buf;
    if (header->cid < 0) {
        size = header->cid & ~SIF_CMD_ID_SYSTEM;
        if (size < sci->nr_sys_handlers) {
            if (sci->sys_cmd_handlers[size].handler != NULL)
                sci->sys_cmd_handlers[size].handler((void *)header, sci->sys_cmd_handlers[size].harg);
        }
    } else {
        size = header->cid;
        if (size < sci->nr_usr_handlers) {
            if (sci->usr_cmd_handlers[size].handler != NULL)
                sci->usr_cmd_handlers[size].handler((void *)header, sci->usr_cmd_handlers[size].harg);
        }
    }
    return 1;
}
