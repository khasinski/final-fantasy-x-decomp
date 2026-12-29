#include "shared/battle/resident_api.h"
#include "shared/yojimbo_scene.h"

extern void *effect_target_get_handle(int);
extern void vec3_add_rotated_offset(void *, void *, void *);

void yojimbo_summon_load_gate_tex(void)
{
    void *gate = effect_target_get_handle(2);

    Ch_TextureSetImageBase(gate, -1, 0x3540);
    Ch_TextureSetClutBase(gate, -1, 0x3BD0);
    Ch_TextureLoadImage(gate, -1);
    Ch_TextureLoadClut(gate, -1);
}

#include "shared/yojimbo_caster_offset.inc.c"
