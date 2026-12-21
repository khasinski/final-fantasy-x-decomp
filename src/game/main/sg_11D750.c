/* tu_032 0x11d750-0x11e2c8: low; ~Sg (config/tu_map.tsv) */
#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/chr_cmd.h"
#include "ffx/atel_chr_cmd.h"
#include "ffx/chr_fx_slot.h"
#include "ffx/atel_actor_table.h"
#include "ffx/menu_to_ext.h"
#include "ffx/chr_gs_packet.h"

#define GS_REG_XYOFFSET_2 0x19
#define GS_REG_SCISSOR_2  0x41
#define GS_REG_FRAME_2    0x4D

void Sg_GsSetPacket(GsDmaPkt *buf)
{
    if (buf) {
        D_00580928 = buf;
    } else {
        D_00580928 = Sg_PacketGetPtr();
    }
    D_00580920 = 1;
}

void Sg_GsStart(void)
{
    s32 i;

    sgClearQword(&D_00580928[D_00580920].data.ul128);
    i = D_00580920;
    D_0058092C = &D_00580928[i];
    D_00580924 = i;
    D_00580928[i].cmd.q.raw = 0x10000000000004D2L;
    D_00580928[i].cmd.id.d = 0xE;
    D_00580920 = i + 1;
}

void func_0011D800(void)
{
    D_00580920 = 0x3;
}

GsDmaPkt *Sg_GsEnd2(void)
{
    D_00580928[0].data.ul128 = 0;
    D_00580928[0].data.ui32[0] = (D_00580920 - 1) | 0x10000000;
    D_00580928[1].data.ul64[0] = 0;
    D_00580928[1].data.ui32[2] = 0x10000000;
    D_00580928[1].data.ui32[3] = (D_00580920 - 2) | 0x50000000;
    D_00580928[2].data.ul64[0] = ((u64)(u32)((D_00580920 - 3) | 0x8000)) | (1UL << 60);
    D_00580928[2].data.ul64[1] = 0xE;
    return &D_00580928[D_00580920];
}

void func_0011D888(void)
{
    sceDmaSync(dmaGif, 0, 0);
}

void Sg_GsEnd(void)
{
    s32 i;

    D_0058092C->tag.nloop = (D_00580920 - D_00580924) - 1;
    i = D_00580920;
    D_00580928[i].cmd.q.raw = 0x1000000000008001L;
    D_00580928[i].cmd.id.d = 0xF;
    D_00580920 = i + 1;
    D_00580928[0].data.ul128 = 0;
    D_00580928[0].data.ui32[0] = D_00580920 | 0x70000000;
    FlushCache(0);
    sceDmaSync(dmaGif, 0, 0);
    sceDmaSend(dmaGif, D_00580928);
}

void Sg_GsPRIM(s64 v)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.q.raw = v;
    D_00580928[i].cmd.id.d = 0;
    D_00580920 = i + 1;
}

void func_0011D998(int r, int g, int b, int a)
{
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_RGBAQ(r, g, b, a, 0);
    D_00580928[i].cmd.id.d = GS_REG_RGBAQ;
    D_00580920 = i + 1;
}

void func_0011D9E0(int r, int g, int b, int a, int q)
{
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_RGBAQ(r, g, b, a, q);
    D_00580928[i].cmd.id.d = GS_REG_RGBAQ;
    D_00580920 = i + 1;
}

void Sg_GsZBUF(int zmsk)
{
    int zbp = Sg_VramGetAddrZ() / 2048;
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_ZBUF(zbp, SCE_GS_PSMZ24, zmsk);
    D_00580928[i].cmd.id.d = GS_REG_ZBUF_1;
    D_00580920 = i + 1;
}

void func_0011DAA8(int zmsk)
{
    int zbp = Sg_VramGetAddrZ() / 2048;
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_ZBUF(zbp, SCE_GS_PSMZ24, zmsk);
    D_00580928[i].cmd.id.d = GS_REG_ZBUF_2;
    D_00580920 = i + 1;
}

void Sg_GsFRAME(int a, int b)
{
    s32 i = D_00580920;
    GsFramePkt *p = &D_00580928[i].frame;

    D_00580928[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = D_00307F40 / 64;
    p->f.PSM = 1;
    p->id.d = GS_REG_FRAME_1;
    p->f.FBMSK = b;
    D_00580920 = i + 1;
}

void Sg_GsFRAME2(int a, int b)
{
    s32 i = D_00580920;
    GsFramePkt *p = &D_00580928[i].frame;

    D_00580928[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = D_00307F40 / 64;
    p->f.PSM = 1;
    p->id.d = GS_REG_FRAME_2;
    p->f.FBMSK = b;
    D_00580920 = i + 1;
}

void Sg_GsFRAME_16(int a, int b)
{
    s32 i = D_00580920;
    GsFramePkt *p = &D_00580928[i].frame;

    D_00580928[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = 8;
    p->f.PSM = 10;
    p->id.d = GS_REG_FRAME_1;
    p->f.FBMSK = b;
    D_00580920 = i + 1;
}

void Sg_GsFRAME2_16(int a, int b)
{
    s32 i = D_00580920;
    GsFramePkt *p = &D_00580928[i].frame;

    D_00580928[i].data.ul64[0] = 0;
    p->f.FBP = a;
    p->f.FBW = 8;
    p->f.PSM = 10;
    p->id.d = GS_REG_FRAME_2;
    p->f.FBMSK = b;
    D_00580920 = i + 1;
}

void Sg_GsSCISSOR2(int x0, int x1, int y0, int y1)
{
    s32 i;

    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 > D_00307F40 - 1) {
        x1 = D_00307F40 - 1;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (y1 > D_00307F44 - 1) {
        y1 = D_00307F44 - 1;
    }
    i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    D_00580928[i].cmd.id.d = GS_REG_SCISSOR_2;
    D_00580920 = i + 1;
}

void Sg_GsSCISSOR(int x0, int x1, int y0, int y1)
{
    s32 i;

    if (x0 < 0) {
        x0 = 0;
    }
    if (x1 > D_00307F40 - 1) {
        x1 = D_00307F40 - 1;
    }
    if (y0 < 0) {
        y0 = 0;
    }
    if (y1 > D_00307F44 - 1) {
        y1 = D_00307F44 - 1;
    }
    i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    D_00580928[i].cmd.id.d = GS_REG_SCISSOR_1;
    D_00580920 = i + 1;
}

void Sg_GsXYOFFSET2(int x, int y)
{
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw =
        SCE_GS_SET_XYOFFSET(0x8000 - ((D_00307F40 / 2 + x) << 4), 0x8000 - ((D_00307F44 / 2 + y) << 4));
    D_00580928[i].cmd.id.d = GS_REG_XYOFFSET_2;
    D_00580920 = i + 1;
}

void Sg_GsXYOFFSET(int x, int y)
{
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw =
        SCE_GS_SET_XYOFFSET(0x8000 - ((D_00307F40 / 2 + x) << 4), 0x8000 - ((D_00307F44 / 2 + y) << 4));
    D_00580928[i].cmd.id.d = GS_REG_XYOFFSET_1;
    D_00580920 = i + 1;
}

void func_0011DEB0(int x, int y, int w)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.q.raw =
        SCE_GS_SET_XYOFFSET(0x8000 - ((x + 0x100) << 4), 0x8000 - ((y + 0xD0) << 4) + w);
    D_00580928[i].cmd.id.d = GS_REG_XYOFFSET_2;
    D_00580920 = i + 1;
}

void func_0011DF08(s64 v)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.q.raw = v;
    D_00580928[i].cmd.id.d = 0x45;
    D_00580920 = i + 1;
}

void func_0011DF38(void)
{
    s32 i = D_00580920;

    D_00580928[i].cmd.q.raw = -4;
    D_00580928[i].cmd.id.d = 0x44;
    D_00580920 = i + 1;
}

void func_0011DF70(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw =
        SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst);
    D_00580928[i].cmd.id.d = GS_REG_TEST_1;
    D_00580920 = i + 1;
}

void func_0011DFD8(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    s32 i = D_00580920;
    D_00580928[i].cmd.q.raw =
        SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst);
    D_00580928[i].cmd.id.d = GS_REG_TEST_2;
    D_00580920 = i + 1;
}

void func_0011E040(int a, int b, int c, int d, int fix)
{
    s32 i;

    sgClearQword(&D_00580928[D_00580920].data.ul128);
    i = D_00580920;
    D_00580928[i].cmd.q.raw = SCE_GS_SET_ALPHA(a, b, c, d, fix);
    D_00580928[i].cmd.id.d = GS_REG_ALPHA_1;
    D_00580920 = i + 1;
}

void Sg_GsTexHokan(int on)
{
    if (on) {
        D_00580928[D_00580920].cmd.q.raw = 0x25;
    } else {
        D_00580928[D_00580920].cmd.q.raw = 5;
    }
    D_00580928[D_00580920++].cmd.id.d = GS_REG_TEX1_1;
}

void Sg_GsXYZF2(int x, int y)
{
    s32 ox = (0x1000 - D_00307F40) / 2;
    s32 oy = (0x1000 - D_00307F44) / 2;
    s32 i = D_00580920;

    D_00580928[i].cmd.id.d = 4;
    D_00580928[i].cmd.q.v.x = (x + ox) << 4;
    D_00580928[i].cmd.q.v.y = (y + oy) << 4;
    D_00580928[i].cmd.q.v.z = 0;
    D_00580920 = i + 1;
}

void func_0011E180(int x, int y, int z)
{
    s32 ox = (0x1000 - D_00307F40) / 2;
    s32 oy = (0x1000 - D_00307F44) / 2;
    s32 i = D_00580920;

    D_00580928[i].cmd.q.v.x = (x + ox) << 4;
    D_00580928[i].cmd.q.v.y = (y + oy) << 4;
    D_00580928[i].cmd.q.v.z = z;
    D_00580928[i].cmd.id.d = 4;
    D_00580920 = i + 1;
}

void Sg_GsXYZF2L(int arg0, int arg1, s32 arg2) {
    D_00580928[D_00580920].cmd.q.v.x = arg0;
    D_00580928[D_00580920].cmd.q.v.y = arg1;
    D_00580928[D_00580920].cmd.q.v.z = 0;
    if (arg2 < 0) {
        D_00580928[D_00580920].cmd.id.d = 0xC;
    } else {
        D_00580928[D_00580920].cmd.id.d = 4;
    }
    D_00580920++;
}

void Sg_GsXYZF2V(int x, int y, int z)
{
    s32 ox = (0x1000 - D_00307F40) / 2;
    s32 oy = (0x1000 - D_00307F44) / 2;
    s32 i = D_00580920;

    D_00580928[i].cmd.q.v.x = (x + ox) << 4;
    D_00580928[i].cmd.q.v.y = (y + oy) << 4;
    D_00580928[i].cmd.q.v.z = z;
    D_00580928[i].cmd.id.d = 4;
    D_00580920 = i + 1;
}
