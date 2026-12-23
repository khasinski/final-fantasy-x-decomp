#include "common.h"
#include "ovl_resident.h"

extern void *D_01B00658;
extern int D_01B00BA4;
extern void func_01B01898(void);

int death_fade_close(void)
{
    Ch_DrawSetSituation(D_01B00658, 0);
    func_01B01898();
    D_01B00BA4 = 1;
    return 1;
}
