#include "shared/battle/effect_types.h"

extern void effect_target_get_bone_pos(int, int, void *, void *);

void wakizashi_track_sword_bone(P8PObj *glint)
{
    float v[4];

    v[0] = -30.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    effect_target_get_bone_pos(-1, 0xE2, v, glint->trans.f);
}
