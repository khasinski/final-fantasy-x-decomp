#include "common.h"

#include "ovl_resident.h"
extern void *effect_target_get_handle(int);

void ovl_09644_1838(void)
{
    void *s0 = effect_target_get_handle(2);

    Ch_TextureSetImageBase(s0, -1, 0x3540);
    Ch_TextureSetClutBase(s0, -1, 0x3BD0);
    Ch_TextureLoadImage(s0, -1);
    Ch_TextureLoadClut(s0, -1);
}
