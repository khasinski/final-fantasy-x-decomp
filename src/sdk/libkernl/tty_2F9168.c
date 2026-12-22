#include "common.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/sif_rpc.h"
extern char D_00791630[], D_00578AF8[];
extern void WakeupThread(int),RotateThreadReadyQueue(int),SuspendThread(int);
extern int kprintf(const char *, ...);
void func_002F9168(void *arg)
{
    V7CharQ *queue = arg;
    for (;;) {
        int index;
        WaitSema(D_00791A30);
        index = queue->w0 & 511;
        queue->w0 = index + 1;
        switch (queue->ent[index].flag) {
        case 0: WakeupThread(queue->ent[index].c); break;
        case 1: RotateThreadReadyQueue(queue->ent[index].c); break;
        case 2: SuspendThread(queue->ent[index].c); break;
        default: kprintf(D_00578AF8); break;
        }
    }
}
int func_002F9240(void)
{
    ThreadParam thread;
    SemaParam sema;
    if (g_KernelThreadRequestThreadId > 0) return -1;
    sema.maxCount = 255;
    sema.initCount = 0;
    D_00791A30 = CreateSema(&sema);
    if (D_00791A30 < 0) return -1;
    thread.entry = func_002F9168;
    thread.stack = D_00791630;
    thread.stackSize = 0x400;
    thread.gpReg = g_GpValue;
    thread.initPriority = 0;
    g_KernelThreadRequestThreadId = CreateThread(&thread);
    if (g_KernelThreadRequestThreadId < 0) {
        DeleteSema(D_00791A30);
        return -1;
    }
    D_00791A38.w0 = 0;
    D_00791A38.count = 0;
    StartThread(g_KernelThreadRequestThreadId, &D_00791A38);
    ChangeThreadPriority(GetThreadId(), 1);
    return g_KernelThreadRequestThreadId;
}
