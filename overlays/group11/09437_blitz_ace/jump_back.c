#include "common.h"

#include "shared/math/vector_ops.h"
#include "shared/blitz_ace_scene.h"

extern void op_et_sword_attribute_origin_off(P8Vec *);

void blitz_ace_jump_back_pos(void)
{
    BlitzAceWork *w = g_scene_work;
    copy_vec(&w->casterPosition, &w->origin);
    w->casterPosition.v.y -= 40.0f;
    op_et_sword_attribute_origin_off(&w->casterPosition);
}

int blitz_ace_has_no_partner(void)
{
    return g_scene_work->partnerModel == -1;
}
