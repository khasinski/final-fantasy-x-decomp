#include "common.h"
#include "ovl_resident.h"

typedef struct {
    int w0;
    int count;
} List9435_09435_1030;

typedef struct {
    u8 pad0[0xD34];
    int wD34;
} Work9435_09435_1030;

extern List9435_09435_1030 D_01B00718;
extern Work9435_09435_1030 *D_01B09248;

extern void *effect_target_get_handle(int);
extern void effect_target_set_weight(int, int);

void func_01B01038(int);

void func_01B01030(void)
{
    func_01B01038(1);
}

void func_01B01038(int a0)
{
    int i;

    for (i = 0; i < D_01B00718.count; i++) {
        effect_target_set_weight(i, a0);
    }
}

void func_01B010A8(void)
{
    Work9435_09435_1030 *w = D_01B09248;

    w->wD34 = op_et_weapon_afterimage(effect_target_get_handle(-1), 0, 0, 0, 0, 0, 0);
}
