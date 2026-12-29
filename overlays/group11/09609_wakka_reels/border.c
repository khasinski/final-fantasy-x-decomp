#include "shared/draw/packet/gs_primitive.h"

/* A border of two lines: the outer one, and one point further in the inner one. */
void reels_slot_draw_frame_border(s32 x, s32 y, s32 w, s32 h, s32 outer_gray, s32 inner_gray, s32 alpha) {
    DmaChannel *ch;
    Qword *p;
    s32 plane_x, plane_y;
    s32 left, top, right, bottom;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    /* twice colour and five points */
    GS_PRIMITIVE_BEGIN(p, 13, SCE_GIF_SET_TAG(2, 1, 1, GS_PRIM_LINE_STRIP | GS_PRIM_BLEND, 0, 6), 0x555551);

    plane_x = GS_PLANE_X(x);
    plane_y = GS_PLANE_Y(y);
    left = GS_SUBPIXEL(plane_x);
    top = GS_SUBPIXEL(plane_y);
    right = GS_SCREEN_X(x + w);
    bottom = GS_SCREEN_Y(y + h);
    GS_PRIMITIVE_COLOR(p, outer_gray, outer_gray, outer_gray, alpha);
    GS_PRIMITIVE_POINT(p, left, top);
    GS_PRIMITIVE_POINT(p, right, top);
    GS_PRIMITIVE_POINT(p, right, bottom);
    GS_PRIMITIVE_POINT(p, left, bottom);
    GS_PRIMITIVE_POINT(p, left, top);

    w--;
    h--;
    left = GS_SCREEN_X(x + 1);
    top = GS_SCREEN_Y(y + 1);
    right = GS_SUBPIXEL(plane_x + w);
    bottom = GS_SUBPIXEL(plane_y + h);
    GS_PRIMITIVE_COLOR(p, inner_gray, inner_gray, inner_gray, alpha);
    GS_PRIMITIVE_POINT(p, left, top);
    GS_PRIMITIVE_POINT(p, right, top);
    GS_PRIMITIVE_POINT(p, right, bottom);
    GS_PRIMITIVE_POINT(p, left, bottom);
    GS_PRIMITIVE_POINT(p, left, top);
    GS_PACKET_SEND(ch);
}
