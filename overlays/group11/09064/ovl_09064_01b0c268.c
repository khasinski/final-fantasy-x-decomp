#include "common.h"

#include "ovl_resident.h"
typedef struct Elem0630 {
    u8 pad[0x140];
} Elem0630;

extern u8 g_fb_capture_packet[];
extern float g_blur_offset_rects[4][4];
extern u8 g_blur_packets[];

extern void scan_dma_capture_fb_half(void *a0);
extern void scan_dma_blend_half_to_fb(void *a0, float f12, float f13, float f14, float f15, float f16);

void scan_draw_layered_blur(s32 stop_idx, float alpha)
{
    s32 i;
    float div = 2.0f;

    scan_dma_capture_fb_half(g_fb_capture_packet);
    for (i = 0; i < 8; i++) {
        float scale = (float)(i / 4 + 1);
        scan_dma_blend_half_to_fb(
            g_blur_packets + i * 0x140,
            alpha / div,
            g_blur_offset_rects[i % 4][0] * 4.0f * scale + (-1.0f),
            g_blur_offset_rects[i % 4][1] * 4.0f * scale + (-1.0f),
            g_blur_offset_rects[i % 4][2] * 4.0f * scale + 1.0f,
            g_blur_offset_rects[i % 4][3] * 4.0f * scale + 1.0f
        );
        div += 1.0f;
        if (i == stop_idx) {
            Ch_DrawMainSituation(1);
            op_zbuf_fill(0);
            scan_dma_capture_fb_half(g_fb_capture_packet);
        }
    }
}
