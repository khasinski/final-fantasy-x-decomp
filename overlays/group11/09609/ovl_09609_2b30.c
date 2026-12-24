#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/oef2.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"

typedef struct {
    s32 tex_idx;
    float u;
    float v;
} SymTex;

extern SymTex g_reel_symbol_texs[];
extern Oef2Hdr g_tex_se_oef2_data;


void reels_slot_draw_symbol(s32 sym, s32 x, s32 y16, s32 w, s32 h, s32 rgb, s32 alpha) {
    DmaChannel *ch;
    Qword *p;
    SymTex *t;
    u64 *tex;
    float u0, v0, u1, v1;
    s32 x0, x1, y0, y1;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    t = &g_reel_symbol_texs[sym];
    u0 = t->u;
    v0 = t->v;
    u1 = u0 + 0.5f;
    v1 = v0 + 0.48f;

    x0 = (x << 4) + 0x6FF8;
    x1 = ((x + w) << 4) + 0x6FF8;
    y0 = y16 + 0x72F8;
    y1 = y16 + ((h + 0x730) << 4) - 8;

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000010;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = 0x0000008000000044ULL;
    p->ul64[1] = 0x42ULL;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0xD02E400000008001ULL;
    p->ul64[1] = 0x0005125125125126ULL;
    p++;

    tex = (u64 *)op_oef2_a_get(&g_tex_se_oef2_data, OEF2_TABLE_TEXTURES, t->tex_idx);
    p->ul64[0] = *tex;
    p++;

    p->f32[0] = u0;
    p->f32[1] = v0;
    p->f32[2] = 1.0f;
    p++;

    p->ui32[0] = rgb;
    p->ui32[1] = rgb;
    p->ui32[2] = rgb;
    p->ui32[3] = alpha;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->f32[0] = u1;
    p->f32[1] = v0;
    p->f32[2] = 1.0f;
    p++;

    p->ui32[0] = rgb;
    p->ui32[1] = rgb;
    p->ui32[2] = rgb;
    p->ui32[3] = alpha;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y0;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->f32[0] = u0;
    p->f32[1] = v1;
    p->f32[2] = 1.0f;
    p++;

    p->ui32[0] = rgb;
    p->ui32[1] = rgb;
    p->ui32[2] = rgb;
    p->ui32[3] = alpha;
    p++;

    p->ui32[0] = x0;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;
    p++;

    p->f32[0] = u1;
    p->f32[1] = v1;
    p->f32[2] = 1.0f;
    p++;

    p->ui32[0] = rgb;
    p->ui32[1] = rgb;
    p->ui32[2] = rgb;
    p->ui32[3] = alpha;
    p++;

    p->ui32[0] = x1;
    p->ui32[1] = y1;
    p->ui32[2] = 0;
    p->ui32[3] = 0;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);
}
