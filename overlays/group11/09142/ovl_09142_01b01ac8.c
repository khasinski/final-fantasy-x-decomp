#include "common.h"
#include "ovl_resident.h"

extern void *D_01B00658;
extern float D_01B00BA0;
extern void death_mdc_delhide_init(void);

int death_fade_init(void)
{
    death_mdc_delhide_init();
    D_01B00BA0 = 1.0f;
    Ch_DrawSetSituation(D_01B00658, 1);
    return 1;
}
