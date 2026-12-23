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

extern Pkt5F60 D_01B05F60;
extern void earthquake_restore_gs_env(void);

void event_scene_draw_fb_fade_quad(u32 alpha)
{
    s32 idx;
    u8 *p = (u8 *)Sg_GetDBuffDC(&idx);
    u8 *buf;
    unsigned long tex;

    D_01B05F60.gif0 = 0xE02A400000008001ULL;
    D_01B05F60.gif1 = 0x005252525216EEEEULL;
    D_01B05F60.w20 = 0x0000008000000080ULL;
    D_01B05F60.w28 = 0x3B;
    D_01B05F60.w30 = 0x44;
    D_01B05F60.w38 = 0x42;

    buf = ((idx & 1) == 0) ? (p + 0x1D0) : (p + 0x60);
    D_01B05F60.w40 = *(unsigned long *)(buf + 0x20);
    D_01B05F60.w48 = 0x18;
    D_01B05F60.w50 = 0x067C007FC00AULL;
    D_01B05F60.w58 = 8;

    tex = *(unsigned long *)buf;
    D_01B05F60.w60 = (unsigned long)(((s32)(tex & 0x1FF) << 5) | 0x24020000) | 0x0000000240000000ULL;
    D_01B05F60.w68 = 0;

    D_01B05F60.rgba[2] = 0x80;
    D_01B05F60.rgba[1] = 0x80;
    D_01B05F60.rgba[0] = 0x80;
    D_01B05F60.rgba[3] = alpha;

    D_01B05F60.stq0[0] = 0.0f;
    D_01B05F60.stq0[1] = 0.0f;
    D_01B05F60.stq0[2] = 1.0f;
    D_01B05F60.stq0[3] = 0.0f;

    D_01B05F60.xyz0[0] = 0x6FE0;
    D_01B05F60.xyz0[1] = 0x72E0;
    D_01B05F60.xyz0[2] = 0x00FFFFFF;
    D_01B05F60.xyz0[3] = 0;

    D_01B05F60.stq1[0] = 1.0f;
    D_01B05F60.stq1[1] = 0.0f;
    D_01B05F60.stq1[2] = 1.0f;
    D_01B05F60.stq1[3] = 0.0f;

    D_01B05F60.xyz1[0] = 0x9010;
    D_01B05F60.xyz1[1] = 0x72E0;
    D_01B05F60.xyz1[2] = 0x00FFFFFF;
    D_01B05F60.xyz1[3] = 0;

    D_01B05F60.stq2[0] = 0.0f;
    D_01B05F60.stq2[1] = 0.8125f;
    D_01B05F60.stq2[2] = 1.0f;
    D_01B05F60.stq2[3] = 0.0f;

    D_01B05F60.xyz2[0] = 0x6FE0;
    D_01B05F60.xyz2[1] = 0x8D10;
    D_01B05F60.xyz2[2] = 0x00FFFFFF;
    D_01B05F60.xyz2[3] = 0;

    D_01B05F60.stq3[0] = 1.0f;
    D_01B05F60.stq3[1] = 0.8125f;
    D_01B05F60.stq3[2] = 1.0f;
    D_01B05F60.stq3[3] = 0.0f;

    D_01B05F60.xyz3[0] = 0x9010;
    D_01B05F60.xyz3[1] = 0x8D10;
    D_01B05F60.xyz3[2] = 0x00FFFFFF;
    D_01B05F60.xyz3[3] = 0;

    op_packet_add_ot_after_ppp(&D_01B05F60, 16, 1, 0);
    earthquake_restore_gs_env();
}
