/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B01020)
 * Load base: 0x01B00000, .text: 0x01B01020..0x01B01078 (1 function)
 */
#include "scene_work.h"

void hellbiter_fade_dim_cb(void)
{
    P8Fade *fade = &g_scene_work->fade;

    effect_screen_fade_gray_start(fade, 1.0f, 0.5f, 0x1E, 0);
    fade->end[1] = 0.65f;
}
