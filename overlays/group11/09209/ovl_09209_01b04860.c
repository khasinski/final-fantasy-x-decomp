#include "common.h"
#include "vu0.h"

extern u8 *g_scene_work;

void diamond_dust_pillar_rescale_target(void)
{
    u8 *s = g_scene_work;
    u8 *p = s + 912;

    *(float *)(p + 108) = 0.26f;
    *(float *)(p + 104) = 0.26f;
    *(float *)(p + 100) = 0.26f;
    *(float *)(p + 96) = 0.26f;
    MMI_COPY_VEC_A3(s + 1120, s + 2544);
    *(float *)(p + 232) = 140.0f;
    *(float *)(p + 212) -= 15.0f;
}
