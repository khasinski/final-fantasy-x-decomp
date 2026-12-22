#include "common.h"
#include "ovl_resident.h"

extern void *effect_target_get_handle(int);
extern void func_01B04FF0(int);

void func_01B01768(void)
{
    Ch_Dispose(effect_target_get_handle(1));
    Ch_Dispose(effect_target_get_handle(2));
    Ch_Dispose(effect_target_get_handle(3));
    Ch_Dispose(effect_target_get_handle(4));
    func_01B04FF0(0x3019);
    func_01B04FF0(0x301F);
}
