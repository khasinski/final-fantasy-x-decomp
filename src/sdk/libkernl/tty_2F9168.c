#include "common.h"
#include "ffx/platform_libc_ext.h"
#include "ffx/sif_rpc.h"
extern char D_00791630[], D_00578AF8[];
extern void SleepThread(int),iChangeThreadPriority(int),iCancelWakeupThread(int);
extern int func_002FA4A8(const char *, ...);
void func_002F9168(void *arg)
{
    V7CharQ *queue = arg;
    for (;;) {
        int index;
        func_002F8420(D_00791A30);
        index = queue->w0 & 511;
        queue->w0 = index + 1;
        switch (queue->ent[index].flag) {
        case 0: SleepThread(queue->ent[index].c); break;
        case 1: iChangeThreadPriority(queue->ent[index].c); break;
        case 2: iCancelWakeupThread(queue->ent[index].c); break;
        default: func_002FA4A8(D_00578AF8); break;
        }
    }
}
int func_002F9240(void)
{
    ThreadParam thread;
    SemaParam sema;
    if (D_00568DE0 > 0) return -1;
    sema.maxCount = 255;
    sema.initCount = 0;
    D_00791A30 = RFU063(&sema);
    if (D_00791A30 < 0) return -1;
    thread.entry = func_002F9168;
    thread.stack = D_00791630;
    thread.stackSize = 0x400;
    thread.gpReg = D_00584670;
    thread.initPriority = 0;
    D_00568DE0 = iReleaseAlarm(&thread);
    if (D_00568DE0 < 0) {
        CreateSema(D_00791A30);
        return -1;
    }
    D_00791A38.w0 = 0;
    D_00791A38.count = 0;
    func_002F8200(D_00568DE0, &D_00791A38);
    EnableDispatchThread(iReleaseWaitThread(), 1);
    return D_00568DE0;
}
