/* EE Battle-Effect Overlay: group 0x11, file 09440 (0x01B03450..0x01B034CC)
 * .text: 1 function (124 bytes)
 */
#include "common.h"
#include "paths.h"

extern int g_limit_mode;

void banishing_blade_three_paths_start(void);
void banishing_blade_four_paths_start(void);

void banishing_blade_paths_dispatch(void)
{
    EffectWork *w = g_scene_work;

    if (g_limit_mode == 0) {
        banishing_blade_three_paths_start();
        return;
    }
    banishing_blade_four_paths_start();
    effect_screen_fade_gray_start(&w->tracks[2], 0.6f, 1.0f, 0x1E, 0x6E);
    w->tracks[2].start[0] = 0.7f;
}
