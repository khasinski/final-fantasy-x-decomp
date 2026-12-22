#include "common.h"

#include "ovl_resident.h"
extern s32 D_01B0C6F8;
extern s32 D_01B0C6FC;
extern u8 D_01B11E30[];
extern u8 D_01BCD960[];

extern void func_01B051A0(void);
extern void func_01B06BD8(void *, s32, s32);
extern void func_01B07308(void);
extern void func_01B074A0(void *, s32, s32);
extern void func_01B074B0(void *, s32, s32);
extern void effect_task_pool_init(void);
extern void effect_list_pool_init(void);

s32 func_01B01090(s32 a0)
{
    D_01B0C6F8 = a0;
    func_01B051A0();
    func_01B07308();
    effect_task_pool_init();
    effect_list_pool_init();
    op_vram_clear(0x3400, 0x800);
    op_oef2_set2(D_01B11E30);
    func_01B06BD8(D_01B11E30, 0, 1000);
    func_01B074A0(D_01B11E30, 0, 1000);
    op_oef2_set2(D_01BCD960);
    func_01B074A0(D_01BCD960, 0, 1000);
    op_oef2_set2(D_01BCD960);
    func_01B074B0(D_01BCD960, 4, 0);
    func_01B074B0(D_01BCD960, 5, 1);
    D_01B0C6FC = 0;
    return 0;
}
