/* tu_371 0x2fac88-0x2fbbe8: medium; unk_2FAC88 (config/tu_map.tsv) */
#define sceSifExitRpc _hdr_sceSifExitRpc
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/sif_rpc.h"
#undef sceSifExitRpc

enum {
    SIF_RPC_END = 0x80000008,
    SIF_RPC_BIND = 0x80000009,
    SIF_RPC_CALL = 0x8000000A,
    SIF_RPC_OTHER_DATA = 0x8000000C,
    SIF_RPC_PACKET_COUNT = 32
};

extern int D_00568DF0;
extern SifRpcPkt D_00792540[SIF_RPC_PACKET_COUNT];
extern SifRpcPkt D_00792D40[SIF_RPC_PACKET_COUNT];
extern SifRpcPkt D_00793540[SIF_RPC_PACKET_COUNT];
void sceSifSetReg(u32, int);
void _request_end(void *packet, void *context);
void _request_rdata(void *packet, void *context);
void _request_bind(void *packet, void *context);
void _request_call(void *packet, void *context);

void sceSifInitRpc(int unused) {
    func_00300280();
    if (D_00568DF0 != 0) {
        func_003002C8();
        return;
    }
    D_00568DF0 = 1;
    func_003002C8();
    func_002FA5B8();
    func_00300280();
    D_00793D40.pkt_table = (SifRpcPkt *)((int)D_00792540 | 0x20000000);
    D_00793D40.pkt_table_len = SIF_RPC_PACKET_COUNT;
    D_00793D40.unused0C = 0;
    D_00793D40.unused10 = 0;
    D_00793D40.rdata_table = (SifRpcPkt *)((int)D_00792D40 | 0x20000000);
    D_00793D40.rdata_table_len = SIF_RPC_PACKET_COUNT;
    D_00793D40.client_table = (SifRpcPkt *)((int)D_00793540 | 0x20000000);
    D_00793D40.client_table_len = SIF_RPC_PACKET_COUNT;
    D_00793D40.rdata_table_idx = 0;
    D_00793D40.pid = 1;
    func_002FA8A0(SIF_RPC_END, _request_end, &D_00793D40);
    func_002FA8A0(SIF_RPC_BIND, _request_bind, &D_00793D40);
    func_002FA8A0(SIF_RPC_CALL, _request_call, &D_00793D40);
    func_002FA8A0(SIF_RPC_OTHER_DATA, _request_rdata, &D_00793D40);
    func_003002C8();
    if (sceSifGetReg(0x80000002) != 0) {
        return;
    }
    (D_00792540 + 1)->header.opt = 1;
    func_002FAA30(SIF_CMD_INIT, D_00792540 + 1, sizeof(SifCmdHeader), 0, 0, 0);
    while (func_002FA570(0) == 0)
        ;
    sceSifSetReg(0x80000002, 1);
}

void sceSifExitRpc(void) {
    func_002FA838();
    D_00568DF0 = 0;
}

SifRpcPkt *_sceRpcGetPacket(SifRpcState *rd) {
    SifRpcPkt *p;
    s32 i;
    s32 id;

    func_00300280();
    p = rd->pkt_table;
    for (i = 0; i < rd->pkt_table_len; i++, p++) {
        if (!(p->rec_id & 1)) {
            p->rec_id = (i << 16) | 5;
            rd->pid++;
            if (rd->pid == 1) {
                rd->pid++;
                id = 1;
            } else {
                id = rd->pid;
            }
            p->pkt_addr = p;
            p->rpc_id = id;
            func_003002C8();
            return p;
        }
    }
    func_003002C8();
    return 0;
}

void _sceRpcFreePacket(SifRpcPkt *pkt) {
    pkt->rpc_id = 0;
    pkt->rec_id &= 0xFFFFFFFE;
}

SifRpcPkt *_sceRpcGetFPacket(SifRpcState *rd) {
    s32 index = rd->rdata_table_idx % rd->rdata_table_len;
    SifRpcPkt *pkt = &rd->rdata_table[index];

    rd->rdata_table_idx = index + 1;
    return pkt;
}

SifRpcPkt *_sceRpcGetFPacket2(SifRpcState *rd, int idx) {
    if (idx < 0 || idx >= rd->client_table_len) {
        return _sceRpcGetFPacket(rd);
    }
    return &rd->client_table[idx];
}

s32 func_002F8410(s32);
void _request_end(void *packet, void *context) {
    SifRpcPkt *pkt = packet;
    SifClientData *cd;

    switch (pkt->data.call.command) {
    case SIF_RPC_CALL:
        cd = pkt->client;
        if (cd->end_func != 0) {
            cd->end_func(cd->end_param);
        }
        break;
    case SIF_RPC_BIND:
        cd = pkt->client;
        cd->serve = pkt->data.bind.server;
        cd->buff = pkt->data.bind.buff;
        cd->cbuff = pkt->data.bind.cbuff;
        break;
    case 0x8000000B:
        break;
    }
    cd = pkt->client;
    if (cd->sema >= 0) {
        func_002F8410(cd->sema);
    }
    _sceRpcFreePacket(cd->pkt);
    cd->pkt = 0;
}

void _request_rdata(void *packet, void *context) {
    SifRpcPkt *req = packet;
    SifRpcState *rd = context;
    SifRpcPkt *reply = _sceRpcGetFPacket(rd);
    SifRpcPkt *pkt_addr = req->pkt_addr;
    SifClientData *client = req->client;

    reply->pkt_addr = pkt_addr;
    reply->client = client;
    reply->data.call.command = SIF_RPC_OTHER_DATA;
    func_002FAA70(SIF_RPC_END, reply, sizeof(*reply), req->data.transfer.src,
                  (u32)req->data.transfer.dst, req->data.transfer.size);
}

int sceSifGetOtherData(SifClientData *cd, void *src, void *dst, int size, int mode) {
    SifRpcPkt *pkt;
    SemaParam sema;

    pkt = _sceRpcGetPacket(&D_00793D40);
    if (pkt == 0) {
        return -1;
    }
    {
        /* DEBT(ORDER): preserve the client and packet store order before dispatch. */
        volatile SifClientData *client = cd;
        volatile SifRpcPkt *request = pkt; /* DEBT(FAKE): SIF packet view that steers load/store order */

        client->pkt = pkt;
        client->rpc_id = pkt->rpc_id;
        request->data.transfer.src = src;
        request->data.transfer.dst = dst;
        request->data.transfer.size = size;
        request->pkt_addr = pkt;
    }
    pkt->client = cd;
    if (!(mode & 1)) {
        sema.maxCount = 1;
        sema.initCount = 0;
        cd->sema = CreateSema(&sema);
        if (cd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (func_002FAA30(SIF_RPC_OTHER_DATA, pkt, sizeof(*pkt), 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            func_002F83F0(cd->sema);
            return -2;
        }
        func_002F8420(cd->sema);
        func_002F83F0(cd->sema);
        return 0;
    }
    cd->sema = -1;
    if (func_002FAA30(SIF_RPC_OTHER_DATA, pkt, sizeof(*pkt), 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

SifServeData *_search_svdata(u32 command, SifRpcState *rd) {
    SifQueueData *q;
    SifServeData *s;

    for (q = rd->active_queue; q != 0; q = q->next) {
        for (s = q->link; s != 0; s = s->link) {
            if (s->command == command) {
                return s;
            }
        }
    }
    return 0;
}

void _request_bind(void *packet, void *context) {
    SifRpcPkt *pkt = packet;
    SifRpcState *rd = context;
    SifRpcPkt *reply = _sceRpcGetFPacket(rd);
    SifRpcPkt *pkt_addr = pkt->pkt_addr;
    SifClientData *client = pkt->client;
    SifServeData *sd;

    reply->client = client;
    reply->pkt_addr = pkt_addr;
    reply->data.bind.command = SIF_RPC_BIND;
    sd = _search_svdata(pkt->data.bind.command, rd);
    if (sd == 0) {
        reply->data.bind.server = 0;
        reply->data.bind.buff = 0;
        reply->data.bind.cbuff = 0;
    } else {
        reply->data.bind.server = sd;
        reply->data.bind.buff = sd->buff;
        reply->data.bind.cbuff = sd->cbuff;
    }
    func_002FAA70(SIF_RPC_END, reply, sizeof(*reply), 0, 0, 0);
}

int sceSifBindRpc(SifClientData *cd, u32 sid, int mode) {
    SifRpcPkt *pkt;
    SemaParam sema;

    cd->command = 0;
    cd->serve = 0;
    pkt = _sceRpcGetPacket(&D_00793D40);
    if (pkt == 0) {
        return -1;
    }
    cd->pkt = pkt;
    cd->rpc_id = pkt->rpc_id;
    pkt->data.bind.command = sid;
    pkt->pkt_addr = pkt;
    pkt->client = cd;
    if (!(mode & 1)) {
        sema.maxCount = 1;
        sema.initCount = 0;
        cd->sema = CreateSema(&sema);
        if (cd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (func_002FAA30(SIF_RPC_BIND, pkt, sizeof(*pkt), 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            func_002F83F0(cd->sema);
            return -2;
        }
        func_002F8420(cd->sema);
        func_002F83F0(cd->sema);
        return 0;
    }
    cd->sema = -1;
    if (func_002FAA30(SIF_RPC_BIND, pkt, sizeof(*pkt), 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

int func_002F9318(s32);
void _request_call(void *packet, void *context) {
    SifRpcPkt *pkt = packet;
    SifServeData *sd = pkt->data.call.server;
    SifQueueData *q = sd->base;

    if (q->start == 0) {
        q->start = sd;
    } else {
        q->end->next = sd;
    }
    /* DEBT(ORDER): finish updating the tail before reading the two request pointers. */
    ((volatile SifQueueData *)q)->end = sd;
    sd->paddr = ((volatile SifRpcPkt *)pkt)->pkt_addr; /* DEBT(FAKE): SIF packet view that steers load order */
    sd->client = ((volatile SifRpcPkt *)pkt)->client; /* DEBT(FAKE): SIF packet view that steers load order */
    sd->fno = pkt->data.call.command;
    sd->size = pkt->data.call.send_size;
    sd->recv = pkt->data.call.recv;
    sd->rsize = pkt->data.call.recv_size;
    sd->rmode = pkt->data.call.rmode;
    sd->rid = pkt->rec_id;
    if (q->key >= 0 && q->active == 0) {
        func_002F9318(q->key);
    }
}

int func_002FB4C8(SifClientData *cd, int rpc, int mode, void *send, int ssize, void *recv, int rsize, SifRpcEndFunc endfunc, volatile void *volatile efarg) { /* volatile: SIF RPC end-callback argument */
    SifRpcPkt *pkt;
    SemaParam sema;
    s32 rpc_id;
    void *serve;

    pkt = _sceRpcGetPacket(&D_00793D40);
    if (pkt == 0) {
        return -1;
    }
    {
        /* DEBT(ORDER): fetch the callback argument before the ID and preserve packet store order. */
        volatile SifClientData *client = cd;
        volatile SifRpcPkt *request = pkt; /* DEBT(FAKE): SIF packet view that steers load/store order */
        volatile void *ef = efarg; /* volatile: SIF RPC end-callback argument */

        rpc_id = request->rpc_id;
        client->end_param = ef;
        client->pkt = pkt;
        client->rpc_id = rpc_id;
        client->end_func = endfunc;
        request->data.call.command = rpc;
        request->data.call.send_size = ssize;
        request->data.call.recv = recv;
        request->data.call.recv_size = rsize;
        request->pkt_addr = pkt;
        serve = client->serve;
        request->client = cd;
    }
    pkt->data.call.server = serve;
    if (!(mode & 2)) {
        if (send == recv) {
            func_002FABD8(send, ssize < rsize ? rsize : ssize);
        } else {
            if (ssize > 0) {
                func_002FABD8(send, ssize);
            }
            if (rsize > 0) {
                func_002FABD8(recv, rsize);
            }
        }
    }
    if (mode & 1) {
        if (endfunc == 0) {
            pkt->data.call.rmode = 0;
        } else {
            pkt->data.call.rmode = 1;
        }
        cd->sema = -1;
        if (func_002FAA30(SIF_RPC_CALL, pkt, sizeof(*pkt), send, (int)cd->buff, ssize) != 0) {
            return 0;
        }
        _sceRpcFreePacket(pkt);
        return -2;
    }
    sema.maxCount = 1;
    sema.initCount = 0;
    cd->sema = CreateSema(&sema);
    if (cd->sema < 0) {
        _sceRpcFreePacket(pkt);
        return -3;
    }
    pkt->data.call.rmode = 1;
    /* DEBT(CAST): a word load keeps the buffer address after the reply mode store. */
    if (func_002FAA30(SIF_RPC_CALL, pkt, sizeof(*pkt), send, *(s32 *)&cd->buff, ssize) == 0) {
        func_002F83F0(cd->sema);
        _sceRpcFreePacket(pkt);
        return -2;
    }
    func_002F8420(cd->sema);
    func_002F83F0(cd->sema);
    return 0;
}

int sceSifCheckStatRpc(SifClientData *client)
{
    SifRpcPkt *pkt = client->pkt;

    if (pkt == 0 || client->rpc_id != pkt->rpc_id || !(pkt->rec_id & 1)) {
        return 0;
    }
    return 1;
}

void sceSifSetRpcQueue(SifQueueData *queue, s32 key)
{
    SifQueueData *next;
    SifQueueData *cursor;
    SifQueueData *tail;

    func_00300280();
    queue->key = key;
    queue->active = 0;
    queue->link = 0;
    queue->start = 0;
    queue->end = 0;
    queue->next = 0;
    if (D_00793D40.active_queue == 0)
    {
        D_00793D40.active_queue = queue;
    }
    else
    {
        tail = D_00793D40.active_queue;
        cursor = tail->next;
        if (cursor != 0)
        {
            do
            {
                tail = cursor;
                next = tail->next;
                cursor = next;
            } while (next != 0);
        }
        tail->next = queue;
    }
    func_003002C8();
}

void sceSifRegisterRpc(SifServeData *server, u32 command,
    SifRpcHandler func, void *buffer,
    SifRpcHandler cfunc, void *cbuffer, SifQueueData *queue)
{
    SifServeData *first;
    SifServeData *tail;
    SifServeData *next;
    SifServeData *current;

    func_00300280();
    /* DEBT(ORDER): clear both links before reading the registered server list. */
    ((volatile SifServeData *)server)->next = 0;
    ((volatile SifServeData *)server)->link = 0; /* DEBT(FAKE): queue view that steers store order */
    server->command = command;
    first = ((volatile SifQueueData *)queue)->link; /* DEBT(FAKE): queue view that steers load order */
    server->func = func;
    server->buff = buffer;
    server->cfunc = cfunc;
    server->cbuff = cbuffer;
    server->base = queue;
    if (first == 0) {
        queue->link = server;
    } else {
        tail = first;
        next = tail->link;
        if (next != 0) {
            do {
                tail = next;
                current = tail->link;
                next = current;
            } while (current != 0);
        }
        tail->link = server;
    }
    func_003002C8();
}

SifServeData *sceSifRemoveRpc(SifServeData *sd, SifQueueData *qd)
{
    SifServeData *s;

    func_00300280();
    s = qd->link;
    if (s == sd) {
        qd->link = s->link;
    } else {
        while (s != 0) {
            if (s->link == sd) {
                s->link = sd->link;
                break;
            }
            s = s->link;
        }
    }
    func_003002C8();
    return s;
}

SifQueueData *sceSifRemoveRpcQueue(SifQueueData *qd)
{
    SifQueueData *q;

    func_00300280();
    q = D_00793D40.active_queue;
    if (q == qd) {
        D_00793D40.active_queue = q->next;
    } else {
        while (q != 0) {
            if (q->next == qd) {
                q->next = qd->next;
                break;
            }
            q = q->next;
        }
    }
    func_003002C8();
    return q;
}

SifServeData *sceSifGetNextRequest(SifQueueData *qd)
{
    SifServeData *sd;

    func_00300280();
    sd = qd->start;
    if (sd == 0) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start = sd->next;
    }
    func_003002C8();
    return sd;
}

void sceSifExecRequest(SifServeData *sd) {
    SifRpcPkt *pkt;
    int rsize;
    void *ret;
    SifDmaTransfer dmat[2];
    int ndma;
    int id;
    int i;

    rsize = 0;
    ret = sd->func(sd->fno, sd->buff, sd->size);
    if (ret != 0) {
        rsize = sd->rsize;
    }
    if (sd->size > 0) {
        func_002FABD8(sd->buff, sd->size);
    }
    if (rsize > 0) {
        func_002FABD8(ret, rsize);
    }
    func_00300280();
    if (sd->rid & 4) {
        pkt = _sceRpcGetFPacket2(&D_00793D40, (sd->rid >> 16) & 0xFFFF);
    } else {
        pkt = _sceRpcGetFPacket(&D_00793D40);
    }
    CALL_func_003002C8_INT();
    {
        SifClientData *client = sd->client;
        pkt->data.call.command = SIF_RPC_CALL;
        pkt->client = client;
    }
    if (sd->rmode != 0) {
        while (func_002FAA30(SIF_RPC_END, pkt, sizeof(*pkt), ret, (u32)sd->recv, rsize) == 0)
            ;
        return;
    }
    pkt->rpc_id = 0;
    pkt->rec_id = 0;
    ndma = 0;
    if (rsize > 0) {
        dmat[ndma].eeAddress = (u32)ret;
        dmat[ndma].iopAddress = (u32)sd->recv;
        dmat[ndma].size = rsize;
        dmat[ndma].attributes.word = SIF_DMA_NORMAL;
        ndma = 1;
    }
    dmat[ndma].eeAddress = (u32)pkt;
    dmat[ndma].iopAddress = (u32)sd->paddr;
    dmat[ndma].size = sizeof(*pkt);
    dmat[ndma].attributes.word = SIF_DMA_NORMAL;
    ndma++;
    do {
        if ((id = sceSifSetDma(dmat, ndma)) != 0) {
            break;
        }
        i = 0x100000;
        while (--i != -1)
            ;
    } while (id == 0);
}

void sceSifRpcLoop(SifQueueData *qd)
{
    SifServeData *sd;

    while (1) {
        while ((sd = sceSifGetNextRequest(qd)) != 0) {
            sceSifExecRequest(sd);
        }
        SleepThread();
    }
}
