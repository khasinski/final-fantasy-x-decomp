/* tu_335 0x2d1d68-0x2d25c8: low; ~Tk (config/tu_map.tsv) */
/* Threads of the Tk library: creates and ends them, and wakes them with semaphores. Three threads each run a
 * registered function when VsyncHandler (tk_2D3D68.c) signals them. A background thread serves libmscd.c or
 * hddcopy.c, whichever registered last. The power-off thread waits for the power-off callback of the CD library, then
 * switches off the hard disk and the console. Also installs the vertical blank interrupt handler. */
#include "common.h"
#include "ffx/platform_cd.h"
#include "ffx/op_trail.h"
#include "ffx/op_packed_resource.h"
#include "ffx/op_sif_ext.h"

#ifdef FFX_TARGET_SEP28
extern char g_TkPowerOffRequestMsg[];
extern char g_TkThreadHandleErrorFmt[];
extern char g_TkAddIntcHandlerErrorMsg[];
extern char g_TkThreadPriorityFmt[];
extern char g_TkBGThreadSemaIdFmt[];
extern char g_TkBGThreadIdFmt[];
extern char g_TkMainThreadSemaIdFmt[];
extern char g_TkRegistPowerOffMsg[];
extern char g_TkStartThreadMsg[];
extern char g_TkStartThreadDoneMsg[];
extern char g_TkStartSyncVCallbackMsg[];
extern char g_TkStartSyncVCallbackDoneMsg[];
#endif

void TkBusyWait(s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        g_TkBusyWaitCounter++;
    }
}

s32 TkGetBusyWaitCounter(void) {
    return g_TkBusyWaitCounter;
}

extern char g_TkPowerOffPfsDeviceName[];
extern char g_TkPowerOffHddDeviceName[];
s32 sceCdPowerOff(void *);

void TkPowerOffThread(void *arg)
{
    u8 buf[16];

    while (1) {
        WaitSema((s32)(sptr)arg);
#ifdef FFX_TARGET_SEP28
        printf(g_TkPowerOffRequestMsg);
#endif
        if (TkGetIopModLoadedMask() & 0x800) {
            sceDevctl(g_TkPowerOffPfsDeviceName, 0x5003, 0, 0, 0, 0);
        }
        while (sceDevctl(g_TkPowerOffHddDeviceName, 0x4806, 0, 0, 0, 0) < 0) {
            TkBusyWait(0x186A0);
        }
        while (sceCdPowerOff(buf) == 0) {
            TkBusyWait(0x186A0);
        }
    }
}

void TkPowerOffCallback(int sid)
{
    iSignalSema(sid);
}

extern u8 g_TkPowerOffThreadStack[];
extern u8 g_GpValue[];
void TkPowerOffThread(void *);
void TkPowerOffCallback(int);

void TkInitPowerOffThread(void)
{
    ThreadParam th;
    SemaParam sem;
    s32 sid;

    sem.initCount = 0;
    sem.maxCount = 1;
    sem.option = 0;
    sid = CreateSema(&sem);
    th.stackSize = 0x1000;
    th.gpReg = g_GpValue;
    th.entry = TkPowerOffThread;
    th.stack = g_TkPowerOffThreadStack;
    th.initPriority = 1;
    StartThread(CreateThread(&th), (void *)(sptr)sid);
    if (TkGetIopModLoadedMask() & 0x400) {
        sceCdPOffCallback(TkPowerOffCallback, sid);
    }
}

s32 TkGetThreadId(s32 mode) {
    mode = W10_CLAMP_IDX(mode);
    return g_TkThreadIds[mode];
}

int TkSetThreadFunc(s32 mode, void (*v)(void)) {
    if (mode >= 3) {
#ifdef FFX_TARGET_SEP28
        printf(g_TkThreadHandleErrorFmt, mode);
#endif
        NO_RESULT;
    }
    mode = W10_CLAMP_IDX(mode);
    g_TkThreadFuncs[mode] = v;
    NO_RESULT;
}

void (*TkGetThreadFunc(s32 mode))(void) {
    mode = W10_CLAMP_IDX(mode);
    return g_TkThreadFuncs[mode];
}

void TkSignalThreadSema(s32 i) {
    iSignalSema(g_TkThreadSemas[i]);
}

void TkSignalSemaBGThread(void) {
    SignalSema(g_TkBGThreadSemas[0]);
}

void (*TkRegistBGThreadFunc(void (*fn)(void)))(void) {
    void (*old)(void) = g_TkBgThreadFuncs[0];

    g_TkBgThreadFuncs[0] = fn;
    return old;
}

void TkWaitSemaBGThread(void) {
    WaitSema(g_TkBGThreadSemas[0]);
}

void TkISignalSyncVSema(void) {
    iSignalSema(g_TkSyncVSema);
}

void TkSignalSyncVSemaIfWaiting(void) {
    SemaParam st;

    ReferSemaStatus(g_TkSyncVSema, &st);
    if (st.numWaitThreads != 0) {
        SignalSema(g_TkSyncVSema);
    }
}

s32 TkGetSyncVSema(void) {
    return g_TkSyncVSema;
}

void TkThreadEntry(ThreadParam *p) {
    for (;;) {
        volatile s32 tid = GetThreadId(); /* DEBT(FAKE): volatile keeps unused stack slot for tid */
        WaitSema(g_TkThreadSemas[p->option]);
        if (g_TkThreadFuncs[p->option] != 0) {
            g_TkThreadFuncs[p->option]();
        }
    }
}

void TkSetVsyncHandler(void (*handler)(void))
{
    if (g_TkVsyncHandlerId != -1) {
        DisableIntc(2);
        RemoveIntcHandler(2,g_TkVsyncHandlerId);
        g_TkVsyncHandlerId = -1;
    }
    if (handler && g_TkVsyncHandlerId == -1) {
        g_TkVsyncHandlerId = AddIntcHandler(2,handler,-1);
#ifdef FFX_TARGET_SEP28
        if (g_TkVsyncHandlerId == -1) {
            printf(g_TkAddIntcHandlerErrorMsg);
        }
#endif
        EnableIntc(2);
    }
}

void TkSetDefaultVsyncHandler(void) {
    TkSetVsyncHandler(VsyncHandler);
}

void TkClearVsyncHandler(void) {
    TkSetVsyncHandler(0);
}

s32 TkGetThreadStatus(void) {
    ThreadParam st;

#ifdef FFX_TARGET_SEP28
    s32 id = GetThreadId();

    ReferThreadStatus(id, &st);
    return printf(g_TkThreadPriorityFmt, id, st.currentPriority);
#else
    return ReferThreadStatus(GetThreadId(), &st);
#endif
}

void TkBGThreadEntry(ThreadParam *p) {
    for (;;) {
        WaitSema(g_TkBGThreadSemas[p->option]);
        if (g_TkBgThreadFuncs[p->option] != 0) {
            g_TkBgThreadFuncs[p->option]();
        }
    }
}

extern ThreadParam g_TkBGThreadParams[];
extern u8 g_TkBGThreadStack[];
extern SemaParam g_TkBGThreadSemaParams[];

void TkInitBGThread(void)
{
    ThreadParam *th;
    s32 i;

    for (i = 0; i < 1; i++) {
        s32 tid;

        g_TkBGThreadSemaParams[i].initCount = 0;
        g_TkBGThreadSemaParams[i].maxCount = 0x10000;
        g_TkBGThreadSemaParams[i].option = i;
        g_TkBGThreadSemas[i] = CreateSema(&g_TkBGThreadSemaParams[i]);
#ifdef FFX_TARGET_SEP28
        printf(g_TkBGThreadSemaIdFmt, i, g_TkBGThreadSemas[i]);
#endif
        th = &g_TkBGThreadParams[i];
        th->entry = (void (*)(void *))TkBGThreadEntry;
        th->stack = &g_TkBGThreadStack[i * 0x1000];
        th->stackSize = 0x1000;
        th->gpReg = g_GpValue;
        th->initPriority = 0x21;
        th->option = i;
        tid = CreateThread(th);
        g_TkBgThreadIds[i] = tid;
        StartThread(tid, th);
#ifdef FFX_TARGET_SEP28
        printf(g_TkBGThreadIdFmt, i, tid);
#endif
    }
}

void TkInitSyncVSema(void) {
    g_TkSyncVSemaParam.maxCount = 0x10000;
    g_TkSyncVSemaParam.initCount = 0;
    g_TkSyncVSemaParam.option = 0;
    g_TkSyncVSema = CreateSema(&g_TkSyncVSemaParam);
#ifdef FFX_TARGET_SEP28
    printf(g_TkMainThreadSemaIdFmt, g_TkSyncVSema);
#endif
}

extern ThreadParam g_TkThreadParams[];
extern u8 g_TkThreadStacks[];
extern SemaParam g_TkThreadSemaParams[];

void TkInitThreads(void)
{
    ThreadParam *th;
    s32 i;
    s32 j;

    TkSyncVDI();
    g_TkVsyncHandlerId = -1;
    for (j = 0; j >= 0; j--) {
        g_TkBgThreadFuncs[j] = 0;
    }
#ifdef FFX_TARGET_SEP28
    printf(g_TkRegistPowerOffMsg);
#endif
    TkInitPowerOffThread();
#ifdef FFX_TARGET_SEP28
    printf(g_TkStartThreadMsg);
#endif
    for (i = 0; i < 3; i++) {
        g_TkThreadSemaParams[i].initCount = 0;
        g_TkThreadSemaParams[i].maxCount = 0x10000;
        g_TkThreadSemaParams[i].option = i;
        g_TkThreadSemas[i] = CreateSema(&g_TkThreadSemaParams[i]);
        th = &g_TkThreadParams[i];
        th->entry = (void (*)(void *))TkThreadEntry;
        th->stack = &g_TkThreadStacks[i * 0x1000];
        th->stackSize = 0x1000;
        th->gpReg = g_GpValue;
        th->initPriority = 0x1F;
        th->option = i;
        g_TkThreadIds[i] = CreateThread(th);
        StartThread(g_TkThreadIds[i], th);
    }
    TkInitBGThread();
    TkInitSyncVSema();
#ifdef FFX_TARGET_SEP28
    printf(g_TkStartThreadDoneMsg);
#endif
    TkSyncVEI();
#ifdef FFX_TARGET_SEP28
    printf(g_TkStartSyncVCallbackMsg);
#endif
    TkSetVsyncHandler(VsyncHandler);
#ifdef FFX_TARGET_SEP28
    printf(g_TkStartSyncVCallbackDoneMsg);
#endif
}


void TkTermThreads(void)
{
    s32 i;
    s32 j;
    s32 tid;

    TkSyncVDI();
    for (i = 0; i < 3; i++) {
        tid = TkGetThreadId(i);
        TerminateThread(tid);
        DeleteThread(tid);
        DeleteSema(g_TkThreadSemas[i]);
    }
    DeleteSema(g_TkSyncVSema);
    for (j = 0; j < 1; j++) {
        DeleteSema(g_TkBGThreadSemas[j]);
        TerminateThread(g_TkBgThreadIds[j]);
        DeleteThread(g_TkBgThreadIds[j]);
    }
    TkSyncVEI();
    TkSetVsyncHandler(0);
}
