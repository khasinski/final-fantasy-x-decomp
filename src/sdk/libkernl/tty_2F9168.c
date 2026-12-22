#include "common.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/sif_rpc.h"
extern char g_KernelThreadRequestStack[], g_KernelThreadRequestErrMsg[];
extern void WakeupThread(int),RotateThreadReadyQueue(int),SuspendThread(int);
extern int kprintf(const char *, ...);
void func_002F9168(void *arg)
{
    V7CharQ *queue = arg;
    for (;;) {
        int index;
        WaitSema(g_KernelThreadRequestSema);
        index = queue->w0 & 511;
        queue->w0 = index + 1;
        switch (queue->ent[index].flag) {
        case 0: WakeupThread(queue->ent[index].c); break;
        case 1: RotateThreadReadyQueue(queue->ent[index].c); break;
        case 2: SuspendThread(queue->ent[index].c); break;
        default: kprintf(g_KernelThreadRequestErrMsg); break;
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
    g_KernelThreadRequestSema = CreateSema(&sema);
    if (g_KernelThreadRequestSema < 0) return -1;
    thread.entry = func_002F9168;
    thread.stack = g_KernelThreadRequestStack;
    thread.stackSize = 0x400;
    thread.gpReg = g_GpValue;
    thread.initPriority = 0;
    g_KernelThreadRequestThreadId = CreateThread(&thread);
    if (g_KernelThreadRequestThreadId < 0) {
        DeleteSema(g_KernelThreadRequestSema);
        return -1;
    }
    g_KernelThreadRequestQueue.w0 = 0;
    g_KernelThreadRequestQueue.count = 0;
    StartThread(g_KernelThreadRequestThreadId, &g_KernelThreadRequestQueue);
    ChangeThreadPriority(GetThreadId(), 1);
    return g_KernelThreadRequestThreadId;
}
