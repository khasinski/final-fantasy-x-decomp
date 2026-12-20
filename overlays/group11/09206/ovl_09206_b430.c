#include "p9_vm.h"

extern P9Opcode D_01B00FB0[];

s32 func_01B0B430(P9Vm *vm)
{
    P9Word *pc = vm->pc;

    while (vm->state == P9_RUNNING) {
        pc = D_01B00FB0[pc->cmd.opcode](vm, pc);
    }
    vm->pc = pc;

    switch (vm->state) {
    case P9_STOPPED:
        return 1;
    case P9_WAIT_FRAMES:
        if (vm->wait != 0xFFFF) {
            if (--vm->wait == 0) {
                vm->state = P9_RUNNING;
            }
        }
        break;
    case P9_WAIT_CALLBACK:
        vm->onWait(vm);
        break;
    default:
        return 0;
    }

    if (vm->onTick != 0) {
        vm->onTick(vm);
    }

    return 0;
}
