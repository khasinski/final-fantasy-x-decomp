#include "common.h"

extern int g_libra_window_closed;
extern float g_darken_level;
extern u8 g_darken_packet[];
extern void scan_dma_draw_tint_rect(void *, int, int, int, u32, float, float, float, float);

int scan_darken_fade_step(void)
{
    if (g_libra_window_closed == 0) {
        g_darken_level += 0.033333337f;
        if (g_darken_level > 1.0f) {
            g_darken_level = 1.0f;
        }
    } else {
        g_darken_level -= 0.033333337f;
        if (g_darken_level < 0.0f) {
            g_darken_level = 0.0f;
        }
    }
    scan_dma_draw_tint_rect(g_darken_packet, 0, 0, 0, (u32)(g_darken_level * 64.0f), -1.0f, -1.0f, 1.0f, 1.0f);
    if (g_darken_level == 0.0f) {
        return 0;
    }
    return 1;
}
