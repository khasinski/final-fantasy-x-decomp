#include "common.h"
#include "externs.h"

typedef struct {
    u8 pad[320];
} Entry0630_09064_01b0beb8;

extern Entry0630_09064_01b0beb8 g_blur_packets[];

void scan_draw_blur_16tap(float f12)
{
    int i;
    float d;

    effect_debug_screen_locate(32, 27);
    d = 2.0f;
    for (i = 0; i < 4; i++) {
        float fk = (float)(i + 1);
        float dx = fk * 0.009615385f;
        float dy;

        scan_dma_blend_fb_offset(&g_blur_packets[i * 4 + 0], f12 / d, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f - dx, 1.0f, 1.0f - dx);
        d += 1.0f;
        scan_dma_blend_fb_offset(&g_blur_packets[i * 4 + 1], f12 / d, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, dx + -1.0f, 1.0f, dx + 1.0f);
        d += 1.0f;
        scan_dma_blend_fb_offset(&g_blur_packets[i * 4 + 2], f12 / d++, -1.0f, -1.0f, 1.0f, 1.0f, (dy = fk * (1.0f / 128.0f)) + -1.0f, -1.0f, dy + 1.0f, 1.0f);
        scan_dma_blend_fb_offset(&g_blur_packets[i * 4 + 3], f12 / d, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f - dy, -1.0f, 1.0f - dy, 1.0f);
        d += 1.0f;
    }
}
