#include "shared/draw/packet/gs_primitive.h"
#include "ffx/oef2.h"

/* The picture of a symbol: its texture, and its upper left corner there. */
typedef struct {
    s32 texture;
    float u;
    float v;
} SymbolTexture;

extern SymbolTexture g_reel_symbol_texs[];
extern Oef2Hdr g_tex_se_oef2_data;

/* `y16` is in sixteenths of a point, so that a turning reel moves smoothly. */
void reels_slot_draw_symbol(s32 symbol, s32 x, s32 y16, s32 w, s32 h, s32 gray, s32 alpha) {
    DmaChannel *ch;
    Qword *p;
    SymbolTexture *picture;
    u64 *tex0;
    float u0, v0, u1, v1;
    s32 left, right, top, bottom;

    sceGsSyncPath(0, 0);
    ch = sceDmaGetChan(2);

    picture = &g_reel_symbol_texs[symbol];
    u0 = picture->u;
    v0 = picture->v;
    u1 = u0 + 0.5f;
    v1 = v0 + 0.48f;

    left = GS_SCREEN_X(x);
    right = GS_SCREEN_X(x + w);
    top = y16 + GS_SCREEN_Y(0);
    bottom = y16 + (GS_PLANE_Y(h) << 4) - 8;

    GS_PRIMITIVE_BEGIN(p, 16, SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1), 0xE); /* address and data */
    GS_PACKET_ADD(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), GS_REG_ALPHA_1);

    /* the texture, then four times texture coordinate, colour, point */
    GS_PRIMITIVE_TAG(p, SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_BLEND, 0, 13), 0x5125125125126);
    tex0 = (u64 *)op_oef2_a_get(&g_tex_se_oef2_data, OEF2_TABLE_TEXTURES, picture->texture);
    p->d[0] = *tex0;
    p++;

    GS_PRIMITIVE_TEXCOORD(p, u0, v0);
    GS_PRIMITIVE_COLOR(p, gray, gray, gray, alpha);
    GS_PRIMITIVE_POINT(p, left, top);
    GS_PRIMITIVE_TEXCOORD(p, u1, v0);
    GS_PRIMITIVE_COLOR(p, gray, gray, gray, alpha);
    GS_PRIMITIVE_POINT(p, right, top);
    GS_PRIMITIVE_TEXCOORD(p, u0, v1);
    GS_PRIMITIVE_COLOR(p, gray, gray, gray, alpha);
    GS_PRIMITIVE_POINT(p, left, bottom);
    GS_PRIMITIVE_TEXCOORD(p, u1, v1);
    GS_PRIMITIVE_COLOR(p, gray, gray, gray, alpha);
    GS_PRIMITIVE_POINT(p, right, bottom);
    GS_PACKET_SEND(ch);
}
