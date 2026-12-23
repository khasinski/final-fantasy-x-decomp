#include "ovl_resident.h"
#include "externs.h"
/* Scale the effect direction and translate it to the target position. */

void swallow_eval_pull_pos(float *p, float scale)
{
    sceVu0ScaleVector(p, D_01D01520, scale);
    p[0] += D_01D01530[0];
    p[1] += D_01D01530[1] + D_01D01510;
    p[2] += D_01D01530[2];
}
