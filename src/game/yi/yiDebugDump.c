/* VU1 dumps, a capture thumbnail and console output for the map code. */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/yi_map.h"
#include "ffx/atel_movie.h"
#include "ffx/menu_caption.h"
#include "ffx/yi_snd_req.h"

void yiDumpVu1Mem(void)
{
    u32 *p = (u32 *)0x1100C000;
    u32 i;

    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    for (i = 0; i < 0x400; i++) {
        printf(g_YiDumpVu1AddrFmt, i, i);
        printf(g_YiDumpVu1WordFmt, *p++);
        printf(g_YiDumpVu1WordFmt, *p++);
        printf(g_YiDumpVu1WordFmt, *p++);
        printf(g_YiDumpVu1LastWordFmt, *p++);
        if ((i & 0xF) == 0) {
            sceGsSyncV(0);
        }
    }
}

void yiDumpVu1Code(void)
{
    u32 *p = (u32 *)0x11008000;
    u32 i;

    sceGsSyncPath(0, 0);
    sceGsSyncV(0);
    for (i = 0; i < 0x800; i++) {
        printf(g_YiDumpVu1AddrFmt, i, i);
        printf(g_YiDumpVu1WordFmt, *p++);
        printf(g_YiDumpVu1CodeFmt, *p++);
        if ((i & 0xF) == 0) {
            sceGsSyncV(0);
        }
    }
}

int yiHighestBit(int a) {
    int r = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if ((a >> i) & 1) {
            r = i;
        }
    }
    return r;
}

void yiDrawCaptureThumbnail(void)
{
    u32 pkt[0x40];
    u32 *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10;

    pkt[0] = 0x800A;
    pkt[1] = 0x10000000;
    pkt[2] = 0xE;
    pkt[3] = 0;

    p1 = &pkt[4];
    p1[0] = 0x20000;
    p1[1] = 0;
    p1[2] = GS_REG_TEST_1;
    p1[3] = 0;

    p2 = &pkt[8];
    p2[0] = 0x64221A00;
    p2[3] = 0;
    p2[2] = GS_REG_TEX0_1;
    p2[1] = 0x60100006;

    p3 = &pkt[12];
    p3[0] = 0x80000A;
    p3[3] = 0;
    p3[2] = GS_REG_CLAMP_1;
    p3[1] = 0x800;

    p4 = &pkt[16];
    p4[0] = 0x80;
    p4[3] = 0;
    p4[2] = 0x3B;
    p4[1] = 0x80;

    p5 = &pkt[20];
    p5[0] = 0x116;
    p5[1] = 0;
    p5[2] = 0;
    p5[3] = 0;

    p6 = &pkt[24];
    p6[0] = 0x80808080;
    p6[1] = 1;
    p6[2] = 1;
    p6[3] = 0;

    p7 = &pkt[28];
    p7[0] = 0;
    p7[1] = 0;
    p7[2] = 3;
    p7[3] = 0;

    p8 = &pkt[32];
    p8[0] = 0x73007000;
    p8[1] = 0;
    p8[2] = 0xD;
    p8[3] = 0;

    p9 = &pkt[36];
    p9[0] = 0x1A002000;
    p9[1] = 0;
    p9[2] = 3;
    p9[3] = 0;

    p10 = &pkt[40];
    p10[0] = 0x79807800;
    p10[1] = 0;
    p10[2] = 5;
    p10[3] = 0;

    yiDrawAcc_SendPacket(pkt, 11);
}

int yiPrintf(const char *fmt, ...)
{
    va_list ap;

    R4_VA_START(ap, fmt);
    return vprintf(fmt, ap);
}
