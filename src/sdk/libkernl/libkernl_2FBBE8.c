/* tu_372 0x2fbbe8-0x2ff270: medium; ~sce (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/op_sif_ext.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 g_FioRpcResult;
extern SifClientData g_FioRpcClient;
extern s32 g_FioRcvIntrArg;
extern void *g_FioInitArg;
extern s32 *g_FioIoctlArgPtr;
extern s32 g_SceFsSemaSlots[FIO_SLOT_COUNT];
void sceSifInitRpc(s32);
void _sceFs_Rcv_Intr(void *packet, void *context);

typedef struct {
    s32 sema;
    void *result;
    s32 resultSize;
} FioRequestHeader;

typedef struct {
    FioRequestHeader header;
    char s1[0x400];
    char s2[0x400];
} Pkt2Str;

typedef struct {
    FioRequestHeader header;
    char s1[0x400];
    u8 buf[0x400];
    s32 cmd;
    s32 arglen;
    void *outbuf;
    s32 buflen;
} PktDevctl;

typedef struct {
    FioRequestHeader header;
    char s1[0x400];
    char s2[0x400];
    u8 buf[0x400];
    s32 flag;
    s32 len;
} PktMount;

typedef struct {
    u8 b[0x40];
} StatBlk64;

typedef struct {
    FioRequestHeader header;
    s32 mask;
    StatBlk64 stat;
    u8 name[0x400];
} PktChstat;

/* Later versions of the IOP protocol append an EE slot index to the
 * open, close, read, write and seek requests. */
typedef struct {
    FioRequestHeader header;
    s32 fd;
#ifndef FFX_TARGET_JP
    s32 slot;
#endif
} PktClose;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    s32 offset;
    s32 whence;
#ifndef FFX_TARGET_JP
    s32 slot;
#endif
} PktLseek;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    void *buf;
    s32 len;
    s32 pad18;
#ifndef FFX_TARGET_JP
    s32 slot;
#endif
} PktRead;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    s32 cmd;
    u8 arg[0x400];
    s32 outbuf;
    u32 buflen;
    u32 arglen;
} PktIoctl2;

typedef struct {
    FioRequestHeader header;
    s8 name[0x400];
} Pkt1Str;

typedef struct {
    FioRequestHeader header;
    s32 arg;
    s8 name[0x400];
} PktStrArg;

typedef struct {
    FioRequestHeader header;
    void *buf;
    u8 name[0x400];
} PktGetstat;

typedef struct {
    FioRequestHeader header;
    u32 pad0C;
    s32 arg;
    s8 name[0x400];
} PktSync;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    s64 offset;
    s32 whence;
#ifndef FFX_TARGET_JP
    s32 slot;
#endif
} PktLseek64;

typedef struct {
    FioRequestHeader header;
    u32 buflen;
    void *buf;
    s8 name[0x400];
    u8 pad414[0x80C - 0x414]; /* readlink transfers the full two-path buffer */
} PktReadlink;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    s32 cmd;
    u8 arg[0x400];
    s32 f414;
    s32 f418;
    s32 len;
} PktIoctl;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    void *buf;
    s32 len;
    s32 prefixLength;
    u8 data[16];
#ifndef FFX_TARGET_JP
    s32 slot;
#endif
} PktWrite;

typedef struct {
    FioRequestHeader header;
    s32 flags;
    s32 mode;
    char name[0x400];
#ifndef FFX_TARGET_JP
    s32 slot;
#endif
} PktOpen;

/* The request semaphore serializes access to the shared RPC buffer. */
typedef union {
    Pkt2Str paths;
    PktDevctl devctl;
    PktMount mount;
    PktChstat chstat;
    PktClose close;
    PktLseek lseek;
    PktRead read;
    PktIoctl2 ioctl2;
    Pkt1Str path;
    PktStrArg strarg;
    PktGetstat getstat;
    PktSync sync;
    PktLseek64 lseek64;
    PktReadlink readlink;
    PktOpen open;
    PktWrite write;
    PktIoctl ioctl;
} FioRequest;
extern FioRequest g_FioRequest;

void _sceFsIobSemaMK(void)
{
    SemaParam sema;

    if (g_SceFsIobSema == -1) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        g_SceFsIobSema = CreateSema(&sema);
        g_SceFsSemaSlotsSema = CreateSema(&sema);
    }
}

FioSlot *new_iob(void)
{
    FioSlot *p;

    _sceFsIobSemaMK();
    WaitSema(g_SceFsIobSema);
    for (p = g_FioSlots; p < g_FioSlots + FIO_SLOT_COUNT; p++) {
        if (p->flags == 0) {
            p->flags = FIO_SLOT_RESERVED;
            SignalSema(g_SceFsIobSema);
            return p;
        }
    }
    SignalSema(g_SceFsIobSema);
    return 0;
}

FioSlot *get_iob(u32 i)
{
    FioSlot *p;

    _sceFsIobSemaMK();
    WaitSema(g_SceFsIobSema);
    if (i >= FIO_SLOT_COUNT) {
        SignalSema(g_SceFsIobSema);
        return 0;
    }
    p = &g_FioSlots[i];
    SignalSema(g_SceFsIobSema);
    return p;
}

typedef struct {
    s32 sema;
    s32 cmd;
    void *result;
    s32 resultSize;
} FioCompletionHeader;

/* The IOP writes the result at +0x10 and command-specific data at +0x14. */
extern FioCompletionHeader g_FioCompletionHeader;
extern union {
    s32 word;
    u64 wide;
} g_FioCompletionResult;
extern union {
    SifReadCompletion read;
    struct { void *dst; u8 bytes[0x144]; } fixed;
    struct { void *dst; u32 length; u8 bytes[0x400]; } variable;
} g_FioCompletionData;

void _sceFs_Rcv_Intr(void *packet, void *context) {
    FioCompletionHeader *p = &g_FioCompletionHeader;
    FioCompletionHeader hdr;
    void *dst;
    u32 len;
    s32 i;
    u8 *p1;
    s32 sema;

    __builtin_memcpy(&hdr.sema, UNCACHED(&p->sema), 4);
    __builtin_memcpy(&hdr.cmd, UNCACHED(&p->cmd), 4);
    __builtin_memcpy(&hdr.result, UNCACHED(&p->result), 4);
    __builtin_memcpy(&hdr.resultSize, UNCACHED(&p->resultSize), 4);
#ifdef FFX_TARGET_JP
    memcpy(hdr.result, UNCACHED(p + 1), hdr.resultSize);
#else
    if (hdr.sema >= 0) {
        memcpy(hdr.result, UNCACHED(p + 1), hdr.resultSize);
    }
#endif
    switch (hdr.cmd) {
    case 2: {
        SifReadCompletion *rd = UNCACHED(&g_FioCompletionData.read);
        if (rd->size1 > 0) {
            p1 = rd->dest1;
            for (i = 0; i < rd->size1; i++) {
                p1[i] = rd->buf1[i];
            }
        }
        if (rd->size2 > 0) {
            p1 = rd->dest2;
            for (i = 0; i < rd->size2; i++) {
                p1[i] = rd->buf2[i];
            }
        }
        break;
    }
    case 11: {
        __builtin_memcpy(&dst, UNCACHED(&g_FioCompletionData.fixed.dst), 4);
        __builtin_memcpy(dst, UNCACHED(&g_FioCompletionData.fixed.bytes), 0x144);
        break;
    }
    case 12: {
        __builtin_memcpy(&dst, UNCACHED(&g_FioCompletionData.fixed.dst), 4);
        __builtin_memcpy(dst, UNCACHED(&g_FioCompletionData.fixed.bytes), 0x40);
        break;
    }
    case 23:
    case 25:
    case 26: {
        __builtin_memcpy(&dst, UNCACHED(&g_FioCompletionData.variable.dst), 4);
        __builtin_memcpy(&len, UNCACHED(&g_FioCompletionData.variable.length), 4);
        if (len > 0x400) {
            len = 0x400;
        }
        memcpy(dst, UNCACHED(&g_FioCompletionData.variable.bytes), len);
        break;
    }
    }
    if (hdr.sema < 0) {
        hdr.sema = -hdr.sema;
        sema = hdr.sema;
        for (i = 0; i < FIO_SLOT_COUNT; i++) {
            if (g_SceFsSemaSlots[i] == sema) {
                g_SceFsSemaSlots[i] = -1;
                __asm__(""); /* DEBT(ORDER): retire the ID before branching out of the scan. */
                break;
            }
            __asm__("" : "+r"(sema)); /* DEBT(ORDER): keep the positive ID live across scan iterations. */
        }
    } else {
        iSignalSema(hdr.sema);
    }
}

void _sceFsSemInit(void)
{
    SemaParam sema;

    if (g_SceFsSema == -1) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        g_SceFsSema = CreateSema(&sema);
    }
}

int _sceFsWaitS(int id)
{
    _sceFsSemInit();
    WaitSema(g_SceFsSema);
    return 0;
}

void _sceFsSigSema(void)
{
    SignalSema(g_SceFsSema);
}

#ifndef FFX_TARGET_JP
SifFileCallback scePowerOffHandler(SifFileCallback func, void *arg)
{
    FioCallback *cb = &g_FioCallbacks;
    SifFileCallback old;

    _sceFsWaitS(0x1B);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    DIntr();
    old = cb->func;
    cb->arg = arg;
    cb->func = func;
    EIntr();
    _sceFsSigSema();
    return old;
}

void _sceFs_Poff_Intr(void *packet, void *context)
{
    FioCallback *cb = context;
    SifFileCallback fn = cb->func;
    if (fn) {
        fn(cb->arg);
    }
    SYNC();
    EI();
}
#endif

int sceFsInit(void) {
#ifdef FFX_TARGET_JP
    void *initArg;
    int status;
#else
    FioCallback *cb = &g_FioCallbacks;
#endif
    FioSlot *p;
    int i;

    sceSifInitRpc(0);
#ifdef FFX_TARGET_JP
    do {
        DI();
        SYNC_P();
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
#else
    cb->func = NULL;
    cb->arg = NULL;
    DIntr();
#endif
    sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, &g_FioRcvIntrArg);
#ifdef FFX_TARGET_JP
    EI();
#else
    sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, cb);
    EIntr();
#endif
    while (1) {
        if (sceSifBindRpc(&g_FioRpcClient, 0x80000001, 0) < 0) {
            return -1;
        }
        if (g_FioRpcClient.serve != 0) {
            break;
        }
        i = 0x100000;
        while (i-- != 0)
            ;
    }
    _sceFsIobSemaMK();
    WaitSema(g_SceFsIobSema);
    for (p = g_FioSlots; p < &g_FioSlots[FIO_SLOT_COUNT]; p++) {
        p->flags = 0;
    }
    SignalSema(g_SceFsIobSema);
#ifdef FFX_TARGET_JP
    initArg = &g_FioCompletionHeader;
    if (sceSifCallRpc(&g_FioRpcClient, 0xFF, 0, &initArg, 4, &g_FioRpcResult, 4, NULL, NULL) < 0) {
#else
    g_FioInitArg = &g_FioCompletionHeader;
    if (sceSifCallRpc(&g_FioRpcClient, 0xFF, 0, &g_FioInitArg, 4, &g_FioRpcResult, 4, NULL, NULL) < 0) {
#endif
        return -0x10001;
    }
    __builtin_memcpy(g_FioVersion, UNCACHED(&g_FioRpcResult), 4);
    g_SceFsInitFlag = 1;
    return 0;
}

int _fs_version(void)
{
    u8 *ver = g_SifRpcVersionString;
    u8 *cur = g_FioVersion;
    int ret = 0;

#ifdef FFX_TARGET_JP
    if (memcmp(cur, ver, 4) != 0) {
        ret = memcmp(cur, g_SceFsVersionString, 4) != 0;
    }
#else
    if (memcmp(cur, ver, 4) != 0 && memcmp(cur, g_SceFsVersionString, 4) != 0) {
        ret = memcmp(ver, g_SceFsVersionString, 4) != 0;
    }
#endif
    return ret;
}

int sceFsReset(void)
{
    g_SceFsInitFlag = 0;
    memset(g_FioVersion, 0, 4);
    return 0;
}

s32 sceOpen(const char *name, s32 flags, ...) {
    PktOpen *pkt = &g_FioRequest.open;
    SemaParam sp10;
    s32 sp30;
    FioSlot *slot;
    s32 i;
    s32 mode;
    s32 requestSize;
#ifndef FFX_TARGET_JP
    s32 idx;
#endif
    s32 sema;
    s32 res2;
    s32 *ap;

    _sceFsWaitS(0);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return -0x10004;
    }
    slot = new_iob();
    if (slot == NULL) {
        _sceFsSigSema();
        return -0x13;
    }
    R7_VA_START(ap, flags, 6);
    mode = *ap;
    for (i = 0; i < 0x400; i++) {
        if ((pkt->name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        i = 0x3FF;
        pkt->name[i] = 0;
    }
#ifdef FFX_TARGET_JP
    pkt->flags = flags & 0x0FFFFFFF;
#else
    idx = slot - g_FioSlots;
    pkt->flags = flags & 0x6FFFFFFF;
#endif
    pkt->mode = mode;
#ifndef FFX_TARGET_JP
    pkt->slot = idx;
#endif
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    sema = CreateSema(&sp10);
    pkt->header.sema = sema;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
#ifdef FFX_TARGET_JP
    requestSize = offsetof(PktOpen, name) + i + 1;
#else
    requestSize = sizeof(*pkt);
#endif
    if (sceSifCallRpc(&g_FioRpcClient, 0, 0, &g_FioRequest, requestSize, &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -0xB;
    }
    res2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (res2 == 0) {
        DeleteSema(sema);
        return -0xB;
    }
    WaitSema(sema);
    DeleteSema(sema);
    if (sp30 < 0) {
        WaitSema(g_SceFsIobSema);
        slot->flags = 0;
        SignalSema(g_SceFsIobSema);
        return sp30;
    }
#ifndef FFX_TARGET_JP
    res2 = idx;
#endif
    WaitSema(g_SceFsIobSema);
    slot->fd = sp30;
    slot->flags |= flags;
#ifdef FFX_TARGET_JP
    res2 = slot - g_FioSlots;
#endif
    SignalSema(g_SceFsIobSema);
    return res2;
}

s32 sceClose(s32 fd) {
    PktClose *pkt = &g_FioRequest.close;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(1);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || (slot->flags == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    sp10.maxCount = 1;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    sp10.initCount = 0;
    sp10.option = 0;
    temp_2 = CreateSema(&sp10);
    pkt->header.sema = temp_2;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 1, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_2);
        _sceFsSigSema();
        return -0xB;
    }
    slot->flags = 0;
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_2);
        return -0xB;
    }
    WaitSema(temp_2);
    DeleteSema(temp_2);
    if (sp30 < 0) {
        return sp30;
    }
#ifdef FFX_TARGET_JP
    WaitSema(g_SceFsIobSema);
    temp_16_2 = slot - g_FioSlots;
    SignalSema(g_SceFsIobSema);
    return temp_16_2;
#else
    return 0;
#endif
}

enum { FIO_ASYNC = 0x8000, FIO_SKIP_CACHE_SYNC = 0x20000000 };

/* A negative semaphore ID tells the completion handler to retire the entry
 * instead of copying a result to the caller's stack.
 * DEBT(ORDER): initialize the caller's index before loading the first pending ID. */
#define FIO_TRACK_ASYNC(header, index) { \
    WaitSema(g_SceFsSemaSlotsSema); \
    index = 0; \
    __asm__("" :  : "m"(g_SceFsSemaSlots[0])); \
    for (; index < FIO_SLOT_COUNT; index++) { \
        if (g_SceFsSemaSlots[index] == -1) { \
            g_SceFsSemaSlots[index] = (header).sema; \
            (header).sema = -(header).sema; \
            break; \
        } \
    } \
    SignalSema(g_SceFsSemaSlotsSema); \
}

s32 sceLseek(s32 fd, s32 b, s32 c) {
    PktLseek *pkt = &g_FioRequest.lseek;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_18;
    s32 flags;
    s32 mode;
    s32 pendingIndex;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(4);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || ((flags = slot->flags) == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    pkt->offset = b;
    pkt->whence = c;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_18 = CreateSema(&sp10);
    pkt->header.sema = temp_18;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    mode = flags;
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (sceSifCallRpc(&g_FioRpcClient, 4, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_18);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(temp_18);
        return 0;
    }
    WaitSema(temp_18);
    DeleteSema(temp_18);
    return sp30;
}

s32 sceRead(s32 fd, void *buf, s32 size) {
    PktRead *pkt = &g_FioRequest.read;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_18;
    s32 flags;
    s32 mode;
    s32 pendingIndex;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(2);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || ((flags = slot->flags) == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    sp10.maxCount = 1;
    pkt->buf = buf;
    pkt->len = size;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_18 = CreateSema(&sp10);
    pkt->header.sema = temp_18;
    mode = flags;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (!(mode & FIO_SKIP_CACHE_SYNC)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&g_FioCompletionHeader, 0xA4);
    sceSifWriteBackDCache(pkt, sizeof(*pkt));
    if (sceSifCallRpc(&g_FioRpcClient, 2, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_18);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(temp_18);
        return 0;
    }
    WaitSema(temp_18);
    DeleteSema(temp_18);
    return sp30;
}

s32 sceWrite(s32 fd, void *buf, s32 size) {
    PktWrite *pkt = &g_FioRequest.write;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_16_3;
    s32 temp_20;
    s32 flags;
    s32 mode;
    s32 var_5;
    s32 pendingIndex;
    s32 tmp;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(3);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || ((flags = slot->flags) == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    sp10.maxCount = 1;
    pkt->len = size;
    pkt->buf = buf;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_20 = CreateSema(&sp10);
    pkt->header.sema = temp_20;
    mode = flags;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (((u32)buf & 0xF) == 0) {
        temp_16_2 = 0;
    } else {
        u32 sh = (u32)buf >> 4;
        tmp = (s32)buf - 0x10;
        sh <<= 4;
        temp_16_2 = sh - tmp;
    }
    temp_16_2 = (size < temp_16_2) ? size : temp_16_2;
    if (!(mode & FIO_SKIP_CACHE_SYNC)) {
        sceSifWriteBackDCache(buf, size);
    }
    buf = UNCACHED(buf);
    pkt->prefixLength = temp_16_2;
    for (var_5 = 0; var_5 < temp_16_2; var_5++) {
        pkt->data[var_5] = ((u8 *)buf)[var_5];
    }
    if (sceSifCallRpc(&g_FioRpcClient, 3, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_20);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_3 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_3 == 0) {
        DeleteSema(temp_20);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(temp_20);
        return 0;
    }
    WaitSema(temp_20);
    DeleteSema(temp_20);
    return sp30;
}

s32 sceIoctl(s32 fd, s32 cmd, void *arg) {
    PktIoctl *pkt = &g_FioRequest.ioctl;
    SemaParam sp10;
    s32 sp30;
    FioSlot *slot;
    s32 i;
    s32 sema;
    s32 res2;
    s32 one = 1;

    slot = get_iob(fd);
    _sceFsWaitS(one + 4);
    g_FioIoctlArgPtr = (s32 *)arg;
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    if (slot == NULL || slot->flags == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->f414 = 0;
    pkt->f418 = 0;
    switch (cmd) {
    case 1: {
        s32 *p, *q;
        WaitSema(g_SceFsSemaSlotsSema);
        p = g_SceFsSemaSlots;
        q = g_SceFsSemaSlots;
        /* DEBT(FAKE): subtract identical pointers to produce zero with the original register allocation. */
        i = p - q;
        __asm__(""); /* DEBT(ORDER): initialize the scan index before the first load. */
        for (; i < FIO_SLOT_COUNT; i++) {
            if (g_SceFsSemaSlots[i] != -1) {
                break;
            }
        }
        if (i == FIO_SLOT_COUNT) {
            *g_FioIoctlArgPtr = 0;
        } else {
            *g_FioIoctlArgPtr = 1;
        }
        SignalSema(g_SceFsSemaSlotsSema);
        _sceFsSigSema();
        return 0;
    }
    case 2:
        *(s32 *)arg = *(s32 *)UNCACHED(&g_FioCompletionResult.word);
        _sceFsSigSema();
        return 0;
    case 3:
        *(u64 *)arg = *(u64 *)UNCACHED(&g_FioCompletionResult.wide);
        _sceFsSigSema();
        return 0;
    }
    pkt->fd = slot->fd;
    pkt->cmd = cmd;
    if (arg == NULL) {
        pkt->len = 0;
    } else {
        pkt->len = 0x400;
        __builtin_memcpy(pkt->arg, arg, 0x400);
    }
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    sema = CreateSema(&sp10);
    pkt->header.sema = sema;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (sceSifCallRpc(&g_FioRpcClient, 5, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(sema);
        _sceFsSigSema();
        return -0xB;
    }
    res2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (res2 == 0) {
        DeleteSema(sema);
        return -0xB;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return sp30;
}

s32 sceIoctl2(s32 fd, s32 arg1, void *arg2, u32 arg3, s32 arg4, u32 arg5) {
    PktIoctl2 *pkt = &g_FioRequest.ioctl2;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_18_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0x1A);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    if ((slot == NULL) || (slot->flags == 0)) {
        _sceFsSigSema();
        return -9;
    }
    if ((arg3 >= 0x401U) || (arg5 >= 0x401U)) {
        return -0x16;
    }
    if (arg2 == NULL) {
        pkt->arglen = 0U;
    } else {
        memcpy(pkt->arg, arg2, arg3);
    }
    pkt->fd = slot->fd;
    pkt->cmd = arg1;
    pkt->arglen = arg3;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_18_2 = CreateSema(&sp10);
    pkt->buflen = arg5;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    pkt->outbuf = arg4;
    pkt->header.sema = temp_18_2;
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (sceSifCallRpc(&g_FioRpcClient, 0x1A, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_18_2);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_18_2);
        return -0xB;
    }
    WaitSema(temp_18_2);
    DeleteSema(temp_18_2);
    return sp30;
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int _sceCallCode(const char *a, int b) {
    Pkt1Str *pkt = &g_FioRequest.path;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_16;

    _sceFsWaitS(b);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_16 = 0; var_16 < 0x400; var_16++) {
        if ((pkt->name[var_16] = a[var_16]) == 0) {
            break;
        }
    }
    if (var_16 == 0x400) {
        pkt->name[0x3FF] = 0;
        var_16 = 0x3FF;
    }
    sp10.initCount = 0;
    sp10.maxCount = 1;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, b, 0, &g_FioRequest, var_16 + 0xD, &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

int sceRemove(const char *a)
{
    return _sceCallCode(a, 6);
}

s32 sceMkdir(s8 *arg0, s32 arg1) {
    PktStrArg *pkt = &g_FioRequest.strarg;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_16;

    _sceFsWaitS(7);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_16 = 0; var_16 < 0x400; var_16++) {
        if ((pkt->name[var_16] = arg0[var_16]) == 0) {
            break;
        }
    }
    if (var_16 == 0x400) {
        pkt->name[0x3FF] = 0;
        var_16 = 0x3FF;
    }
    pkt->arg = arg1;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 7, 0, &g_FioRequest, var_16 + 0x11, &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

int sceRmdir(const char *a)
{
    return _sceCallCode(a, 8);
}

s32 sceFormat(s8 *dev, s8 *a, u8 *b, s32 c) {
    PktMount *pkt = &g_FioRequest.mount;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0xE);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s1[var_5] = dev[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    if (a == NULL) {
        pkt->s2[0] = 0;
    } else {
        for (var_5 = 0; var_5 < 0x400; var_5++) {
            if ((pkt->s2[var_5] = a[var_5]) == 0) {
                break;
            }
        }
        if (var_5 == 0x400) {
            pkt->s2[0x3FF] = 0;
        }
    }
    if (c > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (var_5 = 0; var_5 < c; var_5++) {
        pkt->buf[var_5] = b[var_5];
    }
    pkt->flag = c;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.sema = temp_17;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    sceSifWriteBackDCache(&g_FioRequest, offsetof(PktMount, len));
    if (sceSifCallRpc(&g_FioRpcClient, 0xE, 0, &g_FioRequest, offsetof(PktMount, len), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

s32 sceAddDrv(s32 arg0) {
    PktClose *pkt = &g_FioRequest.close;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_2;

    _sceFsWaitS(0xF);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    pkt->fd = arg0;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_2 = CreateSema(&sp10);
    pkt->header.sema = temp_2;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0xF, 0, &g_FioRequest, offsetof(PktClose, fd) + sizeof(pkt->fd), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_2);
        _sceFsSigSema();
        return -1;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_2);
        return -1;
    }
    WaitSema(temp_2);
    DeleteSema(temp_2);
    return sp30;
}

int sceDelDrv(const char *a)
{
    return _sceCallCode(a, 0x10);
}

s32 sceDopen(s8 *path) {
    s32 var_17;
    FioSlot *slot;

#ifndef FFX_TARGET_JP
    _sceFsWaitS(9);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    _sceFsSigSema();
#endif
    slot = new_iob();
    if (slot == NULL) {
        return -0x13;
    }
    var_17 = _sceCallCode((const char *)path, 9);
    if (var_17 < 0) {
        WaitSema(g_SceFsIobSema);
        slot->flags = 0;
        SignalSema(g_SceFsIobSema);
        return var_17;
    }
    WaitSema(g_SceFsIobSema);
    slot->fd = var_17;
    var_17 = slot - g_FioSlots;
    SignalSema(g_SceFsIobSema);
    return var_17;
}

s32 sceDclose(s32 fd) {
    PktClose *pkt = &g_FioRequest.close;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0xA);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || (slot->flags == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_2 = CreateSema(&sp10);
    pkt->header.sema = temp_2;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0xA, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_2);
        _sceFsSigSema();
        return -0xB;
    }
    slot->flags = 0;
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_2);
        return -0xB;
    }
    WaitSema(temp_2);
    DeleteSema(temp_2);
    if (sp30 < 0) {
        return sp30;
    }
#ifdef FFX_TARGET_JP
    WaitSema(g_SceFsIobSema);
    temp_16_2 = slot - g_FioSlots;
    SignalSema(g_SceFsIobSema);
    return temp_16_2;
#else
    return 0;
#endif
}

s32 sceDread(s32 fd, void *ent) {
    PktRead *pkt = &g_FioRequest.read;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0xB);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || (slot->flags == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->buf = ent;
    pkt->fd = slot->fd;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_2 = CreateSema(&sp10);
    pkt->header.sema = temp_2;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0xB, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        WaitSema(temp_2);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_2);
        return -0xB;
    }
    WaitSema(temp_2);
    DeleteSema(temp_2);
    return sp30;
}

s32 sceGetstat(u8 *a, void *buf) {
    PktGetstat *pkt = &g_FioRequest.getstat;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_16;

    _sceFsWaitS(0xC);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_16 = 0; var_16 < 0x400; var_16++) {
        if ((pkt->name[var_16] = a[var_16]) == 0) {
            break;
        }
    }
    if (var_16 == 0x400) {
        pkt->name[0x3FF] = 0;
        var_16 = 0x3FF;
    }
    pkt->buf = buf;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0xC, 0, &g_FioRequest, var_16 + 0x11, &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

s32 sceChstat(u8 *arg0, StatBlk64 *arg1, s32 arg2) {
    PktChstat *pkt = &g_FioRequest.chstat;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_18;
    s32 var_17;

    _sceFsWaitS(0xD);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_17 = 0; var_17 < 0x400; var_17++) {
        if ((pkt->name[var_17] = arg0[var_17]) == 0) {
            break;
        }
    }
    if (var_17 == 0x400) {
        pkt->name[0x3FF] = 0;
        var_17 = 0x3FF;
    }
    pkt->stat = *arg1;
    pkt->mask = arg2;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_18 = CreateSema(&sp10);
    pkt->header.sema = temp_18;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    sceSifWriteBackDCache(&g_FioRequest, 0x450);
    if (sceSifCallRpc(&g_FioRpcClient, 0xD, 0, &g_FioRequest, var_17 + 0x51, &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_18);
        return -0xB;
    }
    WaitSema(temp_18);
    DeleteSema(temp_18);
    return sp30;
}

s32 sceRename(s8 *arg0, s8 *arg1) {
    Pkt2Str *pkt = &g_FioRequest.paths;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x11);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s1[var_5] = arg0[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s2[var_5] = arg1[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s2[0x3FF] = 0;
    }
    sp10.initCount = 0;
    sp10.maxCount = 1;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.sema = temp_17;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (sceSifCallRpc(&g_FioRpcClient, 0x11, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int sceChdir(const char *a)
{
    return _sceCallCode(a, 0x12);
}

s32 sceSync(s8 *arg0, s32 arg1) {
    PktSync *pkt = &g_FioRequest.sync;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x13);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->name[var_5] = arg0[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->name[0x3FF] = 0;
    }
    pkt->arg = arg1;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0x13, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

s32 sceMount(s8 *dev, s8 *path, s32 flag, u8 *arg, s32 len) {
    PktMount *pkt = &g_FioRequest.mount;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x14);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s1[var_5] = dev[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s2[var_5] = path[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s2[0x3FF] = 0;
    }
    if (len > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (var_5 = 0; var_5 < len; var_5++) {
        pkt->buf[var_5] = arg[var_5];
    }
    pkt->flag = flag;
    pkt->len = len;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.sema = temp_17;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (sceSifCallRpc(&g_FioRpcClient, 0x14, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

int sceUmount(const char *a)
{
    return _sceCallCode(a, 0x15);
}

s64 sceLseek64(s32 fd, s64 b, s32 c) {
    PktLseek64 *pkt = &g_FioRequest.lseek64;
    SemaParam sp10;
    s64 sp30;
    s32 temp_16_2;
    s32 temp_18;
    s32 flags;
    s32 mode;
    s32 pendingIndex;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0x16);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || ((flags = slot->flags) == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    pkt->offset = b;
    pkt->whence = c;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_18 = CreateSema(&sp10);
    pkt->header.sema = temp_18;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    mode = flags;
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (sceSifCallRpc(&g_FioRpcClient, 0x16, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_18);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(temp_18);
        return 0;
    }
    WaitSema(temp_18);
    DeleteSema(temp_18);
    return sp30;
}

s32 sceDevctl(char *dev, s32 cmd, void *arg, s32 arglen, void *buf, s32 buflen) {
    PktDevctl *pkt = &g_FioRequest.devctl;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;
    u32 var_5_2;

    _sceFsWaitS(0x17);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s1[var_5] = dev[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    if (((u32)arglen > 0x400U) || ((u32)buflen > 0x400U)) {
        return -0x16;
    }
    for (var_5_2 = 0; var_5_2 < (u32)arglen; var_5_2++) {
        pkt->buf[var_5_2] = ((u8 *)arg)[var_5_2];
    }
    pkt->cmd = cmd;
    pkt->arglen = arglen;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.sema = temp_17;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    pkt->outbuf = buf;
    pkt->buflen = buflen;
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (sceSifCallRpc(&g_FioRpcClient, 0x17, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

s32 sceSymlink(s8 *arg0, s8 *arg1) {
    Pkt2Str *pkt = &g_FioRequest.paths;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x11);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s1[var_5] = arg0[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->s2[var_5] = arg1[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->s2[0x3FF] = 0;
    }
    sp10.initCount = 0;
    sp10.maxCount = 1;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0x18, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}

s32 sceReadlink(s8 *arg0, void *arg1, u32 arg2) {
    PktReadlink *pkt = &g_FioRequest.readlink;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x11);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (var_5 = 0; var_5 < 0x400; var_5++) {
        if ((pkt->name[var_5] = arg0[var_5]) == 0) {
            break;
        }
    }
    if (var_5 == 0x400) {
        pkt->name[0x3FF] = 0;
    }
    if (arg2 >= 0x400U) {
        arg2 = 0x3FFU;
    }
    pkt->buf = arg1;
    pkt->buflen = arg2;
    sceSifWriteBackDCache(arg1, arg2);
    sp10.initCount = 0;
    sp10.maxCount = 1;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (sceSifCallRpc(&g_FioRpcClient, 0x19, 0, &g_FioRequest, sizeof(*pkt), &g_FioRpcResult, 4, NULL, NULL) < 0) {
        DeleteSema(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        DeleteSema(temp_17);
        return -0xB;
    }
    WaitSema(temp_17);
    DeleteSema(temp_17);
    return sp30;
}
