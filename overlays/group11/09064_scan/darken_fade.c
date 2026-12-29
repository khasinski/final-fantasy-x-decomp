#include "blit_packet.h"

extern int g_libra_window_closed;
extern float g_darken_level;
extern ScanBlitPacket g_darken_packet;

#ifdef FFX_EFFECT_JP
#define DARKEN_STEP (1.0f / 30.0f)
#else
#define DARKEN_STEP 0.033333337f
#endif

int scan_darken_fade_step(void)
{
    if (g_libra_window_closed == 0) {
        g_darken_level += DARKEN_STEP;
        if (g_darken_level > 1.0f) {
            g_darken_level = 1.0f;
        }
    } else {
        g_darken_level -= DARKEN_STEP;
        if (g_darken_level < 0.0f) {
            g_darken_level = 0.0f;
        }
    }
    scan_dma_draw_tint_rect(&g_darken_packet, 0, 0, 0, (u32)(g_darken_level * 64.0f), -1.0f, -1.0f, 1.0f, 1.0f);
    if (g_darken_level == 0.0f) {
        return 0;
    }
    return 1;
}
