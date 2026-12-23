/* tu_354 0x2e06d0-0x2e2220: medium; libcdvd (config/tu_map.tsv) */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/sif_rpc.h"

void sceCdDelayThread(u16 ms)
{
    SemaParam sema;
    int id;

    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    id = CreateSema(&sema);
    SetAlarm(ms, func_002E06A8, id);
    WaitSema(id);
    DeleteSema(id);
}

CdCallback sceCdCallback(CdCallback cb)
{
    CdCallback old;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    DIntr();
    old = g_CdCallback;
    g_CdCallback = cb;
    EIntr();
    return old;
}

void _sceCd_cd_callback(volatile void *arg) /* volatile: CDVD SIF RPC async callback arg */
{
    volatile int *p = arg; /* volatile: CDVD SIF RPC async callback arg */

    g_SceCdFuncCode = *p;
    g_SceCdCallbackFuncCode = g_SceCdFuncCode;
    if (g_SceCdFuncCode == 0xB) {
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
            scePrintf(g_SceCdCbLoopFmt, g_CdCallback, *(int *)&g_SceCdCallbackFuncCode);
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
    DIntr();
    sceSifRemoveCmdHandler(0x80000012U);
    EIntr();
}

void *sceCdPOffCallback(void (*func)(int), int arg)
{
    void (*old)(int);

    if (g_SceCdPowerOffHandlerState < 0) {
        PowerOffCB();
    }
    DIntr();
    old = g_CdPowerOffCallback;
    g_CdPowerOffCallbackArg = arg;
    g_CdPowerOffCallback = func;
    EIntr();
    return old;
}

void _sceCd_Poff_Intr(void *packet, void *context)
{
    if (g_CdPowerOffCallback != 0 && g_SceCdPowerOffBusy == 0) {
        g_CdPowerOffCallback(g_CdPowerOffCallbackArg);
    }
}

s32 PowerOffCB(void)
{
    g_SceCdPowerOffBusy = 1;
    DIntr();
    sceSifAddCmdHandler(0x80000012U, _sceCd_Poff_Intr, 0);
    CALL_EIntr_INT();
    g_SceCdPowerOffBusy = 0;
    g_SceCdPowerOffHandlerState = 1;
    return 1;
}

typedef struct CdFileInfo {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
    u32 flag;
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
                    scePrintf(g_SceCdSearchFileBindErrMsg);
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
        scePrintf(g_SceCdSearchFileCallFmt, g_CdSearchFileBuf.path);
    }
    sceSifWriteBackDCache(&g_CdSearchFileBuf, sizeof(g_CdSearchFileBuf));
    if (sceSifCallRpc(&g_CdSearchRpcClient, 0, 0, &g_CdSearchFileBuf, sizeof(g_CdSearchFileBuf), g_CdSearchFileResult, 4, 0, 0) < 0) {
        SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
        return 0;
    }
    __builtin_memcpy(fp, UNCACHED(&g_CdSearchFileBuf), sizeof(CdFileInfo));
    if (g_SceCdDebugLevel > 0) {
        ((void (*)(const char *, ...))scePrintf)(g_SceCdSearchFileNameFmt, fp->name);
    }
    if (g_SceCdDebugLevel > 0) {
        ((void (*)(const char *, ...))scePrintf)(g_SceCdSearchFileSizeFmt, fp->size);
    }
    if (g_SceCdDebugLevel > 0) {
        ((void (*)(const char *, ...))scePrintf)(g_SceCdSearchFileLbnFmt, fp->lsn);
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
            scePrintf(g_SceCdNCmdSemaFailFmt, cmd, g_SceCdLastNCmd);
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
                    scePrintf(g_SceCdNCmdBindErrMsg);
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
    if (sceSifCallRpc(&g_SceCdNCmdClient, 0xE, 0, 0, 0, &g_SceCdNcmdDiskReadyRecvBuf, 4, 0, 0) < 0) {
        SignalSema(g_SceCdNCmdSema);
        return 0;
    }
    ret = *(int *)UNCACHED(&g_SceCdNcmdDiskReadyRecvBuf);
    SignalSema(g_SceCdNCmdSema);
    return ret;
}

int sceCdSync(int mode)
{
    if (mode == 0) {
        if (g_SceCdDebugLevel > 0) {
            scePrintf(g_SceCdNCmdWaitMsg);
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
            scePrintf(g_SceCdSCmdWaitMsg);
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
            scePrintf(g_SceCdSCmdSemaFailFmt, cmd, g_SceCdLastSCmd);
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
                    scePrintf(g_SceCdSCmdBindErrMsg);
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
    g_SceCdInitCount++;
    while (1) {
        r = sceSifBindRpc(&g_CdInitRpcClient, 0x80000592, 0);
        if (r < 0) {
            if (g_SceCdDebugLevel > 0) {
                scePrintf(g_SceCdInitBindErrFmt, r, g_SceCdInitCount);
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
            scePrintf(g_SceCdExitMsg);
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
        scePrintf(g_SceCdDiskReadyStartMsg);
    }
    cmd_sem_init();
    ret = PollSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    if (g_SceCdSCmdSema != ret) {
        return 6;
    }
    if (sceCdSyncS(1) != 0) {
        SignalSema(g_SceCdSCmdSema);
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (g_SceCdDiskReadyBindState < 0) {
        while (1) {
            if (sceSifBindRpc(&g_CdDiskReadyRpcClient, 0x8000059A, 0) < 0) {
                if (g_SceCdDebugLevel > 0) {
                    scePrintf(g_SceCdDiskReadyBindErrMsg);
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
        scePrintf(g_SceCdDiskReadyEndMsg);
    }
    ret = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return ret;
}

int sceCdMmode(int a)
{
    int *buf = &g_SceCdMmodeSendBuf;
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0x22) == 0) {
        return 0;
    }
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

int sceCdRead(int lbn, int sectors, void *buf, R7CdMode *mode)
{
    R7CdRead *req = &g_SceCdReadRequest;
    int size;

    if ((g_SceCdReadModeFlags & 1) == 0) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    if (_sceCd_ncmd_prechk(4) == 0) {
        return 0;
    }
    req->lbn = lbn;
    req->sectors = sectors;
    req->buf = buf;
    req->mode.trycount = mode->trycount;
    req->mode.spindlctrl = mode->spindlctrl;
    req->mode.datapattern = mode->datapattern;
    req->p10 = g_SceCdReadCompletion;
    req->p14 = &g_SceCdCurReadPos;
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
    if ((*(volatile s32 *)&g_SceCdReadModeFlags & 2) == 0) { /* volatile: CDVD SIF RPC async semaphore/busy state */
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(g_SceCdReadCompletion, 0x90);
    sceSifWriteBackDCache(req, sizeof(g_SceCdReadRequest));
    sceSifWriteBackDCache(&g_SceCdCurReadPos, 4);
    if (g_SceCdDebugLevel > 0) {
        scePrintf(g_SceCdReadCallMsg);
    }
    {
        s32 one = 1;
        g_SceCdFuncCode = one;
        *(volatile s32 *)&g_SceCdBusyFlag = one; /* volatile: CDVD SIF RPC async semaphore/busy state */
    }
    {
        void *p74c0 = g_SceCdReadCompletion;
        if (sceSifCallRpc(&g_SceCdNCmdClient, 1, 1, req, sizeof(g_SceCdReadRequest), 0, 0, _sceCd_cd_read_intr, p74c0) < 0) {
            g_SceCdFuncCode = 0;
            *(volatile int *)&g_SceCdBusyFlag = 0; /* volatile: CDVD SIF RPC async semaphore/busy state */
            SignalSema(*(volatile int *)&g_SceCdNCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
            return 0;
        }
    }
    if (g_SceCdDebugLevel > 0) {
        scePrintf(g_SceCdReadEndMsg);
    }
    return 1;
}

int sceCdSeek(int lbn)
{
    R7CdRead *req = &g_SceCdReadRequest;

    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(9) == 0) {
        return 0;
    }
    req->lbn = lbn;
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
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(1) == 0) {
        return 0;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 3, 0, 0, 0, recv, 4, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
}

int sceCdGetError(void)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(3) == 0) {
        return -1;
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 4, 0, 0, 0, recv, 4, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return -1;
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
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
        scePrintf(g_SceCdStatusCalledMsg);
    }
    return r;
}

int sceCdBreak(void)
{
    int *recv;
    int r;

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
    r = *(int *)UNCACHED(recv);
    SignalSema(*(volatile int *)&g_SceCdSCmdSema); /* volatile: CDVD SIF RPC async semaphore/busy state */
    return r;
}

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

int sceCdReadClock(void *clock)
{
    int *recv;
    int r;

    if (_sceCd_scmd_prechk(0xF) == 0) {
        return 0;
    }
    if (g_SceCdDebugLevel > 0) {
        scePrintf(g_SceCdReadClockCall1Msg);
    }
    recv = g_SceCdSCmdRecvBuf;
    if (sceSifCallRpc(&g_SceCdSCmdClient, 1, 0, 0, 0, recv, 0x10, 0, 0) < 0) {
        SignalSema(g_SceCdSCmdSema);
        return 0;
    }
    *(R7Pair *)clock = *(R7Pair *)UNCACHED(recv + 1);
    if (g_SceCdDebugLevel > 0) {
        scePrintf(g_SceCdReadClockCall2Msg);
    }
    r = *(int *)UNCACHED(recv);
    SignalSema(g_SceCdSCmdSema);
    return r;
}
