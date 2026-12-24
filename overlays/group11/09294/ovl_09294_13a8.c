#include "p8_character_path.h"
extern P8CharacterPath g_caster_return_path;

extern void effect_target_get_btl_pos(int, void *);
extern void effect_chr_path_start(P8CharacterPath *, s32, float *, float, float, float, int);

void thwack_return_path_cb(P8CharacterPath *path)
{
    float v[4];
    P8CharacterPath *obj;

    obj = &g_caster_return_path;
    effect_target_get_btl_pos(-1, v);
    effect_chr_path_start(obj, -1, v, 0.25f, 0.5f, 0.75f, 12);
    obj->delay = 19;
    obj->motion.done = 1;
}
