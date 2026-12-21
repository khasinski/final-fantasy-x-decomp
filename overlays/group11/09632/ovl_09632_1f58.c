#include "common.h"
#include "ffx/op_timed.h"

#include "../../types/Ovl09632State_1de8.h"

extern Ovl09632State_1de8 *D_01B096A0;
extern int D_01B096A8;

extern void func_01B01DE8(void *arg0, void *arg1);

void func_01B01F58(void)
{
    Ovl09632State_1de8 *s = D_01B096A0;

    D_01B096A8 = op_func_after_ot3d_set(func_01B01DE8, 0, 0, 0);
    s->wE0C = 0x32;
    s->wE10 = 0;
}
