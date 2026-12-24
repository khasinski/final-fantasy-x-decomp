/* 09320 fade task (572 B, 09320 @ 0x01B00C18). */

#include "p8_types.h"

typedef struct {
    int delay;
    int timer;
    int state;
} FadeState_09320;

extern FadeState_09320 g_strip_fade;
extern int g_finish_allowed;

extern void effect_draw_jittered_screen_strips(int, int, int, int, u8, u8, u8, u8);

static inline int lerp_chan(int a, int b, int t, int d)
{
    return ((t * a + (d - t) * b) / d) & 0xFF;
}

void sonic_tail_strip_fade_task(P8Task *task)
{
    int r, g, b, a;

    if (g_strip_fade.delay > 0) {
        g_strip_fade.delay--;
        return;
    }

    r = 0x80;
    g = 0x80;
    b = 0x80;
    a = 0;

    switch (g_strip_fade.state) {
    case 0:
        g_strip_fade.timer--;
        r = lerp_chan(0x80, 0x80, g_strip_fade.timer, 0x18);
        g = lerp_chan(0x80, 0x40, g_strip_fade.timer, 0x18);
        b = lerp_chan(0x80, 0x80, g_strip_fade.timer, 0x18);
        a = lerp_chan(0x00, 0x40, g_strip_fade.timer, 0x18);
        if (g_strip_fade.timer <= 0) {
            g_strip_fade.state = 1;
            g_strip_fade.timer = 0x20;
        }
        break;
    case 1:
        g_strip_fade.timer--;
        r = lerp_chan(0x80, 0x50, g_strip_fade.timer, 0x20);
        g = lerp_chan(0x40, 0x46, g_strip_fade.timer, 0x20);
        b = lerp_chan(0x80, 0x80, g_strip_fade.timer, 0x20);
        a = 0x40;
        if (g_strip_fade.timer <= 0) {
            g_strip_fade.timer = 0x20;
            g_strip_fade.state = 2;
        }
        break;
    case 2:
        g_strip_fade.timer--;
        r = lerp_chan(0x50, 0x80, g_strip_fade.timer, 0x20);
        g = lerp_chan(0x46, 0x80, g_strip_fade.timer, 0x20);
        b = lerp_chan(0x80, 0x80, g_strip_fade.timer, 0x20);
        a = lerp_chan(0x40, 0x00, g_strip_fade.timer, 0x20);
        if (g_strip_fade.timer <= 0) {
            g_strip_fade.state = 3;
        }
        break;
    default:
        g_finish_allowed = 1;
        break;
    }

    if (g_finish_allowed == 0) {
        effect_draw_jittered_screen_strips(0xC, 2, 0x80, 0x40, r, g, b, a);
    }
}
