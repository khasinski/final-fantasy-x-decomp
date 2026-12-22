#include "common.h"

#include "ovl_resident.h"
#include "externs.h"
extern u8 D_01B0C808[];
extern u8 D_01B0C828[];

extern s32 effect_target_get_weapon_handle(s32, s32);
extern void func_01B061A0(s32, s32);
extern void func_01B06228(s32, s32);
extern void func_01B06420(s32);
extern void func_01B067D0(s32, s32);
extern void func_01B06BA8(s32);
extern void effect_motion_seq_end(void *, s32);
extern void func_01B099F8(void);

void func_01B03BA0(void)
{
    s32 v;

    Ch_Dispose(effect_target_get_handle(1));
    Ch_Dispose(effect_target_get_handle(2));
    func_01B06BA8(0x3011);
    func_01B06BA8(0x3013);
    func_01B067D0(0, 0);
    func_01B067D0(-1, 0);
    effect_motion_seq_end(D_01B0C808, 0);
    effect_motion_seq_end(D_01B0C828, 0);
    func_01B06228(0, 1);
    func_01B06228(-1, 1);
    func_01B06650(-1, 0);
    func_01B061A0(-1, 1);
    func_01B06420(1);
    Sg_SetFocus(0, 0);
    Sg_SetFocus(1, 0);
    Sg_Blur(0);
    v = effect_target_get_weapon_handle(0, 1);
    if (v != 0) {
        Ch_SetHideEffect(v, 0);
    }
    func_01B099F8();
}
