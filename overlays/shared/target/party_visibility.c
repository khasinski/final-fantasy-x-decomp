#include "effect_targets.h"

/* F3 TU rank 16: target visibility / draw helpers. */

void effect_set_other_allies_visible(int visible)
{
    u8 *list;
    int n;
    int i;
    int self;

    if (effect_target_is_party(-1) == 1) {
        MsSetChrVisible(1, visible);
        return;
    }
    list = MsGetBattleList(11, &n);
    self = effect_target_get_chr_id(-1);
    for (i = 0; i < n; i++) {
        if (list[i] != self) {
            MsSetChrVisible(list[i], visible);
        }
    }
}

void effect_set_opponents_visible(int visible)
{
    u8 *list;
    int n;
    int i;

    if (effect_target_is_party(-1) == 0) {
        effect_set_party_visible(visible);
        return;
    }
    list = MsGetBattleList(11, &n);
    for (i = 0; i < n; i++) {
        MsSetChrVisible(list[i], visible);
    }
}

void effect_hide_opponents_if_allowed(void)
{
    int v = MsGetBattleScene();
    int *p;

    for (p = g_keep_opponents_visible_scenes; *p != -1; p++) {
        if (*p == v) {
            return;
        }
    }
    effect_set_opponents_visible(0);
}

void effect_set_party_visible(int visible)
{
    u8 *list;
    int n;
    int i;

    list = MsGetBattleList(9, &n);
    for (i = 0; i < n; i++) {
        MsSetChrVisible(list[i], visible);
    }
}

int effect_target_set_model_hide(int idx, int model, int hide)
{
    return Ch_ModelSetHide(effect_target_get_handle(idx), model, hide);
}

void effect_target_set_shadow(int idx, int entry)
{
    MsSetChrShadow(effect_target_get_chr_id(idx), entry);
}

void effect_target_set_draw_en_effect(int idx, int enable)
{
    void *h = effect_target_get_handle(idx);

    Ch_DrawEnEffect(h, enable);
    if (enable == 0) {
        op_et_draw_flags_restore(h);
    } else {
        op_et_draw_flags_save(h);
    }
}

int effect_target_set_calc_norm(int idx, int enable)
{
    return Ch_SetCalcNorm(effect_target_get_handle(idx), enable);
}

void effect_target_play_foot_se(int idx, int on)
{
    MsChrSEfoot(effect_target_get_chr_id(idx), on);
}

void effect_target_set_weight(int idx, int dir)
{
    MsSetBtlChrWeight(effect_target_get_chr_id(idx), dir);
}
