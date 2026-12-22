#include "common.h"

#include "ovl_resident.h"
extern int D_01B0A858;
extern int D_01B0A85C;
extern u8 D_01B100E0[];
extern u8 D_01BABFD0[];

extern void func_01B03408(void);
extern void func_01B05570(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void func_01B04E40(void *a0, int a1, int a2);
extern void func_01B05708(void *a0, int a1, int a2);

int func_01B00E60(int a0)
{
    D_01B0A858 = a0;
    func_01B03408();
    func_01B05570();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B100E0);
    func_01B04E40(D_01B100E0, 0, 1000);
    func_01B05708(D_01B100E0, 0, 1000);
    op_oef2_set2(D_01BABFD0);
    func_01B05708(D_01BABFD0, 0, 1000);
    D_01B0A85C = 0;
    return 0;
}
