#include "common.h"

#include "ovl_resident.h"
#include "externs.h"

extern void func_0029A860(void);
extern s32 func_01B064C8(void *, void *);

void func_01B01D00(void)
{
    u8 *s0 = D_01B0A5F0;
    s32 r;

    if (Sg_GetPause() == 0) {
        r = func_01B064C8(D_01B0A508, D_01B0A54C);
    } else {
        r = 0;
    }
    if (r == 1 && *(s32 *)(s0 + 0x1F30) == 1) {
        Ch_SetHideEffect(func_01B03948(-1, 0), 0);
        func_0029A860();
        MsEffectTerminate(D_01B0A500);
    }
}
