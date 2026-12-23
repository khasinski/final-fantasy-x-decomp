#include "ovl_resident.h"
#include "common.h"

#include "../../types/Ovl09474Work_31e8.h"

extern Ovl09474Work_31e8 *D_01B0A480;

extern void *effect_target_get_handle(int);
extern void vec3_add_rotated_offset(void *, void *, void *);

void yojimbo_summon_load_gate_tex(void)
{
    void *s0 = effect_target_get_handle(2);

    Ch_TextureSetImageBase(s0, -1, 0x3540);
    Ch_TextureSetClutBase(s0, -1, 0x3BD0);
    Ch_TextureLoadImage(s0, -1);
    Ch_TextureLoadClut(s0, -1);
}

#define SHARED_FN yojimbo_summon_offset_yojimbo
#define SHARED_S1 D_01B0A480
#define SHARED_S2 vec3_add_rotated_offset
#include "shared/func_01B03248_09474.inc.c"
#undef SHARED_FN
#undef SHARED_S1
#undef SHARED_S2
