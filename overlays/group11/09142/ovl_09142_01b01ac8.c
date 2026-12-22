#include "common.h"
#include "ovl_resident.h"

extern void *D_01B00658;
extern float D_01B00BA0;
extern void func_01B01658(void);

int func_01B01AC8(void)
{
    func_01B01658();
    D_01B00BA0 = 1.0f;
    Ch_DrawSetSituation(D_01B00658, 1);
    return 1;
}
