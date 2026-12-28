/* tu_369 0x2f8000-0x2fac84: low; libkernl/tty (config/tu_map.tsv) */
#include "common.h"
#include "ffx/ee_intr.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#define deci2Putchar deci2Putchar_orig
#include "ffx/platform_libc_ext.h"
#undef deci2Putchar
void deci2Putchar(int c);
#include "ffx/platform_cd.h"
#include "ffx/op_sif_ext.h"

/* Every handwritten entry in this unit is a kernel service wrapper. */
#ifdef FFX_PARTIAL_EE
#include "ee_syscalls.h"
#undef INCLUDE_HASM
#define INCLUDE_HASM(unit, name) EE_SERVICE(name, EE_NR_##name)
#endif

void RFU000_FullReset(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU000_FullReset);

void ResetEE(void);
INCLUDE_HASM("sdk/libkernl/tty", ResetEE);

void SetGsCrt(void);
INCLUDE_HASM("sdk/libkernl/tty", SetGsCrt);

void RFU003(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU003);

void func_002F8000(int a);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8000);

void RFU005(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU005);

void LoadExecPS2(void);
INCLUDE_HASM("sdk/libkernl/tty", LoadExecPS2);

void ExecPS2(void);
INCLUDE_HASM("sdk/libkernl/tty", ExecPS2);

void RFU008(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU008);

void RFU009(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU009);

void AddSbusIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", AddSbusIntcHandler);

void RemoveSbusIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", RemoveSbusIntcHandler);

void Interrupt2Iop(void);
INCLUDE_HASM("sdk/libkernl/tty", Interrupt2Iop);

void SetVTLBRefillHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", SetVTLBRefillHandler);

void SetVCommonHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", SetVCommonHandler);

void SetVInterruptHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", SetVInterruptHandler);

void AddIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", AddIntcHandler);

void AddIntcHandler2(void);
INCLUDE_HASM("sdk/libkernl/tty", AddIntcHandler2);

void RemoveIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", RemoveIntcHandler);

void AddDmacHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", AddDmacHandler);

void AddDmacHandler2(void);
INCLUDE_HASM("sdk/libkernl/tty", AddDmacHandler2);

int RemoveDmacHandler(int irq, int id);
INCLUDE_HASM("sdk/libkernl/tty", RemoveDmacHandler);

int _EnableIntc(int cause);
INCLUDE_HASM("sdk/libkernl/tty", _EnableIntc);

int _DisableIntc(int cause);
INCLUDE_HASM("sdk/libkernl/tty", _DisableIntc);

int _EnableDmac(int channel);
INCLUDE_HASM("sdk/libkernl/tty", _EnableDmac);

int _DisableDmac(int channel);
INCLUDE_HASM("sdk/libkernl/tty", _DisableDmac);

#ifdef FFX_TARGET_JP
int _SetAlarm(u16 delay, void (*fn)(void), int arg);
INCLUDE_HASM("sdk/libkernl/tty", _SetAlarm);

int _ReleaseAlarm(int id);
INCLUDE_HASM("sdk/libkernl/tty", _ReleaseAlarm);
#else
void SetAlarm(int a, void (*fn)(void), int b);
INCLUDE_HASM("sdk/libkernl/tty", SetAlarm);

void ReleaseAlarm(void);
INCLUDE_HASM("sdk/libkernl/tty", ReleaseAlarm);
#endif

int _iEnableIntc(int cause);
INCLUDE_HASM("sdk/libkernl/tty", _iEnableIntc);

int _iDisableIntc(int cause);
INCLUDE_HASM("sdk/libkernl/tty", _iDisableIntc);

int _iEnableDmac(int channel);
INCLUDE_HASM("sdk/libkernl/tty", _iEnableDmac);

int _iDisableDmac(int channel);
INCLUDE_HASM("sdk/libkernl/tty", _iDisableDmac);

#ifdef FFX_TARGET_JP
int _iSetAlarm(u16 delay, void (*fn)(void), int arg);
INCLUDE_HASM("sdk/libkernl/tty", _iSetAlarm);

int _iReleaseAlarm(int id);
INCLUDE_HASM("sdk/libkernl/tty", _iReleaseAlarm);
#else
void iSetAlarm(void);
INCLUDE_HASM("sdk/libkernl/tty", iSetAlarm);

void iReleaseAlarm(void);
INCLUDE_HASM("sdk/libkernl/tty", iReleaseAlarm);
#endif

INCLUDE_HASM("sdk/libkernl/tty", CreateThread);

void DeleteThread(s32 tid);
INCLUDE_HASM("sdk/libkernl/tty", DeleteThread);

INCLUDE_HASM("sdk/libkernl/tty", StartThread);

void ExitThread(void);
INCLUDE_HASM("sdk/libkernl/tty", ExitThread);

void ExitDeleteThread(void);
INCLUDE_HASM("sdk/libkernl/tty", ExitDeleteThread);

void TerminateThread(s32 tid);
INCLUDE_HASM("sdk/libkernl/tty", TerminateThread);

void iTerminateThread(void);
INCLUDE_HASM("sdk/libkernl/tty", iTerminateThread);

void DisableDispatchThread(void);
INCLUDE_HASM("sdk/libkernl/tty", DisableDispatchThread);

void EnableDispatchThread(void);
INCLUDE_HASM("sdk/libkernl/tty", EnableDispatchThread);

void ChangeThreadPriority(void);
INCLUDE_HASM("sdk/libkernl/tty", ChangeThreadPriority);

void iChangeThreadPriority(void);
INCLUDE_HASM("sdk/libkernl/tty", iChangeThreadPriority);

void RotateThreadReadyQueue(void);
INCLUDE_HASM("sdk/libkernl/tty", RotateThreadReadyQueue);

void _iRotateThreadReadyQueue(void);
INCLUDE_HASM("sdk/libkernl/tty", _iRotateThreadReadyQueue);

void ReleaseWaitThread(void);
INCLUDE_HASM("sdk/libkernl/tty", ReleaseWaitThread);

void iReleaseWaitThread(void);
INCLUDE_HASM("sdk/libkernl/tty", iReleaseWaitThread);

s32 GetThreadId(void);
INCLUDE_HASM("sdk/libkernl/tty", GetThreadId);

s32 ReferThreadStatus(s32 tid, ThreadParam * p);
INCLUDE_HASM("sdk/libkernl/tty", ReferThreadStatus);

void iReferThreadStatus(void);
INCLUDE_HASM("sdk/libkernl/tty", iReferThreadStatus);

void SleepThread(void);
INCLUDE_HASM("sdk/libkernl/tty", SleepThread);

void WakeupThread(void);
INCLUDE_HASM("sdk/libkernl/tty", WakeupThread);

void _iWakeupThread(void);
INCLUDE_HASM("sdk/libkernl/tty", _iWakeupThread);

void CancelWakeupThread(void);
INCLUDE_HASM("sdk/libkernl/tty", CancelWakeupThread);

void iCancelWakeupThread(void);
INCLUDE_HASM("sdk/libkernl/tty", iCancelWakeupThread);

void SuspendThread(void);
INCLUDE_HASM("sdk/libkernl/tty", SuspendThread);

void _iSuspendThread(void);
INCLUDE_HASM("sdk/libkernl/tty", _iSuspendThread);

void ResumeThread(void);
INCLUDE_HASM("sdk/libkernl/tty", ResumeThread);

void iResumeThread(void);
INCLUDE_HASM("sdk/libkernl/tty", iResumeThread);

void JoinThread(void);
INCLUDE_HASM("sdk/libkernl/tty", JoinThread);

void RFU060(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU060);

void RFU061(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU061);

void EndOfHeap(void);
INCLUDE_HASM("sdk/libkernl/tty", EndOfHeap);

void RFU063(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU063);

s32 CreateSema(SemaParam * p);
INCLUDE_HASM("sdk/libkernl/tty", CreateSema);

s32 DeleteSema(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", DeleteSema);

s32 SignalSema(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", SignalSema);

s32 iSignalSema(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", iSignalSema);

s32 WaitSema(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", WaitSema);

void PollSema(void);
INCLUDE_HASM("sdk/libkernl/tty", PollSema);

void iPollSema(void);
INCLUDE_HASM("sdk/libkernl/tty", iPollSema);

s32 ReferSemaStatus(s32 sema, SemaParam * p);
INCLUDE_HASM("sdk/libkernl/tty", ReferSemaStatus);

void iReferSemaStatus(void);
INCLUDE_HASM("sdk/libkernl/tty", iReferSemaStatus);

void RFU073(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU073);

void SetOsdConfigParam(void);
INCLUDE_HASM("sdk/libkernl/tty", SetOsdConfigParam);

void GetOsdConfigParam(void);
INCLUDE_HASM("sdk/libkernl/tty", GetOsdConfigParam);

void GetGsHParam(void);
INCLUDE_HASM("sdk/libkernl/tty", GetGsHParam);

void GetGsVParam(void);
INCLUDE_HASM("sdk/libkernl/tty", GetGsVParam);

void SetGsHParam(void);
INCLUDE_HASM("sdk/libkernl/tty", SetGsHParam);

void SetGsVParam(void);
INCLUDE_HASM("sdk/libkernl/tty", SetGsVParam);

void RFU080_CreateEventFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU080_CreateEventFlag);

void RFU081_DeleteEventFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU081_DeleteEventFlag);

void RFU082_SetEventFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU082_SetEventFlag);

void RFU083_iSetEventFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU083_iSetEventFlag);

void RFU084_ClearEventFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU084_ClearEventFlag);

void RFU085_iClearEventFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU085_iClearEventFlag);

void RFU086_WaitEvnetFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU086_WaitEvnetFlag);

void RFU087_PollEvnetFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU087_PollEvnetFlag);

void RFU088_iPollEvnetFlag(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU088_iPollEvnetFlag);

void RFU089_ReferEventFlagStatus(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU089_ReferEventFlagStatus);

void RFU090_iReferEventFlagStatus(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU090_iReferEventFlagStatus);

void RFU091(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU091);

void EnableIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", EnableIntcHandler);

void iEnableIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", iEnableIntcHandler);

void DisableIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", DisableIntcHandler);

void iDisableIntcHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", iDisableIntcHandler);

void EnableDmacHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", EnableDmacHandler);

void iEnableDmacHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", iEnableDmacHandler);

void DisableDmacHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", DisableDmacHandler);

void iDisableDmacHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", iDisableDmacHandler);

void KSeg0(void);
INCLUDE_HASM("sdk/libkernl/tty", KSeg0);

void EnableCache(void);
INCLUDE_HASM("sdk/libkernl/tty", EnableCache);

void DisableCache(void);
INCLUDE_HASM("sdk/libkernl/tty", DisableCache);

void GetCop0(void);
INCLUDE_HASM("sdk/libkernl/tty", GetCop0);

void FlushCache(void);
INCLUDE_HASM("sdk/libkernl/tty", FlushCache);

void CpuConfig(void);
INCLUDE_HASM("sdk/libkernl/tty", CpuConfig);

void iGetCop0(void);
INCLUDE_HASM("sdk/libkernl/tty", iGetCop0);

void iFlushCache(void);
INCLUDE_HASM("sdk/libkernl/tty", iFlushCache);

void iCpuConfig(void);
INCLUDE_HASM("sdk/libkernl/tty", iCpuConfig);

void sceSifStopDma(void);
INCLUDE_HASM("sdk/libkernl/tty", sceSifStopDma);

void SetCPUTimerHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", SetCPUTimerHandler);

void SetCPUTimer(void);
INCLUDE_HASM("sdk/libkernl/tty", SetCPUTimer);

void SetOsdConfigParam2(void);
INCLUDE_HASM("sdk/libkernl/tty", SetOsdConfigParam2);

void GetOsdConfigParam2(void);
INCLUDE_HASM("sdk/libkernl/tty", GetOsdConfigParam2);

void GsGetIMR(void);
INCLUDE_HASM("sdk/libkernl/tty", GsGetIMR);

void iGsGetIMR(void);
INCLUDE_HASM("sdk/libkernl/tty", iGsGetIMR);

void GsPutIMR(void);
INCLUDE_HASM("sdk/libkernl/tty", GsPutIMR);

void iGsPutIMR(void);
INCLUDE_HASM("sdk/libkernl/tty", iGsPutIMR);

void SetPgifHandler(void);
INCLUDE_HASM("sdk/libkernl/tty", SetPgifHandler);

void SetVSyncFlag(volatile int *flag, volatile long *value); /* volatile: IRQ completion wait variables */
INCLUDE_HASM("sdk/libkernl/tty", SetVSyncFlag);

void RFU116(void);
INCLUDE_HASM("sdk/libkernl/tty", RFU116);

void _print(void);
INCLUDE_HASM("sdk/libkernl/tty", _print);

void sceSifDmaStat(void);
INCLUDE_HASM("sdk/libkernl/tty", sceSifDmaStat);

void isceSifDmaStat(void);
INCLUDE_HASM("sdk/libkernl/tty", isceSifDmaStat);

INCLUDE_HASM("sdk/libkernl/tty", sceSifSetDma);

INCLUDE_HASM("sdk/libkernl/tty", isceSifSetDma);

void sceSifSetDChain(void);
INCLUDE_HASM("sdk/libkernl/tty", sceSifSetDChain);

void isceSifSetDChain(void);
INCLUDE_HASM("sdk/libkernl/tty", isceSifSetDChain);

INCLUDE_HASM("sdk/libkernl/tty", sceSifSetReg);

u32 sceSifGetReg(u32 reg);
INCLUDE_HASM("sdk/libkernl/tty", sceSifGetReg);

void ExecOSD(void);
INCLUDE_HASM("sdk/libkernl/tty", ExecOSD);

int Deci2Call(int num, void * args);
INCLUDE_HASM("sdk/libkernl/tty", Deci2Call);

void PSMode(void);
INCLUDE_HASM("sdk/libkernl/tty", PSMode);

void MachineType(void);
INCLUDE_HASM("sdk/libkernl/tty", MachineType);

void GetMemorySize(void);
INCLUDE_HASM("sdk/libkernl/tty", GetMemorySize);

void sceResetttyinit(void)
{
    g_SceTtyInitFlag = 0;
#ifdef FFX_TARGET_JP
    sceTtyInit();
#endif
}

void VSync(void)
{
    volatile u32 *p; /* volatile: INTC_STAT (HW MMIO) pointer */

    p = (volatile u32 *)0x1000F000; /* volatile: INTC_STAT (HW MMIO) */
    *p = 4;
    while (!(*p & 4)) {
    }
    *p = 4;
}

long VSync2(void)
{
    volatile u32 *p; /* volatile: INTC_STAT (HW MMIO) pointer */
    volatile int flag; /* volatile: IRQ completion flag */
    volatile long val; /* volatile: IRQ completion value */

#ifdef FFX_TARGET_JP
    SetVSyncFlag(&flag, &val);
    flag = 0;
#else
    flag = 0;
    SetVSyncFlag(&flag, &val);
#endif
    p = (volatile u32 *)0x1000F000; /* volatile: INTC_STAT (HW MMIO) */
    *p = 4;
    while (!(*p & 4) && flag == 0) {
    }
    *p = 4;
    return val;
}

/* write(): only stdout/stderr */
int write(int fd, const void *buf, int n)
{
    if ((fd == 1 || fd == 2) && (g_SceTtyInitFlag != 0 || (sceTtyInit() != 0 && (g_SceTtyInitFlag = 1) != 0))) {
        return sceTtyWrite(buf, n);
    }
    return -1;
}

/* read(): only stdin, the console is opened on first use */
int read(int fd, void *buf, int n)
{
    if (fd == 0 && (g_SceTtyInitFlag != 0 || (sceTtyInit() != 0 && (g_SceTtyInitFlag = 1) != 0))) {
        return sceTtyRead(buf, n);
    }
    return -1;
}

int open(const char *path, int flags, int mode)
{
    *__errno() = 5;
    return -1;
}

int close(int a)
{
    return -1;
}

int func_002F8A28(void)
{
    return -1;
}

int lseek(int fd, long off, int whence)
{
    return -1;
}

extern u32 g_SbrkCurrentPtr;
u32 sbrk(int a)
{
    int en, t;
    u32 end, ret;

    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        do {
            DI();
            SYNC_P();
            __asm__ volatile("mfc0 %0, $12" : "=r"(t));
        } while (t & 0x10000);
    }
    end = g_SbrkCurrentPtr + a;
    if (((u32(*)(void))EndOfHeap)() < end) {
        *__errno() = 12;
        if (en) {
            EI();
        }
        return -1;
    }
    ret = g_SbrkCurrentPtr;
    g_SbrkCurrentPtr = end;
    if (en) {
        EI();
    }
    return ret;
}

int isatty(int fd)
{
    return 1;
}

int fstat(int fd, V7Stat *st)
{
    st->st_blksize = 0;
    st->st_mode = 0x2000;
    return 0;
}

int getpid(void)
{
    return 1;
}

int kill(int a, int b)
{
    if (a == 1) {
        func_002F8000(b);
    }
    return 0;
}

int func_002F8B38(void)
{
    *__errno() = 5;
    return -1;
}

int func_002F8B60(void)
{
    *__errno() = 5;
    return -1;
}

void _sceSDC(int a, int b)
{
    u32 lo = a, hi = b;
    u32 i, t;

    for (i = 0; (int)i < 0x1000; i += 0x40) {
        SYNC();
        __asm__ volatile("cache 0x10, 0x0(%0)" : : "r"(i) : "memory");
        SYNC();
        __asm__ volatile("mfc0 %0, $28" : "=r"(t));
        t = (t & 0xFFFFF000) + i;
        if (!(t < lo) && !(hi < t)) {
            SYNC();
            __asm__ volatile("cache 0x14, 0x0(%0)" : : "r"(i) : "memory");
            SYNC();
        }
        SYNC();
        __asm__ volatile("cache 0x10, 0x1(%0)" : : "r"(i) : "memory");
        SYNC();
        __asm__ volatile("mfc0 %0, $28" : "=r"(t));
        t = (t & 0xFFFFF000) + i;
        if (!(t < lo) && !(hi < t)) {
            SYNC();
            __asm__ volatile("cache 0x14, 0x1(%0)" : : "r"(i) : "memory");
            SYNC();
        }
        SYNC();
    }
}

void SyncDCache(void *start, void *end)
{
    int en;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    _sceSDC((u32)start & 0xFFFFFFC0, (u32)end & 0xFFFFFFC0);
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
}

void iSyncDCache(u32 a, u32 b)
{
    _sceSDC(a & ~0x3F, b & ~0x3F);
}

void _sceIDC(int a, int b)
{
    u32 lo = a, hi = b;
    u32 i, t;

    for (i = 0; (int)i < 0x1000; i += 0x40) {
        SYNC();
        __asm__ volatile("cache 0x10, 0x0(%0)" : : "r"(i) : "memory");
        SYNC();
        __asm__ volatile("mfc0 %0, $28" : "=r"(t));
        t = (t & 0xFFFFF000) + i;
        if (!(t < lo) && !(hi < t)) {
            SYNC();
            __asm__ volatile("cache 0x16, 0x0(%0)" : : "r"(i) : "memory");
            SYNC();
        }
        SYNC();
        __asm__ volatile("cache 0x10, 0x1(%0)" : : "r"(i) : "memory");
        SYNC();
        __asm__ volatile("mfc0 %0, $28" : "=r"(t));
        t = (t & 0xFFFFF000) + i;
        if (!(t < lo) && !(hi < t)) {
            SYNC();
            __asm__ volatile("cache 0x16, 0x1(%0)" : : "r"(i) : "memory");
            SYNC();
        }
        SYNC();
    }
}

void InvalidDCache_(u32 a, u32 b) __asm__("InvalidDCache");
void InvalidDCache_(u32 a, u32 b)
{
    int en;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    _sceIDC(a & 0xFFFFFFC0, b & 0xFFFFFFC0);
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
}

void iInvalidDCache(u32 a, u32 b)
{
    _sceIDC(a & 0xFFFFFFC0, b & 0xFFFFFFC0);
}

int DisableIntc(int cause)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    r = _DisableIntc(cause);
    SYNC();
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
    return r;
}

int EnableIntc(int cause)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    r = _EnableIntc(cause);
    SYNC();
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
    return r;
}

int DisableDmac(int channel)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    r = _DisableDmac(channel);
    SYNC();
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
    return r;
}

int EnableDmac(int channel)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    r = _EnableDmac(channel);
    SYNC();
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
    return r;
}

#ifdef FFX_TARGET_JP
/* This kernel revision wraps the alarm services in the same interrupt
 * protocol as the INTC and DMAC calls. */
int SetAlarm_(u16 delay, void (*fn)(void), int arg) __asm__("SetAlarm");
int SetAlarm_(u16 delay, void (*fn)(void), int arg)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    r = _SetAlarm(delay, fn, arg);
    SYNC();
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
    return r;
}

int ReleaseAlarm(int id)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        SDK_DISABLE_INTERRUPTS();
    }
    r = _ReleaseAlarm(id);
    SYNC();
    if (en) {
        SDK_ENABLE_INTERRUPTS();
    }
    return r;
}

#endif

int iEnableIntc(int cause)
{
    int result = _iEnableIntc(cause);
    SYNC();
    return result;
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

int iDisableIntc(int cause)
{
    int result = _iDisableIntc(cause);
    SYNC();
    return result;
}

int iEnableDmac(int channel)
{
    int result = _iEnableDmac(channel);
    SYNC();
    return result;
}

int iDisableDmac(int channel)
{
    int result = _iDisableDmac(channel);
    SYNC();
    return result;
}

#ifdef FFX_TARGET_JP
int iSetAlarm(u16 delay, void (*fn)(void), int arg)
{
    int result = _iSetAlarm(delay, fn, arg);
    SYNC();
    return result;
}

int iReleaseAlarm(int id)
{
    int result = _iReleaseAlarm(id);
    SYNC();
    return result;
}
#else
void func_002F9028(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F9028);

void func_002F9038(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F9038);

int kCopy(u32 *dst, u32 *src, u32 n)
{
    u32 i;

    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

void GetEntryAddress(void);
INCLUDE_HASM("sdk/libkernl/tty", GetEntryAddress);
#endif

#if defined(__R5900__) && !defined(FFX_PARTIAL_EE)
/* sbrk starts at the linker symbol just beyond resident storage. */
extern char D_7953E8[];
u32 g_SbrkCurrentPtr PAL_DATA("sbrk_cursor") = (u32)D_7953E8;
#endif
