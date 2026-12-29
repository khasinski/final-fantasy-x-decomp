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

/* The RPC only acknowledges submission. The completion interrupt writes the
 * operation result and signals the caller's semaphore separately. */
#define FIO_SUBMIT(command, requestSize) \
    sceSifCallRpc(&g_FioRpcClient, (command), 0, &g_FioRequest, (requestSize), \
                  &g_FioRpcResult, sizeof(g_FioRpcResult), NULL, NULL)

s32 sceOpen(const char *name, s32 flags, ...)
{
    PktOpen *pkt = &g_FioRequest.open;
    SemaParam semaParam;
    s32 remoteFd;
    FioSlot *slot;
    s32 nameLen;
    s32 mode;
    s32 requestSize;
#ifndef FFX_TARGET_JP
    s32 slotIndex;
#endif
    s32 completionSema;
    s32 result;
    va_list ap;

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
    mode = va_arg(ap, s32);
    va_end(ap);
    for (nameLen = 0; nameLen < 0x400; nameLen++) {
        if ((pkt->name[nameLen] = name[nameLen]) == 0) {
            break;
        }
    }
    if (nameLen == 0x400) {
        nameLen = 0x3FF;
        pkt->name[nameLen] = 0;
    }
#ifdef FFX_TARGET_JP
    pkt->flags = flags & 0x0FFFFFFF;
#else
    slotIndex = slot - g_FioSlots;
    pkt->flags = flags & 0x6FFFFFFF;
#endif
    pkt->mode = mode;
#ifndef FFX_TARGET_JP
    pkt->slot = slotIndex;
#endif
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &remoteFd;
    pkt->header.resultSize = sizeof(remoteFd);
#ifdef FFX_TARGET_JP
    requestSize = offsetof(PktOpen, name) + nameLen + 1;
#else
    requestSize = sizeof(*pkt);
#endif
    if (FIO_SUBMIT(0, requestSize) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    result = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!result) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    if (remoteFd < 0) {
        WaitSema(g_SceFsIobSema);
        slot->flags = 0;
        SignalSema(g_SceFsIobSema);
        return remoteFd;
    }
#ifndef FFX_TARGET_JP
    result = slotIndex;
#endif
    WaitSema(g_SceFsIobSema);
    slot->fd = remoteFd;
    slot->flags |= flags;
#ifdef FFX_TARGET_JP
    result = slot - g_FioSlots;
#endif
    SignalSema(g_SceFsIobSema);
    return result;
}

s32 sceClose(s32 fd)
{
    PktClose *pkt = &g_FioRequest.close;
    SemaParam semaParam;
    s32 result;
    s32 rpcStatus;
    s32 completionSema;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(1);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (slot == NULL || slot->flags == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    semaParam.maxCount = 1;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(1, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    slot->flags = 0;
    rpcStatus = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!rpcStatus) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    if (result < 0) {
        return result;
    }
#ifdef FFX_TARGET_JP
    WaitSema(g_SceFsIobSema);
    rpcStatus = slot - g_FioSlots;
    SignalSema(g_SceFsIobSema);
    return rpcStatus;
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

s32 sceLseek(s32 fd, s32 offset, s32 whence)
{
    PktLseek *pkt = &g_FioRequest.lseek;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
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
    if (slot == NULL || (flags = slot->flags) == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    pkt->offset = offset;
    pkt->whence = whence;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    mode = flags;
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (FIO_SUBMIT(4, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(completionSema);
        return 0;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceRead(s32 fd, void *buf, s32 size)
{
    PktRead *pkt = &g_FioRequest.read;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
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
    if (slot == NULL || (flags = slot->flags) == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    semaParam.maxCount = 1;
    pkt->buf = buf;
    pkt->len = size;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    mode = flags;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (!(mode & FIO_SKIP_CACHE_SYNC)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&g_FioCompletionHeader, 0xA4);
    sceSifWriteBackDCache(pkt, sizeof(*pkt));
    if (FIO_SUBMIT(2, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(completionSema);
        return 0;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceWrite(s32 fd, void *buf, s32 size)
{
    PktWrite *pkt = &g_FioRequest.write;
    SemaParam semaParam;
    s32 result;
    s32 prefixLen;
    s32 accepted;
    s32 completionSema;
    s32 flags;
    s32 mode;
    s32 byteIndex;
    s32 pendingIndex;
    sptr bufMinusBlock;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(3);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (slot == NULL || (flags = slot->flags) == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    semaParam.maxCount = 1;
    pkt->len = size;
    pkt->buf = buf;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    mode = flags;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    /* The packet carries the leading bytes up to the next DMA boundary. */
    if (((uptr)buf & 0xF) == 0) {
        prefixLen = 0;
    } else {
        uptr blockStart = (uptr)buf >> 4;
        bufMinusBlock = (sptr)buf - 0x10;
        blockStart <<= 4;
        prefixLen = blockStart - bufMinusBlock;
    }
    prefixLen = size < prefixLen ? size : prefixLen;
    if (!(mode & FIO_SKIP_CACHE_SYNC)) {
        sceSifWriteBackDCache(buf, size);
    }
    buf = UNCACHED(buf);
    pkt->prefixLength = prefixLen;
    for (byteIndex = 0; byteIndex < prefixLen; byteIndex++) {
        pkt->data[byteIndex] = ((u8 *)buf)[byteIndex];
    }
    if (FIO_SUBMIT(3, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(completionSema);
        return 0;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceIoctl(s32 fd, s32 cmd, void *arg)
{
    PktIoctl *pkt = &g_FioRequest.ioctl;
    SemaParam semaParam;
    s32 result;
    FioSlot *slot;
    s32 pendingIndex;
    s32 completionSema;
    s32 accepted;
    s32 one = 1; /* DEBT(FAKE): folding the command to 5 changes the saved registers. */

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
        s32 *first, *base;
        WaitSema(g_SceFsSemaSlotsSema);
        first = g_SceFsSemaSlots;
        base = g_SceFsSemaSlots;
        /* DEBT(FAKE): subtract identical pointers to produce zero with the original register allocation. */
        pendingIndex = first - base;
        __asm__(""); /* DEBT(ORDER): initialize the scan index before the first load. */
        for (; pendingIndex < FIO_SLOT_COUNT; pendingIndex++) {
            if (g_SceFsSemaSlots[pendingIndex] != -1) {
                break;
            }
        }
        if (pendingIndex == FIO_SLOT_COUNT) {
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
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (FIO_SUBMIT(5, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceIoctl2(s32 fd, s32 cmd, void *arg, u32 arglen, s32 outbuf, u32 buflen)
{
    PktIoctl2 *pkt = &g_FioRequest.ioctl2;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0x1A);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    if (slot == NULL || slot->flags == 0) {
        _sceFsSigSema();
        return -9;
    }
    if (arglen > 0x400U || buflen > 0x400U) {
        return -0x16;
    }
    if (arg == NULL) {
        pkt->arglen = 0U;
    } else {
        memcpy(pkt->arg, arg, arglen);
    }
    pkt->fd = slot->fd;
    pkt->cmd = cmd;
    pkt->arglen = arglen;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->buflen = buflen;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    pkt->outbuf = outbuf;
    pkt->header.sema = completionSema;
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (FIO_SUBMIT(0x1A, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

int _sceCallCode(const char *path, int command)
{
    Pkt1Str *pkt = &g_FioRequest.path;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(command);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->name[pathLen] = path[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->name[0x3FF] = 0;
        pathLen = 0x3FF;
    }
    semaParam.initCount = 0;
    semaParam.maxCount = 1;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.result = &result;
    pkt->header.sema = completionSema;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(command, offsetof(Pkt1Str, name) + pathLen + 1) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

int sceRemove(const char *path)
{
    return _sceCallCode(path, 6);
}

s32 sceMkdir(s8 *path, s32 mode)
{
    PktStrArg *pkt = &g_FioRequest.strarg;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(7);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->name[pathLen] = path[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->name[0x3FF] = 0;
        pathLen = 0x3FF;
    }
    pkt->arg = mode;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.result = &result;
    pkt->header.sema = completionSema;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(7, offsetof(PktStrArg, name) + pathLen + 1) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

int sceRmdir(const char *path)
{
    return _sceCallCode(path, 8);
}

s32 sceFormat(s8 *dev, s8 *blockDevice, u8 *arg, s32 argLen)
{
    PktMount *pkt = &g_FioRequest.mount;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 byteIndex;

    _sceFsWaitS(0xE);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (byteIndex = 0; byteIndex < 0x400; byteIndex++) {
        if ((pkt->s1[byteIndex] = dev[byteIndex]) == 0) {
            break;
        }
    }
    if (byteIndex == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    if (blockDevice == NULL) {
        pkt->s2[0] = 0;
    } else {
        for (byteIndex = 0; byteIndex < 0x400; byteIndex++) {
            if ((pkt->s2[byteIndex] = blockDevice[byteIndex]) == 0) {
                break;
            }
        }
        if (byteIndex == 0x400) {
            pkt->s2[0x3FF] = 0;
        }
    }
    if (argLen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (byteIndex = 0; byteIndex < argLen; byteIndex++) {
        pkt->buf[byteIndex] = arg[byteIndex];
    }
    /* Format ends one word earlier than mount and carries the length here. */
    pkt->flag = argLen;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    sceSifWriteBackDCache(&g_FioRequest, offsetof(PktMount, len));
    if (FIO_SUBMIT(0xE, offsetof(PktMount, len)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceAddDrv(s32 driver)
{
    PktClose *pkt = &g_FioRequest.close;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;

    _sceFsWaitS(0xF);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    pkt->fd = driver;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0xF, offsetof(PktClose, fd) + sizeof(pkt->fd)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -1;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -1;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

int sceDelDrv(const char *driverName)
{
    return _sceCallCode(driverName, 0x10);
}

s32 sceDopen(s8 *path)
{
    s32 directoryFd;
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
    directoryFd = _sceCallCode((const char *)path, 9);
    if (directoryFd < 0) {
        WaitSema(g_SceFsIobSema);
        slot->flags = 0;
        SignalSema(g_SceFsIobSema);
        return directoryFd;
    }
    WaitSema(g_SceFsIobSema);
    /* Keep the IOP descriptor in the slot and return its EE index. */
    slot->fd = directoryFd;
    directoryFd = slot - g_FioSlots;
    SignalSema(g_SceFsIobSema);
    return directoryFd;
}

s32 sceDclose(s32 fd)
{
    PktClose *pkt = &g_FioRequest.close;
    SemaParam semaParam;
    s32 result;
    s32 rpcStatus;
    s32 completionSema;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0xA);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (slot == NULL || slot->flags == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0xA, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    slot->flags = 0;
    rpcStatus = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!rpcStatus) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    if (result < 0) {
        return result;
    }
#ifdef FFX_TARGET_JP
    WaitSema(g_SceFsIobSema);
    rpcStatus = slot - g_FioSlots;
    SignalSema(g_SceFsIobSema);
    return rpcStatus;
#else
    return 0;
#endif
}

s32 sceDread(s32 fd, void *ent)
{
    PktRead *pkt = &g_FioRequest.read;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0xB);
    if (g_SceFsInitFlag == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (slot == NULL || slot->flags == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->buf = ent;
    pkt->fd = slot->fd;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0xB, sizeof(*pkt)) < 0) {
        /* The original directory read waits even when RPC submission fails. */
        WaitSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceGetstat(u8 *path, void *buf)
{
    PktGetstat *pkt = &g_FioRequest.getstat;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(0xC);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->name[pathLen] = path[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->name[0x3FF] = 0;
        pathLen = 0x3FF;
    }
    pkt->buf = buf;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.result = &result;
    pkt->header.sema = completionSema;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0xC, offsetof(PktGetstat, name) + pathLen + 1) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceChstat(u8 *path, StatBlk64 *stat, s32 mask)
{
    PktChstat *pkt = &g_FioRequest.chstat;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(0xD);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->name[pathLen] = path[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->name[0x3FF] = 0;
        pathLen = 0x3FF;
    }
    pkt->stat = *stat;
    pkt->mask = mask;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (FIO_SUBMIT(0xD, offsetof(PktChstat, name) + pathLen + 1) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceRename(s8 *oldPath, s8 *newPath)
{
    Pkt2Str *pkt = &g_FioRequest.paths;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(0x11);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->s1[pathLen] = oldPath[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->s2[pathLen] = newPath[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->s2[0x3FF] = 0;
    }
    semaParam.initCount = 0;
    semaParam.maxCount = 1;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (FIO_SUBMIT(0x11, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

int sceChdir(const char *path)
{
    return _sceCallCode(path, 0x12);
}

s32 sceSync(s8 *device, s32 flags)
{
    PktSync *pkt = &g_FioRequest.sync;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 nameLen;

    _sceFsWaitS(0x13);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (nameLen = 0; nameLen < 0x400; nameLen++) {
        if ((pkt->name[nameLen] = device[nameLen]) == 0) {
            break;
        }
    }
    if (nameLen == 0x400) {
        pkt->name[0x3FF] = 0;
    }
    pkt->arg = flags;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.result = &result;
    pkt->header.sema = completionSema;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0x13, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceMount(s8 *dev, s8 *path, s32 flag, u8 *arg, s32 len)
{
    PktMount *pkt = &g_FioRequest.mount;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 byteIndex;

    _sceFsWaitS(0x14);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (byteIndex = 0; byteIndex < 0x400; byteIndex++) {
        if ((pkt->s1[byteIndex] = dev[byteIndex]) == 0) {
            break;
        }
    }
    if (byteIndex == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    for (byteIndex = 0; byteIndex < 0x400; byteIndex++) {
        if ((pkt->s2[byteIndex] = path[byteIndex]) == 0) {
            break;
        }
    }
    if (byteIndex == 0x400) {
        pkt->s2[0x3FF] = 0;
    }
    if (len > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (byteIndex = 0; byteIndex < len; byteIndex++) {
        pkt->buf[byteIndex] = arg[byteIndex];
    }
    pkt->flag = flag;
    pkt->len = len;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (FIO_SUBMIT(0x14, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

int sceUmount(const char *path)
{
    return _sceCallCode(path, 0x15);
}

s64 sceLseek64(s32 fd, s64 offset, s32 whence)
{
    PktLseek64 *pkt = &g_FioRequest.lseek64;
    SemaParam semaParam;
    s64 result;
    s32 accepted;
    s32 completionSema;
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
    if (slot == NULL || (flags = slot->flags) == 0) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    pkt->offset = offset;
    pkt->whence = whence;
#ifndef FFX_TARGET_JP
    pkt->slot = slot - g_FioSlots;
#endif
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    mode = flags;
    if (mode & FIO_ASYNC) {
        FIO_TRACK_ASYNC(pkt->header, pendingIndex);
    }
    if (FIO_SUBMIT(0x16, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        DeleteSema(completionSema);
        return 0;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceDevctl(char *dev, s32 cmd, void *arg, s32 arglen, void *buf, s32 buflen)
{
    PktDevctl *pkt = &g_FioRequest.devctl;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 nameLen;
    u32 argIndex;

    _sceFsWaitS(0x17);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (nameLen = 0; nameLen < 0x400; nameLen++) {
        if ((pkt->s1[nameLen] = dev[nameLen]) == 0) {
            break;
        }
    }
    if (nameLen == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    if ((u32)arglen > 0x400U || (u32)buflen > 0x400U) {
        return -0x16;
    }
    for (argIndex = 0; argIndex < (u32)arglen; argIndex++) {
        pkt->buf[argIndex] = ((u8 *)arg)[argIndex];
    }
    pkt->cmd = cmd;
    pkt->arglen = arglen;
    semaParam.maxCount = 1;
    semaParam.initCount = 0;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.sema = completionSema;
    pkt->header.result = &result;
    pkt->header.resultSize = sizeof(result);
    pkt->outbuf = buf;
    pkt->buflen = buflen;
    sceSifWriteBackDCache(&g_FioRequest, sizeof(*pkt));
    if (FIO_SUBMIT(0x17, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceSymlink(s8 *target, s8 *linkPath)
{
    Pkt2Str *pkt = &g_FioRequest.paths;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(0x11);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->s1[pathLen] = target[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->s1[0x3FF] = 0;
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->s2[pathLen] = linkPath[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->s2[0x3FF] = 0;
    }
    semaParam.initCount = 0;
    semaParam.maxCount = 1;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.result = &result;
    pkt->header.sema = completionSema;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0x18, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

s32 sceReadlink(s8 *path, void *buf, u32 buflen)
{
    PktReadlink *pkt = &g_FioRequest.readlink;
    SemaParam semaParam;
    s32 result;
    s32 accepted;
    s32 completionSema;
    s32 pathLen;

    _sceFsWaitS(0x11);
    if (g_SceFsInitFlag == 0) {
        sceFsInit();
    }
    for (pathLen = 0; pathLen < 0x400; pathLen++) {
        if ((pkt->name[pathLen] = path[pathLen]) == 0) {
            break;
        }
    }
    if (pathLen == 0x400) {
        pkt->name[0x3FF] = 0;
    }
    if (buflen >= 0x400U) {
        buflen = 0x3FFU;
    }
    pkt->buf = buf;
    pkt->buflen = buflen;
    sceSifWriteBackDCache(buf, buflen);
    semaParam.initCount = 0;
    semaParam.maxCount = 1;
    semaParam.option = 0;
    completionSema = CreateSema(&semaParam);
    pkt->header.result = &result;
    pkt->header.sema = completionSema;
    pkt->header.resultSize = sizeof(result);
    if (FIO_SUBMIT(0x19, sizeof(*pkt)) < 0) {
        DeleteSema(completionSema);
        _sceFsSigSema();
        return -0xB;
    }
    accepted = *(s32 *)UNCACHED(&g_FioRpcResult);
    _sceFsSigSema();
    if (!accepted) {
        DeleteSema(completionSema);
        return -0xB;
    }
    WaitSema(completionSema);
    DeleteSema(completionSema);
    return result;
}

#ifndef FFX_PARTIAL_EE
/* File I/O creates the shared semaphores and the slot IDs lazily. */
s32 g_SceFsSemaSlots[FIO_SLOT_COUNT] PAL_DATA("fio_slot_semas") = {
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1
};
int g_SceFsSema PAL_DATA("fio_sema") = -1;
int g_SceFsIobSema PAL_DATA("fio_iob_sema") = -1;
int g_SceFsSemaSlotsSema PAL_DATA("fio_slots_sema") = -1;

extern u8 g_SceFsVersionText[];
u8 *g_SceFsVersionString PAL_DATA("fio_version") = g_SceFsVersionText;
#endif
