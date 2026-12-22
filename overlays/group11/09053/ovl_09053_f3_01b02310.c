#include "p7_overlay.h"

/* F3 TU rank 26: per-target forwarding wrappers. */

void func_01B02310(int idx, int a1)
{
    MsSetChrMoveFlag(effect_target_get_chr_id(idx), a1);
}

void func_01B02340(int idx)
{
    op_et_bindeff(effect_target_get_handle(idx));
}

void func_01B02360(int idx)
{
    op_et_bindeff_off_signal(effect_target_get_handle(idx));
}

void func_01B02380(int idx)
{
    op_et_bindeff_draw_on(effect_target_get_handle(idx));
}

void func_01B023A0(int idx)
{
    op_et_bindeff_draw_off(effect_target_get_handle(idx));
}

void func_01B023C0(int idx)
{
    op_et_draw_flags_save(effect_target_get_handle(idx));
}

void func_01B023E0(int idx)
{
    op_et_draw_flags_restore(effect_target_get_handle(idx));
}

int func_01B02400(int idx)
{
    return Ch_EffectGetEffectLevel(effect_target_get_handle(idx));
}

void func_01B02428(int idx, int a1)
{
    Ch_EffectSetEffectLevel(effect_target_get_handle(idx), a1);
}

int func_01B02458(int idx)
{
    return MsGetChrMotionLevel(effect_target_get_chr_id(idx));
}

void func_01B02480(int idx, int a1)
{
    MsSetChrMotionLevel(effect_target_get_chr_id(idx), a1);
}

void func_01B024B0(int idx, int visible)
{
    int chr;

    if (D_01B005A0.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsSetChrVisible(chr, visible);
            return;
        }
    }
    func_01B02520(idx, visible == 0);
}

void func_01B02520(int idx, int a1)
{
    Ch_SetHideEffect(effect_target_get_handle(idx), a1);
}

void func_01B02550(int idx, int a1)
{
    MsSetChrVisibleAppear(effect_target_get_chr_id(idx), a1);
}
