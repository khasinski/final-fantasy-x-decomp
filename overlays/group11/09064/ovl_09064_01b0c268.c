#include "common.h"

#include "ovl_resident.h"
typedef struct Elem0630 {
    u8 pad[0x140];
} Elem0630;

extern u8 D_01B05630[];
extern float D_01B00410[4][4];
extern u8 D_01B00630[];

extern void scan_dma_capture_fb_half(void *a0);
extern void scan_dma_blend_half_to_fb(void *a0, float f12, float f13, float f14, float f15, float f16);

void scan_draw_layered_blur(s32 stop_idx, float alpha)
{
    s32 i;
    float div = 2.0f;

    scan_dma_capture_fb_half(D_01B05630);
    for (i = 0; i < 8; i++) {
        float scale = (float)(i / 4 + 1);
        scan_dma_blend_half_to_fb(
            D_01B00630 + i * 0x140,
            alpha / div,
            D_01B00410[i % 4][0] * 4.0f * scale + (-1.0f),
            D_01B00410[i % 4][1] * 4.0f * scale + (-1.0f),
            D_01B00410[i % 4][2] * 4.0f * scale + 1.0f,
            D_01B00410[i % 4][3] * 4.0f * scale + 1.0f
        );
        div += 1.0f;
        if (i == stop_idx) {
            Ch_DrawMainSituation(1);
            op_zbuf_fill(0);
            scan_dma_capture_fb_half(D_01B05630);
        }
    }
}
