#include "effect_targets.h"

/* F3 TU rank 26: per-target forwarding wrappers. */

void effect_target_set_move_flag(int idx, int a1)
{
    MsSetChrMoveFlag(effect_target_get_chr_id(idx), a1);
}

void effect_target_bindeff_on(int idx)
{
    op_et_bindeff(effect_target_get_handle(idx));
}

void effect_target_bindeff_off(int idx)
{
    op_et_bindeff_off_signal(effect_target_get_handle(idx));
}

void effect_target_bindeff_draw_on(int idx)
{
    op_et_bindeff_draw_on(effect_target_get_handle(idx));
}

void effect_target_bindeff_draw_off(int idx)
{
    op_et_bindeff_draw_off(effect_target_get_handle(idx));
}

void effect_target_draw_flags_save(int idx)
{
    op_et_draw_flags_save(effect_target_get_handle(idx));
}

void effect_target_draw_flags_restore(int idx)
{
    op_et_draw_flags_restore(effect_target_get_handle(idx));
}

int effect_target_get_effect_level(int idx)
{
    return Ch_EffectGetEffectLevel(effect_target_get_handle(idx));
}

void effect_target_set_effect_level(int idx, int a1)
{
    Ch_EffectSetEffectLevel(effect_target_get_handle(idx), a1);
}

int effect_target_get_motion_level(int idx)
{
    return MsGetChrMotionLevel(effect_target_get_chr_id(idx));
}

void effect_target_set_motion_level(int idx, int a1)
{
    MsSetChrMotionLevel(effect_target_get_chr_id(idx), a1);
}

void effect_target_set_visible(int idx, int visible)
{
    int chr;

    if (g_targets.mode == 0) {
        chr = effect_target_get_chr_id(idx);
        if (chr < 32) {
            MsSetChrVisible(chr, visible);
            return;
        }
    }
    effect_target_set_hide_effect(idx, visible == 0);
}

void effect_target_set_hide_effect(int idx, int a1)
{
    Ch_SetHideEffect(effect_target_get_handle(idx), a1);
}

void effect_target_set_visible_appear(int idx, int a1)
{
    MsSetChrVisibleAppear(effect_target_get_chr_id(idx), a1);
}
