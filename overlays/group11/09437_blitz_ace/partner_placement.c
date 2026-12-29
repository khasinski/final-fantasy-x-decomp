#include "common.h"

#include "shared/math/effect_interpolation.h"
#include "shared/battle/resident_api.h"
#include "shared/blitz_ace_scene.h"

extern void Ch_SetDirF(struct Chr *, float);
extern void effect_target_set_pos(int, void *);

void blitz_ace_ball_clear_mtx(void)
{
    effect_target_set_org_mtx(1, 0);
}

#include "shared/blitz_ace_place_partner.inc.c"
