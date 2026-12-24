#include "common.h"
#include "ffx/dma_channel.h"

#include "ffx/gs_image.h"
#include "ovl_resident.h"
#include "externs.h"
#include "reels_slot.h"


extern void reels_slot_draw_reel_shade(s32, s32);

void reels_slot_draw_reel(Reel *r, s32 x, s32 y) {
    DmaChannel *ch;
    Qword *p;
    s32 x0, x1, y0, y1;
    s32 idx, draw_y, i;
    ReelStrip *strip;
    u8 *symbols;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    x0 = x;
    x1 = x + 0x37;
    y0 = y;
    y1 = y + 0x69;
    if (x0 > 0x200) {
        x0 = 0;
        x1 = 0x200;
    } else {
        if (x0 < 0) x0 = 0;
        if (x1 > 0x200) x1 = 0x200;
    }

    if (y0 > 0x1A0) {
        y0 = 0;
        y1 = 0x1A0;
    } else {
        if (y0 < 0) y0 = 0;
        if (y1 > 0x1A0) y1 = 0x1A0;
    }

    p->ul128 = 0;
    p->ui32[0] = 0x70000002;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = (u64)x0 | ((u64)x1 << 16) | ((u64)y0 << 32) | ((u64)y1 << 48);
    p->ul64[1] = 0x40ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    idx = r->pos >> 16;
    draw_y = (y << 4) - (((r->pos & 0xFFFF) * 0x23) >> 12);
    strip = r->strip;
    symbols = strip->symbols;

    r->pulse_phase++;
    if (r->pulse_phase > 3) {
        r->pulse_phase = -3;
    }

    for (i = 0; i < 4; i++) {
        s32 sym = symbols[idx];
        s32 rgb;
        if (sym == 10) {
            s32 d = 3;
            rgb = r->pulse_phase;
            if (rgb < 0) rgb = -rgb;
            rgb = (rgb * 0x80 + (d - rgb) * 0xF0) / d;
        } else {
            rgb = 0x80;
        }
        reels_slot_draw_symbol(sym, x, draw_y, 0x37, 0x23, rgb, 0x80);
        idx++;
        if (idx >= strip->count) {
            idx = 0;
        }
        draw_y += 0x230;
    }

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = (Qword *)0x70000000;
    p->ul128 = 0;
    p->ui32[0] = 0x70000002;
    p++;

    p->ul128 = 0;
    p->ul64[0] = 0x1000000000008001ULL;
    p->ul64[1] = 0xEULL;
    p++;

    p->ul64[0] = g_GsEnvInitPacket[10];
    p->ul64[1] = 0x40ULL;

    sceDmaSend(ch, (void *)0xF0000000U);
    sceGsSyncPath(0, 0);

    reels_slot_draw_reel_shade(x, y);
}
