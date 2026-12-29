#include "common.h"

#include "shared/battle/resident_api.h"
#include "blit_packet.h"

extern ScanBlitPacket g_fb_capture_packet;
extern float g_blur_offset_rects[4][4];

void scan_draw_layered_blur(s32 stop_idx, float alpha)
{
    s32 i;
    float div = 2.0f;

    scan_dma_capture_fb_half(&g_fb_capture_packet);
    for (i = 0; i < 8; i++) {
        float scale = (float)(i / 4 + 1);
        scan_dma_blend_half_to_fb(
            &g_blur_packets[i],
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
            scan_dma_capture_fb_half(&g_fb_capture_packet);
        }
    }
}
