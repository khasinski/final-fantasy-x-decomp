#include "common.h"

#include "ovl_resident.h"
typedef struct {
    unsigned long q[2];
    unsigned long gif0;
    unsigned long gif1;
    unsigned long w20;
    unsigned long w28;
    unsigned long w30;
    unsigned long w38;
    unsigned long w40;
    unsigned long w48;
    unsigned long w50;
    unsigned long w58;
    unsigned long w60;
    unsigned long w68;
    u32 rgba[4];
    float stq0[4];
    u32 xyz0[4];
    float stq1[4];
    u32 xyz1[4];
    float stq2[4];
    u32 xyz2[4];
    float stq3[4];
    u32 xyz3[4];
} Pkt5F60;

extern Pkt5F60 g_fb_fade_packet;
extern void earthquake_restore_gs_env(void);

void event_scene_draw_fb_fade_quad(u32 alpha)
{
    s32 idx;
    u8 *p = (u8 *)Sg_GetDBuffDC(&idx);
    u8 *buf;
    unsigned long tex;

    g_fb_fade_packet.gif0 = 0xE02A400000008001ULL;
    g_fb_fade_packet.gif1 = 0x005252525216EEEEULL;
    g_fb_fade_packet.w20 = 0x0000008000000080ULL;
    g_fb_fade_packet.w28 = 0x3B;
    g_fb_fade_packet.w30 = 0x44;
    g_fb_fade_packet.w38 = 0x42;

    buf = ((idx & 1) == 0) ? (p + 0x1D0) : (p + 0x60);
    g_fb_fade_packet.w40 = *(unsigned long *)(buf + 0x20);
    g_fb_fade_packet.w48 = 0x18;
    g_fb_fade_packet.w50 = 0x067C007FC00AULL;
    g_fb_fade_packet.w58 = 8;

    tex = *(unsigned long *)buf;
    g_fb_fade_packet.w60 = (unsigned long)(((s32)(tex & 0x1FF) << 5) | 0x24020000) | 0x0000000240000000ULL;
    g_fb_fade_packet.w68 = 0;

    g_fb_fade_packet.rgba[2] = 0x80;
    g_fb_fade_packet.rgba[1] = 0x80;
    g_fb_fade_packet.rgba[0] = 0x80;
    g_fb_fade_packet.rgba[3] = alpha;

    g_fb_fade_packet.stq0[0] = 0.0f;
    g_fb_fade_packet.stq0[1] = 0.0f;
    g_fb_fade_packet.stq0[2] = 1.0f;
    g_fb_fade_packet.stq0[3] = 0.0f;

    g_fb_fade_packet.xyz0[0] = 0x6FE0;
    g_fb_fade_packet.xyz0[1] = 0x72E0;
    g_fb_fade_packet.xyz0[2] = 0x00FFFFFF;
    g_fb_fade_packet.xyz0[3] = 0;

    g_fb_fade_packet.stq1[0] = 1.0f;
    g_fb_fade_packet.stq1[1] = 0.0f;
    g_fb_fade_packet.stq1[2] = 1.0f;
    g_fb_fade_packet.stq1[3] = 0.0f;

    g_fb_fade_packet.xyz1[0] = 0x9010;
    g_fb_fade_packet.xyz1[1] = 0x72E0;
    g_fb_fade_packet.xyz1[2] = 0x00FFFFFF;
    g_fb_fade_packet.xyz1[3] = 0;

    g_fb_fade_packet.stq2[0] = 0.0f;
    g_fb_fade_packet.stq2[1] = 0.8125f;
    g_fb_fade_packet.stq2[2] = 1.0f;
    g_fb_fade_packet.stq2[3] = 0.0f;

    g_fb_fade_packet.xyz2[0] = 0x6FE0;
    g_fb_fade_packet.xyz2[1] = 0x8D10;
    g_fb_fade_packet.xyz2[2] = 0x00FFFFFF;
    g_fb_fade_packet.xyz2[3] = 0;

    g_fb_fade_packet.stq3[0] = 1.0f;
    g_fb_fade_packet.stq3[1] = 0.8125f;
    g_fb_fade_packet.stq3[2] = 1.0f;
    g_fb_fade_packet.stq3[3] = 0.0f;

    g_fb_fade_packet.xyz3[0] = 0x9010;
    g_fb_fade_packet.xyz3[1] = 0x8D10;
    g_fb_fade_packet.xyz3[2] = 0x00FFFFFF;
    g_fb_fade_packet.xyz3[3] = 0;

    op_packet_add_ot_after_ppp(&g_fb_fade_packet, 16, 1, 0);
    earthquake_restore_gs_env();
}
