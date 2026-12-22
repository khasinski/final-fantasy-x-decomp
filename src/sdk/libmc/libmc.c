/* tu_353 0x2deef0-0x2e06d0: medium; libmc (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#define sceMcInit sceMcInit_orig
#include "ffx/op_trail.h"
#undef sceMcInit
#include "ffx/sif_rpc.h"

extern char g_SceMcBindErrMsg[];
extern char g_SceMcOldMcservMsg[];
extern char g_SceMcOldMcmanMsg[];
int WaitSema(int);
void sceSifInitRpc(int);

int sceMcInit(void)
{
    SemaParam sema;
    int ret;
    int i;

    if (g_SceMcSema < 0) {
        sema.option = 0;
        sema.initCount = 1;
        sema.maxCount = 1;
        g_SceMcSema = CreateSema(&sema);
    }
    sceMcSync(0, 0, 0);
    WaitSema(g_SceMcSema);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&g_McRpcClient, 0x80000400, 0) < 0) {
            func_002EF240(g_SceMcBindErrMsg);
            while (1) {
                __asm__ volatile("nop");
                __asm__ volatile("nop");
                __asm__ volatile("nop");
                __asm__ volatile("nop");
                __asm__ volatile("nop");
            }
        }
        if (g_McRpcClient.serve != 0) {
            break;
        }
        i = 0x100000;
        do {
            i--;
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
            __asm__ volatile("nop");
        } while (i != 0);
    }
    ret = sceSifCallRpc(&g_McRpcClient, 0xFE, 0, &g_McDescParam, 0x30, g_McRpcResult, 0xC, 0, 0);
    SignalSema(g_SceMcSema);
    if (ret < 0) {
        g_McRpcClient.serve = 0;
        return ret - 100;
    }
    if (g_McRpcResult[1] < 0x20A) {
        func_002EF240(g_SceMcOldMcservMsg);
        g_McRpcClient.serve = 0;
        return -120;
    }
    if (g_McRpcResult[2] < 0x20E) {
        func_002EF240(g_SceMcOldMcmanMsg);
        g_McRpcClient.serve = 0;
        return -121;
    }
    return g_McRpcResult[0];
}

SifClientData *_lmcGetClientPtr(s32 **rdata, s32 **cmd)
{
    *rdata = g_McRpcResult;
    *cmd = &g_SceMcCurrentCmd;
    g_McRpcResult[15] = g_SceMcSema;
    return &g_McRpcClient;
}

int sceMcChangeThreadPriority(int a)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.origin = a;
    ret = sceSifCallRpc(&g_McRpcClient, 0x14, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0x14;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcGetSlotMax(int port)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.port = port;
    ret = sceSifCallRpc(&g_McRpcClient, 0x15, 0, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret != 0) {
        SignalSema(g_SceMcSema);
        return ret;
    }
    SignalSema(g_SceMcSema);
    return g_McRpcResult[0];
}

int sceMcOpen(int port, int slot, const char *path, int flags)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (path == 0 || *path == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    func_002F0C10(g_McNameParam.name, path, 0x3FF);
    g_McNameParam.port = port;
    g_McNameParam.flags = flags;
    g_McNameParam.slot = slot;
    g_McNameParam.name[0x3FF] = 0;
    ret = sceSifCallRpc(&g_McRpcClient, 2, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 2;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcMkdir(int port, int slot, const char *path)
{
    int ret = sceMcOpen(port, slot, path, 0x40);

    if (ret == 0) {
        g_SceMcCurrentCmd = 0xB;
    }
    return ret;
}

int sceMcClose(int fd)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.fd = fd;
    ret = sceSifCallRpc(&g_McRpcClient, 3, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 3;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcSeek(int fd, int offset, int origin)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.fd = fd;
    g_McDescParam.offset = offset;
    g_McDescParam.origin = origin;
    ret = sceSifCallRpc(&g_McRpcClient, 4, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 4;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

void mceIntrReadFixAlign(volatile void *p) /* volatile: SIF RPC async completion callback arg */
{
    SifReadCompletion *u = UNCACHED(p);
    u8 *dst;
    int i;

    if (u->size1 != 0) {
        dst = u->dest1;
        for (i = 0; i < u->size1; i++) {
            *dst++ = u->buf1[i];
        }
    }
    if (u->size2 != 0) {
        dst = u->dest2;
        for (i = 0; i < u->size2; i++) {
            *dst++ = u->buf2[i];
        }
    }
}

int sceMcRead(int fd, void *buf, int size)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.fd = fd;
    g_McDescParam.param = &g_McReadCompletion;
    g_McDescParam.buffer = buf;
    g_McDescParam.size = size;
    sceSifWriteBackDCache(buf, size);
    sceSifWriteBackDCache(&g_McReadCompletion, 0xC0);
    ret = sceSifCallRpc(&g_McRpcClient, 5, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, mceIntrReadFixAlign, &g_McReadCompletion);
    if (ret == 0) {
        g_SceMcCurrentCmd = 5;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcWrite(int fd, void *buf, int size)
{
    u8 *src = buf;
    u8 *base;
    int ret;
    u32 i;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.fd = fd;
    if (size < 17) {
        g_McDescParam.origin = size;
        g_McDescParam.size = 0;
        g_McDescParam.buffer = 0;
    } else {
        base = src - 16; /* DEBT(FAKE): keeps (src - 16) from being folded */
        g_McDescParam.origin = ((u32)(src - 1) & 0xFFFFFFF0) - (u32)base;
        g_McDescParam.size = size - g_McDescParam.origin;
        g_McDescParam.buffer = src + g_McDescParam.origin;
    }
    for (i = 0; i < g_McDescParam.origin; i++) {
        g_McDescParam.data[i] = src[i];
    }
    FlushCache(0);
    ret = sceSifCallRpc(&g_McRpcClient, 6, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 6;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

extern int iWakeupThread(s32 sema);
void mcHearAlarm_(s32 a, s32 b, s32 sema) __asm__("mcHearAlarm");
void mcHearAlarm_(s32 a, s32 b, s32 sema)
{
    iWakeupThread(sema);
    SYNC();
    EI();
}

void mcDelayThread(u16 id)
{
    SetAlarm(id, mcHearAlarm, GetThreadId());
    SleepThread();
}

int sceMcSync(int mode, int *cmd, int *result)
{
    int ret;

    if (g_SceMcCurrentCmd == 0) {
        return -1;
    }
    ret = sceSifCheckStatRpc(&g_McRpcClient);
    if (mode == 0 && ret != 0) {
        while (sceSifCheckStatRpc(&g_McRpcClient) != 0) {
            mcDelayThread(0x3C);
        }
        ret = 0;
    }
    ret = ret == 0;
    if (cmd != 0) {
        *cmd = g_SceMcCurrentCmd;
    }
    if (ret != 0) {
        g_SceMcCurrentCmd = 0;
        if (result != 0) {
            *result = g_McRpcResult[0];
        }
        SignalSema(g_SceMcSema);
    }
    return ret;
}

void mceGetInfoApdx(volatile void *arg) /* volatile: SIF RPC async completion callback arg */
{
    u32 *r = (u32 *)((u32)arg | 0x20000000);

    if (g_McInfoTypePtr != 0) {
        *g_McInfoTypePtr = r[0];
    }
    if (g_McInfoFreePtr != 0) {
        *g_McInfoFreePtr = r[1];
    }
    if (g_McInfoFormatPtr != 0) {
        *g_McInfoFormatPtr = r[0x24];
    }
}

int sceMcGetInfo(int port, int slot, u32 *type, u32 *free, u32 *format)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.port = port;
    g_McDescParam.slot = slot;
    g_McDescParam.param = &g_McReadCompletion;
    if (type != 0) {
        g_McDescParam.origin = 1;
    } else {
        g_McDescParam.origin = 0;
    }
    if (free != 0) {
        g_McDescParam.offset = 1;
    } else {
        g_McDescParam.offset = 0;
    }
    if (format != 0) {
        g_McDescParam.size = 1;
    } else {
        g_McDescParam.size = 0;
    }
    g_McInfoTypePtr = type;
    g_McInfoFreePtr = free;
    g_McInfoFormatPtr = format;
    sceSifWriteBackDCache(&g_McReadCompletion, 0xC0);
    ret = sceSifCallRpc(&g_McRpcClient, 1, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, mceGetInfoApdx, &g_McReadCompletion);
    if (ret == 0) {
        g_SceMcCurrentCmd = 1;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcGetDir(int port, int slot, const char *name, int flags, int maxent, McTblGetDir *table)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (name == 0 || *name == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    g_McNameParam.port = port;
    g_McNameParam.slot = slot;
    g_McNameParam.flags = flags;
    g_McNameParam.maxent = maxent;
    g_McNameParam.table = table;
    func_002F0C10(g_McNameParam.name, name, 0x3FF);
    g_McNameParam.name[0x3FF] = 0;
    if (maxent >= 0) {
        sceSifWriteBackDCache(table, maxent * sizeof(McTblGetDir));
    }
    ret = sceSifCallRpc(&g_McRpcClient, 0xD, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0xD;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

void mceStorePwd(volatile void *arg) /* volatile: SIF RPC async completion callback arg */
{
    char *dst = (char *)arg;
    u32 n;

    if (dst != 0) {
        /* DEBT(TYPE): strlen is declared int in funcs.h, the code compares it unsigned (size_t) */
        n = (u32)func_002F0840(UNCACHED(g_McPwdBuf)) < 0x400 ? func_002F0840(UNCACHED(g_McPwdBuf)) : 0x3FF;
        func_002EEF1C(dst, UNCACHED(g_McPwdBuf), n);
        dst[n] = 0;
    }
}

int sceMcChdir(int port, int slot, const char *path, char *dst)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (path == 0 || *path == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    g_McNameParam.port = port;
    g_McNameParam.table = g_McPwdBuf;
    g_McNameParam.slot = slot;
    func_002F0C10(g_McNameParam.name, path, 0x3FF);
    g_McNameParam.name[0x3FF] = 0;
    sceSifWriteBackDCache(g_McPwdBuf, 0x400);
    ret = sceSifCallRpc(&g_McRpcClient, 0xC, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, mceStorePwd, dst);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0xC;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcFormat(int port, int slot)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.slot = slot;
    g_McDescParam.port = port;
    ret = sceSifCallRpc(&g_McRpcClient, 0x10, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0x10;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcDelete(int port, int slot, const char *path)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (path == 0 || *path == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    func_002F0C10(g_McNameParam.name, path, 0x3FF);
    g_McNameParam.port = port;
    g_McNameParam.slot = slot;
    g_McNameParam.name[0x3FF] = 0;
    g_McNameParam.flags = 0;
    ret = sceSifCallRpc(&g_McRpcClient, 0xF, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0xF;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcFlush(int fd)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.fd = fd;
    ret = sceSifCallRpc(&g_McRpcClient, 0xA, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0xA;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcSetFileInfo(int port, int slot, const char *name, McTblGetDir *info, u32 flags)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (name == 0 || *name == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    g_McNameParam.port = port;
    g_McNameParam.slot = slot;
    flags &= 7;
    g_McNameParam.flags = flags;
    g_McRenameDirEntry = *info;
    g_McNameParam.table = &g_McRenameDirEntry;
    func_002F0C10(g_McNameParam.name, name, 0x3FF);
    g_McNameParam.name[0x3FF] = 0;
    FlushCache(0);
    ret = sceSifCallRpc(&g_McRpcClient, 0xE, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0xE;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcRename(int port, int slot, const char *path, const char *dst)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (path == 0 || *path == 0 || dst == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    g_McNameParam.port = port;
    g_McNameParam.slot = slot;
    g_McNameParam.flags = 0x10;
    func_002F0C10(g_McNameParam.name, path, 0x3FF);
    g_McNameParam.name[0x3FF] = 0;
    func_002F0C10(g_McRenameDirEntry.name, dst, 0x20);
    g_McRenameDirEntry.name[0x1F] = 0;
    g_McNameParam.table = &g_McRenameDirEntry;
    FlushCache(0);
    ret = sceSifCallRpc(&g_McRpcClient, 0xE, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0x13;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcUnformat(int port, int slot)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    g_McDescParam.slot = slot;
    g_McDescParam.port = port;
    ret = sceSifCallRpc(&g_McRpcClient, 0x11, 1, &g_McDescParam, 0x30, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0x11;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

int sceMcGetEntSpace(int port, int slot, const char *path)
{
    int ret;

    if (PollSema(g_SceMcSema) < 0) {
        return -200;
    }
    if (g_McRpcClient.serve == 0) {
        SignalSema(g_SceMcSema);
        return -100;
    }
    if (path == 0 || *path == 0) {
        SignalSema(g_SceMcSema);
        return -210;
    }
    g_McNameParam.port = port;
    g_McNameParam.slot = slot;
    func_002F0C10(g_McNameParam.name, path, 0x3FF);
    g_McNameParam.name[0x3FF] = 0;
    ret = sceSifCallRpc(&g_McRpcClient, 0x12, 1, &g_McNameParam, 0x414, g_McRpcResult, 4, 0, 0);
    if (ret == 0) {
        g_SceMcCurrentCmd = 0x12;
    } else {
        SignalSema(g_SceMcSema);
    }
    return ret;
}

void func_002E06A8_(s32 a, s32 b, s32 sema) __asm__("func_002E06A8");
void func_002E06A8_(s32 a, s32 b, s32 sema)
{
    iSignalSema(sema);
    SYNC();
    EI();
}
