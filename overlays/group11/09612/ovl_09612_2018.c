#include "common.h"
#include "ovl_resident.h"


void effect_set_sg_focus_default(void)
{
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
}
