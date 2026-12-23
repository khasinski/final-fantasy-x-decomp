#include "color_track.h"
#include "common.h"
#include "ovl_resident.h"

typedef struct {
    u8 pad00[0xCE0];
    ColorTrack ce0;
    u8 padD80[0xC0];
    u8 fE40[0x10];
} Ovl09644Work_1578;

extern Ovl09644Work_1578 *D_01B08A90;

extern void effect_color_flash_start(void *, int);
extern void effect_screen_fade_gray_start(void *, int, int, float, float);

void yojimbo_summon_short_fade_flash_in(void)
{
    Ovl09644Work_1578 *w = D_01B08A90;
    ColorTrack *s0;

    Sg_SetFocus(0, 0x10000);
    Sg_SetFocus(1, 0x20000);
    effect_screen_fade_gray_start(w->fE40, 1, 0, 1.0f, 0.3f);
    s0 = &w->ce0;
    s0->start[3] = 0x80;
    s0->start[2] = 0xFF;
    s0->start[1] = 0xFF;
    s0->start[0] = 0xFF;
    s0->end[0] = 0xFF;
    s0->end[1] = 0xFF;
    s0->end[2] = 0xFF;
    s0->end[3] = 0;
    s0->delay = 0;
    s0->blend = 0x44;
    s0->fix = 0;
    effect_color_flash_start(s0, 0x14);
}
