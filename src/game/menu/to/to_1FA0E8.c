/* tu_223 0x1fa0e8-0x2004d0: low; ~locNameTmpSetLanguage (config/tu_map.tsv) */
#include "common.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_work_addr.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_panel.h"
#include "ffx/op_pad.h"

void *TOAdpWindowPlainXY2(void *list, int x0, int y0, int w, int h)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(0xC8)->parts;

    w -= x0;
    h -= y0;
    list = TOAddPktShapeXYWHC2(list, 0xC8, x0, y0, 0, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    list = TOAddPktShapeXYWHC2(list, 0xC9, x0 + t->w, y0, w - t->w, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    list = TOAddPktShapeXYWHC2(list, 0xCA, x0, y0 + t->h, 0, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    return TOAddPktShapeXYWHC2(list, 0xCB, x0 + t->w, y0 + t->h, w - t->w, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
}

void *TOAdpWindowPlain(void *list, int x, int y, int w, int h)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(0xC8)->parts;

    list = TOAddPktShapeXYWHC2(list, 0xC8, x, y, 0, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    list = TOAddPktShapeXYWHC2(list, 0xC9, x + t->w, y, w - t->w, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    list = TOAddPktShapeXYWHC2(list, 0xCA, x, y + t->h, 0, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    return TOAddPktShapeXYWHC2(list, 0xCB, x + t->w, y + t->h, w - t->w, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
}

void *TOAdpWindowFrame(void *list, int x, int y, int w, int h, u32 c0, u32 c1)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(0xC8)->parts;

    list = TOAddPktShapeXYWHC2(list, 0xC8, x, y, 0, 0, c0, c0);
    list = TOAddPktShapeXYWHC2(list, 0xC9, x + t->w, y, w - t->w, 0, c0, c1);
    list = TOAddPktShapeXYWHC2(list, 0xCA, x, y + t->h, 0, h - t->h, c0, c0);
    return TOAddPktShapeXYWHC2(list, 0xCB, x + t->w, y + t->h, w - t->w, h - t->h, c0, c1);
}

void TOMkpWindowPlainXY2(int x0, int y0, int w, int h)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(0xC8)->parts;

    w -= x0;
    h -= y0;
    TOMkpShapeXYWHC2(0xC8, x0, y0, 0, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    TOMkpShapeXYWHC2(0xC9, x0 + t->w, y0, w - t->w, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    TOMkpShapeXYWHC2(0xCA, x0, y0 + t->h, 0, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    TOMkpShapeXYWHC2(0xCB, x0 + t->w, y0 + t->h, w - t->w, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    TOCtrlPkt();
}

void TOMkpShapePartIndexXYWHC2(int id, int x, int y, int w, int h, int c0, int c1);

void TOMkpWindowPlain(int x, int y, int w, int h)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(0xC8)->parts;
    int partX, partY, partW; /* place and width of the part drawn next */

    if (w < 16) {
        t = TOGetEasyShapeAdrs(0xC8)->parts;
        partX = x;
        partY = y;
        partW = w;
        TOMkpShapePartIndexXYWHC2(0xC8, partX, partY, partW, t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
        partX = x;
        partY = y + t->h;
        partW = w;
        TOMkpShapePartIndexXYWHC2(0xCA, partX, partY, partW, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    } else {
        partX = x;
        partY = y;
        partW = 0;
        TOMkpShapeXYWHC2(0xC8, partX, partY, partW, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
        partX = x + t->w;
        partY = y;
        partW = w - t->w;
        TOMkpShapeXYWHC2(0xC9, partX, partY, partW, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
        partX = x;
        partY = y + t->h;
        partW = 0;
        TOMkpShapeXYWHC2(0xCA, partX, partY, partW, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
        partX = x + t->w;
        partY = y + t->h;
        partW = w - t->w;
        TOMkpShapeXYWHC2(0xCB, partX, partY, partW, h - t->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    }
    TOCtrlPkt();
}

void TOMkpWindowFrame(int x, int y, int w, int h, int c0, int c1)
{
    MenuShapePart *t;

    if (w < 16) {
        w = 16;
    }
    t = TOGetEasyShapeAdrs(0xC8)->parts;
    TOMkpShapeXYWHC2(0xC8, x, y, 0, 0, c0, c0);
    TOMkpShapeXYWHC2(0xC9, x + t->w, y, w - t->w, 0, c0, c1);
    TOMkpShapeXYWHC2(0xCA, x, y + t->h, 0, h - t->h, c0, c0);
    TOMkpShapeXYWHC2(0xCB, x + t->w, y + t->h, w - t->w, h - t->h, c0, c1);
    TOCtrlPkt();
}

void TOMkpBtlWindowFrame(int x, int y, int w, int h)
{
    int partY; /* y of the part drawn next */

    partY = y;
    TOMkpShapeXYWHC2(0x194, x, partY, w, h, 0x80808080, 0x80808080);
    TOMkpShapeXYWHC2(0x190, x, partY, 0, 0, 0x80808080, 0x80808080);
    TOMkpShapeXYWHC2(0x191, x, partY, 0, h, 0x80808080, 0x80808080);
    partY = y + h;
    TOMkpShapeXYWHC2(0x192, x, partY, 0, 0, 0x80808080, 0x80808080);
    partY = y;
    TOMkpShapeXYWHC2(0x193, x, partY, w, 0, 0x80808080, 0x80808080);
    partY = y + h;
    TOMkpShapeXYWHC2(0x195, x, partY, w, 0, 0x80808080, 0x80808080);
    partY = y;
    TOMkpShapeXYWHC2(0x196, x + w, partY, 0, 0, 0x80808080, 0x80808080);
    TOMkpShapeXYWHC2(0x197, x + w, partY, 0, h, 0x80808080, 0x80808080);
    partY = y + h;
    TOMkpShapeXYWHC2(0x198, x + w, partY, 0, 0, 0x80808080, 0x80808080);
    TOCtrlPkt();
}

/* GS display-list helpers: wrappers appending SCE_GS_SET_* packets at the cursor g_TOPktCursor.
 * Module name unknown (no source-file string found nearby). */

void TOMkpWindowSheetBlit(int u0, int v0, int w, int h, int x0, int y0)
{
    GIF_AD_TAG(5);
    TOGsTEXFLUSH();
    TOGsSCISSOR(0, 0x1FF, 0, 0x19F);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = 0x50AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(u0, v0);
    TOGsXYZ2Offset(x0, y0);
    TOGsXY2(u0 + w + 1, v0 + h + 1);
    TOGsXYZ2Offset(x0 + w + 1, y0 + h + 1);
    TOCtrlPkt();
}

void TOMkpSetEnvBtlWindow(void)
{
    GIF_CUR()->ul64[0] = 0x1000000000000006UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    TOGsTEXFLUSH();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    TOCtrlPkt();
}

void TOMakePktButtonIconBox(u8 kind, s16 x, s16 y)
{
    TOMakePktBoxXY2RGBA(x, y, x + 16, y + 14, 0x20, 0x20, 0x80, 0x80);
}

void TOMkpIconSprite(int x, int y, int idx)
{
    g_TOPktCursor = TOAdpIconSprite(g_TOPktCursor, x, y, idx);
    TOCtrlPkt();
}

void TOMkpActiveChrCursor(int x0, int y0, int x1, int y1, int x2, int y2, u32 baseColor, u32 tipColor)
{
    GIF_CUR()->ul64[0] = 0x80A5C00000008001UL;
    GIF_CUR()->ul64[1] = 0x414141EE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    TOGsDirectRGBA(tipColor);
    TOGsXYZOffset(x0, y0, 1);
    TOGsDirectRGBA(baseColor);
    TOGsXYZOffset(x1, y1, 1);
    TOGsDirectRGBA(baseColor);
    TOGsXYZOffset(x2, y2, 1);
    TOCtrlPkt();
}

void TOAdpFRAME_AtCursor(int fbp, int fbw, int psm, int fbmsk)
{
    g_TOPktCursor = TOAdpFRAME(g_TOPktCursor, fbp, fbw, psm, fbmsk);
}

void TOAdpXYOFFSET_AtCursor(int x, int y)
{
    g_TOPktCursor = TOAdpXYOFFSET(g_TOPktCursor, x, y);
}

void TOAdpTEXFLUSH_AtCursor(void)
{
    g_TOPktCursor = TOAdpTEXFLUSH(g_TOPktCursor);
}

void TOAdpALPHA_AtCursor(int a, int b, int c, int d, int fix)
{
    g_TOPktCursor = TOAdpALPHA(g_TOPktCursor, a, b, c, d, fix);
}

void TOAdpSCISSOR_AtCursor(int x0, int x1, int y0, int y1)
{
    g_TOPktCursor = TOAdpSCISSOR(g_TOPktCursor, x0, x1, y0, y1);
}

void TOAdpTEST_AtCursor(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    g_TOPktCursor = TOAdpTEST(g_TOPktCursor, ate, atst, aref, afail, date, datm, zte, ztst);
}

void TOAdpTEX0_AtCursor(int tbp0, int tbw, int psm, int tw, int th, int tcc, int tfx, int cbp, int cpsm, int csm, int csa, int cld)
{
    g_TOPktCursor = TOAdpTEX0(g_TOPktCursor, tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld);
}

void TOAdpTEX1_AtCursor(int lcm, int mxl, int mmag, int mmin, int mtba, int l, int k)
{
    g_TOPktCursor = TOAdpTEX1(g_TOPktCursor, lcm, mxl, mmag, mmin, mtba, l, k);
}

void TOAdpCLAMP_AtCursor(int wms, int wmt, int minu, int maxu, int minv, int maxv)
{
    g_TOPktCursor = TOAdpCLAMP(g_TOPktCursor, wms, wmt, minu, maxu, minv, maxv);
}

void TOAdpCOLCLAMP_AtCursor(u64 colclamp)
{
    g_TOPktCursor = TOAdpCOLCLAMP(g_TOPktCursor, colclamp);
}

void TOAdpXY2_AtCursor(s32 x, s32 y)
{
    g_TOPktCursor = TOAdpXY2(g_TOPktCursor, x, y);
}

void TOAdpWords4_AtCursor(s32 a, s32 b, s32 c, s32 d)
{
    g_TOPktCursor = TOAdpWords4(g_TOPktCursor, a, b, c, d);
}

void TOAdpGsDirectRGBA_AtCursor(u32 rgba)
{
    g_TOPktCursor = TOAdpGsDirectRGBA(g_TOPktCursor, rgba);
}

void TOAdpXYZ2Offset_AtCursor(s32 x, s32 y)
{
    g_TOPktCursor = TOAdpXYZ2Offset(g_TOPktCursor, x, y);
}

void TOAdpXYZOffset_AtCursor(s32 x, s32 y, s32 z)
{
    g_TOPktCursor = TOAdpXYZOffset(g_TOPktCursor, x, y, z);
}

void TOAdpFBA_AtCursor(u64 fba)
{
    g_TOPktCursor = TOAdpFBA(g_TOPktCursor, fba);
}

void TOGsFRAME(int fbp, int fbw, int psm, int fbmsk)
{
    g_TOPktCursor = TOAdpFRAME(g_TOPktCursor, fbp, fbw, psm, fbmsk);
}

void TOGsXYOFFSET(int x, int y)
{
    g_TOPktCursor = TOAdpXYOFFSET(g_TOPktCursor, x, y);
}

void TOGsTEXFLUSH(void)
{
    g_TOPktCursor = TOAdpTEXFLUSH(g_TOPktCursor);
}

void TOGsALPHA(int a, int b, int c, int d, int fix)
{
    g_TOPktCursor = TOAdpALPHA(g_TOPktCursor, a, b, c, d, fix);
}

void TOGsSCISSOR(int x0, int x1, int y0, int y1)
{
    g_TOPktCursor = TOAdpSCISSOR(g_TOPktCursor, x0, x1, y0, y1);
}

void TOGsTEST(int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    g_TOPktCursor = TOAdpTEST(g_TOPktCursor, ate, atst, aref, afail, date, datm, zte, ztst);
}

void TOGsTEX0(int tbp0, int tbw, int psm, int tw, int th, int tcc, int tfx, int cbp, int cpsm, int csm, int csa, int cld)
{
    g_TOPktCursor = TOAdpTEX0(g_TOPktCursor, tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld);
}

void TOGsTEX1(int lcm, int mxl, int mmag, int mmin, int mtba, int l, int k)
{
    g_TOPktCursor = TOAdpTEX1(g_TOPktCursor, lcm, mxl, mmag, mmin, mtba, l, k);
}

void TOGsCLAMP(int wms, int wmt, int minu, int maxu, int minv, int maxv)
{
    g_TOPktCursor = TOAdpCLAMP(g_TOPktCursor, wms, wmt, minu, maxu, minv, maxv);
}

void TOGsCOLCLAMP(u64 colclamp)
{
    g_TOPktCursor = TOAdpCOLCLAMP(g_TOPktCursor, colclamp);
}

void TOGsXY2(s32 x, s32 y)
{
    g_TOPktCursor = TOAdpXY2(g_TOPktCursor, x, y);
}

void TOGsXYFrac(s32 x, s32 xo, s32 y, s32 yo)
{
    g_TOPktCursor = TOAdpXYFrac(g_TOPktCursor, x, xo, y, yo);
}

void TOGsWords4(s32 a, s32 b, s32 c, s32 d)
{
    g_TOPktCursor = TOAdpWords4(g_TOPktCursor, a, b, c, d);
}

void TOGsDirectRGBA(u32 rgba)
{
    g_TOPktCursor = TOAdpGsDirectRGBA(g_TOPktCursor, rgba);
}

void TOGsDirectRGBA2(u32 rgba)
{
    g_TOPktCursor = TOAdpGsDirectRGBA(g_TOPktCursor, rgba);
}

void TOGsXYZ2Offset(s32 x, s32 y)
{
    g_TOPktCursor = TOAdpXYZ2Offset(g_TOPktCursor, x, y);
}

void TOGsXYZOffset(s32 x, s32 y, s32 z)
{
    g_TOPktCursor = TOAdpXYZOffset(g_TOPktCursor, x, y, z);
}

void TOGsXYZWOffset(s32 x, s32 y, s32 z, s32 w)
{
    g_TOPktCursor = TOAdpXYZWOffset(g_TOPktCursor, x, y, z, w);
}

void TOGsWords2Reg10(s32 a, s32 b)
{
    g_TOPktCursor = TOAdpWords2Reg10(g_TOPktCursor, a, b);
}

void TOGsWords3(s32 a, s32 b, s32 c)
{
    g_TOPktCursor = TOAdpWords3(g_TOPktCursor, a, b, c);
}

void TOGsFBA(u64 fba)
{
    g_TOPktCursor = TOAdpFBA(g_TOPktCursor, fba);
}

void TOGsZBUF(int zbp, int psm, int zmsk)
{
    g_TOPktCursor = TOAdpZBUF(g_TOPktCursor, zbp, psm, zmsk);
}

void TOGsFOG(int fog)
{
    g_TOPktCursor = TOAdpFOG(g_TOPktCursor, fog);
}

void TOGsFOGCOL(int r, int g, int b)
{
    g_TOPktCursor = TOAdpFOGCOL(g_TOPktCursor, r, g, b);
}

void TOSetPktSide(int mode)
{
    mode--;
    if ((u32)mode < 2) {
        g_TOPktSide = mode;
    }
}

GsAdPacket *TOAdpFRAME(GsAdPacket *p, int fbp, int fbw, int psm, int fbmsk)
{
    p->data = SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk);
    p->reg = GS_REG_FRAME_1;
    return p + 1;
}

GsAdPacket *TOAdpXYOFFSET(GsAdPacket *p, int x, int y)
{
    p->data = SCE_GS_SET_XYOFFSET(x, y);
    p->reg = GS_REG_XYOFFSET_1;
    return p + 1;
}

GsAdPacket *TOAdpTEXFLUSH(GsAdPacket *p)
{
    p->data = 0;
    p->reg = GS_REG_TEXFLUSH;
    return p + 1;
}

GsAdPacket *TOAdpALPHA(GsAdPacket *p, int a, int b, int c, int d, int fix)
{
    p->data = SCE_GS_SET_ALPHA(a, b, c, d, fix);
    p->reg = GS_REG_ALPHA_1;
    return p + 1;
}

GsAdPacket *TOAdpSCISSOR(GsAdPacket *p, int x0, int x1, int y0, int y1)
{
    p->data = SCE_GS_SET_SCISSOR(x0, x1, y0, y1);
    p->reg = GS_REG_SCISSOR_1;
    return p + 1;
}

GsAdPacket *TOAdpTEST(GsAdPacket *p, int ate, int atst, int aref, int afail, int date, int datm, int zte, int ztst)
{
    p->data = SCE_GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst);
    p->reg = GS_REG_TEST_1;
    return p + 1;
}

/* GS A+D / quad packet builders (SCE_GS_SET_FRAME/ALPHA/TEST/TEX0/... equivalents).
 * Module name unknown. */

GsAdPacket *TOAdpTEX0(GsAdPacket *p, int tbp0, int tbw, int psm, int tw, int th, int tcc, int tfx, int cbp, int cpsm, int csm, int csa, int cld)
{
    p->data = SCE_GS_SET_TEX0(tbp0, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld);
    p->reg = GS_REG_TEX0_1;
    return p + 1;
}

GsAdPacket *TOAdpTEX1(GsAdPacket *p, int lcm, int mxl, int mmag, int mmin, int mtba, int l, int k)
{
    p->data = SCE_GS_SET_TEX1(lcm, mxl, mmag, mmin, mtba, l, k);
    p->reg = GS_REG_TEX1_1;
    return p + 1;
}

GsAdPacket *TOAdpCLAMP(GsAdPacket *p, int wms, int wmt, int minu, int maxu, int minv, int maxv)
{
    p->data = SCE_GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv);
    p->reg = GS_REG_CLAMP_1;
    return p + 1;
}

GsAdPacket *TOAdpCOLCLAMP(GsAdPacket *p, u64 colclamp)
{
    p->data = colclamp;
    p->reg = GS_REG_COLCLAMP;
    return p + 1;
}

Quad32 *TOAdpXY2(Quad32 *p, s32 x, s32 y)
{
    p->w[0] = (x << 4) + 8;
    p->w[1] = (y << 4) + 8;
    return p + 1;
}

Quad32 *TOAdpXYFrac(Quad32 *p, s32 x, s32 xo, s32 y, s32 yo)
{
    p->w[0] = (x << 4) + xo;
    p->w[1] = (y << 4) + yo;
    return p + 1;
}

Quad32 *TOAdpWords4(Quad32 *p, s32 a, s32 b, s32 c, s32 d)
{
    p->w[0] = a;
    p->w[1] = b;
    p->w[2] = c;
    p->w[3] = d;
    return p + 1;
}

Quad32 *TOAdpGsDirectRGBA(Quad32 *p, u32 rgba)
{
    p->w[0] = rgba & 0xFF;
    p->w[1] = (rgba >> 8) & 0xFF;
    p->w[2] = (rgba >> 16) & 0xFF;
    p->w[3] = rgba >> 24;
    return p + 1;
}

Quad32 *TOAdpWords2Reg10(Quad32 *p, s32 a, s32 b)
{
    p->w[0] = a;
    p->w[1] = b;
    p->w[2] = 0x10;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpWords3(Quad32 *p, s32 a, s32 b, s32 c)
{
    p->w[0] = a;
    p->w[1] = b;
    p->w[2] = c;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpXYZ2Offset(Quad32 *p, s32 x, s32 y)
{
    p->w[0] = (x + 0x700) << 4;
    p->w[1] = (y + 0x730) << 4;
    p->w[2] = 0x10;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpXYZOffset(Quad32 *p, s32 x, s32 y, s32 z)
{
    p->w[0] = (x + 0x700) << 4;
    p->w[1] = (y + 0x730) << 4;
    p->w[2] = z << 4;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpXYZWOffset(Quad32 *p, s32 x, s32 y, s32 z, s32 w)
{
    p->w[0] = (x + 0x700) << 4;
    p->w[1] = (y + 0x730) << 4;
    p->w[2] = z << 4;
    p->w[3] = w << 4;
    return p + 1;
}

GsAdPacket *TOAdpFBA(GsAdPacket *p, u64 fba)
{
    p->data = fba;
    p->reg = GS_REG_FBA_1;
    return p + 1;
}

GsAdPacket *TOAdpZBUF(GsAdPacket *p, int zbp, int psm, int zmsk)
{
    p->data = SCE_GS_SET_ZBUF(zbp, psm, zmsk);
    p->reg = GS_REG_ZBUF_1;
    return p + 1;
}

GsAdPacket *TOAdpFOG(GsAdPacket *p, int fog)
{
    p->data = (u64)fog << 56;
    p->reg = GS_REG_FOG;
    return p + 1;
}

GsAdPacket *TOAdpFOGCOL(GsAdPacket *p, int r, int g, int b)
{
    p->data = (u64)r | ((u64)g << 8) | ((u64)b << 16);
    p->reg = GS_REG_FOGCOL;
    return p + 1;
}

void TOMkpFBA(int fba)
{
    GIF_AD_TAG(1);
    GIF_CUR()->ul64[0] = fba;
    GIF_CUR()->ul64[1] = GS_REG_FBA_1;
    GIF_NEXT();
}

void func_001FBD00(void) {
}

void TOMkpZFillRectXY2(int x0, int y0, int x1, int y1, int z)
{
    GIF_CUR()->ul64[0] = 0x6023400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EEE;
    GIF_NEXT();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 0, 0, 2, 0, 0, 1, 1), GS_REG_TEST_1);
    TOGsWords4(0, 0, 0, 0);
    TOGsXYZOffset(x0, y0, z);
    TOGsXYZOffset(x1, y1, z);
    TOCtrlPkt();
}

void TOMkpVertBarStep10(int x, int y, int n)
{
    float dy;

    GIF_CUR()->ul64[0] = 0x1000000000000003UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = 0x30A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441;
    GIF_NEXT();
    dy = n * 10.0f;
    TOGsWords4(0xE3, 0xE3, 0xE3, 0x80);
    if (n == 0) {
        TOGsXYZ2Offset(x, y);
    } else {
        TOGsXYZ2Offset(x, (int)(y + dy));
    }
    if (n == 8) {
        TOGsXYZ2Offset(x + 2, y + 0xAC);
    } else {
        TOGsXYZ2Offset(x + 2, (int)(y + dy + 80.0f));
    }
    TOCtrlPkt();
}

void TOMkpScrollBar(int x, int y, int w, int h, int total, int page, int pos)
{
    int ix1;
    int ix2;
    int iy2;
    int iy1;
    double dx1;
    double dx2;
    double dy1;
    double dy2;
    int x2;
    int y2;

    x2 = x + w;
    y2 = y + h;
    ix1 = x + 1;
    iy1 = y + 1;
    ix2 = x2 - 1;
    iy2 = y2 - 1;
    dx1 = ix1;
    dy1 = iy1;
    dx2 = ix2;
    dy2 = iy2;

    if (page < total) {
        double step = (dy2 - dy1) / (double)total;
        dy1 += step * (double)pos;
        dy2 = dy1 + step * (double)page;
        if (pos == 0) {
            dy1 = iy1;
        }
        if (pos + page >= total) {
            dy2 = iy2;
        }
        TOMakePktBoxXY2RGBA(x, y, x2, y2, 0x70, 0x70, 0x70, 0x80);
        TOMakePktBoxXY2RGBA(ix1, iy1, ix2, iy2, 0, 0, 0, 0x80);
        TOMakePktBoxXY2RGBA((int)dx1, (int)dy1, (int)dx2, (int)dy2, 0xC0, 0xC0, 0xC0, 0x80);
        TOCtrlPkt();
    }
}

void TOMkpSheetBSprite32x11Scale(int x, int y, int scale, int alpha)
{
    float fx, fy, x0, y0, x1, y1, dw, dh;

    GIF_CUR()->ul64[0] = 0x1000000000000004UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    fx = x;
    fy = y;
    dw = ((scale * 32) / 100) * 0.5f;
    dh = ((scale * 11) / 100) * 0.5f;
    x0 = fx - dw;
    x1 = fx + dw;
    y0 = fy - dh;
    y1 = fy + dh;
    GIF_CUR()->ul64[0] = 0x50AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0xDF, 0x8D);
    TOGsXYZ2Offset((int)x0, (int)y0);
    TOGsXY2(0xFF, 0x98);
    TOGsXYZ2Offset((int)x1, (int)y1);
    TOCtrlPkt();
}

void TOMkpPadButtonState(int x, int y)
{
    s16 bx;
    s16 by;

    if (toPad.hold & 0xF000) {
        if (toPad.hold & OP_PAD_UP) {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP, x, y);
        }
        if (toPad.hold & OP_PAD_RIGHT) {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT, x, y);
        }
        if (toPad.hold & OP_PAD_DOWN) {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN, x, y);
        }
        if (toPad.hold & OP_PAD_LEFT) {
            TOMkpShapeXY(MENU_SHAPE_PAD_LEFT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_LEFT, x, y);
        }
    } else {
        if (toPad.leftY < 0x40) {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP, x, y);
        }
        if (toPad.leftX >= 0xC1) {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT, x, y);
        }
        if (toPad.leftY >= 0xC1) {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN, x, y);
        }
        if (toPad.leftX < 0x40) {
            TOMkpShapeXY(MENU_SHAPE_PAD_LEFT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_LEFT, x, y);
        }
    }

    bx = x + 0x14;
    by = y;
    if (toPad.hold & OP_PAD_TRIANGLE) {
        TOMkpShapeXY(MENU_SHAPE_PAD_TRIANGLE, bx, by);
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 1) {
        if (toPad.hold & OP_PAD_CIRCLE) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CROSS, bx + 0x12, by);
        }
        if (toPad.hold & OP_PAD_CROSS) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CIRCLE, bx + 0x24, by);
        }
    } else {
        if (toPad.hold & OP_PAD_CIRCLE) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CIRCLE, bx + 0x12, by);
        }
        if (toPad.hold & OP_PAD_CROSS) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CROSS, bx + 0x24, by);
        }
    }
    if (toPad.hold & OP_PAD_SQUARE) {
        TOMkpShapeXY(MENU_SHAPE_PAD_SQUARE, bx + 0x36, by);
    }

    bx = x;
    by = y + 0x14;
    if (toPad.hold & OP_PAD_L1) {
        TOMkpShapeXY(MENU_SHAPE_PAD_L1, bx, by);
    }
    if (toPad.hold & OP_PAD_R1) {
        TOMkpShapeXY(MENU_SHAPE_PAD_R1, bx + 0x18, by);
    }
    if (toPad.hold & OP_PAD_L2) {
        TOMkpShapeXY(MENU_SHAPE_PAD_L2, bx + 0x30, by);
    }
    if (toPad.hold & OP_PAD_R2) {
        TOMkpShapeXY(MENU_SHAPE_PAD_R2, bx + 0x48, by);
    }
    if (toPad.hold & OP_PAD_START) {
        TOMkpShapeXY(MENU_SHAPE_PAD_START, bx + 0x60, by);
    }
    if (toPad.hold & OP_PAD_SELECT) {
        TOMkpShapeXY(MENU_SHAPE_PAD_SELECT, bx + 0x8E, by);
    }
    TOCtrlPkt();
}

void TOMkpPadButtonData(int buttons, int x, int y)
{
    u16 pad = buttons;
    if (pad & 0xF000) {
        if (pad & OP_PAD_UP) {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP, x, y);
        }
        if (pad & OP_PAD_RIGHT) {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT, x, y);
        }
        if (pad & OP_PAD_DOWN) {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN, x, y);
        }
        if (pad & OP_PAD_LEFT) {
            TOMkpShapeXY(MENU_SHAPE_PAD_LEFT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_LEFT, x, y);
        }
    }
    if (pad & OP_PAD_TRIANGLE) {
        TOMkpShapeXY(MENU_SHAPE_PAD_TRIANGLE, x, y);
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 1) {
        if (pad & OP_PAD_CIRCLE) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CROSS, x, y);
        }
        if (pad & OP_PAD_CROSS) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CIRCLE, x, y);
        }
    } else {
        if (pad & OP_PAD_CIRCLE) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CIRCLE, x, y);
        }
        if (pad & OP_PAD_CROSS) {
            TOMkpShapeXY(MENU_SHAPE_PAD_CROSS, x, y);
        }
    }
    if (pad & OP_PAD_SQUARE) {
        TOMkpShapeXY(MENU_SHAPE_PAD_SQUARE, x, y);
    }
    if (pad & OP_PAD_L1) {
        TOMkpShapeXY(MENU_SHAPE_PAD_L1, x, y);
    }
    if (pad & OP_PAD_R1) {
        TOMkpShapeXY(MENU_SHAPE_PAD_R1, x, y);
    }
    if (pad & OP_PAD_L2) {
        TOMkpShapeXY(MENU_SHAPE_PAD_L2, x, y);
    }
    if (pad & OP_PAD_R2) {
        TOMkpShapeXY(MENU_SHAPE_PAD_R2, x, y);
    }
    if (pad & OP_PAD_START) {
        TOMkpShapeXY(MENU_SHAPE_PAD_START, x, y);
    }
    if (pad & OP_PAD_SELECT) {
        TOMkpShapeXY(MENU_SHAPE_PAD_SELECT, x, y);
    }
    TOCtrlPkt();
}

void TOMkpPadShapeByIndex(int n, int x, int y)
{
    V4IconTbl dpad = g_TOPadDpadShapeIds;
    V4IconTbl2 buttons = g_TOPadButtonShapeIds;

    if (n >= 0) {
        TOMkpShapeXY(dpad.id[n][0], x, y);
        TOMkpShapeXY(dpad.id[n][1], x, y);
        TOMkpShapeXY(dpad.id[n][2], x, y);
        TOMkpShapeXY(dpad.id[n][3], x, y);
    }
    if ((u32)(n - 0x10) < 0x7F1) {
        TOMkpShapeXY(buttons.id[n - 0x10], x, y);
    }
    TOCtrlPkt();
}

void TOMkpBtlRatioNumber(float value, int x, int y, u32 rgba)
{
    char buf[0x10];
    int i;

    sprintf(buf, g_TOFmtFixed2, value);
    for (i = 0; i < 16 && buf[i] != 0; i++, x += 20) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            TOMkpShapeXYC2(buf[i] + 0x1B0, x, y, rgba, rgba);
        }
        if (buf[i] == '.') {
            TOMkpShapeXYC2(0x1DF, x, y, rgba, rgba);
        }
    }
    TOCtrlPkt();
}

void TOMkpBtlLimitLuluMidareCounter(int value, int x, int y, u32 rgba)
{
    char buf[0x10];
    int i;

    sprintf(buf, g_TOFmtDecimal2, value);
    for (i = 0; i < 8 && buf[i] != 0; i++, x += 16) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            TOMkpShapeXYC2(buf[i] + 0x1BA, x, y, rgba, rgba);
        }
    }
    TOCtrlPkt();
}


extern s32 g_TOMkpDBuffIndex;

void TOMkpSetFrameBase(void)
{
    SgDBuffDc *p = Sg_GetDBuffDC(&g_TOMkpDBuffIndex);

    if (g_TOMkpDBuffIndex & 1) {
        g_TODrawFbp = p->page[1].draw[0].bits.frame.FBP;
    } else {
        g_TODrawFbp = p->page[0].draw[0].bits.frame.FBP;
    }
    GIF_AD_TAG(1);
    TOGsFRAME(0, 8, SCE_GS_PSMCT32, 0);
}

void TOMkpRestoreFrame(void)
{
    GIF_AD_TAG(1);
    TOGsFRAME(g_TODrawFbp, 8, SCE_GS_PSMCT24, 0);
}

void TOMkpFrameBufSprite(int x0, int y0, int x1, int y1, int u0, int v0, int u1, int v1, int alpha)
{
    GIF_AD_TAG(4);
    TOGsTEXFLUSH();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0, 8, SCE_GS_PSMCT32, 9, 8, 1, 0, 0, SCE_GS_PSMCT32, 0, 0, 0), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = 0x50AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(u0, v0);
    TOGsXYZ2Offset(x0, y0);
    TOGsXY2(u1, v1);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

void TOMkpUiPrimLine(UiPrim *p)
{
    u32 c0 = p->col0;
    u32 c1 = p->col1;
    int r0 = c0 & 0xFF;
    int g0 = (c0 >> 8) & 0xFF;
    int b0 = (c0 >> 16) & 0xFF;
    int a0 = c0 >> 24;
    int r1 = c1 & 0xFF;
    int g1 = (c1 >> 8) & 0xFF;
    int b1 = (c1 >> 16) & 0xFF;
    int a1 = c1 >> 24;

    GIF_CUR()->ul64[0] = 0x60A4C00000008001UL;
    GIF_CUR()->ul64[1] = 0x4141EE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    TOGsWords4(r0, g0, b0, a0);
    TOGsXYZOffset(p->x, p->y, 1);
    TOGsWords4(r1, g1, b1, a1);
    TOGsXYZOffset(p->x2, p->y2, 1);
    TOCtrlPkt();
}

void TOSeqDrawRect(UiPrim *p)
{
    u32 c0 = p->col0;
    u32 c1 = p->col1;
    int r0 = c0 & 0xFF;
    int g0 = (c0 >> 8) & 0xFF;
    int b0 = (c0 >> 16) & 0xFF;
    int a0 = c0 >> 24;
    int r1 = c1 & 0xFF;
    int g1 = (c1 >> 8) & 0xFF;
    int b1 = (c1 >> 16) & 0xFF;
    int a1 = c1 >> 24;

    GIF_CUR()->ul64[0] = 0xA0A6400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141EEUL;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    TOGsWords4(r0, g0, b0, a0);
    TOGsXYZOffset(p->x, p->y, 1);
    TOGsWords4(r1, g1, b1, a1);
    TOGsXYZOffset(p->x + p->x2, p->y, 1);
    TOGsWords4(r0, g0, b0, a0);
    TOGsXYZOffset(p->x, p->y + p->y2, 1);
    TOGsWords4(r1, g1, b1, a1);
    TOGsXYZOffset(p->x + p->x2, p->y + p->y2, 1);
    TOCtrlPkt();
}

void TOMakePktSeqPrimLayout(UiPrim *p)
{
    MenuShape *shape;
    MenuShapePart *part;
    int tbp, cbp;
    u32 col;
    int r, g, b, a;
    u32 i;

    if (p->layout.u < 0xC8) {
        shape = TOGetWindowLayoutBank0(p->layout.u);
        part = shape->parts;
        tbp = 0x3E00;
        cbp = 0x2EA0;
    }
    if (p->layout.u >= 0xC8 && p->layout.u < 0x190) {
        shape = TOGetWindowLayoutBank0(p->layout.u - 0xC8);
        part = shape->parts;
        tbp = 0x3E00;
        cbp = 0x2EA0;
    }
    if (p->layout.u >= 0x190 && p->layout.u < 0x258) {
        shape = TOGetWindowLayoutBank1(p->layout.u - 0x190);
        part = shape->parts;
        tbp = 0x3F00;
        cbp = 0x2EA4;
    }
    col = p->col0;
    r = col & 0xFF;
    g = (col >> 8) & 0xFF;
    b = (col >> 16) & 0xFF;
    a = col >> 24;
    GIF_CUR()->ul64[0] = 0x3000000000000001UL;
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(tbp, 4, SCE_GS_PSMT8, 8, 8, 1, 0, cbp, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    for (i = 0; i < shape->count; i++, part++) {
        double dx0, dx1, dy0, dy1;
        int x0, x1, y0, y1;

        GIF_CUR()->ul64[0] = 0x60AB400000008001UL;
        GIF_CUR()->ul64[1] = 0x431431;
        GIF_NEXT();
        dx0 = part->dx;
        dx1 = part->dx + part->w;
        dy0 = part->dy;
        dy1 = part->dy + part->h;
        if (p->x2 != 100) {
            dx0 = (dx0 / 100.0) * p->x2;
            dx1 = (dx1 / 100.0) * p->x2;
        }
        if (p->y2 != 100) {
            dy0 = (dy0 / 100.0) * p->y2;
            dy1 = (dy1 / 100.0) * p->y2;
        }
        if (part->flipX == 1) {
            x0 = (int)dx1 + p->x;
            x1 = (int)dx0 + p->x;
        } else {
            x0 = (int)dx0 + p->x;
            x1 = (int)dx1 + p->x;
        }
        if (part->flipY == 1) {
            y0 = (int)dy1 + p->y;
            y1 = (int)dy0 + p->y;
        } else {
            y0 = (int)dy0 + p->y;
            y1 = (int)dy1 + p->y;
        }
        TOGsWords4(r, g, b, a);
        TOGsXY2(part->u, part->v);
        TOGsXYZOffset(x0, y0, 1);
        TOGsWords4(r, g, b, a);
        TOGsXY2(part->u + (part->w - 1), part->v + (part->h - 1));
        TOGsXYZOffset(x1, y1, 1);
    }
    TOCtrlPkt();
}

void TOMakePktSeqPrimMes(UiPrim *p)
{
    TOMkpEasyStrFontM(g_TOSeqPrimMesTestStr, p->x, p->y);
    TOCtrlPkt();
}

void TOMakePktSeqPrimFunc(UiPrim *p)
{
    TOBtlDrawChangeSeqAnm0(p->anim, p->x, p->y);
    TOCtrlPkt();
}

MenuShape *TOGetShapeFromBank(MenuShapeBank *tbl, u32 index)
{
    if (index >= tbl->count) {
        return 0;
    }
    return (MenuShape *)((u8 *)tbl + tbl->offset[index]);
}

MenuShape *TOGetWindowLayoutBank0(u32 id)
{
    return TOGetShapeFromBank(&g_TOShapeBank0, id);
}

MenuShape *TOGetWindowLayoutBank1(u32 id)
{
    return TOGetShapeFromBank(&g_TOShapeBank1, id);
}

MenuShape *TOGetWindowLayoutBank2(u32 id)
{
    return TOGetShapeFromBank(&g_TOShapeBank2, id);
}

MenuShape *TOGetEasyShapeAdrs(u32 id)
{
    MenuShape *shape; /* left unset when id is out of every range, as in the original */

    if (id < 0xC7) {
        shape = TOGetWindowLayoutBank0(id);
    }
    if (id - 0xC8 < 0xC7) {
        shape = TOGetWindowLayoutBank0(id - 0xC8);
    }
    if (id - 0x190 < 0xC7) {
        shape = TOGetWindowLayoutBank1(id - 0x190);
    }
    if (id - 0x258 < 0x32) {
        shape = TOGetWindowLayoutBank2(id - 0x258);
    }
    return shape;
}

GsAdPacket * TOAdpSetShapeSheetA_thunk(GsAdPacket *p)
{
    return TOAdpSetShapeSheetA(p);
}

GsAdPacket *TOAdpSetShapeSheetA(GsAdPacket *p)
{
    p->data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->reg = 0xEEE;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    return TOAdpTEX0(p, 0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1);
}

GsAdPacket *TOAdpSetShapeSheetB(GsAdPacket *p)
{
    p->data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->reg = 0xEEE;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    return TOAdpTEX0(p, 0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 1);
}

GsAdPacket *TOAdpSetShapeSheetC(GsAdPacket *p)
{
    p->data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 4);
    p->reg = 0xEEEE;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    p = TOAdpTEX0(p, 0x3DC0, 4, SCE_GS_PSMT8, 8, 7, 1, 0, 0x2ECC, SCE_GS_PSMCT32, 0, 0, 2);
    return TOAdpTEX0(p, 0x3DC0, 4, SCE_GS_PSMT4, 8, 7, 1, 0, 0x2ECC, SCE_GS_PSMCT32, 0, 2, 0);
}

void *TOAdpShapePartIndexXYWHC2(void *list, int id, int x, int y, int w, int h, int c0, int c1)
{
    Qword *p = list;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;
    int x0, x1, y0, y1;

    if (w == 0 || h == 0) {
        return p;
    }
    if ((u32)id < 0xC7) {
        p = (Qword *)TOAdpSetShapeSheetA_thunk((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank0(id);
    }
    if ((u32)(id - 0xC8) < 0xC7) {
        p = (Qword *)TOAdpSetShapeSheetA((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank0(id - 0xC8);
    }
    if ((u32)(id - 0x190) < 0xC7) {
        p = (Qword *)TOAdpSetShapeSheetB((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank1(id - 0x190);
    }
    if ((u32)(id - 0x258) < 0x32) {
        p = (Qword *)TOAdpSetShapeSheetC((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank2(id - 0x258);
    }
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        if (part->flipX == 1) {
            x0 = part->dx + x + w;
            x1 = part->dx + x;
        } else {
            x0 = part->dx + x;
            x1 = x0 + w;
        }
        if (part->flipY == 1) {
            y0 = part->dy + y + h;
            y1 = part->dy + y;
        } else {
            y0 = part->dy + y;
            y1 = y0 + h;
        }
        p->ul64[0] = 0xC0AE400000008001UL;
        p->ul64[1] = 0x431431431431UL;
        p++;
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c0);
        p->ui32[0] = (part->u << 4) + 8;
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c1);
        p->ui32[0] = ((part->u + w - 1) << 4) + 8;
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c0);
        p->ui32[0] = (part->u << 4) + 8;
        p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y1);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c1);
        p->ui32[0] = ((part->u + w - 1) << 4) + 8;
        p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y1);
    }
    return p;
}

void TOMkpShapePartIndexXYWHC2(int id, int x, int y, int w, int h, int c0, int c1)
{
    g_TOPktCursor = TOAdpShapePartIndexXYWHC2(g_TOPktCursor, id, x, y, w, h, c0, c1);
    TOCtrlPkt();
}

void *TOAdpEasyShapeXYWHC2(void *list, int id, int x, int y, int w, int h, u32 c0, u32 c1)
{
    Qword *p = list;
    MenuShape *shape;
    MenuShapePart *part;
    int pw, ph;
    u32 i;
    int x0, x1, y0, y1;

    if ((u32)id < 0xC7) {
        p = (Qword *)TOAdpSetShapeSheetA_thunk((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank0(id);
    }
    if ((u32)(id - 0xC8) < 0xC7) {
        p = (Qword *)TOAdpSetShapeSheetA((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank0(id - 0xC8);
    }
    if ((u32)(id - 0x190) < 0xC7) {
        p = (Qword *)TOAdpSetShapeSheetB((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank1(id - 0x190);
    }
    if ((u32)(id - 0x258) < 0x32) {
        p = (Qword *)TOAdpSetShapeSheetC((GsAdPacket *)p);
        shape = TOGetWindowLayoutBank2(id - 0x258);
    }
    part = shape->parts;
    pw = w;
    ph = h;
    for (i = 0; i < shape->count; i++, part++) {
        if (w == 0) {
            pw = part->w;
        }
        if (h == 0) {
            ph = part->h;
        }
        if (part->flipX == 1) {
            x0 = part->dx + x + pw;
            x1 = part->dx + x;
        } else {
            x0 = part->dx + x;
            x1 = x0 + pw;
        }
        if (part->flipY == 1) {
            y0 = part->dy + y + ph;
            y1 = part->dy + y;
        } else {
            y0 = part->dy + y;
            y1 = y0 + ph;
        }
        p->ul64[0] = 0xC0AE400000008001UL;
        p->ul64[1] = 0x431431431431UL;
        p++;
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c0);
        p->ui32[0] = (part->u << 4) + 8;
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c1);
        if (w == 0) {
            p->ui32[0] = ((part->u + part->w) << 4) + 8;
        } else {
            p->ui32[0] = ((part->u + part->w - 1) << 4) + 8;
        }
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c0);
        p->ui32[0] = (part->u << 4) + 8;
        if (h == 0) {
            p->ui32[1] = ((part->v + part->h) << 4) + 8;
        } else {
            p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        }
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y1);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, c1);
        if (w == 0) {
            p->ui32[0] = ((part->u + part->w) << 4) + 8;
        } else {
            p->ui32[0] = ((part->u + part->w - 1) << 4) + 8;
        }
        if (h == 0) {
            p->ui32[1] = ((part->v + part->h) << 4) + 8;
        } else {
            p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        }
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y1);
    }
    return p;
}

void *TOAddPktShapeXY(void *list, int id, int x, int y)
{
    return TOAdpEasyShapeXYWHC2(list, id, x, y, 0, 0, 0x80808080, 0x80808080);
}

void *TOAddPktShapeXYC2(void *list, int id, int x, int y, u32 c0, u32 c1)
{
    return TOAdpEasyShapeXYWHC2(list, id, x, y, 0, 0, c0, c1);
}

void *TOAddPktShapeXYWHC2(void *list, int id, int x, int y, int w, int h, u32 c0, u32 c1)
{
    return TOAdpEasyShapeXYWHC2(list, id, x, y, w, h, c0, c1);
}

void TOMkpShapeXY(int id, int x, int y)
{
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, id, x, y, 0, 0, 0x80808080, 0x80808080);
    TOCtrlPkt();
}

void TOMkpShapeXYC2(int id, int x, int y, int c0, int c1)
{
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, id, x, y, 0, 0, c0, c1);
    TOCtrlPkt();
}

void TOMkpShapeXYWHC2(int id, int x, int y, int w, int h, int c0, int c1)
{
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, id, x, y, w, h, c0, c1);
    TOCtrlPkt();
}

extern u32 g_TOCursorColorHand;
extern u32 g_TOCursorColorMode4;
extern u32 g_TOCursorColorMode5;

Qword *TOAdpShapeCursorId8Id9(Qword *p, int mode, int x, int y)
{
    u32 col = g_TOCursorColorHand;
    int r = col & 0xFF;
    int g = (col >> 8) & 0xFF;
    int b = (col >> 16) & 0xFF;
    int a = col >> 24;
    int id;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;

    if (mode == 0) {
        id = 8;
    }
    if (mode == 1) {
        id = 9;
    }
    shape = TOGetWindowLayoutBank0(id);
    p->ul64[0] = 0x3000000000000001UL;
    p->ul64[1] = 0xEEE;
    p++;
    p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    p->ul64[1] = GS_REG_ALPHA_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    p->ul64[1] = GS_REG_TEST_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1);
    p->ul64[1] = GS_REG_TEX0_1;
    p++;
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        Quad32 *q;

        p->ul64[0] = 0x60AB400000008001UL;
        p->ul64[1] = 0x431431;
        p++;
        if (i == 0) {
            q = TOAdpWords4((Quad32 *)p, r, g, b, a);
            q = TOAdpXY2(q, part->u, part->v);
            q = TOAdpXYZOffset(q, x + part->dx, y + part->dy, 1);
            q = TOAdpWords4(q, r, g, b, a);
            q = TOAdpXY2(q, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(q, x + part->dx + part->w, y + part->dy + part->h, 1);
        } else {
            q = TOAdpWords4((Quad32 *)p, 0x80, 0x80, 0x80, 0x80);
            q = TOAdpXY2(q, part->u, part->v);
            q = TOAdpXYZOffset(q, x + part->dx, y + part->dy, 1);
            q = TOAdpWords4(q, 0x80, 0x80, 0x80, 0x80);
            q = TOAdpXY2(q, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(q, x + part->dx + part->w, y + part->dy + part->h, 1);
        }
    }
    return p;
}

void *TOAdpShapeCursorId45Id9(void *pkt, int mode, int x, int y)
{
    Qword *p = pkt;
    u32 col = g_TOCursorColorHand;
    int r = col & 0xFF;
    int g = (col >> 8) & 0xFF;
    int b = (col >> 16) & 0xFF;
    int a = col >> 24;
    int id;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;

    if (mode == 0) {
        id = 0x2D;
    }
    if (mode == 1) {
        id = 9;
    }
    shape = TOGetWindowLayoutBank0(id);
    p->ul64[0] = 0x3000000000000001UL;
    p->ul64[1] = 0xEEE;
    p++;
    p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    p->ul64[1] = GS_REG_ALPHA_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    p->ul64[1] = GS_REG_TEST_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1);
    p->ul64[1] = GS_REG_TEX0_1;
    p++;
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        Quad32 *q;

        p->ul64[0] = 0x60AB400000008001UL;
        p->ul64[1] = 0x431431;
        p++;
        if (i == 0) {
            q = TOAdpWords4((Quad32 *)p, r, g, b, a);
            q = TOAdpXY2(q, part->u, part->v);
            q = TOAdpXYZOffset(q, x + part->dx, y + part->dy, 1);
            q = TOAdpWords4(q, r, g, b, a);
            q = TOAdpXY2(q, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(q, x + part->dx + part->w, y + part->dy + part->h, 1);
        } else {
            q = TOAdpWords4((Quad32 *)p, 0x80, 0x80, 0x80, 0x80);
            q = TOAdpXY2(q, part->u, part->v);
            q = TOAdpXYZOffset(q, x + part->dx, y + part->dy, 1);
            q = TOAdpWords4(q, 0x80, 0x80, 0x80, 0x80);
            q = TOAdpXY2(q, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(q, x + part->dx + part->w, y + part->dy + part->h, 1);
        }
    }
    return p;
}

void TOMakePktShapeCursor(int mode, int x, int y)
{
    int r, g, b, a;
    int id;
    int gsCoords;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;

    if (mode == 0) {
        id = 0x2D;
        r = g_TOCursorColorHand & 0xFF;
        g = (g_TOCursorColorHand >> 8) & 0xFF;
        b = (g_TOCursorColorHand >> 16) & 0xFF;
        a = g_TOCursorColorHand >> 24;
        gsCoords = 0;
    }
    if (mode == 4) {
        id = 8;
        if (x < 0x22) {
            x = 0x22;
        }
        if (y < 9) {
            y = 9;
        }
        if (x > 0x200) {
            x = 0x200;
        }
        if (y > 0x197) {
            y = 0x197;
        }
        r = g_TOCursorColorMode4 & 0xFF;
        g = (g_TOCursorColorMode4 >> 8) & 0xFF;
        b = (g_TOCursorColorMode4 >> 16) & 0xFF;
        a = g_TOCursorColorMode4 >> 24;
        gsCoords = 0;
    }
    if (mode == 5) {
        id = 9;
        if (x < 0) {
            x = 0;
        }
        if (y < 9) {
            y = 9;
        }
        if (x > 0x200) {
            x = 0x1DE;
        }
        if (y > 0x197) {
            y = 0x197;
        }
        r = g_TOCursorColorMode5 & 0xFF;
        g = (g_TOCursorColorMode5 >> 8) & 0xFF;
        b = (g_TOCursorColorMode5 >> 16) & 0xFF;
        a = g_TOCursorColorMode5 >> 24;
        gsCoords = 0;
    }
    shape = TOGetWindowLayoutBank0(id);
    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    GIF_CUR()->ul64[0] = 0x3000000000000001UL;
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        GIF_CUR()->ul64[0] = 0x60AB400000008001UL;
        GIF_CUR()->ul64[1] = 0x431431;
        GIF_NEXT();
        if (gsCoords == 1) {
            if (i == 0) {
                TOGsWords4(r, g, b, a);
                TOGsXY2(part->u, part->v);
                TOGsWords3(x + (part->dx << 4), y + (part->dy << 4), 1);
                TOGsWords4(r, g, b, a);
                TOGsXY2(part->u + (part->w - 1), part->v + (part->h - 1));
                TOGsWords3(x + (part->dx << 4) + (part->w << 4), y + (part->dy << 4) + (part->h << 4), 1);
            } else {
                TOGsWords4(0x80, 0x80, 0x80, 0x80);
                TOGsXY2(part->u, part->v);
                TOGsWords3(x + (part->dx << 4), y + (part->dy << 4), 1);
                TOGsWords4(0x80, 0x80, 0x80, 0x80);
                TOGsXY2(part->u + (part->w - 1), part->v + (part->h - 1));
                TOGsWords3(x + (part->dx << 4) + (part->w << 4), y + (part->dy << 4) + (part->h << 4), 1);
            }
        } else {
            if (i == 0) {
                TOGsWords4(r, g, b, a);
                TOGsXY2(part->u, part->v);
                TOGsXYZOffset(x + part->dx, y + part->dy, 1);
                TOGsWords4(r, g, b, a);
                TOGsXY2(part->u + (part->w - 1), part->v + (part->h - 1));
                TOGsXYZOffset(x + part->dx + part->w, y + part->dy + part->h, 1);
            } else {
                TOGsWords4(0x80, 0x80, 0x80, 0x80);
                TOGsXY2(part->u, part->v);
                TOGsXYZOffset(x + part->dx, y + part->dy, 1);
                TOGsWords4(0x80, 0x80, 0x80, 0x80);
                TOGsXY2(part->u + (part->w - 1), part->v + (part->h - 1));
                TOGsXYZOffset(x + part->dx + part->w, y + part->dy + part->h, 1);
            }
        }
    }
    TOCtrlPkt();
}

void TOMkpShapePartsGsXY(MenuShape *shape, int x, int y);

void TOMkpShapeGsXY(int id, int x, int y)
{
    MenuShape *shape;

    GIF_CUR()->ul64[0] = 0x3000000000000001UL;
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    if (id < 0xC8) {
        GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
        shape = TOGetWindowLayoutBank0(id);
    }
    if ((u32)(id - 0xC8) < 0xC8) {
        GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
        shape = TOGetWindowLayoutBank0(id - 0xC8);
    }
    if (id >= 0x190) {
        GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
        shape = TOGetWindowLayoutBank1(id - 0x190);
    }
    TOMkpShapePartsGsXY(shape, x, y);
}

void TOMkpShapePartsGsXY(MenuShape *shape, int x, int y)
{
    MenuShapePart *part = shape->parts;
    u32 i;
    int x0, x1, y0, y1;

    for (i = 0; i < shape->count; i++, part++) {
        GIF_CUR()->ul64[0] = 0x60AB400000008001UL;
        GIF_CUR()->ul64[1] = 0x431431;
        GIF_NEXT();
        if (part->flipX == 1) {
            x1 = (part->dx << 4) + x;
            x0 = ((part->dx + part->w) << 4) + x;
        } else {
            x0 = (part->dx << 4) + x;
            x1 = ((part->dx + part->w) << 4) + x;
        }
        if (part->flipY == 1) {
            y1 = (part->dy << 4) + y;
            y0 = ((part->dy + part->h) << 4) + y;
        } else {
            y0 = (part->dy << 4) + y;
            y1 = ((part->dy + part->h) << 4) + y;
        }
        TOGsWords4(0x80, 0x80, 0x80, 0x80);
        TOGsXY2(part->u, part->v);
        GIF_CUR()->ui32[0] = x0;
        GIF_CUR()->ui32[1] = y0;
        GIF_CUR()->ui32[2] = 0x10;
        GIF_CUR()->ui32[3] = 0;
        GIF_NEXT();
        TOGsWords4(0x80, 0x80, 0x80, 0x80);
        TOGsXY2(part->u + (part->w - 1), part->v + (part->h - 1));
        GIF_CUR()->ui32[0] = x1;
        GIF_CUR()->ui32[1] = y1;
        GIF_CUR()->ui32[2] = 0x10;
        GIF_CUR()->ui32[3] = 0;
        GIF_NEXT();
    }
    TOCtrlPkt();
}

/* draw texture a, then texture b stretched to fill the rest of width w */
void *TOAdpShapePair(void *list, int a, int b, int x, int y, int w, u32 c0, u32 c1)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(a)->parts;

    list = TOAdpEasyShapeXYWHC2(list, a, x, y, 0, 0, c0, c0);
    return TOAdpEasyShapeXYWHC2(list, b, x + t->w, y, w - t->w, 0, c0, c1);
}

/* draw texture a stretched to width w minus texture b, then b at the right end */
void *TOAdpShapeLeftRight(void *list, int a, int b, int x, int y, int w, u32 c0, u32 c1)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(b)->parts;

    list = TOAdpEasyShapeXYWHC2(list, a, x, y, w - t->w, 0, c0, c1);
    return TOAdpEasyShapeXYWHC2(list, b, x + w - t->w, y, 0, 0, c1, c1);
}

void TOMkpShapePair(int a, int b, int x, int y, int w, u32 c0, u32 c1)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(a)->parts;

    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, a, x, y, 0, 0, c0, c0);
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, b, x + t->w, y, w - t->w, 0, c0, c1);
}

int TODrawMenuPlateXYWC2_Rfix(int a, int b, int x, int y, int w, u32 c0, u32 c1)
{
    MenuShapePart *t = TOGetEasyShapeAdrs(b)->parts;

    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, a, x, y, w - t->w, 0, c0, c1);
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, b, x + w - t->w, y, 0, 0, c1, c1);
    NO_RESULT;
}

void TOMkpSheetABoxXYWHC2(int x, int y, int w, int h, int c0, int c1)
{
    GIF_CUR()->ul64[0] = 0x3000000000000001UL;
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = 0x80A6400000008001UL;
    GIF_CUR()->ul64[1] = 0x41414141;
    GIF_NEXT();
    TOGsDirectRGBA(c0);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA(c1);
    TOGsXYZ2Offset(x + w, y);
    TOGsDirectRGBA(c0);
    TOGsXYZ2Offset(x, y + h);
    TOGsDirectRGBA(c1);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TOMkpPlateShape4And5XYWC2_Rfix(int x, int y, int w, int h, u32 c0, u32 c1)
{
    MenuShape *p[2];
    MenuShapePart *t[2];

    p[0] = TOGetWindowLayoutBank0(4);
    t[0] = p[0]->parts;
    p[1] = TOGetWindowLayoutBank0(5);
    t[1] = p[1]->parts;
    GIF_CUR()->ul64[0] = 0x3000000000000001UL;
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3E00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA0, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = 0xC0AE400000000001UL;
    GIF_CUR()->ul64[1] = 0x431431431431UL;
    GIF_NEXT();
    TOGsDirectRGBA(c0);
    TOGsXY2(t[0]->u, t[0]->v);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA(c1);
    TOGsXY2(t[0]->u + t[0]->w, t[0]->v);
    TOGsXYZ2Offset(x + (w - t[1]->w), y);
    TOGsDirectRGBA(c0);
    TOGsXY2(t[0]->u, t[0]->v + t[0]->h);
    TOGsXYZ2Offset(x, y + t[0]->h);
    TOGsDirectRGBA(c1);
    TOGsXY2(t[0]->u + t[0]->w, t[0]->v + t[0]->h);
    TOGsXYZ2Offset(x + (w - t[1]->w), y + t[0]->h);
    x += w - t[1]->w;
    GIF_CUR()->ul64[0] = 0xC0AE400000008001UL;
    GIF_CUR()->ul64[1] = 0x431431431431UL;
    GIF_NEXT();
    TOGsDirectRGBA(c1);
    TOGsXY2(t[1]->u, t[1]->v);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA(c1);
    TOGsXY2(t[1]->u + t[1]->w, t[1]->v);
    TOGsXYZ2Offset(x + t[1]->w, y);
    TOGsDirectRGBA(c1);
    TOGsXY2(t[1]->u, t[1]->v + t[1]->h);
    TOGsXYZ2Offset(x, y + t[1]->h);
    TOGsDirectRGBA(c1);
    TOGsXY2(t[1]->u + t[1]->w, t[1]->v + t[1]->h);
    TOGsXYZ2Offset(x + t[1]->w, y + t[1]->h);
    TOCtrlPkt();
}

void TOMkpSheetBSprite178x65(int x, int y)
{
    GIF_CUR()->ul64[0] = 0x1000000000000004UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_CUR()->ul64[0] = 0x30AE400000008004UL;
    GIF_CUR()->ul64[1] = 0x431;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0, 0);
    TOGsXYZ2Offset(x, y);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xB2, 0);
    TOGsXYZ2Offset(x + 0xB2, y);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0, 0x41);
    TOGsXYZ2Offset(x, y + 0x41);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xB2, 0x41);
    TOGsXYZ2Offset(x + 0xB2, y + 0x41);
    TOCtrlPkt();
}

void TOMkpSheetBSprite178x65Alpha(int x, int y, int alpha)
{
    GIF_CUR()->ul64[0] = 0x1000000000000004UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_CUR()->ul64[0] = 0x30AE400000008004UL;
    GIF_CUR()->ul64[1] = 0x431;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0, 0);
    TOGsXYZ2Offset(x, y);
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0xB2, 0);
    TOGsXYZ2Offset(x + 0xB2, y);
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0, 0x41);
    TOGsXYZ2Offset(x, y + 0x41);
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0xB2, 0x41);
    TOGsXYZ2Offset(x + 0xB2, y + 0x41);
    TOCtrlPkt();
}

void TOMkpSheetBSprite178x65Scale(int x, int y, int scale, int alpha)
{
    float fx, fy, x0, y0, x1, y1, dw, dh;

    GIF_CUR()->ul64[0] = 0x1000000000000004UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_TEX0(0x3F00, 4, SCE_GS_PSMT8, 8, 8, 1, 0, 0x2EA4, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    fx = x;
    fy = y;
    dw = ((scale * 0xB2) / 100) * 0.5f;
    dh = ((scale * 0x41) / 100) * 0.5f;
    x0 = fx - dw;
    x1 = fx + dw;
    y0 = fy - dh;
    y1 = fy + dh;
    GIF_CUR()->ul64[0] = 0x50AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0, 0);
    TOGsXYZ2Offset((int)x0, (int)y0);
    TOGsXY2(0xB2, 0x41);
    TOGsXYZ2Offset((int)x1, (int)y1);
    TOCtrlPkt();
}

void TOMenuTransSmallFacePlyTex(void)
{
    TOTransImageHL((void *)TO_BUF_SMALL_FACE_ADDR, 0x3100, SCE_GS_PSMT8, 0, 0, 0x100, 0x80);
}

void TOMenuTransFacePlyTex(void)
{
    TOTransImageHL((void *)TO_BUF_SUB0_ADDR, 0x3A00, SCE_GS_PSMT8, 0, 0, 0x200, 0x100);
}

void TOMenuTransFaceSmnTex(void)
{
    TOTransImageHL((void *)TO_BUF_SUB1_ADDR, 0x3800, SCE_GS_PSMT8, 0, 0, 0x200, 0x100);
}

void TOMkpFaceSprite(int id, int x, int y)
{
    g_TOPktCursor = TOAdpFaceSprite(g_TOPktCursor, id, x, y, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpFaceSprite(void *list, int id, int x, int y, int r, int g, int b, int a)
{
    GsAdPacket *p = list;
    int v, u;

    if ((u32)id >= 8) {
        return p;
    }
    p->data = 0x1000000000000002UL;
    p->reg = 0xE;
    p = TOAdpTEST(p + 1, 1, 7, 0, 0, 0, 0, 0, 0);
    p = TOAdpTEX0(p, 0x3100, 4, SCE_GS_PSMT8, 8, 7, 1, 0, 0x2ED8, SCE_GS_PSMCT32, 0, 0, 2);
    p->data = 0x508F400000008001UL;
    p->reg = 0x43431;
    p = (GsAdPacket *)TOAdpWords4((Quad32 *)(p + 1), r, g, b, a);
    v = (id / 4) * 64;
    u = (id % 4) * 64;
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, u, v);
    p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, u + 64, v + 64);
    return TOAdpXYZ2Offset((Quad32 *)p, x + 64, y + 64);
}

void TOMkpFacePlySmnSprite(int id, int x, int y)
{
    g_TOPktCursor = TOAdpFacePlySmnSprite(g_TOPktCursor, id, x, y, 0x80, 0x80, 0x80, 0x80);
}

extern u8 AtelGetAlbhedRikku(void);

void *TOAdpFacePlySmnSprite(void *list, int id, int x, int y, int r, int g, int b, int a)
{
    GsAdPacket *p = list;
    int u, v;

    if ((u32)id >= 0x12) {
        return p;
    }
    p->data = 0x70AF400000008001UL;
    p->reg = 0x43431EE;
    p++;
    p->data = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    p->reg = GS_REG_TEST_1;
    p++;
    if ((u32)id < 7) {
        p = TOAdpTEX0(p, 0x3A00, 8, SCE_GS_PSMT8, 9, 8, 1, 0, 0x2ED0, SCE_GS_PSMCT32, 0, 0, 2);
        if (id == 6 && AtelGetAlbhedRikku() == 1) {
            id = 7;
        }
        p = (GsAdPacket *)TOAdpWords4((Quad32 *)p, r, g, b, a);
        u = (id % 4) * 0x5B;
        v = (id / 4) * 0x62;
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, u, v);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, u + 0x5B, v + 0x62);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x + 0x5B, y + 0x62);
    } else {
        p = TOAdpTEX0(p, 0x3800, 8, SCE_GS_PSMT8, 9, 8, 1, 0, 0x2ED4, SCE_GS_PSMCT32, 0, 0, 2);
        id -= 8;
        p = (GsAdPacket *)TOAdpWords4((Quad32 *)p, r, g, b, a);
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, (id % 5) * 0x5B, (id / 5) * 0x62);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, (id % 5) * 0x5B + 0x5B, (id / 5) * 0x62 + 0x62);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x + 0x5B, y + 0x62);
    }
    return p;
}

void TOMkpUIPicture(int x, int y, int c0, int c1)
{
    g_TOPktCursor = TODrawUIPicture(g_TOPktCursor, x, y, c0, c1);
}

void *TODrawUIPicture(void *list, int x, int y, int c0, int c1)
{
    GsAdPacket *p = list;

    p[0].data = 0xF0AE400000008001UL;
    p[0].reg = 0x431431431431EEEUL;
    p[1].data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    p[1].reg = GS_REG_ALPHA_1;
    p[2].data = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    p[2].reg = GS_REG_TEST_1;
    p = TOAdpTEX0(p + 3, 0x3800, 8, SCE_GS_PSMT8, 9, 9, 1, 0, 0x2EAC, SCE_GS_PSMCT32, 0, 0, 2);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, c0);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0, 0);
    p = (GsAdPacket *)TOAdpXYZWOffset((Quad32 *)p, x, y, 0x400, 0xC8);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, c1);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0x200, 0);
    p = (GsAdPacket *)TOAdpXYZWOffset((Quad32 *)p, x + 0x200, y, 0x400, 0xC8);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, c0);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0, 0x200);
    p = (GsAdPacket *)TOAdpXYZOffset((Quad32 *)p, x, y + 0x200, 0x400);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, c1);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0x200, 0x1A0);
    return TOAdpXYZOffset((Quad32 *)p, x + 0x200, y + 0x1A0, 0x400);
}
