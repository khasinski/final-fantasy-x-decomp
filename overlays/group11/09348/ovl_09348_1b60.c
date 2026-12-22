#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern void *D_01B0A9B8;
extern s32 D_01B0A9BC;

extern void func_01B035D0(void);
extern void func_01B05738(void);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);
extern void func_01B05008(void *, s32, s32);
extern void func_01B058D0(void *, s32, s32);
extern void func_01B058E0(void *, s32, s32);

s32 func_01B01B60(void *a0) {
    D_01B0A9B8 = a0;
    func_01B035D0();
    func_01B05738();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B10130);
    func_01B05008(D_01B10130, 0, 1000);
    func_01B058D0(D_01B10130, 0, 1000);
    op_oef2_set2(D_01C00590);
    func_01B058D0(D_01C00590, 0, 1000);
    op_oef2_set2(D_01C00590);
    func_01B058E0(D_01C00590, 0, 0);
    func_01B058E0(D_01C00590, 1, 1);
    D_01B0A9BC = 0;
    return 0;
}
