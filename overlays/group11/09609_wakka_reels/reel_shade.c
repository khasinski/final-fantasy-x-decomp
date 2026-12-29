#include "shared/draw/packet/gs_primitive.h"
#include "slot_types.h"

extern void reels_slot_draw_frame_border(s32, s32, s32, s32, s32, s32, s32);

/* The reel turns behind a window: its upper and lower edge fade to black, and the border comes on top. */
void reels_slot_draw_reel_shade(s32 x, s32 y) {
    DmaChannel *ch;
    Qword *p;
    s32 left, right, top, bottom;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    p = GS_PACKET;
    p->q = 0;
    p->w[0] = 0x70000000 | 19;
    p++;
    GS_PRIMITIVE_TAG(p, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE); /* address and data */
    GS_PACKET_ADD(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), GS_REG_ALPHA_1);

    top = GS_SUBPIXEL(GS_PLANE_Y(y));
    /* two strips of four times colour, point */
    GS_PRIMITIVE_TAG(p, SCE_GIF_SET_TAG(2, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND, 0, 8), 0x51515151);

    left = GS_SCREEN_X(x);
    right = GS_SCREEN_X(x + REEL_WIDTH);
    bottom = GS_SCREEN_Y(y + 60);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0x70);
    GS_PRIMITIVE_POINT(p, left, top);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0x70);
    GS_PRIMITIVE_POINT(p, right, top);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0);
    GS_PRIMITIVE_POINT(p, left, bottom);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0);
    GS_PRIMITIVE_POINT(p, right, bottom);

    top = GS_SCREEN_Y(y + 46);
    bottom = GS_SCREEN_Y(y + 106);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0);
    GS_PRIMITIVE_POINT(p, left, top);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0);
    GS_PRIMITIVE_POINT(p, right, top);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0x70);
    GS_PRIMITIVE_POINT(p, left, bottom);
    GS_PRIMITIVE_COLOR(p, 0, 0, 0, 0x70);
    GS_PRIMITIVE_POINT(p, right, bottom);
    GS_PACKET_SEND(ch);

    reels_slot_draw_frame_border(x, y, REEL_WIDTH, REEL_HEIGHT, 0xC0, 0x50, 0x80);
}
