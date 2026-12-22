#include "common.h"

#include "../../types/Ovl09474Work.h"

extern int D_01B0A2F0;
extern u8 D_01B0A2F8[];
extern void *D_01B0A33C;
extern Ovl09474Work *D_01B0A480;

extern void MsEffectTerminate(int);
extern int func_01B061B0(void *, void *);

void func_01B01EC0(void)
{
    Ovl09474Work *s0 = D_01B0A480;

    if (func_01B061B0(D_01B0A2F8, D_01B0A33C) == 1 && s0->wEDC == 1) {
        MsEffectTerminate(D_01B0A2F0);
    }
}
