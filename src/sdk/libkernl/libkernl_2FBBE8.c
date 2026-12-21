/* tu_372 0x2fbbe8-0x2ff270: medium; ~sce (config/tu_map.tsv) */
#define func_002EEF1C _hdr_func_002EEF1C
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#include "ffx/sif_rpc.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/op_sif_ext.h"
#undef func_002EEF1C

#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 D_00794A00;
extern SifClientData D_00795080;
extern s32 D_007950C0;
extern void *D_00793D80;
extern s32 *D_00793D84;
extern s32 D_00568DF8[FIO_SLOT_COUNT];
void sceSifInitRpc(s32);
void func_002FBD40(void *packet, void *context);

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

typedef struct {
    FioRequestHeader header;
    s32 fd;
    s32 slot;
} PktClose;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    s32 offset;
    s32 whence;
    s32 slot;
} PktLseek;

typedef struct {
    FioRequestHeader header;
    s32 fd;
    void *buf;
    s32 len;
    s32 pad18;
    s32 slot;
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
    s32 slot;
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
    s32 slot;
} PktWrite;

typedef struct {
    FioRequestHeader header;
    s32 flags;
    s32 mode;
    char name[0x400];
    s32 slot;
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
extern FioRequest D_00793DC0;

void _sceFsIobSemaMK(void)
{
    SemaParam sema;

    if (D_00568E80 == -1) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        D_00568E80 = CreateSema(&sema);
        D_00568E84 = CreateSema(&sema);
    }
}

FioSlot *new_iob(void)
{
    FioSlot *p;

    _sceFsIobSemaMK();
    func_002F8420(D_00568E80);
    for (p = D_00794E80; p < D_00794E80 + FIO_SLOT_COUNT; p++) {
        if (p->flags == 0) {
            p->flags = FIO_SLOT_RESERVED;
            func_002F8400(D_00568E80);
            return p;
        }
    }
    func_002F8400(D_00568E80);
    return 0;
}

FioSlot *get_iob(u32 i)
{
    FioSlot *p;

    _sceFsIobSemaMK();
    func_002F8420(D_00568E80);
    if (i >= FIO_SLOT_COUNT) {
        func_002F8400(D_00568E80);
        return 0;
    }
    p = &D_00794E80[i];
    func_002F8400(D_00568E80);
    return p;
}

typedef struct {
    s32 sema;
    s32 cmd;
    void *result;
    s32 resultSize;
} FioCompletionHeader;

/* The IOP writes the result at +0x10 and command-specific data at +0x14. */
extern FioCompletionHeader D_00794A40;
extern union {
    s32 word;
    u64 wide;
} D_00794A50;
extern union {
    SifReadCompletion read;
    struct { void *dst; u8 bytes[0x144]; } fixed;
    struct { void *dst; u32 length; u8 bytes[0x400]; } variable;
} D_00794A54;

void func_002FBD40(void *packet, void *context) {
    FioCompletionHeader *p = &D_00794A40;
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
    if (hdr.sema >= 0) {
        func_002EEF1C(hdr.result, UNCACHED(p + 1), hdr.resultSize);
    }
    switch (hdr.cmd) {
    case 2: {
        SifReadCompletion *rd = UNCACHED(&D_00794A54.read);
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
        __builtin_memcpy(&dst, UNCACHED(&D_00794A54.fixed.dst), 4);
        __builtin_memcpy(dst, UNCACHED(&D_00794A54.fixed.bytes), 0x144);
        break;
    }
    case 12: {
        __builtin_memcpy(&dst, UNCACHED(&D_00794A54.fixed.dst), 4);
        __builtin_memcpy(dst, UNCACHED(&D_00794A54.fixed.bytes), 0x40);
        break;
    }
    case 23:
    case 25:
    case 26: {
        __builtin_memcpy(&dst, UNCACHED(&D_00794A54.variable.dst), 4);
        __builtin_memcpy(&len, UNCACHED(&D_00794A54.variable.length), 4);
        if (len > 0x400) {
            len = 0x400;
        }
        func_002EEF1C(dst, UNCACHED(&D_00794A54.variable.bytes), len);
        break;
    }
    }
    if (hdr.sema < 0) {
        hdr.sema = -hdr.sema;
        sema = hdr.sema;
        for (i = 0; i < FIO_SLOT_COUNT; i++) {
            if (D_00568DF8[i] == sema) {
                D_00568DF8[i] = -1;
                __asm__(""); /* DEBT(ORDER): retire the ID before branching out of the scan. */
                break;
            }
            __asm__("" : "+r"(sema)); /* DEBT(ORDER): keep the positive ID live across scan iterations. */
        }
    } else {
        func_002F8410(hdr.sema);
    }
}

void _sceFsSemInit(void)
{
    SemaParam sema;

    if (D_00568E7C == -1) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        D_00568E7C = CreateSema(&sema);
    }
}

int _sceFsWaitS(int id)
{
    _sceFsSemInit();
    func_002F8420(D_00568E7C);
    return 0;
}

void _sceFsSigSema(void)
{
    func_002F8400(D_00568E7C);
}

SifFileCallback func_002FC190(SifFileCallback func, void *arg)
{
    FioCallback *cb = &D_00795100;
    SifFileCallback old;

    _sceFsWaitS(0x1B);
    if (D_00568E78 == 0) {
        func_002FC250();
    }
    func_00300280();
    old = cb->func;
    cb->arg = arg;
    cb->func = func;
    func_003002C8();
    _sceFsSigSema();
    return old;
}

void func_002FC220(void *packet, void *context)
{
    FioCallback *cb = context;
    SifFileCallback fn = cb->func;
    if (fn) {
        fn(cb->arg);
    }
    SYNC();
    EI();
}

int func_002FC250(void) {
    FioCallback *cb = &D_00795100;
    FioSlot *p;
    int i;

    sceSifInitRpc(0);
    cb->func = NULL;
    cb->arg = NULL;
    func_00300280();
    func_002FA8A0(0x80000011, func_002FBD40, &D_007950C0);
    func_002FA8A0(0x80000013, func_002FC220, cb);
    func_003002C8();
    while (1) {
        if (sceSifBindRpc(&D_00795080, 0x80000001, 0) < 0) {
            return -1;
        }
        if (D_00795080.serve != 0) {
            break;
        }
        i = 0x100000;
        while (i-- != 0)
            ;
    }
    _sceFsIobSemaMK();
    func_002F8420(D_00568E80);
    for (p = D_00794E80; p < &D_00794E80[FIO_SLOT_COUNT]; p++) {
        p->flags = 0;
    }
    func_002F8400(D_00568E80);
    D_00793D80 = &D_00794A40;
    if (func_002FB4C8(&D_00795080, 0xFF, 0, &D_00793D80, 4, &D_00794A00, 4, NULL, NULL) < 0) {
        return -0x10001;
    }
    __builtin_memcpy(D_007950A8, UNCACHED(&D_00794A00), 4);
    D_00568E78 = 1;
    return 0;
}

int _fs_version(void)
{
    u8 *ver = D_0056862C;
    u8 *cur = D_007950A8;
    int ret = 0;

    if (func_002EEE88(cur, ver, 4) != 0 && func_002EEE88(cur, D_00568E88, 4) != 0) {
        ret = func_002EEE88(ver, D_00568E88, 4) != 0;
    }
    return ret;
}

int sceFsReset(void)
{
    D_00568E78 = 0;
    func_002EF0D0(D_007950A8, 0, 4);
    return 0;
}

s32 sceOpen(const char *name, s32 flags, ...) {
    PktOpen *pkt = &D_00793DC0.open;
    SemaParam sp10;
    s32 sp30;
    FioSlot *slot;
    s32 i;
    s32 mode;
    s32 idx;
    s32 sema;
    s32 res2;
    s32 *ap;

    _sceFsWaitS(0);
    if (D_00568E78 == 0) {
        func_002FC250();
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
        pkt->name[0x3FF] = 0;
    }
    idx = slot - D_00794E80;
    pkt->flags = flags & 0x6FFFFFFF;
    pkt->mode = mode;
    pkt->slot = idx;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    sema = CreateSema(&sp10);
    pkt->header.sema = sema;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (func_002FB4C8(&D_00795080, 0, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(sema);
        _sceFsSigSema();
        return -0xB;
    }
    res2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (res2 == 0) {
        func_002F83F0(sema);
        return -0xB;
    }
    func_002F8420(sema);
    func_002F83F0(sema);
    if (sp30 < 0) {
        func_002F8420(D_00568E80);
        slot->flags = 0;
        func_002F8400(D_00568E80);
        return sp30;
    }
    res2 = idx;
    func_002F8420(D_00568E80);
    slot->fd = sp30;
    slot->flags |= flags;
    func_002F8400(D_00568E80);
    return res2;
}

s32 sceClose(s32 fd) {
    PktClose *pkt = &D_00793DC0.close;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(1);
    if (D_00568E78 == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || (slot->flags == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    sp10.maxCount = 1;
    pkt->slot = slot - D_00794E80;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_2 = CreateSema(&sp10);
    pkt->header.sema = temp_2;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (func_002FB4C8(&D_00795080, 1, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_2);
        _sceFsSigSema();
        return -0xB;
    }
    slot->flags = 0;
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_2);
        return -0xB;
    }
    func_002F8420(temp_2);
    func_002F83F0(temp_2);
    if (sp30 < 0) {
        return sp30;
    }
    return 0;
}

enum { FIO_ASYNC = 0x8000, FIO_SKIP_CACHE_SYNC = 0x20000000 };

/* A negative semaphore ID tells the completion handler to retire the entry
 * instead of copying a result to the caller's stack.
 * DEBT(ORDER): initialize the caller's index before loading the first pending ID. */
#define FIO_TRACK_ASYNC(header, index) { \
    func_002F8420(D_00568E84); \
    index = 0; \
    __asm__("" :  : "m"(D_00568DF8[0])); \
    for (; index < FIO_SLOT_COUNT; index++) { \
        if (D_00568DF8[index] == -1) { \
            D_00568DF8[index] = (header).sema; \
            (header).sema = -(header).sema; \
            break; \
        } \
    } \
    func_002F8400(D_00568E84); \
}

s32 sceLseek(s32 fd, s32 b, s32 c) {
    PktLseek *pkt = &D_00793DC0.lseek;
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
    if (D_00568E78 == 0) {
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
    pkt->slot = slot - D_00794E80;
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
    if (func_002FB4C8(&D_00795080, 4, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_18);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        func_002F83F0(temp_18);
        return 0;
    }
    func_002F8420(temp_18);
    func_002F83F0(temp_18);
    return sp30;
}

s32 sceRead(s32 fd, void *buf, s32 size) {
    PktRead *pkt = &D_00793DC0.read;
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
    if (D_00568E78 == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || ((flags = slot->flags) == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    pkt->slot = slot - D_00794E80;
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
        func_002FABD8(buf, size);
    }
    func_002FABD8(&D_00794A40, 0xA4);
    func_002FABD8(pkt, 0x20);
    if (func_002FB4C8(&D_00795080, 2, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_18);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        func_002F83F0(temp_18);
        return 0;
    }
    func_002F8420(temp_18);
    func_002F83F0(temp_18);
    return sp30;
}

s32 sceWrite(s32 fd, void *buf, s32 size) {
    PktWrite *pkt = &D_00793DC0.write;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_16_3;
    s32 temp_20;
    s32 flags;
    s32 var_5;
    s32 pendingIndex;
    s32 tmp;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(3);
    if (D_00568E78 == 0) {
        _sceFsSigSema();
        return -1;
    }
    if ((slot == NULL) || ((flags = slot->flags) == 0)) {
        _sceFsSigSema();
        return -9;
    }
    pkt->fd = slot->fd;
    pkt->slot = slot - D_00794E80;
    sp10.maxCount = 1;
    pkt->len = size;
    pkt->buf = buf;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_20 = CreateSema(&sp10);
    pkt->header.sema = temp_20;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (flags & FIO_ASYNC) {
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
    if (!(flags & FIO_SKIP_CACHE_SYNC)) {
        __asm__("" : "+r"(flags) : "r"(size)); /* DEBT(ORDER): keep the length live until the cache sync. */
        func_002FABD8(buf, size);
    }
    buf = UNCACHED(buf);
    pkt->prefixLength = temp_16_2;
    for (var_5 = 0; var_5 < temp_16_2; var_5++) {
        pkt->data[var_5] = ((u8 *)buf)[var_5];
    }
    if (func_002FB4C8(&D_00795080, 3, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_20);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_3 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_3 == 0) {
        func_002F83F0(temp_20);
        return -0xB;
    }
    if (flags & FIO_ASYNC) {
        func_002F83F0(temp_20);
        return 0;
    }
    func_002F8420(temp_20);
    func_002F83F0(temp_20);
    return sp30;
}

s32 sceIoctl(s32 fd, s32 cmd, void *arg) {
    PktIoctl *pkt = &D_00793DC0.ioctl;
    SemaParam sp10;
    s32 sp30;
    FioSlot *slot;
    s32 i;
    s32 sema;
    s32 res2;
    s32 one = 1;

    slot = get_iob(fd);
    _sceFsWaitS(one + 4);
    D_00793D84 = (s32 *)arg;
    if (D_00568E78 == 0) {
        func_002FC250();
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
        func_002F8420(D_00568E84);
        p = D_00568DF8;
        q = D_00568DF8;
        /* DEBT(FAKE): subtract identical pointers to produce zero with the original register allocation. */
        i = p - q;
        __asm__(""); /* DEBT(ORDER): initialize the scan index before the first load. */
        for (; i < FIO_SLOT_COUNT; i++) {
            if (D_00568DF8[i] != -1) {
                break;
            }
        }
        if (i == FIO_SLOT_COUNT) {
            *D_00793D84 = 0;
        } else {
            *D_00793D84 = 1;
        }
        func_002F8400(D_00568E84);
        _sceFsSigSema();
        return 0;
    }
    case 2:
        *(s32 *)arg = *(s32 *)UNCACHED(&D_00794A50.word);
        _sceFsSigSema();
        return 0;
    case 3:
        *(u64 *)arg = *(u64 *)UNCACHED(&D_00794A50.wide);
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
    func_002FABD8(&D_00793DC0, sizeof(*pkt));
    if (func_002FB4C8(&D_00795080, 5, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(sema);
        _sceFsSigSema();
        return -0xB;
    }
    res2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (res2 == 0) {
        func_002F83F0(sema);
        return -0xB;
    }
    func_002F8420(sema);
    func_002F83F0(sema);
    return sp30;
}

s32 sceIoctl2(s32 fd, s32 arg1, void *arg2, u32 arg3, s32 arg4, u32 arg5) {
    PktIoctl2 *pkt = &D_00793DC0.ioctl2;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_18_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0x1A);
    if (D_00568E78 == 0) {
        func_002FC250();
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
        func_002EEF1C(pkt->arg, arg2, arg3);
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
    func_002FABD8(&D_00793DC0, sizeof(*pkt));
    if (func_002FB4C8(&D_00795080, 0x1A, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_18_2);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_18_2);
        return -0xB;
    }
    func_002F8420(temp_18_2);
    func_002F83F0(temp_18_2);
    return sp30;
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int _sceCallCode(const char *a, int b) {
    Pkt1Str *pkt = &D_00793DC0.path;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_16;

    _sceFsWaitS(b);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    if (func_002FB4C8(&D_00795080, b, 0, &D_00793DC0, var_16 + 0xD, &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

int sceRemove(const char *a)
{
    return _sceCallCode(a, 6);
}

s32 sceMkdir(s8 *arg0, s32 arg1) {
    PktStrArg *pkt = &D_00793DC0.strarg;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_16;

    _sceFsWaitS(7);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    if (func_002FB4C8(&D_00795080, 7, 0, &D_00793DC0, var_16 + 0x11, &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

int sceRmdir(const char *a)
{
    return _sceCallCode(a, 8);
}

s32 sceFormat(s8 *dev, s8 *a, u8 *b, s32 c) {
    PktMount *pkt = &D_00793DC0.mount;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0xE);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    func_002FABD8(&D_00793DC0, offsetof(PktMount, len));
    if (func_002FB4C8(&D_00795080, 0xE, 0, &D_00793DC0, offsetof(PktMount, len), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

s32 sceAddDrv(s32 arg0) {
    PktClose *pkt = &D_00793DC0.close;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_2;

    _sceFsWaitS(0xF);
    if (D_00568E78 == 0) {
        func_002FC250();
    }
    pkt->fd = arg0;
    sp10.maxCount = 1;
    sp10.initCount = 0;
    sp10.option = 0;
    temp_2 = CreateSema(&sp10);
    pkt->header.sema = temp_2;
    pkt->header.result = &sp30;
    pkt->header.resultSize = sizeof(sp30);
    if (func_002FB4C8(&D_00795080, 0xF, 0, &D_00793DC0, offsetof(PktClose, slot), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_2);
        _sceFsSigSema();
        return -1;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_2);
        return -1;
    }
    func_002F8420(temp_2);
    func_002F83F0(temp_2);
    return sp30;
}

int sceDelDrv(const char *a)
{
    return _sceCallCode(a, 0x10);
}

s32 func_002FDCC0(s8 *path) {
    s32 var_17;
    FioSlot *slot;

    _sceFsWaitS(9);
    if (D_00568E78 == 0) {
        func_002FC250();
    }
    _sceFsSigSema();
    slot = new_iob();
    if (slot == NULL) {
        return -0x13;
    }
    var_17 = _sceCallCode((const char *)path, 9);
    if (var_17 < 0) {
        func_002F8420(D_00568E80);
        slot->flags = 0;
        func_002F8400(D_00568E80);
        return var_17;
    }
    func_002F8420(D_00568E80);
    slot->fd = var_17;
    var_17 = slot - D_00794E80;
    func_002F8400(D_00568E80);
    return var_17;
}

s32 sceDclose(s32 fd) {
    PktClose *pkt = &D_00793DC0.close;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0xA);
    if (D_00568E78 == 0) {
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
    if (func_002FB4C8(&D_00795080, 0xA, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_2);
        _sceFsSigSema();
        return -0xB;
    }
    slot->flags = 0;
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_2);
        return -0xB;
    }
    func_002F8420(temp_2);
    func_002F83F0(temp_2);
    if (sp30 < 0) {
        return sp30;
    }
    return 0;
}

s32 sceDread(s32 fd, void *ent) {
    PktRead *pkt = &D_00793DC0.read;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_2;
    FioSlot *slot;

    slot = get_iob(fd);
    _sceFsWaitS(0xB);
    if (D_00568E78 == 0) {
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
    if (func_002FB4C8(&D_00795080, 0xB, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F8420(temp_2);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_2);
        return -0xB;
    }
    func_002F8420(temp_2);
    func_002F83F0(temp_2);
    return sp30;
}

s32 sceGetstat(u8 *a, void *buf) {
    PktGetstat *pkt = &D_00793DC0.getstat;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_16;

    _sceFsWaitS(0xC);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    if (func_002FB4C8(&D_00795080, 0xC, 0, &D_00793DC0, var_16 + 0x11, &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

s32 sceChstat(u8 *arg0, StatBlk64 *arg1, s32 arg2) {
    PktChstat *pkt = &D_00793DC0.chstat;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_18;
    s32 var_17;

    _sceFsWaitS(0xD);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    func_002FABD8(&D_00793DC0, 0x450);
    if (func_002FB4C8(&D_00795080, 0xD, 0, &D_00793DC0, var_17 + 0x51, &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_18);
        return -0xB;
    }
    func_002F8420(temp_18);
    func_002F83F0(temp_18);
    return sp30;
}

s32 sceRename(s8 *arg0, s8 *arg1) {
    Pkt2Str *pkt = &D_00793DC0.paths;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x11);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    func_002FABD8(&D_00793DC0, sizeof(*pkt));
    if (func_002FB4C8(&D_00795080, 0x11, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int sceChdir(const char *a)
{
    return _sceCallCode(a, 0x12);
}

s32 sceSync(s8 *arg0, s32 arg1) {
    PktSync *pkt = &D_00793DC0.sync;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x13);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    if (func_002FB4C8(&D_00795080, 0x13, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

s32 sceMount(s8 *dev, s8 *path, s32 flag, u8 *arg, s32 len) {
    PktMount *pkt = &D_00793DC0.mount;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x14);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    func_002FABD8(&D_00793DC0, sizeof(*pkt));
    if (func_002FB4C8(&D_00795080, 0x14, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

int sceUmount(const char *a)
{
    return _sceCallCode(a, 0x15);
}

s64 sceLseek64(s32 fd, s64 b, s32 c) {
    PktLseek64 *pkt = &D_00793DC0.lseek64;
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
    if (D_00568E78 == 0) {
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
    pkt->slot = slot - D_00794E80;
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
    if (func_002FB4C8(&D_00795080, 0x16, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_18);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_18);
        return -0xB;
    }
    if (mode & FIO_ASYNC) {
        func_002F83F0(temp_18);
        return 0;
    }
    func_002F8420(temp_18);
    func_002F83F0(temp_18);
    return sp30;
}

s32 sceDevctl(s8 *dev, s32 cmd, u8 *arg, s32 arglen, void *buf, s32 buflen) {
    PktDevctl *pkt = &D_00793DC0.devctl;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;
    u32 var_5_2;

    _sceFsWaitS(0x17);
    if (D_00568E78 == 0) {
        func_002FC250();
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
        pkt->buf[var_5_2] = arg[var_5_2];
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
    func_002FABD8(&D_00793DC0, sizeof(*pkt));
    if (func_002FB4C8(&D_00795080, 0x17, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

s32 sceSymlink(s8 *arg0, s8 *arg1) {
    Pkt2Str *pkt = &D_00793DC0.paths;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x11);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    if (func_002FB4C8(&D_00795080, 0x18, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}

s32 sceReadlink(s8 *arg0, void *arg1, u32 arg2) {
    PktReadlink *pkt = &D_00793DC0.readlink;
    SemaParam sp10;
    s32 sp30;
    s32 temp_16_2;
    s32 temp_17;
    s32 var_5;

    _sceFsWaitS(0x11);
    if (D_00568E78 == 0) {
        func_002FC250();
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
    func_002FABD8(arg1, arg2);
    sp10.initCount = 0;
    sp10.maxCount = 1;
    sp10.option = 0;
    temp_17 = CreateSema(&sp10);
    pkt->header.result = &sp30;
    pkt->header.sema = temp_17;
    pkt->header.resultSize = sizeof(sp30);
    if (func_002FB4C8(&D_00795080, 0x19, 0, &D_00793DC0, sizeof(*pkt), &D_00794A00, 4, NULL, NULL) < 0) {
        func_002F83F0(temp_17);
        _sceFsSigSema();
        return -0xB;
    }
    temp_16_2 = *(s32 *)UNCACHED(&D_00794A00);
    _sceFsSigSema();
    if (temp_16_2 == 0) {
        func_002F83F0(temp_17);
        return -0xB;
    }
    func_002F8420(temp_17);
    func_002F83F0(temp_17);
    return sp30;
}
