#include "p9_vm.h"
#include "p9_camera.h"

P9Camera *func_01B09BE8(int id);
void func_01B0A070(P9Camera *slot, int samples1, int samples0, float amplitude1, float amplitude0);
void func_01B0A090(P9Camera *slot);
void Sg_SetFocus(u32 a, u32 b);
void func_01B060B8(s32 a);

P9Word *func_01B0B110(P9Vm *vm, P9Word *pc)
{
    float a = (float)(pc[1].fixed) * (1.0f / 4096.0f);
    float b = (float)(pc[2].fixed) * (1.0f / 4096.0f);
    P9Camera *s = func_01B09BE8(pc->cmd.arg);
    func_01B0A070(s, pc[3].half[0], pc[3].half[1], a, b);
    return pc + 4;
}

P9Word *func_01B0B188(P9Vm *vm, P9Word *pc)
{
    func_01B0A090(func_01B09BE8(pc->cmd.arg));
    return pc + 1;
}

P9Word *func_01B0B1C0(P9Vm *vm, P9Word *pc)
{
    Sg_SetFocus(pc->cmd.arg, pc[1].value);
    return pc + 2;
}

P9Word *func_01B0B1F0(P9Vm *vm, P9Word *pc)
{
    func_01B060B8(pc->signedHalf[1]);
    return pc + 1;
}
