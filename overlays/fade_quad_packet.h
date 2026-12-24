#ifndef FFX_FADE_QUAD_PACKET_H
#define FFX_FADE_QUAD_PACKET_H

#include "ffx/types.h"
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

static __inline__ void fade_quad_fill(int alpha)
{
    s32 idx;
    SgDBuffDc *dbuff = Sg_GetDBuffDC(&idx);
    SgDrawEnv *other;           /* draw environment of the page that is shown */
    u64 frame;

    g_fb_fade_packet.giftag[0] = SCE_GIF_SET_TAG(1, 1, 1, 0x54, 0, 14); /* textured, blended strip */
    g_fb_fade_packet.giftag[1] = 0x005252525216EEEEULL;
    g_fb_fade_packet.texa.data = 0x0000008000000080ULL;
    g_fb_fade_packet.texa.reg = GS_REG_TEXA;
    g_fb_fade_packet.alpha.data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
    g_fb_fade_packet.alpha.reg = GS_REG_ALPHA_1;
    other = ((idx & 1) == 0) ? &dbuff->page[1].draw[0] : &dbuff->page[0].draw[0];
    g_fb_fade_packet.xyoffset.data = other->ad.xyoffset.data;
    g_fb_fade_packet.xyoffset.reg = GS_REG_XYOFFSET_1;
    g_fb_fade_packet.clamp.data = SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 415);
    g_fb_fade_packet.clamp.reg = GS_REG_CLAMP_1;
    frame = other->ad.frame.data;
    g_fb_fade_packet.tex0[0] = (u64)(((s32)(frame & 0x1FF) << 5) | 0x24020000) | 0x0000000240000000ULL;
    g_fb_fade_packet.tex0[1] = 0;
    g_fb_fade_packet.rgba[2] = 0x80;
    g_fb_fade_packet.rgba[1] = 0x80;
    g_fb_fade_packet.rgba[0] = 0x80;
    g_fb_fade_packet.rgba[3] = alpha;
    g_fb_fade_packet.vertices[0].stq[0] = 0.0f;
    g_fb_fade_packet.vertices[0].stq[1] = 0.0f;
    g_fb_fade_packet.vertices[0].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[0].stq[3] = 0.0f;
    g_fb_fade_packet.vertices[0].xyz[0] = 0x6FE0;
    g_fb_fade_packet.vertices[0].xyz[1] = 0x72E0;
    g_fb_fade_packet.vertices[0].xyz[2] = 0xFFFFFF;
    g_fb_fade_packet.vertices[0].xyz[3] = 0;
    g_fb_fade_packet.vertices[1].stq[0] = 1.0f;
    g_fb_fade_packet.vertices[1].stq[1] = 0.0f;
    g_fb_fade_packet.vertices[1].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[1].stq[3] = 0.0f;
    g_fb_fade_packet.vertices[1].xyz[0] = 0x9010;
    g_fb_fade_packet.vertices[1].xyz[1] = 0x72E0;
    g_fb_fade_packet.vertices[1].xyz[2] = 0xFFFFFF;
    g_fb_fade_packet.vertices[1].xyz[3] = 0;
    g_fb_fade_packet.vertices[2].stq[0] = 0.0f;
    g_fb_fade_packet.vertices[2].stq[1] = 0.8125f;
    g_fb_fade_packet.vertices[2].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[2].stq[3] = 0.0f;
    g_fb_fade_packet.vertices[2].xyz[0] = 0x6FE0;
    g_fb_fade_packet.vertices[2].xyz[1] = 0x8D10;
    g_fb_fade_packet.vertices[2].xyz[2] = 0xFFFFFF;
    g_fb_fade_packet.vertices[2].xyz[3] = 0;
    g_fb_fade_packet.vertices[3].stq[0] = 1.0f;
    g_fb_fade_packet.vertices[3].stq[1] = 0.8125f;
    g_fb_fade_packet.vertices[3].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[3].stq[3] = 0.0f;
    g_fb_fade_packet.vertices[3].xyz[0] = 0x9010;
    g_fb_fade_packet.vertices[3].xyz[1] = 0x8D10;
    g_fb_fade_packet.vertices[3].xyz[2] = 0xFFFFFF;
    g_fb_fade_packet.vertices[3].xyz[3] = 0;
}

#endif
