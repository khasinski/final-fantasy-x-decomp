#include "common.h"
#include "ffx/gs_regs.h"
#include "frame_blend_packet.h"
#include "shared/battle/resident_api.h"

extern FrameBlendPacket g_screen_blur_packet;
extern void earthquake_restore_gs_env(void);

void earthquake_draw_screen_blur(u32 alpha)
{
    s32 idx;
    u8 *p = (u8 *)Sg_GetDBuffDC(&idx);
    u8 *buf;
    unsigned long tex;

    g_screen_blur_packet.gifTag = 0xE02A400000008001ULL;
    g_screen_blur_packet.gifRegs = 0x005252525216EEEEULL;
    g_screen_blur_packet.texa = 0x0000008000000080ULL;
    g_screen_blur_packet.texaReg = 0x3B;
    g_screen_blur_packet.alpha = 0x44;
    g_screen_blur_packet.alphaReg = GS_REG_ALPHA_1;

    buf = ((idx & 1) == 0) ? (p + 0x1D0) : (p + 0x60);
    g_screen_blur_packet.xyOffset = *(unsigned long *)(buf + 0x20);
    g_screen_blur_packet.xyOffsetReg = GS_REG_XYOFFSET_1;
    g_screen_blur_packet.clamp = 0x067C007FC00AULL;
    g_screen_blur_packet.clampReg = GS_REG_CLAMP_1;

    tex = *(unsigned long *)buf;
    g_screen_blur_packet.tex0 = (unsigned long)(((s32)(tex & 0x1FF) << 5) | 0x24020000) | 0x0000000240000000ULL;
    g_screen_blur_packet.tex0High = 0;

    g_screen_blur_packet.rgba[2] = 0x80;
    g_screen_blur_packet.rgba[1] = 0x80;
    g_screen_blur_packet.rgba[0] = 0x80;
    g_screen_blur_packet.rgba[3] = alpha;

    g_screen_blur_packet.stq0[0] = 0.0f;
    g_screen_blur_packet.stq0[1] = 0.0f;
    g_screen_blur_packet.stq0[2] = 1.0f;
    g_screen_blur_packet.stq0[3] = 0.0f;

    g_screen_blur_packet.xyz0[0] = 0x7000;
    g_screen_blur_packet.xyz0[1] = 0x7300;
    g_screen_blur_packet.xyz0[2] = 0x00FFFFFF;
    g_screen_blur_packet.xyz0[3] = 0;

    g_screen_blur_packet.stq1[0] = 1.0f;
    g_screen_blur_packet.stq1[1] = 0.0f;
    g_screen_blur_packet.stq1[2] = 1.0f;
    g_screen_blur_packet.stq1[3] = 0.0f;

    g_screen_blur_packet.xyz1[0] = 0x8FF0;
    g_screen_blur_packet.xyz1[1] = 0x7300;
    g_screen_blur_packet.xyz1[2] = 0x00FFFFFF;
    g_screen_blur_packet.xyz1[3] = 0;

    g_screen_blur_packet.stq2[0] = 0.0f;
    g_screen_blur_packet.stq2[1] = 0.8125f;
    g_screen_blur_packet.stq2[2] = 1.0f;
    g_screen_blur_packet.stq2[3] = 0.0f;

    g_screen_blur_packet.xyz2[0] = 0x7000;
    g_screen_blur_packet.xyz2[1] = 0x8CF0;
    g_screen_blur_packet.xyz2[2] = 0x00FFFFFF;
    g_screen_blur_packet.xyz2[3] = 0;

    g_screen_blur_packet.stq3[0] = 1.0f;
    g_screen_blur_packet.stq3[1] = 0.8125f;
    g_screen_blur_packet.stq3[2] = 1.0f;
    g_screen_blur_packet.stq3[3] = 0.0f;

    g_screen_blur_packet.xyz3[0] = 0x8FF0;
    g_screen_blur_packet.xyz3[1] = 0x8CF0;
    g_screen_blur_packet.xyz3[2] = 0x00FFFFFF;
    g_screen_blur_packet.xyz3[3] = 0;

    op_packet_add_ot_after_ppp(&g_screen_blur_packet, 16, 1, 0);
    earthquake_restore_gs_env();
}
