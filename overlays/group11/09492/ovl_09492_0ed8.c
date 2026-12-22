#include "scene.h"
#include "ovl_resident.h"

extern void *effect_target_get_handle(int);
extern void effect_target_set_weight(int, int);

void func_01B00EE0(int);

void func_01B00ED8(void)
{
    func_01B00EE0(1);
}

void func_01B00EE0(int a0)
{
    int i;

    for (i = 0; i < D_01B00678.count; i++) {
        effect_target_set_weight(i, a0);
    }
}

void func_01B00F50(void)
{
    TargetScene *w = D_01B09098;

    w->character = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
