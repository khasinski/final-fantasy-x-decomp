#include "sifcmd.h"

typedef struct t_SifRpcClientData SifRpcClientData_t;
typedef struct t_SifRpcServerData SifRpcServerData_t;
typedef struct t_SifRpcDataQueue SifRpcDataQueue_t;
typedef struct t_SifRpcReceiveData SifRpcReceiveData_t;

typedef void *(*SifRpcFunc_t)(int fno, void *buffer, int length);
typedef void (*SifRpcEndFunc_t)(void *end_param);

typedef struct {
    SifCmdHeader_t sifcmd;
    int rec_id;     /* 0x10 */
    void *pkt_addr; /* 0x14 */
    int rpc_id;     /* 0x18 */
} SifRpcPktHeader_t;

typedef struct {
    SifCmdHeader_t sifcmd;
    int rec_id;                 /* 0x10 */
    void *pkt_addr;             /* 0x14 */
    int rpc_id;                 /* 0x18 */
    SifRpcClientData_t *client; /* 0x1c */
    u32 cid;                    /* 0x20 */
    SifRpcServerData_t *server; /* 0x24 */
    void *buff;                 /* 0x28 */
    void *cbuff;                /* 0x2c */
} SifRpcRendPkt_t;

typedef struct {
    SifCmdHeader_t sifcmd;
    int rec_id;                   /* 0x10 */
    void *pkt_addr;               /* 0x14 */
    int rpc_id;                   /* 0x18 */
    SifRpcReceiveData_t *receive; /* 0x1c */
    void *src;                    /* 0x20 */
    void *dest;                   /* 0x24 */
    int size;                     /* 0x28 */
} SifRpcOtherDataPkt_t;

typedef struct {
    SifCmdHeader_t sifcmd;
    int rec_id;                 /* 0x10 */
    void *pkt_addr;             /* 0x14 */
    int rpc_id;                 /* 0x18 */
    SifRpcClientData_t *client; /* 0x1c */
    int sid;                    /* 0x20 */
} SifRpcBindPkt_t;

typedef struct {
    SifCmdHeader_t sifcmd;
    int rec_id;                 /* 0x10 */
    void *pkt_addr;             /* 0x14 */
    int rpc_id;                 /* 0x18 */
    SifRpcClientData_t *client; /* 0x1c */
    int rpc_number;             /* 0x20 */
    int send_size;              /* 0x24 */
    void *receive;              /* 0x28 */
    int recv_size;              /* 0x2c */
    int rmode;                  /* 0x30 */
    SifRpcServerData_t *server; /* 0x34 */
} SifRpcCallPkt_t;

struct t_SifRpcServerData {
    int sid;                    /* 0x00 */
    SifRpcFunc_t func;          /* 0x04 */
    void *buff;                 /* 0x08 */
    int size;                   /* 0x0c */
    SifRpcFunc_t cfunc;         /* 0x10 */
    void *cbuff;                /* 0x14 */
    int size2;                  /* 0x18 */
    SifRpcClientData_t *client; /* 0x1c */
    void *pkt_addr;             /* 0x20 */
    int rpc_number;             /* 0x24 */
    void *receive;              /* 0x28 */
    int rsize;                  /* 0x2c */
    int rmode;                  /* 0x30 */
    u32 rid;                    /* 0x34 */
    SifRpcServerData_t *link;   /* 0x38 */
    SifRpcServerData_t *next;   /* 0x3c */
    SifRpcDataQueue_t *base;    /* 0x40 */
};

typedef struct {
    void *pkt_addr; /* 0x00 */
    int rpc_id;     /* 0x04 */
    int sema_id;    /* 0x08 */
    u32 mode;       /* 0x0c */
} SifRpcHeader_t;

struct t_SifRpcClientData {
    SifRpcHeader_t hdr;
    u32 command;                  /* 0x10 */
    void *buff;                   /* 0x14 */
    void *cbuff;                  /* 0x18 */
    SifRpcEndFunc_t end_function; /* 0x1c */
    void *end_param;              /* 0x20 */
    SifRpcServerData_t *server;   /* 0x24 */
};

struct t_SifRpcReceiveData {
    SifRpcHeader_t hdr;
    void *src;  /* 0x10 */
    void *dest; /* 0x14 */
    int size;   /* 0x18 */
};

struct t_SifRpcDataQueue {
    int thread_id;             /* 0x00 */
    int active;                /* 0x04 */
    SifRpcServerData_t *link;  /* 0x08 */
    SifRpcServerData_t *start; /* 0x0c */
    SifRpcServerData_t *end;   /* 0x10 */
    SifRpcDataQueue_t *next;   /* 0x14 */
};

typedef struct {
    int pid;                         /* 0x00 */
    void *pkt_table;                 /* 0x04 */
    int pkt_table_len;               /* 0x08 */
    int unused1;                     /* 0x0c */
    int unused2;                     /* 0x10 */
    u8 *rdata_table;                 /* 0x14 */
    int rdata_table_len;             /* 0x18 */
    u8 *client_table;                /* 0x1c */
    int client_table_len;            /* 0x20 */
    int rdata_table_idx;             /* 0x24 */
    SifRpcDataQueue_t *active_queue; /* 0x28 */
    int sif_rpc_sema_ef;             /* 0x2c */
    int used_sema_bitfield;          /* 0x30 */
} sif_rpc_data_t;

typedef struct {
    SifCmdHeader_t header;
    int index;
    int value;
} SifCmdSRegData_t;

static int sif_rpc_init = 0;

static u8 pkt_table[0x800];
static u8 rdata_table[0x800];
static u8 client_table[0x800];
static sif_rpc_data_t sif_rpc_data;

static void sif_cmdh_rpc_end(void *data, sif_rpc_data_t *rpc_data);
static void sif_cmdh_rdata(SifRpcOtherDataPkt_t *request, sif_rpc_data_t *rpc_data);
static void sif_cmdh_bind(SifRpcBindPkt_t *bind, sif_rpc_data_t *rpc_data);
static void sif_cmdh_call(SifRpcCallPkt_t *request, sif_rpc_data_t *rpc_data);

void sceSifInitRpc(int mode)
{
    iop_event_t evf;
    int state;

    sceSifInitCmd();
    CpuSuspendIntr(&state);
    if (sif_rpc_init) {
        CpuResumeIntr(state);
    } else {
        SifCmdSRegData_t *sreg;

        sif_rpc_init = 1;
        sif_rpc_data.pkt_table = pkt_table;
        sif_rpc_data.pkt_table_len = 32;
        sif_rpc_data.unused1 = 0;
        sif_rpc_data.unused2 = 0;
        sif_rpc_data.rdata_table = rdata_table;
        sif_rpc_data.rdata_table_len = 32;
        sif_rpc_data.client_table = client_table;
        sif_rpc_data.client_table_len = 32;
        sif_rpc_data.rdata_table_idx = 0;
        sif_rpc_data.pid = 1;
        sceSifAddCmdHandler(SIF_CMD_RPC_END, (SifCmdHandler_t)sif_cmdh_rpc_end, &sif_rpc_data);
        sceSifAddCmdHandler(SIF_CMD_RPC_BIND, (SifCmdHandler_t)sif_cmdh_bind, &sif_rpc_data);
        sceSifAddCmdHandler(SIF_CMD_RPC_CALL, (SifCmdHandler_t)sif_cmdh_call, &sif_rpc_data);
        sceSifAddCmdHandler(SIF_CMD_RPC_RDATA, (SifCmdHandler_t)sif_cmdh_rdata, &sif_rpc_data);
        evf.attr = 2;
        evf.bits = 0;
        sif_rpc_data.sif_rpc_sema_ef = CreateEventFlag(&evf);
        sif_rpc_data.used_sema_bitfield = 0;
        CpuResumeIntr(state);
        sreg = (SifCmdSRegData_t *)pkt_table;
        sreg->index = 0;
        sreg->value = 1;
        sceSifSendCmd(SIF_CMD_SET_SREG, sreg, sizeof(SifCmdSRegData_t), NULL, NULL, 0);
    }
    WaitEventFlag(GetSystemStatusFlag(), 0x800, 0, NULL);
}

static int sif_rpc_get_sema(sif_rpc_data_t *rpc_data)
{
    int state;
    int i;

    CpuSuspendIntr(&state);
    for (i = 0; i < 32; i++) {
        int mask = 1 << i;

        if (!(rpc_data->used_sema_bitfield & mask)) {
            rpc_data->used_sema_bitfield |= mask;
            CpuResumeIntr(state);
            return i;
        }
    }
    CpuResumeIntr(state);
    return -1;
}

static void sif_rpc_free_sema(sif_rpc_data_t *rpc_data, int sema)
{
    int state;

    CpuSuspendIntr(&state);
    rpc_data->used_sema_bitfield &= ~(1 << sema);
    CpuResumeIntr(state);
}

static void *sif_rpc_packet_get(sif_rpc_data_t *rpc_data)
{
    SifRpcPktHeader_t *packet;
    int state;
    int i, rid;

    CpuSuspendIntr(&state);
    packet = rpc_data->pkt_table;
    for (i = 0; i < rpc_data->pkt_table_len; i++, packet = (SifRpcPktHeader_t *)((u8 *)packet + 64)) {
        if (!(packet->rec_id & 2)) {
            packet->rec_id = (i << 16) | 6;
            if (++rpc_data->pid == 1)
                rid = rpc_data->pid++;
            else
                rid = rpc_data->pid;
            packet->rpc_id = rid;
            packet->pkt_addr = packet;
            CpuResumeIntr(state);
            return packet;
        }
    }
    CpuResumeIntr(state);
    return NULL;
}

static void sif_rpc_packet_free(void *pkt)
{
    SifRpcPktHeader_t *packet = pkt;

    packet->rpc_id = 0;
    packet->rec_id &= ~2;
}

static void *sif_rpc_get_fpacket(sif_rpc_data_t *rpc_data)
{
    rpc_data->rdata_table_idx %= rpc_data->rdata_table_len;
    return rpc_data->rdata_table + (rpc_data->rdata_table_idx++ << 6);
}

static void *sif_rpc_get_fpacket2(sif_rpc_data_t *rpc_data, int rid)
{
    if (rid < 0 || rid >= rpc_data->client_table_len)
        return sif_rpc_get_fpacket(rpc_data);
    return rpc_data->client_table + (rid << 6);
}

static void sif_cmdh_rpc_end(void *data, sif_rpc_data_t *rpc_data)
{
    SifRpcRendPkt_t *request = data;
    SifRpcClientData_t *client, *cd;

    switch (request->cid) {
    case SIF_CMD_RPC_CALL:
        cd = request->client;
        if (cd->end_function != NULL)
            cd->end_function(cd->end_param);
        break;
    case SIF_CMD_RPC_BIND:
        cd = request->client;
        cd->server = request->server;
        cd->buff = request->buff;
        cd->cbuff = request->cbuff;
        break;
    case SIF_CMD_RPC_RDATA:
        break;
    default:
        break;
    }
    client = request->client;
    if (client->hdr.sema_id >= 0)
        iSetEventFlag(rpc_data->sif_rpc_sema_ef, 1 << client->hdr.sema_id);
    sif_rpc_packet_free(client->hdr.pkt_addr);
    client->hdr.pkt_addr = NULL;
}

static void sif_cmdh_rdata(SifRpcOtherDataPkt_t *request, sif_rpc_data_t *rpc_data)
{
    SifRpcRendPkt_t *rend;

    rend = sif_rpc_get_fpacket(rpc_data);
    rend->pkt_addr = request->pkt_addr;
    rend->client = (SifRpcClientData_t *)request->receive;
    rend->cid = SIF_CMD_RPC_RDATA;
    isceSifSendCmd(SIF_CMD_RPC_END, rend, 64, request->src, request->dest, request->size);
}

int sceSifGetOtherData(SifRpcReceiveData_t *rd, void *src, void *dest, int size, int mode)
{
    SifRpcOtherDataPkt_t *other;

    other = sif_rpc_packet_get(&sif_rpc_data);
    if (other == NULL)
        return -1;
    rd->hdr.pkt_addr = other;
    rd->hdr.rpc_id = other->rpc_id;
    other->pkt_addr = other;
    other->receive = rd;
    other->src = src;
    other->dest = dest;
    other->size = size;
    if (!(mode & 1)) {
        rd->hdr.sema_id = sif_rpc_get_sema(&sif_rpc_data);
        if (rd->hdr.sema_id < 0) {
            sif_rpc_packet_free(other);
            return -4;
        }
        if (sceSifSendCmd(SIF_CMD_RPC_RDATA, other, 64, NULL, NULL, 0) == 0) {
            sif_rpc_packet_free(other);
            sif_rpc_free_sema(&sif_rpc_data, rd->hdr.sema_id);
            return -2;
        }
        WaitEventFlag(sif_rpc_data.sif_rpc_sema_ef, 1 << rd->hdr.sema_id, 0, NULL);
        ClearEventFlag(sif_rpc_data.sif_rpc_sema_ef, ~(1 << rd->hdr.sema_id));
        sif_rpc_free_sema(&sif_rpc_data, rd->hdr.sema_id);
        return 0;
    }
    rd->hdr.sema_id = -1;
    if (sceSifSendCmd(SIF_CMD_RPC_RDATA, other, 64, NULL, NULL, 0) == 0) {
        sif_rpc_packet_free(other);
        return -2;
    }
    return 0;
}

static SifRpcServerData_t *sif_search_svdata(int sid, sif_rpc_data_t *rpc_data)
{
    SifRpcDataQueue_t *queue;
    SifRpcServerData_t *server;

    for (queue = rpc_data->active_queue; queue != NULL; queue = queue->next) {
        for (server = queue->link; server != NULL; server = server->link) {
            if (server->sid == sid)
                return server;
        }
    }
    return NULL;
}

static void sif_cmdh_bind(SifRpcBindPkt_t *bind, sif_rpc_data_t *rpc_data)
{
    SifRpcRendPkt_t *rend;
    SifRpcServerData_t *server;

    rend = sif_rpc_get_fpacket(rpc_data);
    rend->pkt_addr = bind->pkt_addr;
    rend->client = bind->client;
    rend->cid = SIF_CMD_RPC_BIND;
    server = sif_search_svdata(bind->sid, rpc_data);
    if (server == NULL) {
        rend->server = NULL;
        rend->buff = NULL;
        rend->cbuff = NULL;
    } else {
        rend->server = server;
        rend->buff = server->buff;
        rend->cbuff = server->cbuff;
    }
    isceSifSendCmd(SIF_CMD_RPC_END, rend, 64, NULL, NULL, 0);
}

int sceSifBindRpc(SifRpcClientData_t *client, int sid, int mode)
{
    SifRpcBindPkt_t *bind;

    client->command = 0;
    client->server = NULL;
    bind = sif_rpc_packet_get(&sif_rpc_data);
    if (bind == NULL)
        return -1;
    client->hdr.pkt_addr = bind;
    client->hdr.rpc_id = bind->rpc_id;
    bind->pkt_addr = bind;
    bind->client = client;
    bind->sid = sid;
    if (!(mode & 1)) {
        client->hdr.sema_id = sif_rpc_get_sema(&sif_rpc_data);
        if (client->hdr.sema_id < 0) {
            sif_rpc_packet_free(bind);
            return -4;
        }
        if (sceSifSendCmd(SIF_CMD_RPC_BIND, bind, 64, NULL, NULL, 0) == 0) {
            sif_rpc_packet_free(bind);
            sif_rpc_free_sema(&sif_rpc_data, client->hdr.sema_id);
            return -2;
        }
        WaitEventFlag(sif_rpc_data.sif_rpc_sema_ef, 1 << client->hdr.sema_id, 0, NULL);
        ClearEventFlag(sif_rpc_data.sif_rpc_sema_ef, ~(1 << client->hdr.sema_id));
        sif_rpc_free_sema(&sif_rpc_data, client->hdr.sema_id);
        return 0;
    }
    client->hdr.sema_id = -1;
    if (sceSifSendCmd(SIF_CMD_RPC_BIND, bind, 64, NULL, NULL, 0) == 0) {
        sif_rpc_packet_free(bind);
        return -2;
    }
    return 0;
}

static void sif_cmdh_call(SifRpcCallPkt_t *request, sif_rpc_data_t *rpc_data)
{
    SifRpcServerData_t *server;
    SifRpcDataQueue_t *base;

    server = request->server;
    base = server->base;
    if (base->start == NULL)
        base->start = server;
    else
        base->end->next = server;
    base->end = server;
    server->pkt_addr = request->pkt_addr;
    server->client = request->client;
    server->rpc_number = request->rpc_number;
    server->size = request->send_size;
    server->receive = request->receive;
    server->rsize = request->recv_size;
    server->rmode = request->rmode;
    server->rid = request->rec_id;
    if (base->thread_id >= 0 && base->active == 0)
        iWakeupThread(base->thread_id);
}

int sceSifCallRpc(SifRpcClientData_t *client, int rpc_number, int mode, void *send, int ssize, void *receive,
                  int rsize, SifRpcEndFunc_t end_function, void *end_param)
{
    SifRpcCallPkt_t *call;

    call = sif_rpc_packet_get(&sif_rpc_data);
    if (call == NULL)
        return -1;
    client->hdr.pkt_addr = call;
    client->hdr.rpc_id = call->rpc_id;
    client->end_function = end_function;
    client->end_param = end_param;
    call->pkt_addr = call;
    call->client = client;
    call->rpc_number = rpc_number;
    call->send_size = ssize;
    call->receive = receive;
    call->recv_size = rsize;
    call->server = client->server;
    if (mode & 1) {
        if (end_function == NULL)
            call->rmode = 0;
        else
            call->rmode = 1;
        client->hdr.sema_id = -1;
        if (sceSifSendCmd(SIF_CMD_RPC_CALL, call, 64, send, client->buff, ssize) == 0) {
            sif_rpc_packet_free(call);
            return -2;
        }
        return 0;
    }
    call->rmode = 1;
    client->hdr.sema_id = sif_rpc_get_sema(&sif_rpc_data);
    if (client->hdr.sema_id < 0) {
        sif_rpc_packet_free(call);
        return -4;
    }
    if (sceSifSendCmd(SIF_CMD_RPC_CALL, call, 64, send, client->buff, ssize) != 0) {
    WaitEventFlag(sif_rpc_data.sif_rpc_sema_ef, 1 << client->hdr.sema_id, 0, NULL);
    ClearEventFlag(sif_rpc_data.sif_rpc_sema_ef, ~(1 << client->hdr.sema_id));
    sif_rpc_free_sema(&sif_rpc_data, client->hdr.sema_id);
        return 0;
    }
        sif_rpc_packet_free(call);
        sif_rpc_free_sema(&sif_rpc_data, client->hdr.sema_id);
        return -2;
}

int sceSifCheckStatRpc(SifRpcClientData_t *cd)
{
    SifRpcPktHeader_t *packet = cd->hdr.pkt_addr;

    if (packet == NULL || cd->hdr.rpc_id != packet->rpc_id || !(packet->rec_id & 2))
        return 0;
    return 1;
}

void sceSifSetRpcQueue(SifRpcDataQueue_t *qd, int thread_id)
{
    SifRpcDataQueue_t *queue;
    int state;

    CpuSuspendIntr(&state);
    qd->thread_id = thread_id;
    qd->active = 0;
    qd->link = NULL;
    qd->start = NULL;
    qd->end = NULL;
    qd->next = NULL;
    if (sif_rpc_data.active_queue == NULL) {
        sif_rpc_data.active_queue = qd;
    } else {
        queue = sif_rpc_data.active_queue;
        while (queue->next != NULL)
            queue = queue->next;
        queue->next = qd;
    }
    CpuResumeIntr(state);
}

void sceSifRegisterRpc(SifRpcServerData_t *sd, int sid, SifRpcFunc_t func, void *buff, SifRpcFunc_t cfunc,
                       void *cbuff, SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *server;
    int state;

    CpuSuspendIntr(&state);
    sd->sid = sid;
    sd->func = func;
    sd->buff = buff;
    sd->next = NULL;
    sd->link = NULL;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (qd->link == NULL) {
        qd->link = sd;
    } else {
        server = qd->link;
        while (server->link != NULL)
            server = server->link;
        server->link = sd;
    }
    CpuResumeIntr(state);
}

SifRpcServerData_t *sceSifRemoveRpc(SifRpcServerData_t *sd, SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *server;
    int state;

    CpuSuspendIntr(&state);
    server = qd->link;
    if (server == sd) {
        qd->link = server->link;
    } else {
        while (server != NULL) {
            if (server->link == sd) {
                server->link = server->link->link;
                break;
            }
            server = server->link;
        }
    }
    CpuResumeIntr(state);
    return server;
}

SifRpcDataQueue_t *sceSifRemoveRpcQueue(SifRpcDataQueue_t *qd)
{
    SifRpcDataQueue_t *queue;
    int state;

    CpuSuspendIntr(&state);
    queue = sif_rpc_data.active_queue;
    if (queue == qd) {
        sif_rpc_data.active_queue = queue->next;
    } else {
        while (queue != NULL) {
            if (queue->next == qd) {
                queue->next = queue->next->next;
                break;
            }
            queue = queue->next;
        }
    }
    CpuResumeIntr(state);
    return queue;
}

SifRpcServerData_t *sceSifGetNextRequest(SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *server;
    int state;

    CpuSuspendIntr(&state);
    server = qd->start;
    if (server == NULL) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start = server->next;
    }
    CpuResumeIntr(state);
    return server;
}

void sceSifExecRequest(SifRpcServerData_t *sd)
{
    SifDmaTransfer_t dmat[2];
    int state;
    SifRpcRendPkt_t *rend;
    void *rec;
    int size, count, i;
    u32 id;

    size = 0;
    rec = sd->func(sd->rpc_number, sd->buff, sd->size);
    if (rec != NULL)
        size = sd->rsize;
    CpuSuspendIntr(&state);
    if (sd->rid & 4)
        rend = sif_rpc_get_fpacket2(&sif_rpc_data, sd->rid >> 16);
    else
        rend = sif_rpc_get_fpacket(&sif_rpc_data);
    CpuResumeIntr(state);
    rend->client = sd->client;
    rend->cid = SIF_CMD_RPC_CALL;
    if (sd->rmode) {
        while (!sceSifSendCmd(SIF_CMD_RPC_END, rend, 64, rec, sd->receive, size))
            ;
        return;
    }
    rend->rpc_id = 0;
    rend->rec_id = 0;
    count = 0;
    if (size > 0) {
        dmat[count].src = rec;
        dmat[count].dest = sd->receive;
        dmat[count].size = size;
        dmat[count].attr = 0;
        count++;
    }
    dmat[count].src = rend;
    dmat[count].dest = sd->pkt_addr;
    dmat[count].size = 64;
    dmat[count].attr = 0;
    count++;
    do {
        CpuSuspendIntr(&state);
        id = sceSifSetDma(dmat, count);
        CpuResumeIntr(state);
        if (id == 0) {
            for (i = 0xffff; i != -1; i--)
                ;
        }
    } while (id == 0);
}

void sceSifRpcLoop(SifRpcDataQueue_t *qd)
{
    SifRpcServerData_t *server;

    for (;;) {
        if ((server = sceSifGetNextRequest(qd)) != NULL)
            sceSifExecRequest(server);
        else
            SleepThread();
    }
}
