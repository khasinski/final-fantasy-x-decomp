#ifndef FFX_FADE_QUAD_PACKET_H
#define FFX_FADE_QUAD_PACKET_H

#include "ffx/types.h"
#include "ffx/gs_prim.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_values.h"

/* A full-screen quad with the last frame as its texture. */
typedef struct {
    u64 pad00[2];
    u64 giftag[2];
    GsAdPacket texa, alpha, xyoffset, clamp;
    u64 tex0[2];
    u32 rgba[4];
    struct {
        float stq[4];
        u32 xyz[4];
    } vertices[4];
} FadeQuadPacket;

extern FadeQuadPacket g_fb_fade_packet;
extern SgDBuffDc *Sg_GetDBuffDC(s32 *index);

/* The corners in 1/16 pixel. The screen of 512 x 416 pixels has its center at 2048, 2048; the quad is two pixels larger at the left
 * and at the top and one pixel at the right and at the bottom. */
#define FADE_QUAD_LEFT ((2048 - 256 - 2) * 16)
#define FADE_QUAD_RIGHT ((2048 + 256 + 1) * 16)
#define FADE_QUAD_TOP ((2048 - 208 - 2) * 16)
#define FADE_QUAD_BOTTOM ((2048 + 208 + 1) * 16)

static __inline__ void fade_quad_set_vertex(int index, float s, float t, u32 x, u32 y)
{
    g_fb_fade_packet.vertices[index].stq[0] = s;
    g_fb_fade_packet.vertices[index].stq[1] = t;
    g_fb_fade_packet.vertices[index].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[index].stq[3] = 0.0f;
    g_fb_fade_packet.vertices[index].xyz[0] = x;
    g_fb_fade_packet.vertices[index].xyz[1] = y;
    g_fb_fade_packet.vertices[index].xyz[2] = 0xFFFFFF;
    g_fb_fade_packet.vertices[index].xyz[3] = 0;
}

static __inline__ void fade_quad_fill(int alpha)
{
    s32 idx;
    SgDBuffDc *dbuff = Sg_GetDBuffDC(&idx);
    SgDrawEnv *other;           /* draw environment of the page that is shown */
    u64 frame;

    g_fb_fade_packet.giftag[0] = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(GS_PRIM_TRIANGLE_STRIP, 0, 1, 0, 1, 0, 0, 0, 0), 0, 14);
    g_fb_fade_packet.giftag[1] = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_AD, GIF_REG_AD) |
                                 (GIF_REGS4(GIF_REG_TEX0_1, GIF_REG_RGBAQ, GIF_REG_ST, GIF_REG_XYZ2) << 16) |
                                 (GIF_REGS4(GIF_REG_ST, GIF_REG_XYZ2, GIF_REG_ST, GIF_REG_XYZ2) << 32) |
                                 (GIF_REGS2(GIF_REG_ST, GIF_REG_XYZ2) << 48);
    g_fb_fade_packet.texa.data = SCE_GS_SET_TEXA(128, 0, 128);
    g_fb_fade_packet.texa.reg = GS_REG_TEXA;
    g_fb_fade_packet.alpha.data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    g_fb_fade_packet.alpha.reg = GS_REG_ALPHA_1;
    other = ((idx & 1) == 0) ? &dbuff->page[1].draw[0] : &dbuff->page[0].draw[0];
    g_fb_fade_packet.xyoffset.data = other->ad.xyoffset.data;
    g_fb_fade_packet.xyoffset.reg = GS_REG_XYOFFSET_1;
    g_fb_fade_packet.clamp.data = SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415);
    g_fb_fade_packet.clamp.reg = GS_REG_CLAMP_1;
    frame = other->ad.frame.data;
    g_fb_fade_packet.tex0[0] = SCE_GS_SET_TEX0((s32)(frame & 0x1FF) << 5, 8, 0, 9, 9, 0, 0, 0, 0, 0, 0, 0);
    g_fb_fade_packet.tex0[1] = 0;
    g_fb_fade_packet.rgba[2] = 0x80;
    g_fb_fade_packet.rgba[1] = 0x80;
    g_fb_fade_packet.rgba[0] = 0x80;
    g_fb_fade_packet.rgba[3] = alpha;
    fade_quad_set_vertex(0, 0.0f, 0.0f, FADE_QUAD_LEFT, FADE_QUAD_TOP);
    fade_quad_set_vertex(1, 1.0f, 0.0f, FADE_QUAD_RIGHT, FADE_QUAD_TOP);
    fade_quad_set_vertex(2, 0.0f, 416.0f / 512.0f, FADE_QUAD_LEFT, FADE_QUAD_BOTTOM);
    fade_quad_set_vertex(3, 1.0f, 416.0f / 512.0f, FADE_QUAD_RIGHT, FADE_QUAD_BOTTOM);
}

#endif
