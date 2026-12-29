#include "common.h"

#include "shared/battle/resident_api.h"
extern void *effect_target_get_handle(int);

void yojimbo_summon_load_gate_tex(void)
{
    void *chr = effect_target_get_handle(2);

    Ch_TextureSetImageBase(chr, -1, 0x3540);
    Ch_TextureSetClutBase(chr, -1, 0x3BD0);
    Ch_TextureLoadImage(chr, -1);
    Ch_TextureLoadClut(chr, -1);
}
