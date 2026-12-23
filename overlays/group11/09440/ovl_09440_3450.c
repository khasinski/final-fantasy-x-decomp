/* EE Battle-Effect Overlay: group 0x11, file 09440 (0x01B03450..0x01B034CC)
 * .text: 1 function (124 bytes)
 */
#include "common.h"
#include "paths.h"

extern int D_01B0A2D8;

void banishing_blade_three_paths_start(void);
void banishing_blade_four_paths_start(void);

void banishing_blade_paths_dispatch(void)
{
    EffectWork *w = D_01B0A2C0;

    if (D_01B0A2D8 == 0) {
        banishing_blade_three_paths_start();
        return;
    }
    banishing_blade_four_paths_start();
    effect_screen_fade_gray_start(&w->tracks[2], 0.6f, 1.0f, 0x1E, 0x6E);
    w->tracks[2].value = 0.7f;
}
