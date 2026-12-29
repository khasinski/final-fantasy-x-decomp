/* tu_354 0x2e06d0-0x2e2220: medium; libcdvd (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/ee_intr.h"
#include "ffx/op_trail.h"
#include "ffx/sif_rpc.h"

#ifdef FFX_TARGET_JP
extern SifClientData g_CdPowerOffRpcClient;
extern int g_CdPowerOffFuncCode;
extern int g_SceCdSeekLbn;
extern int g_SceCdBindState53A570;
extern char g_CdPowerOffBindErrMsg[];

#define CD_CHECK_CALLBACK (*(volatile int *)&g_SceCdPowerOffBusy)
#define CD_READ_FLAGS 0
#define CD_READ_REQUEST (&g_SceCdReadRequest)
#define CD_PRINT printf
#define CD_SEARCH_PRINT CD_PRINT
#define CD_SEMA_VALUE(id) (*(volatile int *)&(id))
#else
#define CD_CHECK_CALLBACK 1
#define CD_READ_FLAGS g_SceCdReadModeFlags
#define CD_READ_REQUEST req
#define CD_PRINT scePrintf
#define CD_SEARCH_PRINT ((void (*)(const char *, ...))scePrintf)
#define CD_SEMA_VALUE(id) (id)
#endif

/* The Japanese library releases the command semaphore before reading the reply. */
#ifdef FFX_TARGET_JP
#define CD_REPLY(result, recv, sema) do { \
    SignalSema(CD_SEMA_VALUE(sema)); \
    result = *(int *)UNCACHED(recv); \
} while (0)
#else
#define CD_REPLY(result, recv, sema) do { \
    result = *(int *)UNCACHED(recv); \
    SignalSema(CD_SEMA_VALUE(sema)); \
} while (0)
#endif

void sceCdDelayThread(u16 ms)
{
    SemaParam sema;
    int id;

    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    id = CreateSema(&sema);
    SetAlarm(ms, cdDelayThreadAlarm, id);
    WaitSema(id);
    DeleteSema(id);
}

CdCallback sceCdCallback(CdCallback cb)
{
    CdCallback old;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    SDK_DISABLE_INTERRUPTS();
    old = g_CdCallback;
    g_CdCallback = cb;
    SDK_ENABLE_INTERRUPTS();
    return old;
}

void _sceCd_cd_callback(volatile void *arg) /* volatile: CDVD SIF RPC async callback arg */
{
    volatile int *p = arg; /* volatile: CDVD SIF RPC async callback arg */

    g_SceCdFuncCode = *p;
    g_SceCdCallbackFuncCode = g_SceCdFuncCode;
    if (CD_CHECK_CALLBACK && g_SceCdFuncCode == 0xB) {
        g_SceCdFuncCode = 0;
        *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        return;
    }
    iSignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (g_SceCdCallbackThreadId != 0 && g_CdCallback != 0) {
        iSignalSema(*(volatile int *)&g_SceCdCallbackSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    } else {
        g_SceCdBusyFlag = 0;
    }
    g_SceCdFuncCode = 0;
}

void _Cdvd_cbLoop(void *arg)
{
    while (1) {
        WaitSema(g_SceCdCallbackSema);
        if (g_SceCdFuncCode == -1) {
            g_SceCdBusyFlag = 0;
            g_SceCdFuncCode = 0;
            g_SceCdCallbackThreadId = 0;
            D_0078D60C = 0;
            ExitDeleteThread();
        }
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_SceCdCbLoopFmt, g_CdCallback, *(int *)&g_SceCdCallbackFuncCode);
        }
        if (g_CdCallback != 0) {
            if (g_SceCdCallbackFuncCode != 0) {
                g_CdCallback(*(int *)&g_SceCdCallbackFuncCode);
            }
        }
        __asm__(""); /* DEBT(ORDER): keep busy flag clear at loop back-edge rather than hoisted into if delay slot */
        g_SceCdBusyFlag = 0;
    }
}

int sceCdInitEeCB(int prio, void *stack, int size)
{
    int ret = 1;

    if (g_SceCdCallbackThreadId == 0) {
        g_CdCallerThreadId = GetThreadId();
        ReferThreadStatus(g_CdCallerThreadId, &g_CdCallerThreadParam);
        g_CdCallbackThreadParam.stackSize = size;
        g_CdCallbackThreadParam.gpReg = g_GpValue;
        g_CdCallbackThreadParam.entry = _Cdvd_cbLoop;
        g_CdCallbackThreadParam.stack = stack;
        g_CdCallbackThreadParam.initPriority = prio;
        g_SceCdCallbackThreadId = CreateThread(&g_CdCallbackThreadParam);
        StartThread(g_SceCdCallbackThreadId, 0);
    } else {
        ChangeThreadPriority(g_SceCdCallbackThreadId, prio);
        ret = 0;
    }
    return ret;
}

void _sceCd_cd_read_intr(volatile void *data) /* volatile: CDVD SIF RPC async callback arg */
{
    SifReadCompletion *u = UNCACHED(data);
    u8 *dst;
    int i;

    if (u->size1 > 0) {
        dst = u->dest1;
        for (i = 0; i < u->size1; i++) {
            dst[i] = u->buf1[i];
        }
    }
    if (u->size2 > 0) {
        dst = u->dest2;
        for (i = 0; i < u->size2; i++) {
            dst[i] = u->buf2[i];
        }
    }
    _sceCd_cd_callback(&g_SceCdFuncCode);
}

void cmd_sem_init(void)
{
    SemaParam sema;

    if (g_SceCdNCmdSema == -1 || g_SceCdSCmdSema == -1) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        *(volatile int *)&g_SceCdNCmdSema = CreateSema(&sema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        g_SceCdSCmdSema = CreateSema(&sema);
        sema.initCount = 0;
        *(volatile int *)&g_SceCdCallbackSema = CreateSema(&sema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
}

void cdvd_exit(void) {
    if (g_SceCdCallbackThreadId != 0) {
        g_SceCdFuncCode = -1;
        SignalSema(*(volatile int *)&g_SceCdCallbackSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
    DeleteSema(g_SceCdNCmdSema);
    DeleteSema(g_SceCdSCmdSema);
    DeleteSema(g_SceCdCallbackSema);
#ifndef FFX_TARGET_JP
    SDK_DISABLE_INTERRUPTS();
    sceSifRemoveCmdHandler(0x80000012U);
    SDK_ENABLE_INTERRUPTS();
#endif
}

#ifdef FFX_TARGET_JP
typedef struct CdPosition {
    u8 minute, second, sector, track;
} CdPosition;

#define CD_TO_BCD(n) ((((n) / 10) << 4) + (n) % 10)
#define CD_FROM_BCD(n) (((n) >> 4) * 10 + ((n) & 15))

CdPosition *sceCdIntToPos(int lbn, CdPosition *pos)
{
    lbn += 150;
    pos->sector = CD_TO_BCD(lbn % 75);
    lbn /= 75;
    pos->second = CD_TO_BCD(lbn % 60);
    lbn /= 60;
    pos->minute = CD_TO_BCD(lbn);
    return pos;
}

int sceCdPosToInt(CdPosition *pos)
{
    return (CD_FROM_BCD(pos->minute) * 60 + CD_FROM_BCD(pos->second)) * 75
        + CD_FROM_BCD(pos->sector) - 150;
}
#endif

void *sceCdPOffCallback(void (*func)(int), int arg)
{
    void (*old)(int);

    if (g_SceCdPowerOffHandlerState < 0) {
        PowerOffCB();
    }
    SDK_DISABLE_INTERRUPTS();
    old = g_CdPowerOffCallback;
    g_CdPowerOffCallbackArg = arg;
    g_CdPowerOffCallback = func;
    SDK_ENABLE_INTERRUPTS();
    return old;
}

void _sceCd_Poff_Intr(void *packet, void *context)
{
#ifdef FFX_TARGET_JP
    if (g_CdPowerOffCallback != 0) {
#else
    if (g_CdPowerOffCallback != 0 && g_SceCdPowerOffBusy == 0) {
#endif
        g_CdPowerOffCallback(g_CdPowerOffCallbackArg);
    }
}

s32 PowerOffCB(void)
{
#ifdef FFX_TARGET_JP
    int retries;
    int wait;
    sceSifInitRpc(0);
#else
    g_SceCdPowerOffBusy = 1;
#endif
    SDK_DISABLE_INTERRUPTS();
    sceSifAddCmdHandler(0x80000012U, _sceCd_Poff_Intr, 0);
    SDK_ENABLE_INTERRUPTS();
#ifdef FFX_TARGET_JP
    if (g_SceCdPowerOffHandlerState < 0) {
        retries = 0;
        while (1) {
            if (sceSifBindRpc(&g_CdPowerOffRpcClient, 0x80000596, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_CdPowerOffBindErrMsg);
                }
                wait = 0x100000;
                while (wait--) {
                }
                continue;
            }
            if (g_CdPowerOffRpcClient.serve != 0) {
                g_SceCdPowerOffHandlerState = 0;
                break;
            }
            wait = 0x100000;
            while (wait--) {
            }
            if (retries++ > 16) {
                return 0;
            }
        }
    }
    g_CdPowerOffFuncCode = 11;
    if (sceSifCallRpc(&g_CdPowerOffRpcClient, 1, 1, 0, 0, 0, 0, 0, 0) < 0) {
        return 0;
    }
    return 1;
#else
    g_SceCdPowerOffBusy = 0;
    g_SceCdPowerOffHandlerState = 1;
    return 1;
#endif
}

typedef struct CdFileInfo {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
#ifndef FFX_TARGET_JP
    u32 flag;
#endif
} CdFileInfo;

typedef struct CdFileBuf {
    CdFileInfo info;
    char path[0x100];
    void *self;
} CdFileBuf;

extern int g_SceCdLastNCmd;
extern int g_SceCdNCmdBindState;
extern int g_SceCdSearchBindState;
extern int g_SceCdDiskReadyBindState;
extern int g_SceCdInitBindState;
extern int g_SceCdInitCount;
extern CdFileBuf g_CdSearchFileBuf;
extern int g_CdSearchFileResult[];
extern SifClientData g_CdSearchRpcClient;
extern SifClientData g_CdInitRpcClient;
extern SifClientData g_CdDiskReadyRpcClient;
extern int g_CdInitSendBuf[];
extern int g_CdDiskReadyBuf[];
extern char g_SceCdSearchFileBindErrMsg[];
extern char g_SceCdSearchFileCallFmt[];
extern char g_SceCdSearchFileNameFmt[];
extern char g_SceCdSearchFileSizeFmt[];
extern char g_SceCdSearchFileLbnFmt[];
extern char g_SceCdInitBindErrFmt[];
extern char g_SceCdExitMsg[];
extern char g_SceCdDiskReadyStartMsg[];
extern char g_SceCdDiskReadyBindErrMsg[];
extern char g_SceCdDiskReadyEndMsg[];
void sceSifInitRpc(int mode);
int PollSema(int sid);

int sceCdSearchFile(CdFileInfo *fp, const u8 *name)
{
    int i;
    int j;
    int ret;

    cmd_sem_init();
    ret = PollSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (g_SceCdNCmdSema != ret) {
        return 0;
    }
    g_SceCdLastNCmd = 1;
    ReferThreadStatus(g_CdCallerThreadId, &g_CdCallerThreadParam);
    if (sceCdSync(1) != 0) {
        SignalSema(g_SceCdNCmdSema);
        return 0;
    }
    sceSifInitRpc(0);
    if (g_SceCdSearchBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&g_CdSearchRpcClient, 0x80000597, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_SceCdSearchFileBindErrMsg);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (g_CdSearchRpcClient.serve != 0) {
                g_SceCdSearchBindState = 0;
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
    }
    for (j = 0; j < 0x100; j++) {
        if ((g_CdSearchFileBuf.path[j] = name[j]) == '\0') {
            break;
        }
    }
    if (j == 0x100) {
        g_CdSearchFileBuf.path[0xFF] = '\0';
    }
    g_CdSearchFileBuf.self = &g_CdSearchFileBuf;
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdSearchFileCallFmt, g_CdSearchFileBuf.path);
    }
    sceSifWriteBackDCache(&g_CdSearchFileBuf, sizeof(g_CdSearchFileBuf));
    if (sceSifCallRpc(&g_CdSearchRpcClient, 0, 0, &g_CdSearchFileBuf, sizeof(g_CdSearchFileBuf), g_CdSearchFileResult, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    __builtin_memcpy(fp, UNCACHED(&g_CdSearchFileBuf), sizeof(CdFileInfo));
    if (g_SceCdDebugLevel > 0) {
        CD_SEARCH_PRINT(g_SceCdSearchFileNameFmt, fp->name);
    }
    if (g_SceCdDebugLevel > 0) {
        CD_SEARCH_PRINT(g_SceCdSearchFileSizeFmt, fp->size);
    }
    if (g_SceCdDebugLevel > 0) {
        CD_SEARCH_PRINT(g_SceCdSearchFileLbnFmt, fp->lsn);
    }
    ret = *(int *)UNCACHED(g_CdSearchFileResult);
    SignalSema(g_SceCdNCmdSema);
    return ret;
}

extern char g_SceCdNCmdSemaFailFmt[];
extern char g_SceCdNCmdBindErrMsg[];
void sceSifInitRpc(int mode);
int PollSema(int sid);

int _sceCd_ncmd_prechk(int cmd)
{
    int i;
    int ret;

    cmd_sem_init();
    ret = PollSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (g_SceCdNCmdSema != ret) {
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_SceCdNCmdSemaFailFmt, cmd, g_SceCdLastNCmd);
        }
        return 0;
    }
    g_SceCdLastNCmd = cmd;
    ReferThreadStatus(g_CdCallerThreadId, &g_CdCallerThreadParam);
    if (sceCdSync(1) != 0) {
        SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    sceSifInitRpc(0);
    if (g_SceCdNCmdBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&g_SceCdNCmdClient, 0x80000595, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_SceCdNCmdBindErrMsg);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (g_SceCdNCmdClient.serve != 0) {
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
        g_SceCdNCmdBindState = 0;
    }
    return 1;
}

int sceCdNcmdDiskReady(void)
{
    int ret;

    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    if (sceSifCallRpc(&g_SceCdNCmdClient, 0xE, 0, 0, 0, g_SceCdNcmdDiskReadyRecvBuf, 4, 0, 0) < 0) {
        SignalSema(CD_SEMA_VALUE(g_SceCdNCmdSema));
        return 0;
    }
    CD_REPLY(ret, g_SceCdNcmdDiskReadyRecvBuf, g_SceCdNCmdSema);
    return ret;
}

int sceCdSync(int mode)
{
    if (mode == 0) {
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_SceCdNCmdWaitMsg);
        }
        while (g_SceCdBusyFlag != 0 || sceSifCheckStatRpc(&g_SceCdNCmdClient) != 0) {
            sceCdDelayThread(0x3C);
        }
        return 0;
    }
    if (g_SceCdBusyFlag != 0 || sceSifCheckStatRpc(&g_SceCdNCmdClient) != 0) {
        return 1;
    }
    return 0;
}

int sceCdSyncS(int mode)
{
    if (mode == 0) {
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_SceCdSCmdWaitMsg);
        }
        while (sceSifCheckStatRpc(&g_SceCdSCmdClient) != 0) {
            sceCdDelayThread(0x3C);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&g_SceCdSCmdClient);
}

extern int g_SceCdLastSCmd;
extern int g_SceCdSCmdBindState;
extern char g_SceCdSCmdSemaFailFmt[];
extern char g_SceCdSCmdBindErrMsg[];

int _sceCd_scmd_prechk(int cmd)
{
    int i;
    int ret;

    cmd_sem_init();
    ret = PollSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (g_SceCdSCmdSema != ret) {
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_SceCdSCmdSemaFailFmt, cmd, g_SceCdLastSCmd);
        }
        return 0;
    }
    g_SceCdLastSCmd = cmd;
    ReferThreadStatus(g_CdCallerThreadId, &g_CdCallerThreadParam);
    if (sceCdSyncS(1) != 0) {
        SignalSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    sceSifInitRpc(0);
    if (g_SceCdSCmdBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&g_SceCdSCmdClient, 0x80000593, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_SceCdSCmdBindErrMsg);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (g_SceCdSCmdClient.serve != 0) {
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
        g_SceCdSCmdBindState = 0;
    }
    return 1;
}

/*
 * Adapted from the ICO decompilation (third-party code; notice below).
 *
 * sceCdInit (sceCdInit) is adapted from the ICO decompilation's
 * sce/libcdvd/cdvd000.c: renamed to this project's names and written with this
 * unit's existing declarations.
 * The notice applies to these parts only; it does not relicense the rest of
 * this file or the repository.
 *
 * Source: https://github.com/nathanialf/ico.git, commit 5ebb9a4bd285ff63dac17ad5689a41c1a8663442,
 * LICENSE sha256 5863dd400e983ed3da8f00cca4ed44da13df942968a806a6d7834d2f7ca3547a
 *
 * MIT License
 *
 * Copyright (c) 2026 the ico decompilation contributors
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
int sceCdInit(int mode)
{
    int *p;
    int ver;
    int r;
    int w;
    int type;
    int v1;
    int v2;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    g_CdCallerThreadId = GetThreadId();
#ifdef FFX_TARGET_JP
    g_SceCdPowerOffBusy = 1;
    g_SceCdSearchBindState = -1;
    g_SceCdNCmdBindState = -1;
    g_SceCdBindState53A570 = -1;
    g_SceCdSCmdBindState = -1;
    g_SceCdDiskReadyBindState = -1;
    g_SceCdInitBindState = -1;
    g_SceCdPowerOffHandlerState = -1;
#else
    *(volatile int *)&g_SceCdPowerOffBusy = 1; /* volatile: CDVD SIF RPC async init/busy flag */
    /* DEBT(ORDER): g_SceCdPowerOffHandlerState is reset after g_SceCdInitBindState to match the original's store schedule */
    g_SceCdSearchBindState = -1;
    g_SceCdNCmdBindState = -1;
    g_SceCdSCmdBindState = -1;
    g_SceCdDiskReadyBindState = -1;
    g_SceCdInitBindState = -1;
    g_SceCdPowerOffHandlerState = -1;
    /* DEBT(FAKE): volatile only so that this store keeps its place in the first scheduling pass */
    *(volatile int *)&g_SceCdReadModeFlags = 0;
#endif
    g_SceCdInitCount++;
    while (1) {
        r = sceSifBindRpc(&g_CdInitRpcClient, 0x80000592, 0);
        if (r < 0) {
            if (g_SceCdDebugLevel > 0) {
                CD_PRINT(g_SceCdInitBindErrFmt, r, g_SceCdInitCount);
            }
            w = 0x100000;
            while (w--) {
            }
            continue;
        }
        if (g_CdInitRpcClient.serve != 0) {
            g_CdInitSendBuf[0] = mode;
            g_SceCdInitBindState = 0;
            sceSifWriteBackDCache(g_CdInitSendBuf, 4);
            p = g_SceCdSCmdRecvBuf;
            if (sceSifCallRpc(&g_CdInitRpcClient, 0, 0, g_CdInitSendBuf, 4, p, 16, 0, 0) < 0) {
                *(volatile int *)&g_SceCdPowerOffBusy = 0; /* volatile: CDVD SIF RPC async init/busy flag */
                return 0;
            }
            break;
        }
        w = 0x100000;
        while (w--) {
        }
    }
    v1 = *(int *)((int)(p + 1) | 0x20000000);
    v2 = *(int *)((int)(p + 2) | 0x20000000);
    type = *(int *)((int)(p + 3) | 0x20000000);
    ver = 1;
    if (type == 0xFF) {
    } else if (type == 0xFE) {
        g_SceCdDebugLevel = 1;
    } else if (v1 / 256 < 2 || v2 / 256 < 2) {
        ver = 2;
    }
    *(volatile int *)&g_SceCdPowerOffBusy = 0; /* volatile: CDVD SIF RPC async init/busy flag */
    switch (mode) {
    case 5:
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_SceCdExitMsg);
        }
        cdvd_exit();
        *(volatile int *)&g_SceCdNCmdSema = -1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        *(volatile int *)&g_SceCdSCmdSema = -1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        *(volatile int *)&g_SceCdCallbackSema = -1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        break;
    }
    return ver;
}

int sceCdDiskReady(int mode)
{
    int i;
    int ret;
    int *recv;

    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdDiskReadyStartMsg);
    }
    cmd_sem_init();
    ret = PollSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (g_SceCdSCmdSema != ret) {
        return 6;
    }
    if (sceCdSyncS(1) != 0) {
        SignalSema(CD_SEMA_VALUE(g_SceCdSCmdSema));
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (g_SceCdDiskReadyBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&g_CdDiskReadyRpcClient, 0x8000059A, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_SceCdDiskReadyBindErrMsg);
                }
                i = 0x100000;
                while (i--) {
                }
                continue;
            }
            if (g_CdDiskReadyRpcClient.serve != 0) {
                g_SceCdDiskReadyBindState = 0;
                break;
            }
            i = 0x100000;
            while (i--) {
            }
        }
    }
    g_CdDiskReadyBuf[0] = mode;
    sceSifWriteBackDCache(g_CdDiskReadyBuf, 4);
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_CdDiskReadyRpcClient, 0, 0, g_CdDiskReadyBuf, 4, recv, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return (mode != 8) ? 6 : -1;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdDiskReadyEndMsg);
    }
#ifdef FFX_TARGET_JP
    SignalSema(CD_SEMA_VALUE(g_SceCdSCmdSema));
    return *(int *)UNCACHED(recv);
#else
    ret = *(int *)UNCACHED(recv);
    SignalSema(CD_SEMA_VALUE(g_SceCdSCmdSema));
    return ret;
#endif
}

int sceCdMmode(int a)
{
#ifdef FFX_TARGET_JP
    int *buf;
#else
    int *buf = &g_SceCdMmodeSendBuf;
#endif
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
#ifdef FFX_TARGET_JP
    buf = &g_SceCdMmodeSendBuf;
#endif
    *buf = a;
    sceSifWriteBackDCache(buf, 4);
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 0x22, 0, buf, 4, recv, 4, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
}

#ifdef FFX_TARGET_JP
int sceCdGetReadPos(void)
{
    if (g_SceCdFuncCode == 1) {
        return *(int *)UNCACHED(&g_SceCdCurReadPos);
    }
    return 0;
}

/* Each chain entry contains the sector, count and destination. The low
 * destination bit identifies transfers that stay on the IOP. */
typedef struct CdChainPacket {
    u32 words[65 * 3];
    sceCdRMode mode;
    int *position;
} CdChainPacket;
extern CdChainPacket g_CdChainRequest;
extern char g_CdChainStartMsg[], g_CdChainPrepareMsg[], g_CdChainCacheFmt[], g_CdChainCallMsg[];

int sceCdReadChain(u32 *chain, sceCdRMode *mode)
{
    int i, end, size;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (!_sceCd_ncmd_prechk(3)) {
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdChainStartMsg);
    }
    for (i = 0; i < 64 * 3 && *chain != 0xFFFFFFFF; i++) {
        g_CdChainRequest.words[i] = *chain++;
    }
    end = (i / 3) * 3;
    g_CdChainRequest.words[end] = 0xFFFFFFFF;
    g_CdChainRequest.words[end + 1] = 0xFFFFFFFF;
    g_CdChainRequest.words[end + 2] = 0xFFFFFFFF;
    g_CdChainRequest.mode.trycount = mode->trycount;
    g_CdChainRequest.mode.spindlctrl = mode->spindlctrl;
    g_CdChainRequest.mode.datapattern = mode->datapattern;
    g_CdChainRequest.position = &g_SceCdCurReadPos;
    switch (mode->datapattern) {
    case 0:
        size = 0x800;
        break;
    case 1:
        size = 0x918;
        break;
    case 2:
        size = 0x924;
        break;
    default:
        size = 0x800;
        break;
    }
    g_SceCdCurReadPos = 0;
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdChainPrepareMsg);
    }
    for (i = 1; i < end; i += 3) {
        if ((g_CdChainRequest.words[i + 1] & 1) == 0) {
            if (g_SceCdDebugLevel > 0) {
                CD_PRINT(g_CdChainCacheFmt, g_CdChainRequest.words[i + 1], g_CdChainRequest.words[i] * size);
            }
            sceSifWriteBackDCache((void *)g_CdChainRequest.words[i + 1], g_CdChainRequest.words[i] * size);
        }
    }
    /* The original flush covers only the size of a standard read request. */
    sceSifWriteBackDCache(&g_CdChainRequest, sizeof(R7CdRead));
    sceSifWriteBackDCache(&g_SceCdCurReadPos, 4);
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdChainCallMsg);
    }
    g_SceCdFuncCode = 1;
    *(volatile int *)&g_SceCdBusyFlag = 1;
    if (sceSifCallRpc(&g_SceCdNCmdClient, 15, 1, &g_CdChainRequest, sizeof(g_CdChainRequest), 0, 0,
                      _sceCd_cd_callback, &g_SceCdFuncCode) < 0) {
        g_SceCdFuncCode = 0;
        *(volatile int *)&g_SceCdBusyFlag = 0;
        SignalSema(CD_SEMA_VALUE(g_SceCdNCmdSema));
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadEndMsg);
    }
    return 1;
}
#endif

int sceCdRead(int lbn, int sectors, void *buf, sceCdRMode *mode)
{
#ifdef FFX_TARGET_JP
    R7CdRead *req;
#else
    R7CdRead *req = &g_SceCdReadRequest;
#endif
    int size;

    if ((CD_READ_FLAGS & 1) == 0) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (_sceCd_ncmd_prechk(4) == 0) {
        return 0;
    }
#ifdef FFX_TARGET_JP
    req = &g_SceCdReadRequest;
#endif
    req->lbn = lbn;
    req->sectors = sectors;
    req->buf = buf;
    req->mode.trycount = mode->trycount;
    req->mode.spindlctrl = mode->spindlctrl;
    req->mode.datapattern = mode->datapattern;
    req->completion = g_SceCdReadCompletion;
    req->readPos = &g_SceCdCurReadPos;
    switch (mode->datapattern) {
    case 0:
        size = sectors * 0x800;
        break;
    case 1:
        size = sectors * 0x918;
        break;
    case 2:
        size = sectors * 0x924;
        break;
    default:
        size = sectors * 0x800;
        break;
    }
    g_SceCdCurReadPos = 0;
#ifndef FFX_TARGET_JP
    if ((*(volatile s32 *)&g_SceCdReadModeFlags & 2) == 0)
#endif
    {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(g_SceCdReadCompletion, 0x90);
    sceSifWriteBackDCache(CD_READ_REQUEST, sizeof(g_SceCdReadRequest));
    sceSifWriteBackDCache(&g_SceCdCurReadPos, 4);
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadCallMsg);
    }
    {
        s32 one = 1;
        g_SceCdFuncCode = one;
        *(volatile s32 *)&g_SceCdBusyFlag = one; /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
    {
        void *p74c0 = g_SceCdReadCompletion;
        if (sceSifCallRpc(&g_SceCdNCmdClient, 1, 1, CD_READ_REQUEST, sizeof(g_SceCdReadRequest), 0, 0, _sceCd_cd_read_intr, p74c0) < 0) {
            g_SceCdFuncCode = 0;
            *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
            SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
            return 0;
        }
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadEndMsg);
    }
    return 1;
}

#ifdef FFX_TARGET_JP
/* IOP read packets carry addresses as words. Copy the words into the
 * shared request layout without dereferencing an IOP address on the EE. */
static inline void cdSetIopReadAddress(void **dst, uptr addr)
{
    __builtin_memcpy(dst, &addr, sizeof(*dst));
}

int sceCdReadIOPMem(int lbn, int sectors, void *buf, sceCdRMode *mode)
{
    R7CdRead *req;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (!_sceCd_ncmd_prechk(5)) {
        return 0;
    }
    req = &g_SceCdReadRequest;
    req->lbn = lbn;
    req->sectors = sectors;
    cdSetIopReadAddress(&req->buf, (uptr)buf);
    req->mode.trycount = mode->trycount;
    req->mode.spindlctrl = mode->spindlctrl;
    req->mode.datapattern = mode->datapattern;
    cdSetIopReadAddress(&req->completion, (uptr)g_SceCdReadCompletion);
    cdSetIopReadAddress(&req->readPos, (uptr)&g_SceCdCurReadPos);
    sceSifWriteBackDCache(req, sizeof(*req));
    g_SceCdFuncCode = 1;
    *(volatile int *)&g_SceCdBusyFlag = 1;
    if (sceSifCallRpc(&g_SceCdNCmdClient, 13, 1, req, sizeof(*req), 0, 0,
                      _sceCd_cd_callback, &g_SceCdFuncCode) < 0) {
        g_SceCdFuncCode = 0;
        *(volatile int *)&g_SceCdBusyFlag = 0;
        SignalSema(CD_SEMA_VALUE(g_SceCdNCmdSema));
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadEndMsg);
    }
    return 1;
}

extern u8 g_CdTocData[2064];
extern void *g_CdTocRequest[3];

int sceCdGetToc(void *toc)
{
    int *recv;
    int result;

    if (!_sceCd_ncmd_prechk(8)) {
        return 0;
    }
    g_CdTocRequest[0] = g_CdTocData;
    sceSifWriteBackDCache(g_CdTocData, sizeof(g_CdTocData));
    sceSifWriteBackDCache(g_CdTocRequest, sizeof(g_CdTocRequest));
    recv = g_SceCdNcmdDiskReadyRecvBuf;
    g_SceCdFuncCode = 3;
    if (sceSifCallRpc(&g_SceCdNCmdClient, 4, 0, g_CdTocRequest, sizeof(g_CdTocRequest), recv, 8, 0, 0) < 0) {
        g_SceCdFuncCode = 0;
        SignalSema(CD_SEMA_VALUE(g_SceCdNCmdSema));
        return 0;
    }
    g_SceCdFuncCode = 0;
    result = recv[0];
    if (recv[1] == 0) {
        __builtin_memcpy(toc, UNCACHED(g_CdTocData), 1024);
    } else {
        __builtin_memcpy(toc, UNCACHED(g_CdTocData), sizeof(g_CdTocData));
    }
    SignalSema(g_SceCdNCmdSema);
    return result;
}
#endif

int sceCdSeek(int lbn)
{
#ifdef FFX_TARGET_JP
    int *req;
#else
    R7CdRead *req = &g_SceCdReadRequest;
#endif

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(9) == 0) {
        return 0;
    }
#ifdef FFX_TARGET_JP
    req = &g_SceCdSeekLbn;
    *req = lbn;
#else
    req->lbn = lbn;
#endif
    sceSifWriteBackDCache(req, 4);
    {
        g_SceCdFuncCode = 4;
        *(volatile s32 *)&g_SceCdBusyFlag = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
        if (sceSifCallRpc(&g_SceCdNCmdClient, 5, 1, req, 4, 0, 0, _sceCd_cd_callback, &g_SceCdFuncCode) < 0) {
            g_SceCdFuncCode = 0;
            *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
            SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
            return 0;
        }
    }
    return 1;
}

s32 sceCdStandby(void)
{
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(0xA) == 0) {
        return 0;
    }
    g_SceCdFuncCode = 5;
    *(volatile s32 *)&g_SceCdBusyFlag = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (sceSifCallRpc(&g_SceCdNCmdClient, 6, 1, 0, 0, 0, 0, _sceCd_cd_callback, (void *)&g_SceCdFuncCode) < 0) {
        g_SceCdFuncCode = 0;
        *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    return 1;
}

#ifdef FFX_TARGET_JP
s32 sceCdStop(void)
{
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(0xB) == 0) {
        return 0;
    }
    g_SceCdFuncCode = 6;
    *(volatile s32 *)&g_SceCdBusyFlag = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (sceSifCallRpc(&g_SceCdNCmdClient, 7, 1, 0, 0, 0, 0, _sceCd_cd_callback, (void *)&g_SceCdFuncCode) < 0) {
        g_SceCdFuncCode = 0;
        *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    return 1;
}
#endif

s32 sceCdPause(void)
{
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(0xC) == 0) {
        return 0;
    }
    g_SceCdFuncCode = 7;
    *(volatile s32 *)&g_SceCdBusyFlag = 1; /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (sceSifCallRpc(&g_SceCdNCmdClient, 8, 1, 0, 0, 0, 0, _sceCd_cd_callback, (void *)&g_SceCdFuncCode) < 0) {
        g_SceCdFuncCode = 0;
        *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
        SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    return 1;
}

int sceCdGetDiskType(void)
{
    int ret;
    int *recv;

    if (_sceCd_scmd_prechk(1) == 0) {
        return 0;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 3, 0, 0, 0, recv, 4, 0, 0) < 0) {
        SignalSema(CD_SEMA_VALUE(g_SceCdSCmdSema));
        return 0;
    }
    CD_REPLY(ret, recv, g_SceCdSCmdSema);
    return ret;
}

int sceCdGetError(void)
{
    int ret;
    int *recv;

    if (_sceCd_scmd_prechk(3) == 0) {
        return -1;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 4, 0, 0, 0, recv, 4, 0, 0) < 0) {
        SignalSema(CD_SEMA_VALUE(g_SceCdSCmdSema));
        return -1;
    }
    CD_REPLY(ret, recv, g_SceCdSCmdSema);
    return ret;
}

int sceCdStatus(void)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(2) == 0) {
        return -1;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 0xC, 0, 0, 0, recv, 4, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return -1;
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    if (g_SceCdDebugLevel >= 2) {
        CD_PRINT(g_SceCdStatusCalledMsg);
    }
    return r;
}

int sceCdBreak(void)
{
    int *recv;
    int ret;

    if (_sceCd_scmd_prechk(0x1E) == 0) {
        return 0;
    }
    g_SceCdFuncCode = 8;
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 0x16, 0, 0, 0, recv, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        g_SceCdFuncCode = 0;
        return 0;
    }
    g_SceCdFuncCode = 0;
#ifdef FFX_TARGET_JP
    SignalSema(*(volatile int *)&g_SceCdSCmdSema);
    return *(int *)UNCACHED(recv);
#else
    ret = *(int *)UNCACHED(recv);
    SignalSema(*(volatile int *)&g_SceCdSCmdSema);
    return ret;
#endif
}

#ifdef FFX_TARGET_JP
typedef struct CdId { u8 bytes[8]; } CdId;
typedef struct CdModel { u8 bytes[16]; } CdModel;

int sceCdRI(CdId *id, int *status)
{
    int *recv;
    int result;

    if (!_sceCd_scmd_prechk(4)) {
        return 0;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 6, 0, 0, 0, recv, 16, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    *id = *(CdId *)UNCACHED(recv + 2);
    *status = *(int *)UNCACHED(recv + 1);
    result = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return result;
}

int sceCdRM(CdModel *id, int *status)
{
    int *recv;
    int result;

    if (!_sceCd_scmd_prechk(5)) {
        return 0;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 0x1A, 0, 0, 0, recv, 24, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    *id = *(CdModel *)UNCACHED(recv + 2);
    *status = *(int *)UNCACHED(recv + 1);
    result = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return result;
}
#endif

int sceCdPowerOff(int *out)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x21) == 0) {
        return 0;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 0x21, 0, 0, 0, recv, 8, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    *out = *(int *)UNCACHED(recv + 1);
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
}

#ifdef FFX_TARGET_JP
extern int g_CdSCmd23Request;

int sceCdSCmd23(int a)
{
    int *buf;
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x23) == 0) {
        return -1;
    }
    buf = &g_CdSCmd23Request;
    *buf = a;
    sceSifWriteBackDCache(buf, 4);
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 0x23, 0, buf, 4, recv, 4, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return -1;
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
}
#endif

int sceCdReadClock(void *clock)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadClockCall1Msg);
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 1, 0, 0, 0, recv, 0x10, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    *(R7Pair *)clock = *(R7Pair *)UNCACHED(recv + 1);
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadClockCall2Msg);
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
}

#ifdef FFX_TARGET_JP
typedef struct CdNCmdPacket {
    u16 command;
    u16 size;
    u8 data[128];
} CdNCmdPacket;

extern CdNCmdPacket g_CdNCmdPacket;
extern char g_CdApplyNCmdStartMsg[], g_CdApplyNCmdBindErrMsg[], g_CdApplyNCmdCallMsg[], g_CdApplyNCmdEndMsg[];
extern int g_CdTrayRequest;

int sceCdApplyNCmd(u8 command, void *data, int size)
{
    int wait;

    WaitSema(g_SceCdNCmdSema);
    g_SceCdLastNCmd = 14;
    sceCdSync(0);
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdApplyNCmdStartMsg);
    }
    sceSifInitRpc(0);
    if (g_SceCdNCmdBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&g_SceCdNCmdClient, 0x80000595, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_CdApplyNCmdBindErrMsg);
                }
                wait = 0x100000;
                while (wait--) {
                }
                continue;
            }
            if (g_SceCdNCmdClient.serve != 0) {
                g_SceCdNCmdBindState = 0;
                break;
            }
            wait = 0x100000;
            while (wait--) {
            }
        }
    }
    g_CdNCmdPacket.command = command;
    g_CdNCmdPacket.size = size;
    memcpy(g_CdNCmdPacket.data, data, size);
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdApplyNCmdCallMsg);
    }
    sceSifWriteBackDCache(&g_CdNCmdPacket, sizeof(g_CdNCmdPacket));
    while (sceSifCallRpc(&g_SceCdNCmdClient, 12, 0, &g_CdNCmdPacket, sizeof(g_CdNCmdPacket),
                         g_SceCdNcmdDiskReadyRecvBuf, 4, 0, 0) < 0) {
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdApplyNCmdEndMsg);
    }
    SignalSema(g_SceCdNCmdSema);
    return 1;
}

int sceCdTrayReq(int request, int *changed)
{
    int *recv;
    int result;

    if (!_sceCd_scmd_prechk(0x1A)) {
        return -1;
    }
    g_CdTrayRequest = request;
    sceSifWriteBackDCache(&g_CdTrayRequest, 4);
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 5, 0, &g_CdTrayRequest, 4, recv, 8, 0, 0) < 0) {
        SignalSema(CD_SEMA_VALUE(g_SceCdSCmdSema));
        return -1;
    }
    if (changed) {
        *changed = *(int *)UNCACHED(recv + 1);
    }
    result = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return result;
}

/* The original release also links the sector streaming interface. RPC 9
 * shares its response word with the normal command disk-ready check. */
enum {
    CD_ST_START = 1, CD_ST_READ, CD_ST_STOP, CD_ST_SEEK, CD_ST_INIT,
    CD_ST_STAT, CD_ST_PAUSE, CD_ST_RESUME, CD_ST_SEEKF
};

typedef struct CdStreamRequest {
    u32 lbn;
    u32 sectors;
    void *buf;
    int command;
    sceCdRMode mode;
} CdStreamRequest;

extern int g_CdStreamActive;
extern sceCdRMode g_CdStreamMode;
extern CdStreamRequest g_CdStreamRequest;
extern char g_CdStreamPauseMsg[], g_CdStreamResumeMsg[], g_CdStreamStatMsg[];
extern char g_CdStreamCallMsg[], g_CdStreamCommandMsg[], g_CdStreamReadFmt[];
extern char g_CdStreamReadErrorFmt[], g_CdStreamReadEndMsg[];
int sceCdStCall(u32 lbn, u32 sectors, void *buf, int command, sceCdRMode *mode);

int sceCdStInit(u32 sectors, u32 banks, void *buf)
{
    g_CdStreamActive = 0;
    return sceCdStCall(sectors, banks, buf, CD_ST_INIT, &g_CdStreamMode);
}

int sceCdStStart(u32 lbn, sceCdRMode *mode)
{
    g_CdStreamActive = 1;
    return sceCdStCall(lbn, 0, 0, CD_ST_START, mode);
}

int sceCdStSeekF(u32 lbn)
{
    return sceCdStCall(lbn, 0, 0, CD_ST_SEEKF, &g_CdStreamMode);
}

int sceCdStSeek(u32 lbn)
{
    return sceCdStCall(lbn, 0, 0, CD_ST_SEEK, &g_CdStreamMode);
}

int sceCdStStop(void)
{
    g_CdStreamActive = 0;
    return sceCdStCall(0, 0, 0, CD_ST_STOP, &g_CdStreamMode);
}

u32 sceCdStRead(u32 sectors, u8 *buf, int blocking, u32 *error)
{
    u32 result, count, current, err;
    u32 lastError;
    int active;
    const int *activePtr = &g_CdStreamActive;

    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdStreamReadFmt, sectors, blocking);
    }
    lastError = 0;
    active = *activePtr;
    if (active == 0) {
        return 0;
    }
    current = 0;
    sceSifWriteBackDCache(buf, sectors << 11);
    if (blocking != 0) {
        do {
            result = sceCdStCall(0, sectors - current, buf + (current << 11), CD_ST_READ, &g_CdStreamMode);
            count = result & 0xFFFF;
            err = result >> 16;
            current += count;
            if (err) {
                lastError = err;
                if (g_SceCdDebugLevel > 0) {
                    CD_PRINT(g_CdStreamReadErrorFmt, current, count, sectors, err);
                }
            } else if (count == 0) {
                sceCdDelayThread(16);
            }
        } while (current != sectors && (!err || count));
        if (g_SceCdDebugLevel > 0) {
            CD_PRINT(g_CdStreamReadEndMsg);
        }
        *error = lastError;
    } else {
        result = sceCdStCall(0, sectors, buf, CD_ST_READ, &g_CdStreamMode);
        err = result >> 16;
        current = result & 0xFFFF;
        *error = err;
    }
    return current;
}

int sceCdStPause(void)
{
    g_CdStreamActive = 0;
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdStreamPauseMsg);
    }
    return sceCdStCall(0, 0, 0, CD_ST_PAUSE, &g_CdStreamMode);
}

int sceCdStResume(void)
{
    g_CdStreamActive = 1;
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdStreamResumeMsg);
    }
    return sceCdStCall(0, 0, 0, CD_ST_RESUME, &g_CdStreamMode);
}

int sceCdStStat(void)
{
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdStreamStatMsg);
    }
    return sceCdStCall(0, 0, 0, CD_ST_STAT, &g_CdStreamMode);
}

int sceCdStCall(u32 lbn, u32 sectors, void *buf, int command, sceCdRMode *mode)
{
    CdStreamRequest *req;
    int *recv;
    int result;

    if (!_sceCd_ncmd_prechk(15)) {
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdStreamCallMsg);
    }
    req = &g_CdStreamRequest;
    req->lbn = lbn;
    req->sectors = sectors;
    req->buf = buf;
    req->command = command;
    if (mode) {
        req->mode.trycount = mode->trycount;
        req->mode.spindlctrl = mode->spindlctrl;
        req->mode.datapattern = mode->datapattern;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_CdStreamCommandMsg);
    }
    sceSifWriteBackDCache(req, sizeof(*req));
    recv = g_SceCdNcmdDiskReadyRecvBuf;
    if (sceSifCallRpc(&g_SceCdNCmdClient, 9, 0, req, sizeof(*req), recv, 4, 0, 0) < 0) {
        SignalSema(g_SceCdNCmdSema);
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        CD_PRINT(g_SceCdReadEndMsg);
    }
    result = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdNCmdSema);
    return result;
}
#endif

#ifndef FFX_PARTIAL_EE
/* Semaphore creation replaces the invalid IDs. RPC binding is lazy and each
 * command family checks its own state for a negative value on first use. */
int g_SceCdCallbackSema PAL_DATA("cd_callback_sema") = -1;
int g_SceCdNCmdSema PAL_DATA("cd_ncmd_sema") = -1;
int g_SceCdSCmdSema PAL_DATA("cd_scmd_sema") = -1;
int g_SceCdNCmdBindState PAL_DATA("cd_ncmd_bind") = -1;
int g_SceCdPowerOffHandlerState PAL_DATA("cd_poweroff") = -1;
int g_SceCdSearchBindState PAL_DATA("cd_search_bind") = -1;
int g_SceCdDiskReadyBindState PAL_DATA("cd_ready_bind") = -1;
int g_SceCdSCmdBindState PAL_DATA("cd_scmd_bind") = -1;
int g_SceCdInitBindState PAL_DATA("cd_init_bind") = -1;
#endif

#ifndef FFX_PARTIAL_EE
/* Transfer sizes bound the portions in use. In particular, the request
 * submitted by sceCdRead is one R7CdRead, despite the page-sized gap
 * before the completion block. The callback receives 0x90 bytes. */
int g_SceCdInitCount PAL_DATA("cd_init_count") = 0;
volatile int g_SceCdFuncCode PAL_DATA("cd_func_code") = 0;
volatile int g_SceCdCallbackFuncCode PAL_DATA("cd_callback_code") = 0;
R7CdRead g_SceCdReadRequest PAL_DATA("cd_read_request") = { 0 };
int g_SceCdReadCompletion[sizeof(SifReadCompletion) / sizeof(int)] PAL_DATA("cd_read_completion") = { 0 };
int g_SceCdCurReadPos PAL_DATA("cd_read_position") = 0;
SifClientData g_SceCdNCmdClient PAL_DATA("cd_ncmd_client") = { 0 };
SifClientData g_SceCdSCmdClient PAL_DATA("cd_scmd_client") = { 0 };

/* The TOC reply uses two words of the N-command return area. The
 * longest S-command reply in this unit is the 24 bytes for RPC 0x1A. */
int g_SceCdNcmdDiskReadyRecvBuf[2] PAL_DATA("cd_ncmd_reply") = { 0 };
int g_SceCdSCmdRecvBuf[6] PAL_DATA("cd_scmd_reply") = { 0 };
int g_SceCdMmodeSendBuf PAL_DATA("cd_mmode_word") = 0;
#endif
