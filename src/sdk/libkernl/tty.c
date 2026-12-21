/* tu_369 0x2f8000-0x2fac84: low; libkernl/tty (config/tu_map.tsv) */
#include "common.h"
#include "vu0.h"
#include "ffx/op_trail.h"
#include "ffx/platform_sound_ext.h"
#define func_002F9C00 func_002F9C00_orig
#include "ffx/platform_libc_ext.h"
#undef func_002F9C00
void func_002F9C00(int c);
#include "ffx/platform_cd.h"
#include "ffx/op_sif_ext.h"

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

void _EnableIntc(void);
INCLUDE_HASM("sdk/libkernl/tty", _EnableIntc);

void _DisableIntc(void);
INCLUDE_HASM("sdk/libkernl/tty", _DisableIntc);

void _EnableDmac(void);
INCLUDE_HASM("sdk/libkernl/tty", _EnableDmac);

void _DisableDmac(void);
INCLUDE_HASM("sdk/libkernl/tty", _DisableDmac);

void SetAlarm(int a, void (*fn)(void), int b);
INCLUDE_HASM("sdk/libkernl/tty", SetAlarm);

void ReleaseAlarm(void);
INCLUDE_HASM("sdk/libkernl/tty", ReleaseAlarm);

void _iEnableIntc(void);
INCLUDE_HASM("sdk/libkernl/tty", _iEnableIntc);

void _iDisableIntc(void);
INCLUDE_HASM("sdk/libkernl/tty", _iDisableIntc);

void _iEnableDmac(void);
INCLUDE_HASM("sdk/libkernl/tty", _iEnableDmac);

void _iDisableDmac(void);
INCLUDE_HASM("sdk/libkernl/tty", _iDisableDmac);

void iSetAlarm(void);
INCLUDE_HASM("sdk/libkernl/tty", iSetAlarm);

void iReleaseAlarm(void);
INCLUDE_HASM("sdk/libkernl/tty", iReleaseAlarm);

void func_002F81E0(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F81E0);

void func_002F81F0(s32 tid);
INCLUDE_HASM("sdk/libkernl/tty", func_002F81F0);

void func_002F8200(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8200);

void ExitThread(void);
INCLUDE_HASM("sdk/libkernl/tty", ExitThread);

void ExitDeleteThread(void);
INCLUDE_HASM("sdk/libkernl/tty", ExitDeleteThread);

void func_002F8230(s32 tid);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8230);

void iTerminateThread(void);
INCLUDE_HASM("sdk/libkernl/tty", iTerminateThread);

void DisableDispatchThread(void);
INCLUDE_HASM("sdk/libkernl/tty", DisableDispatchThread);

void EnableDispatchThread(void);
INCLUDE_HASM("sdk/libkernl/tty", EnableDispatchThread);

void func_002F8270(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8270);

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

s32 func_002F82D0(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F82D0);

s32 func_002F82E0(s32 tid, ThreadParam * p);
INCLUDE_HASM("sdk/libkernl/tty", func_002F82E0);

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

s32 func_002F83F0(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", func_002F83F0);

s32 func_002F8400(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8400);

s32 func_002F8410(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8410);

s32 func_002F8420(s32 sema);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8420);

void func_002F8430(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8430);

void iPollSema(void);
INCLUDE_HASM("sdk/libkernl/tty", iPollSema);

s32 func_002F8450(s32 sema, SemaParam * p);
INCLUDE_HASM("sdk/libkernl/tty", func_002F8450);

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

void sceSifSetReg(void);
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

void func_002F8850(void)
{
    D_00568630 = 0;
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

    flag = 0;
    SetVSyncFlag(&flag, &val);
    p = (volatile u32 *)0x1000F000; /* volatile: INTC_STAT (HW MMIO) */
    *p = 4;
    while (!(*p & 4) && flag == 0) {
    }
    *p = 4;
    return val;
}

/* write(): only stdout/stderr */
int func_002F8900(int fd, const void *buf, int n)
{
    if ((fd == 1 || fd == 2) && (D_00568630 != 0 || (sceTtyInit() != 0 && (D_00568630 = 1) != 0))) {
        return sceTtyWrite(buf, n);
    }
    return -1;
}

/* read(): only stdin, the console is opened on first use */
int func_002F8980(int fd, void *buf, int n)
{
    if (fd == 0 && (D_00568630 != 0 || (sceTtyInit() != 0 && (D_00568630 = 1) != 0))) {
        return sceTtyRead(buf, n);
    }
    return -1;
}

int func_002F89F8(const char *path, int flags, int mode)
{
    func_002ED118()->_errno = 5;
    return -1;
}

int func_002F8A20(int a)
{
    return -1;
}

int func_002F8A28(void)
{
    return -1;
}

int func_002F8A30(int fd, long off, int whence)
{
    return -1;
}

extern u32 D_00568634;
u32 func_002F8A38(int a)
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
    end = D_00568634 + a;
    if (((u32(*)(void))EndOfHeap)() < end) {
        func_002ED118()->_errno = 12;
        if (en) {
            EI();
        }
        return -1;
    }
    ret = D_00568634;
    D_00568634 = end;
    if (en) {
        EI();
    }
    return ret;
}

int func_002F8AE8(int fd)
{
    return 1;
}

int func_002F8AF0(int fd, V7Stat *st)
{
    st->field48 = 0;
    st->st_mode = 0x2000;
    return 0;
}

int getpid(void)
{
    return 1;
}

int func_002F8B10(int a, int b)
{
    if (a == 1) {
        func_002F8000(b);
    }
    return 0;
}

int func_002F8B38(void)
{
    func_002ED118()->_errno = 5;
    return -1;
}

int func_002F8B60(void)
{
    func_002ED118()->_errno = 5;
    return -1;
}

void func_002F8B88(int a, int b)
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

void func_002F8C30(void *start, void *end)
{
    int en;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        func_00300280();
    }
    func_002F8B88((u32)start & 0xFFFFFFC0, (u32)end & 0xFFFFFFC0);
    if (en) {
        func_003002C8();
    }
}

void func_002F8CB0(u32 a, u32 b)
{
    func_002F8B88(a & ~0x3F, b & ~0x3F);
}

void func_002F8CC8(int a, int b)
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

void func_002F8D70_(u32 a, u32 b) __asm__("func_002F8D70");
void func_002F8D70_(u32 a, u32 b)
{
    int en;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        func_00300280();
    }
    func_002F8CC8(a & 0xFFFFFFC0, b & 0xFFFFFFC0);
    if (en) {
        func_003002C8();
    }
}

void func_002F8DF0(u32 a, u32 b)
{
    func_002F8CC8(a & 0xFFFFFFC0, b & 0xFFFFFFC0);
}

int func_002F8E08(int a)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        func_00300280();
    }
    r = ((int (*)(int))_DisableIntc)(a);
    SYNC();
    if (en) {
        func_003002C8();
    }
    return r;
}

int func_002F8E70(int a)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        func_00300280();
    }
    r = ((int (*)(int))_EnableIntc)(a);
    SYNC();
    if (en) {
        func_003002C8();
    }
    return r;
}

int func_002F8ED8(int a)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        func_00300280();
    }
    r = ((int (*)(int))_DisableDmac)(a);
    SYNC();
    if (en) {
        func_003002C8();
    }
    return r;
}

int func_002F8F40(int a)
{
    int en, r;
    __asm__ volatile("mfc0 %0, $12" : "=r"(en));
    en &= 0x10000;
    if (en) {
        func_00300280();
    }
    r = ((int (*)(int))_EnableDmac)(a);
    SYNC();
    if (en) {
        func_003002C8();
    }
    return r;
}

void func_002F8FA8(void)
{
    _iEnableIntc();
    SYNC();
}

/* Module: EE kernel/syscall wrapper library, SIO, misc libc */

void func_002F8FC8(void)
{
    _iDisableIntc();
    SYNC();
}

void func_002F8FE8(void)
{
    _iEnableDmac();
    SYNC();
}

void func_002F9008(void)
{
    _iDisableDmac();
    SYNC();
}

void func_002F9028(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F9028);

void func_002F9038(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F9038);

int func_002F9048(u32 *dst, u32 *src, u32 n)
{
    u32 i;

    n >>= 2;
    for (i = 0; i < n; i++) {
        *dst++ = *src++;
    }
    return 0;
}

void func_002F9080(void);
INCLUDE_HASM("sdk/libkernl/tty", func_002F9080);
