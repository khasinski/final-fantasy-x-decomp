#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 D_01B090E8[];
extern u8 D_01B09108[];

extern void *effect_target_get_handle(int);
extern void func_01B02F98(int);
extern void func_01B03348(int, int);
extern void func_01B03720(int);
extern void effect_motion_seq_end(void *, int);
extern void func_01B06570(void);

void func_01B013C8(void)
{
    int p;

    Ch_Dispose(effect_target_get_handle(1));
    func_01B03720(0x3013);
    func_01B03348(0, 0);
    func_01B03348(-1, 0);
    effect_motion_seq_end(D_01B090E8, 0);
    effect_motion_seq_end(D_01B09108, 0);
    func_01B02DA0(0, 1);
    func_01B02DA0(-1, 1);
    func_01B031C8(-1, 0);
    func_01B02D18(-1, 1);
    func_01B02F98(1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    Sg_Blur(0);
    p = effect_target_get_weapon_handle(0, 1);
    if (p != 0) {
        Ch_SetHideEffect(p, 0);
    }
    func_01B06570();
}

int func_01B014A0(void)
{
    func_01B013C8();
    return 0;
}
