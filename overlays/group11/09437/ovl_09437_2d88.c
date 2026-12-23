#include "common.h"

#include "vector_ops.h"
extern u8 *D_01B0A310;

void blitz_ace_ball_trail_track(u8 *a0)
{
    copy_vec(a0 + 0xD0, D_01B0A310 + 0x1C00);
}
