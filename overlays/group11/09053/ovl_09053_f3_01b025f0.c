#include "p7_overlay.h"

/* F3 TU rank 16: target visibility / draw helpers. */

void func_01B025F0(int visible)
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

void func_01B026A8(int visible)
{
    u8 *list;
    int n;
    int i;

    if (effect_target_is_party(-1) == 0) {
        func_01B02798(visible);
        return;
    }
    list = MsGetBattleList(11, &n);
    for (i = 0; i < n; i++) {
        MsSetChrVisible(list[i], visible);
    }
}

void func_01B02738(void)
{
    int v = MsGetBattleScene();
    int *p;

    for (p = D_01B00598; *p != -1; p++) {
        if (*p == v) {
            return;
        }
    }
    func_01B026A8(0);
}

void func_01B02798(int visible)
{
    u8 *list;
    int n;
    int i;

    list = MsGetBattleList(9, &n);
    for (i = 0; i < n; i++) {
        MsSetChrVisible(list[i], visible);
    }
}

int func_01B02810(int idx, int a1, int a2)
{
    return Ch_ModelSetHide(effect_target_get_handle(idx), a1, a2);
}

void func_01B02850(int idx, int a1)
{
    MsSetChrShadow(effect_target_get_chr_id(idx), a1);
}

void func_01B02880(int idx, int a1)
{
    void *h = effect_target_get_handle(idx);

    Ch_DrawEnEffect(h, a1);
    if (a1 == 0) {
        op_et_draw_flags_restore(h);
    } else {
        op_et_draw_flags_save(h);
    }
}

int func_01B028D8(int idx, int a1)
{
    return Ch_SetCalcNorm(effect_target_get_handle(idx), a1);
}

void func_01B02908(int idx, int a1)
{
    MsChrSEfoot(effect_target_get_chr_id(idx), a1);
}

void func_01B02938(int idx, int a1)
{
    MsSetBtlChrWeight(effect_target_get_chr_id(idx), a1);
}
