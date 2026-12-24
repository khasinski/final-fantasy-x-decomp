#include "ffx/types.h"
#include "ovl_resident.h"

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
extern void earthquake_restore_gs_env(void);

void event_scene_draw_fb_fade_quad(u32 alpha)
{
    s32 idx;
    SgDBuffDc *dbuff = Sg_GetDBuffDC(&idx);
    SgDrawEnv *other;            /* draw environment of the page that is shown */
    u64 frame;

    g_fb_fade_packet.giftag[0] = 0xE02A400000008001ULL;
    g_fb_fade_packet.giftag[1] = 0x005252525216EEEEULL;
    g_fb_fade_packet.texa.data = 0x0000008000000080ULL;
    g_fb_fade_packet.texa.reg = 0x3B;
    g_fb_fade_packet.alpha.data = 0x44;
    g_fb_fade_packet.alpha.reg = 0x42;

    other = ((idx & 1) == 0) ? &dbuff->page[1].draw[0] : &dbuff->page[0].draw[0];
    g_fb_fade_packet.xyoffset.data = other->ad.xyoffset.data;
    g_fb_fade_packet.xyoffset.reg = 0x18;
    g_fb_fade_packet.clamp.data = 0x067C007FC00AULL;
    g_fb_fade_packet.clamp.reg = 8;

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
    g_fb_fade_packet.vertices[0].xyz[2] = 0x00FFFFFF;
    g_fb_fade_packet.vertices[0].xyz[3] = 0;

    g_fb_fade_packet.vertices[1].stq[0] = 1.0f;
    g_fb_fade_packet.vertices[1].stq[1] = 0.0f;
    g_fb_fade_packet.vertices[1].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[1].stq[3] = 0.0f;

    g_fb_fade_packet.vertices[1].xyz[0] = 0x9010;
    g_fb_fade_packet.vertices[1].xyz[1] = 0x72E0;
    g_fb_fade_packet.vertices[1].xyz[2] = 0x00FFFFFF;
    g_fb_fade_packet.vertices[1].xyz[3] = 0;

    g_fb_fade_packet.vertices[2].stq[0] = 0.0f;
    g_fb_fade_packet.vertices[2].stq[1] = 0.8125f;
    g_fb_fade_packet.vertices[2].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[2].stq[3] = 0.0f;

    g_fb_fade_packet.vertices[2].xyz[0] = 0x6FE0;
    g_fb_fade_packet.vertices[2].xyz[1] = 0x8D10;
    g_fb_fade_packet.vertices[2].xyz[2] = 0x00FFFFFF;
    g_fb_fade_packet.vertices[2].xyz[3] = 0;

    g_fb_fade_packet.vertices[3].stq[0] = 1.0f;
    g_fb_fade_packet.vertices[3].stq[1] = 0.8125f;
    g_fb_fade_packet.vertices[3].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[3].stq[3] = 0.0f;

    g_fb_fade_packet.vertices[3].xyz[0] = 0x9010;
    g_fb_fade_packet.vertices[3].xyz[1] = 0x8D10;
    g_fb_fade_packet.vertices[3].xyz[2] = 0x00FFFFFF;
    g_fb_fade_packet.vertices[3].xyz[3] = 0;

    op_packet_add_ot_after_ppp(&g_fb_fade_packet, 16, 1, 0);
    earthquake_restore_gs_env();
}
