#include "common.h"

typedef struct {
    u8 pad00[0x104];
    u32 w104;
} Obj1940;

extern void effect_target_get_bone_pos(s32, s32, s32, void *);
extern void effect_vibrate_stream_play(void *, s32, s32);

extern u8 D_01B0D3E0;

void ovl_09461_1928(u8 *a0)
{
    effect_target_get_bone_pos(-1, 11, 0, a0 + 0xD0);
}

void ovl_09461_1940(Obj1940 *s0)
{
    effect_vibrate_stream_play(&D_01B0D3E0, 2, 0);
    s0->w104 = 0;
}
