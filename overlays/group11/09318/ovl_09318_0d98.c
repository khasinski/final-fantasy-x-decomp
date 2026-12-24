#include "p8_types.h"
/* 09318 context callback (96 B). */

extern void effect_target_get_bone_pos(int, int, float *, float *);

void stone_gaze_attach_bone14_cb(P8PObj *ctx)
{
    float v[4];

    v[0] = 300.0f;
    v[1] = 400.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    effect_target_get_bone_pos(-1, 14, v, ctx->trans.f);
    ctx->on_tick = 0;
}
