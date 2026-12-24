#include "ffx/gs_regs.h"
#include "ffx/types.h"
#include "ovl_resident.h"

typedef struct {
    float stq[4];
    u32 xyz[4];
} FadeQuadVertex;

/* A full-screen quad with the last frame as its texture. */
typedef struct {
    u64 pad00[2];
    u64 giftag[2];
    GsAdPacket texa, alpha, xyoffset, clamp;
    u64 tex0[2];
    u32 rgba[4];
    FadeQuadVertex vertices[4];
} FadeQuadPacket;

extern FadeQuadPacket g_fb_fade_packet;
extern void earthquake_restore_gs_env(void);

static inline void set_fade_quad_vertex(int index, float s, float t, u32 x, u32 y)
{
    g_fb_fade_packet.vertices[index].stq[0] = s;
    g_fb_fade_packet.vertices[index].stq[1] = t;
    g_fb_fade_packet.vertices[index].stq[2] = 1.0f;
    g_fb_fade_packet.vertices[index].stq[3] = 0.0f;

    g_fb_fade_packet.vertices[index].xyz[0] = x;
    g_fb_fade_packet.vertices[index].xyz[1] = y;
    g_fb_fade_packet.vertices[index].xyz[2] = 0x00FFFFFF;
    g_fb_fade_packet.vertices[index].xyz[3] = 0;
}

void event_scene_draw_fb_fade_quad(u32 alpha)
{
    s32 idx;
    SgDBuffDc *dbuff = Sg_GetDBuffDC(&idx);
    SgDrawEnv *other;            /* draw environment of the page that is shown */
    u64 frame;

    g_fb_fade_packet.giftag[0] = 0xE02A400000008001ULL;
    g_fb_fade_packet.giftag[1] = 0x005252525216EEEEULL;
    g_fb_fade_packet.texa.data = 0x0000008000000080ULL;
    g_fb_fade_packet.texa.reg = GS_REG_TEXA;
    g_fb_fade_packet.alpha.data = 0x44;
    g_fb_fade_packet.alpha.reg = GS_REG_ALPHA_1;

    other = ((idx & 1) == 0) ? &dbuff->page[1].draw[0] : &dbuff->page[0].draw[0];
    g_fb_fade_packet.xyoffset.data = other->ad.xyoffset.data;
    g_fb_fade_packet.xyoffset.reg = GS_REG_XYOFFSET_1;
    g_fb_fade_packet.clamp.data = 0x067C007FC00AULL;
    g_fb_fade_packet.clamp.reg = GS_REG_CLAMP_1;

    frame = other->ad.frame.data;
    g_fb_fade_packet.tex0[0] = (u64)(((s32)(frame & 0x1FF) << 5) | 0x24020000) | 0x0000000240000000ULL;
    g_fb_fade_packet.tex0[1] = 0;

    g_fb_fade_packet.rgba[2] = 0x80;
    g_fb_fade_packet.rgba[1] = 0x80;
    g_fb_fade_packet.rgba[0] = 0x80;
    g_fb_fade_packet.rgba[3] = alpha;

    set_fade_quad_vertex(0, 0.0f, 0.0f, 0x6FE0, 0x72E0);
    set_fade_quad_vertex(1, 1.0f, 0.0f, 0x9010, 0x72E0);
    set_fade_quad_vertex(2, 0.0f, 0.8125f, 0x6FE0, 0x8D10);
    set_fade_quad_vertex(3, 1.0f, 0.8125f, 0x9010, 0x8D10);

    op_packet_add_ot_after_ppp(&g_fb_fade_packet, 16, 1, 0);
    earthquake_restore_gs_env();
}
