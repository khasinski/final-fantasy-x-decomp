/* EE Battle-Effect Overlay: group 0x11, file 09635 (unique 0x01B01540)
 * Load base: 0x01B00000, .text: 0x01B01540..0x01B01598 (1 function)
 */
#include "scene_work.h"

void hellbiter_fade_restore_cb(void)
{
    P8Fade *fade = &g_scene_work->fade;

    effect_screen_fade_gray_start(fade, 0.5f, 1.0f, 0x1E, 0);
    fade->start[1] = 0.65f;
}
