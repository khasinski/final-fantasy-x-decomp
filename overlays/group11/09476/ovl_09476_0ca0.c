#include "common.h"

#include "../../types/Ovl09476Work.h"
#include "externs.h"

extern int D_01B08798;
extern Ovl09476Work *D_01B08868;

extern void MsEffectTerminate(int);
extern int func_01B04870(void *, void *);

void ovl_09476_0ca0(void)
{
    Ovl09476Work *s0 = D_01B08868;

    if (func_01B04870(D_01B087A0, D_01B087E4) == 1 && s0->w3388 == 1) {
        MsEffectTerminate(D_01B08798);
    }
}
