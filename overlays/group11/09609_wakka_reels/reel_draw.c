#include "common.h"

#include "shared/draw/packet/packet_state.h"
#include "slot_types.h"
#include "shared/draw/packet/gs_packet.h"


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

    p = GS_PACKET;
    x0 = x;
    x1 = x + REEL_WIDTH;
    y0 = y;
    y1 = y + REEL_HEIGHT;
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

    /* GS_PACKET_BEGIN(p, 1), but p is set above, before the clipping. */
    p->q = 0;
    p->w[0] = 0x70000002;
    p++;
    p->q = 0;
    p->d[0] = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    p->d[1] = 0xE; /* address and data */
    p++;
    GS_PACKET_ADD(p, SCE_GS_SET_SCISSOR(x0, x1, y0, y1), GS_REG_SCISSOR_1);
    GS_PACKET_SEND(ch);

    idx = r->pos >> 16;
    draw_y = (y << 4) - (((r->pos & 0xFFFF) * REEL_SYMBOL_HEIGHT) >> 12);
    strip = r->strip;
    symbols = strip->symbols;

    r->pulse_phase++;
    if (r->pulse_phase > 3) {
        r->pulse_phase = -3;
    }

    for (i = 0; i < 4; i++) {
        s32 sym = symbols[idx];
        s32 gray;
        if (sym == 10) {
            s32 d = 3;
            gray = r->pulse_phase;
            if (gray < 0) gray = -gray;
            gray = (gray * 0x80 + (d - gray) * 0xF0) / d;
        } else {
            gray = 0x80;
        }
        reels_slot_draw_symbol(sym, x, draw_y, REEL_WIDTH, REEL_SYMBOL_HEIGHT, gray, 0x80);
        idx++;
        if (idx >= strip->count) {
            idx = 0;
        }
        draw_y += REEL_SYMBOL_HEIGHT * 16;
    }

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    GS_PACKET_BEGIN(p, 1);
    GS_PACKET_ADD(p, g_GsEnvInitPacket[10], GS_REG_SCISSOR_1);
    GS_PACKET_SEND(ch);

    reels_slot_draw_reel_shade(x, y);
}
