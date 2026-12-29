#include "common.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/sif_rpc.h"
extern char g_KernelThreadRequestStack[], g_KernelThreadRequestErrMsg[];
extern void WakeupThread(int),RotateThreadReadyQueue(int),SuspendThread(int);
extern int kprintf(const char *, ...);
void KernelThreadRequestLoop(void *arg)
{
    KernelThreadRequestQueue *queue = arg;
    for (;;) {
        int index;
        WaitSema(g_KernelThreadRequestSema);
        index = queue->read & 511;
        queue->read = index + 1;
        switch (queue->requests[index].kind) {
        case 0: WakeupThread(queue->requests[index].arg); break;
        case 1: RotateThreadReadyQueue(queue->requests[index].arg); break;
        case 2: SuspendThread(queue->requests[index].arg); break;
        default: kprintf(g_KernelThreadRequestErrMsg); break;
        }
    }
}
int InitThread(void)
{
    ThreadParam thread;
    SemaParam sema;
    if (g_KernelThreadRequestThreadId > 0) return -1;
    sema.maxCount = 255;
    sema.initCount = 0;
    g_KernelThreadRequestSema = CreateSema(&sema);
    if (g_KernelThreadRequestSema < 0) return -1;
    thread.entry = KernelThreadRequestLoop;
    thread.stack = g_KernelThreadRequestStack;
    thread.stackSize = 0x400;
    thread.gpReg = g_GpValue;
    thread.initPriority = 0;
    g_KernelThreadRequestThreadId = CreateThread(&thread);
    if (g_KernelThreadRequestThreadId < 0) {
        DeleteSema(g_KernelThreadRequestSema);
        return -1;
    }
    g_KernelThreadRequestQueue.read = 0;
    g_KernelThreadRequestQueue.write = 0;
    StartThread(g_KernelThreadRequestThreadId, &g_KernelThreadRequestQueue);
    ChangeThreadPriority(GetThreadId(), 1);
    return g_KernelThreadRequestThreadId;
}
