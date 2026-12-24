#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0x5D20];
    u8 sub5D20[0x40];
} Ovl09209State;

extern Ovl09209State *g_scene_work;

extern void effect_target_get_bone_pos(int, int, int, void *);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void diamond_dust_gray_fade_in(void)
{
    effect_screen_fade_gray_start(g_scene_work->sub5D20, 0x1E, 0, 1.0f, 0.5f);
    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
}

void diamond_dust_get_hand_pos(void *a0)
{
    effect_target_get_bone_pos(-1, 0x8A, 0, a0);
}
