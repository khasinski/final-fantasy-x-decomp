/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B01020)
 * Load base: 0x01B00000, .text: 0x01B01020..0x01B01078 (1 function)
 */
#include "common.h"

extern u8 *g_scene_work;

void effect_screen_fade_gray_start(void *a0, int a1, int a2, float f0, float f1);

void hellbiter_fade_dim_cb(void)
{
    u8 *p = g_scene_work + 0x1A60;

    effect_screen_fade_gray_start(p, 0x1E, 0, 1.0f, 0.5f);
    *(float *)(p + 0x14) = 0.65f;
}
