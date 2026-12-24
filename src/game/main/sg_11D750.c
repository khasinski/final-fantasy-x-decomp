/* tu_032 0x11d750-0x11e2c8: low; ~Sg (config/tu_map.tsv) */
/* Builds GS packets for simple drawing: one starts a packet, adds registers one by one (primitive, color, frame, Z
 * buffer, scissor, offset, test, blending, vertex) and sends it to the GIF by DMA at the end. The screen filters in
 * sg_117D78.c, the clear in ch_10D0A0.c and the debug lines in sg_11E2C8.c use it. Texture coordinates and texture
 * flush are in sg_11E2C8.c. */
#include "ffx/gs_regs.h"
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/menu_to_ext.h"
#include "ffx/chr_gs_packet.h"

#define GS_REG_SCISSOR_2  0x41
#define GS_REG_FRAME_2    0x4D

void Sg_GsSetPacket(GsDmaPkt *buf)
{
    if (buf) {
        g_SgGsPacket = buf;
    } else {
        g_SgGsPacket = Sg_PacketGetPtr();
    }
    g_SgGsPacketIndex = 1;
}

void Sg_GsStart(void)
{
    s32 i;

    sgClearQword(&g_SgGsPacket[g_SgGsPacketIndex].data.ul128);
    i = g_SgGsPacketIndex;
    g_SgGsPacketHead = &g_SgGsPacket[i];
    g_SgGsPacketStartIdx = i;
    g_SgGsPacket[i].cmd.data.raw = 0x10000000000004D2L;
    g_SgGsPacket[i].cmd.reg.d = 0xE;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsStartVIF(void)
{
    g_SgGsPacketIndex = 0x3;
}

GsDmaPkt *Sg_GsEnd2(void)
{
    g_SgGsPacket[0].data.ul128 = 0;
    g_SgGsPacket[0].data.ui32[0] = (g_SgGsPacketIndex - 1) | 0x10000000;
    g_SgGsPacket[1].data.ul64[0] = 0;
    g_SgGsPacket[1].data.ui32[2] = 0x10000000;
    g_SgGsPacket[1].data.ui32[3] = (g_SgGsPacketIndex - 2) | 0x50000000;
    g_SgGsPacket[2].data.ul64[0] = ((u64)(u32)((g_SgGsPacketIndex - 3) | 0x8000)) | (1UL << 60);
    g_SgGsPacket[2].data.ul64[1] = 0xE;
    return &g_SgGsPacket[g_SgGsPacketIndex];
}

void Sg_GsSync(void)
{
    sceDmaSync(dmaGif, 0, 0);
}

void Sg_GsEnd(void)
{
    s32 i;

    g_SgGsPacketHead->tag.nloop = (g_SgGsPacketIndex - g_SgGsPacketStartIdx) - 1;
    i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = 0x1000000000008001L;
    g_SgGsPacket[i].cmd.reg.d = 0xF;
    g_SgGsPacketIndex = i + 1;
    g_SgGsPacket[0].data.ul128 = 0;
    g_SgGsPacket[0].data.ui32[0] = g_SgGsPacketIndex | 0x70000000;
    FlushCache(0);
    sceDmaSync(dmaGif, 0, 0);
    sceDmaSend(dmaGif, g_SgGsPacket);
}

void Sg_GsPRIM(s64 v)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.data.raw = v;
    g_SgGsPacket[i].cmd.reg.d = 0;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsRGBAQ(int r, int g, int b, int a)
{
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_RGBAQ(r, g, b, a, 0);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_RGBAQ;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsRGBAQZ(int r, int g, int b, int a, int q)
{
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_RGBAQ(r, g, b, a, q);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_RGBAQ;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsZBUF(int zmsk)
{
    int zbp = Sg_VramGetAddrZ() / 2048;
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_ZBUF(zbp, SCE_GS_PSMZ24, zmsk);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_ZBUF_1;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsZBUF2(int zmsk)
{
    int zbp = Sg_VramGetAddrZ() / 2048;
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_ZBUF(zbp, SCE_GS_PSMZ24, zmsk);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_ZBUF_2;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsFRAME(int a, int b)
{
    s32 i = g_SgGsPacketIndex;
    GsFramePkt *p = &g_SgGsPacket[i].frame;

    g_SgGsPacket[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = g_SgScreenWidth / 64;
    p->f.PSM = SCE_GS_PSMCT24;
    p->id.d = GS_REG_FRAME_1;
    p->f.FBMSK = b;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsFRAME2(int a, int b)
{
    s32 i = g_SgGsPacketIndex;
    GsFramePkt *p = &g_SgGsPacket[i].frame;

    g_SgGsPacket[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = g_SgScreenWidth / 64;
    p->f.PSM = SCE_GS_PSMCT24;
    p->id.d = GS_REG_FRAME_2;
    p->f.FBMSK = b;
    g_SgGsPacketIndex = i + 1;
}

int Sg_GsFRAME_16(int a, int b)
{
    s32 i = g_SgGsPacketIndex;
    GsFramePkt *p = &g_SgGsPacket[i].frame;

    g_SgGsPacket[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = 8;
    p->f.PSM = SCE_GS_PSMCT16S;
    p->id.d = GS_REG_FRAME_1;
    p->f.FBMSK = b;
    g_SgGsPacketIndex = i + 1;
    NO_RESULT;
}

void Sg_GsFRAME2_16(int a, int b)
{
    s32 i = g_SgGsPacketIndex;
    GsFramePkt *p = &g_SgGsPacket[i].frame;

    g_SgGsPacket[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = 8;
    p->f.PSM = SCE_GS_PSMCT16S;
    p->id.d = GS_REG_FRAME_2;
    p->f.FBMSK = b;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsSCISSOR2(int x0, int x1, int y0, int y1)
{
    s32 i;

    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 > g_SgScreenWidth - 1) {
        x1 = g_SgScreenWidth - 1;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (y1 > g_SgScreenHeight - 1) {
        y1 = g_SgScreenHeight - 1;
    }
    i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_SCISSOR_2;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsSCISSOR(int x0, int x1, int y0, int y1)
{
    s32 i;

    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 > g_SgScreenWidth - 1) {
        x1 = g_SgScreenWidth - 1;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (y1 > g_SgScreenHeight - 1) {
        y1 = g_SgScreenHeight - 1;
    }
    i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_SCISSOR_1;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsXYOFFSET2(int x, int y)
{
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw =
        SCE_GS_SET_XYOFFSET(0x8000 - ((g_SgScreenWidth / 2 + x) << 4), 0x8000 - ((g_SgScreenHeight / 2 + y) << 4));
    g_SgGsPacket[i].cmd.reg.d = GS_REG_XYOFFSET_2;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsXYOFFSET(int x, int y)
{
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw =
        SCE_GS_SET_XYOFFSET(0x8000 - ((g_SgScreenWidth / 2 + x) << 4), 0x8000 - ((g_SgScreenHeight / 2 + y) << 4));
    g_SgGsPacket[i].cmd.reg.d = GS_REG_XYOFFSET_1;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsXYOFFSET2H(int x, int y, int w)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.data.raw =
        SCE_GS_SET_XYOFFSET(0x8000 - ((x + 0x100) << 4), 0x8000 - ((y + 0xD0) << 4) + w);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_XYOFFSET_2;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsDTHE(s64 v)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.data.raw = v;
    g_SgGsPacket[i].cmd.reg.d = 0x45;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsDIMX(void)
{
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.data.raw = -4;
    g_SgGsPacket[i].cmd.reg.d = 0x44;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsTEST(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw =
        SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_TEST_1;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsTEST2(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    s32 i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw =
        SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_TEST_2;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsALPHA(int a, int b, int c, int d, int fix)
{
    s32 i;

    sgClearQword(&g_SgGsPacket[g_SgGsPacketIndex].data.ul128);
    i = g_SgGsPacketIndex;
    g_SgGsPacket[i].cmd.data.raw = SCE_GS_SET_ALPHA(a, b, c, d, fix);
    g_SgGsPacket[i].cmd.reg.d = GS_REG_ALPHA_1;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsTexHokan(int on)
{
    if (on) {
        g_SgGsPacket[g_SgGsPacketIndex].cmd.data.raw = 0x25;
    } else {
        g_SgGsPacket[g_SgGsPacketIndex].cmd.data.raw = 5;
    }
    g_SgGsPacket[g_SgGsPacketIndex++].cmd.reg.d = GS_REG_TEX1_1;
}

void Sg_GsXYZF2(int x, int y)
{
    s32 ox = (0x1000 - g_SgScreenWidth) / 2;
    s32 oy = (0x1000 - g_SgScreenHeight) / 2;
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.reg.d = 4;
    g_SgGsPacket[i].cmd.data.xyz.x = (x + ox) << 4;
    g_SgGsPacket[i].cmd.data.xyz.y = (y + oy) << 4;
    g_SgGsPacket[i].cmd.data.xyz.z = 0;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsXYZF2_XYZ(int x, int y, int z)
{
    s32 ox = (0x1000 - g_SgScreenWidth) / 2;
    s32 oy = (0x1000 - g_SgScreenHeight) / 2;
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.data.xyz.x = (x + ox) << 4;
    g_SgGsPacket[i].cmd.data.xyz.y = (y + oy) << 4;
    g_SgGsPacket[i].cmd.data.xyz.z = z;
    g_SgGsPacket[i].cmd.reg.d = 4;
    g_SgGsPacketIndex = i + 1;
}

void Sg_GsXYZF2L(int arg0, int arg1, s32 arg2) {
    g_SgGsPacket[g_SgGsPacketIndex].cmd.data.xyz.x = arg0;
    g_SgGsPacket[g_SgGsPacketIndex].cmd.data.xyz.y = arg1;
    g_SgGsPacket[g_SgGsPacketIndex].cmd.data.xyz.z = 0;
    if (arg2 < 0) {
        g_SgGsPacket[g_SgGsPacketIndex].cmd.reg.d = 0xC;
    } else {
        g_SgGsPacket[g_SgGsPacketIndex].cmd.reg.d = 4;
    }
    g_SgGsPacketIndex++;
}

void Sg_GsXYZF2V(int x, int y, int z)
{
    s32 ox = (0x1000 - g_SgScreenWidth) / 2;
    s32 oy = (0x1000 - g_SgScreenHeight) / 2;
    s32 i = g_SgGsPacketIndex;

    g_SgGsPacket[i].cmd.data.xyz.x = (x + ox) << 4;
    g_SgGsPacket[i].cmd.data.xyz.y = (y + oy) << 4;
    g_SgGsPacket[i].cmd.data.xyz.z = z;
    g_SgGsPacket[i].cmd.reg.d = 4;
    g_SgGsPacketIndex = i + 1;
}
