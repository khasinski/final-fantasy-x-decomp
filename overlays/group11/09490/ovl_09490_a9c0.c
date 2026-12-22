#include "p9_vm.h"
#include "ovl_resident.h"

extern P9Opcode D_01B00F50[];


s32 func_01B0A9C0(P9Vm *arg0) {
    P9Word *p;

    if (Sg_GetCurExecFrames() == 0) {
        return 0;
    }

    p = arg0->pc;
    while (arg0->state == P9_RUNNING) {
        p = D_01B00F50[p->cmd.opcode](arg0, p);
    }
    arg0->pc = p;

    switch (arg0->state) {
        case P9_STOPPED:
            return 1;
        case P9_WAIT_FRAMES:
            if (arg0->wait != 0xFFFF) {
                arg0->wait--;
                if (arg0->wait == 0) {
                    arg0->state = P9_RUNNING;
                }
            }
            break;
        case P9_WAIT_CALLBACK:
            arg0->onWait(arg0);
            break;
        default:
            return 0;
    }
    if (arg0->onTick != 0) {
        arg0->onTick(arg0);
    }
    return 0;
}
