/* tu_223 0x1fa0e8-0x2004d0: low; ~locNameTmpSetLanguage (config/tu_map.tsv) */
/* Drawing layer of the TO menus and battle windows. It has packers for GS registers and vertices, and draws shapes:
 * sprites made of several parts, looked up by id in three shape banks. From the shapes it builds window frames,
 * plates, cursors, pad button displays and the numbers of the overdrive timer and counter. The rest draws scroll
 * bars, sequencer primitives and the face pictures of characters and aeons. */
#include "common.h"
#include "ffx/menu_vram.h"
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
#include "ffx/menu_screens.h"
#include "ffx/battle_ids.h"

/* The easy lookup skips the last ID of each 200-entry range. The GS
 * coordinate path below accepts that ID too. */
enum { EASY_SHAPE_LIMIT = 199, PAD_SHAPE_LIMIT = 50 };
enum { CURSOR_WIDTH = 34, CURSOR_HALF_HEIGHT = 9 };
enum { FACE_WIDTH = 91, FACE_HEIGHT = 98, FACE_EARLY_RIKKU = 7 };
enum { PAD_DISPLAY_LOW = 0x40, PAD_DISPLAY_HIGH = 0xC1 };

#define SHAPE_SETUP_REGS GIF_REGS3(GIF_REG_AD, GIF_REG_AD, GIF_REG_AD)
#define CURSOR_TRIANGLE_REGS (TO_REGS_COLORED_PAIR | (TO_REGS_COLOR_VERTEX << 16))

void *TOAdpWindowPlainXY2(void *list, int x0, int y0, int w, int h)
{
    MenuShapePart *corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;

    w -= x0;
    h -= y0;
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_TOP_LEFT, x0, y0, 0, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_TOP, x0 + corner->w, y0, w - corner->w, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_LEFT, x0, y0 + corner->h, 0, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    return TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_BODY, x0 + corner->w, y0 + corner->h, w - corner->w, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
}

void *TOAdpWindowPlain(void *list, int x, int y, int w, int h)
{
    MenuShapePart *corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;

    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_TOP_LEFT, x, y, 0, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_TOP, x + corner->w, y, w - corner->w, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_LEFT, x, y + corner->h, 0, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    return TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_BODY, x + corner->w, y + corner->h, w - corner->w, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
}

void *TOAdpWindowFrame(void *list, int x, int y, int w, int h, u32 leftColor, u32 rightColor)
{
    MenuShapePart *corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;

    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_TOP_LEFT, x, y, 0, 0, leftColor, leftColor);
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_TOP, x + corner->w, y, w - corner->w, 0, leftColor, rightColor);
    list = TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_LEFT, x, y + corner->h, 0, h - corner->h, leftColor, leftColor);
    return TOAddPktShapeXYWHC2(list, MENU_SHAPE_WINDOW_BODY, x + corner->w, y + corner->h, w - corner->w, h - corner->h, leftColor, rightColor);
}

void TOMkpWindowPlainXY2(int x0, int y0, int w, int h)
{
    MenuShapePart *corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;

    w -= x0;
    h -= y0;
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_TOP_LEFT, x0, y0, 0, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_TOP, x0 + corner->w, y0, w - corner->w, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_LEFT, x0, y0 + corner->h, 0, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_BODY, x0 + corner->w, y0 + corner->h, w - corner->w, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    TOCtrlPkt();
}

void TOMkpShapePartIndexXYWHC2(int id, int x, int y, int w, int h, int c0, int c1);

void TOMkpWindowPlain(int x, int y, int w, int h)
{
    MenuShapePart *corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;
    int partX, partY, partW; /* place and width of the part drawn next */

    if (w < 16) {
        corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;
        partX = x;
        partY = y;
        partW = w;
        TOMkpShapePartIndexXYWHC2(MENU_SHAPE_WINDOW_TOP_LEFT, partX, partY, partW, corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
        partX = x;
        partY = y + corner->h;
        partW = w;
        TOMkpShapePartIndexXYWHC2(MENU_SHAPE_WINDOW_LEFT, partX, partY, partW, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
    } else {
        partX = x;
        partY = y;
        partW = 0;
        TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_TOP_LEFT, partX, partY, partW, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
        partX = x + corner->w;
        partY = y;
        partW = w - corner->w;
        TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_TOP, partX, partY, partW, 0, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
        partX = x;
        partY = y + corner->h;
        partW = 0;
        TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_LEFT, partX, partY, partW, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor0);
        partX = x + corner->w;
        partY = y + corner->h;
        partW = w - corner->w;
        TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_BODY, partX, partY, partW, h - corner->h, g_TOSeqWindowColor0, g_TOSeqWindowColor1);
    }
    TOCtrlPkt();
}

void TOMkpWindowFrame(int x, int y, int w, int h, int leftColor, int rightColor)
{
    MenuShapePart *corner;

    if (w < 16) {
        w = 16;
    }
    corner = TOGetEasyShapeAdrs(MENU_SHAPE_WINDOW_TOP_LEFT)->parts;
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_TOP_LEFT, x, y, 0, 0, leftColor, leftColor);
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_TOP, x + corner->w, y, w - corner->w, 0, leftColor, rightColor);
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_LEFT, x, y + corner->h, 0, h - corner->h, leftColor, leftColor);
    TOMkpShapeXYWHC2(MENU_SHAPE_WINDOW_BODY, x + corner->w, y + corner->h, w - corner->w, h - corner->h, leftColor, rightColor);
    TOCtrlPkt();
}

void TOMkpBtlWindowFrame(int x, int y, int w, int h)
{
    int partY; /* y of the part drawn next */

    partY = y;
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_BODY, x, partY, w, h, 0x80808080, 0x80808080);
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_TOP_LEFT, x, partY, 0, 0, 0x80808080, 0x80808080);
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_LEFT, x, partY, 0, h, 0x80808080, 0x80808080);
    partY = y + h;
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_BOTTOM_LEFT, x, partY, 0, 0, 0x80808080, 0x80808080);
    partY = y;
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_TOP, x, partY, w, 0, 0x80808080, 0x80808080);
    partY = y + h;
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_BOTTOM, x, partY, w, 0, 0x80808080, 0x80808080);
    partY = y;
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_TOP_RIGHT, x + w, partY, 0, 0, 0x80808080, 0x80808080);
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_RIGHT, x + w, partY, 0, h, 0x80808080, 0x80808080);
    partY = y + h;
    TOMkpShapeXYWHC2(MENU_SHAPE_BTL_WINDOW_BOTTOM_RIGHT, x + w, partY, 0, 0, 0x80808080, 0x80808080);
    TOCtrlPkt();
}

/* Copy a region of sheet A, including its last row and column. */

void TOMkpWindowSheetBlit(int u0, int v0, int w, int h, int x0, int y0)
{
    GIF_AD_TAG(5);
    TOGsTEXFLUSH();
    TOGsSCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1);
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 5);
    GIF_CUR()->ul64[1] = TO_REGS_SPRITE;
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = GIF_REG_AD;
    GIF_NEXT();
    TOGsTEXFLUSH();
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV, 0, 8);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(2, CURSOR_TRIANGLE_REGS);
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

void TOAdpWords4_AtCursor(s32 r, s32 g, s32 b, s32 a)
{
    g_TOPktCursor = TOAdpWords4(g_TOPktCursor, r, g, b, a);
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

void TOGsXYFrac(s32 x, s32 xFrac, s32 y, s32 yFrac)
{
    g_TOPktCursor = TOAdpXYFrac(g_TOPktCursor, x, xFrac, y, yFrac);
}

void TOGsWords4(s32 r, s32 g, s32 b, s32 a)
{
    g_TOPktCursor = TOAdpWords4(g_TOPktCursor, r, g, b, a);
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

void TOGsWords2Reg10(s32 x, s32 y)
{
    g_TOPktCursor = TOAdpWords2Reg10(g_TOPktCursor, x, y);
}

void TOGsWords3(s32 x, s32 y, s32 z)
{
    g_TOPktCursor = TOAdpWords3(g_TOPktCursor, x, y, z);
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

/* The caller numbers the two buffers from one. Ignore other mode values. */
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

/* Four fractional bits. Sample the center of each texel. */
Quad32 *TOAdpXY2(Quad32 *p, s32 x, s32 y)
{
    p->w[0] = (x << 4) + 8;
    p->w[1] = (y << 4) + 8;
    return p + 1;
}

Quad32 *TOAdpXYFrac(Quad32 *p, s32 x, s32 xFrac, s32 y, s32 yFrac)
{
    p->w[0] = (x << 4) + xFrac;
    p->w[1] = (y << 4) + yFrac;
    return p + 1;
}

Quad32 *TOAdpWords4(Quad32 *p, s32 r, s32 g, s32 b, s32 a)
{
    p->w[0] = r;
    p->w[1] = g;
    p->w[2] = b;
    p->w[3] = a;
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

Quad32 *TOAdpWords2Reg10(Quad32 *p, s32 x, s32 y)
{
    p->w[0] = x;
    p->w[1] = y;
    p->w[2] = 0x10;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpWords3(Quad32 *p, s32 x, s32 y, s32 z)
{
    p->w[0] = x;
    p->w[1] = y;
    p->w[2] = z;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpXYZ2Offset(Quad32 *p, s32 x, s32 y)
{
    p->w[0] = (x + MENU_ORIGIN_X) << 4;
    p->w[1] = (y + MENU_ORIGIN_Y) << 4;
    p->w[2] = 0x10;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpXYZOffset(Quad32 *p, s32 x, s32 y, s32 z)
{
    p->w[0] = (x + MENU_ORIGIN_X) << 4;
    p->w[1] = (y + MENU_ORIGIN_Y) << 4;
    p->w[2] = z << 4;
    p->w[3] = 0;
    return p + 1;
}

Quad32 *TOAdpXYZWOffset(Quad32 *p, s32 x, s32 y, s32 z, s32 w)
{
    p->w[0] = (x + MENU_ORIGIN_X) << 4;
    p->w[1] = (y + MENU_ORIGIN_Y) << 4;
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX, 0, 6);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(3, TO_REGS_BOX);
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 0, 0, 2, 0, 0, 1, 1), GS_REG_TEST_1);
    TOGsWords4(0, 0, 0, 0);
    TOGsXYZOffset(x0, y0, z);
    TOGsXYZOffset(x1, y1, z);
    TOCtrlPkt();
}

void TOMkpVertBarStep10(int x, int y, int step)
{
    float dy;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(3, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = GIF_REG_AD;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 1, 1), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 3);
    GIF_CUR()->ul64[1] = TO_REGS_BOX;
    GIF_NEXT();
    dy = step * 10.0f;
    TOGsWords4(0xE3, 0xE3, 0xE3, 0x80);
    if (step == 0) {
        TOGsXYZ2Offset(x, y);
    } else {
        TOGsXYZ2Offset(x, (int)(y + dy));
    }
    if (step == 8) {
        TOGsXYZ2Offset(x + 2, y + 0xAC);
    } else {
        TOGsXYZ2Offset(x + 2, (int)(y + dy + 80.0f));
    }
    TOCtrlPkt();
}

/* Snap the thumb to the inner edges on the first and last pages. */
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
        double step = (dy2 - dy1) / total;
        dy1 += step * pos;
        dy2 = dy1 + step * page;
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

static inline void setBtlMenuSheet(void)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = GIF_REG_AD;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
}

void TOMkpSheetBSprite32x11Scale(int x, int y, int scale, int alpha)
{
    float fx, fy, x0, y0, x1, y1, dw, dh;

    setBtlMenuSheet();
    fx = x;
    fy = y;
    dw = ((scale * 32) / 100) * 0.5f;
    dh = ((scale * 11) / 100) * 0.5f;
    x0 = fx - dw;
    x1 = fx + dw;
    y0 = fy - dh;
    y1 = fy + dh;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 5);
    GIF_CUR()->ul64[1] = TO_REGS_SPRITE;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(0xDF, 0x8D);
    TOGsXYZ2Offset((int)x0, (int)y0);
    TOGsXY2(0xFF, 0x98);
    TOGsXYZ2Offset((int)x1, (int)y1);
    TOCtrlPkt();
}

/* The debug display lights a direction at a smaller stick deflection
 * than the menu repeat handler requires. */
void TOMkpPadButtonState(int x, int y)
{
    s16 bx;
    s16 by;

    if (toPad.hold & OP_PAD_DIRECTIONS) {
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
        if (toPad.leftY < PAD_DISPLAY_LOW) {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_UP, x, y);
        }
        if (toPad.leftX >= PAD_DISPLAY_HIGH) {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_RIGHT, x, y);
        }
        if (toPad.leftY >= PAD_DISPLAY_HIGH) {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN_ON, x, y);
        } else {
            TOMkpShapeXY(MENU_SHAPE_PAD_DOWN, x, y);
        }
        if (toPad.leftX < PAD_DISPLAY_LOW) {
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
    if (TO_SWAP_PAD_ICONS()) {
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
    if (pad & OP_PAD_DIRECTIONS) {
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
    if (TO_SWAP_PAD_ICONS()) {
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

/* No known callers. The original tests overlap and do not bound either
 * table. Only indices 0 to 8 are safe nonnegative inputs. */
void TOMkpPadShapeByIndex(int index, int x, int y)
{
    V4IconTbl dpad = g_TOPadDpadShapeIds;
    V4IconTbl2 buttons = g_TOPadButtonShapeIds;

    if (index >= 0) {
        TOMkpShapeXY(dpad.id[index][0], x, y);
        TOMkpShapeXY(dpad.id[index][1], x, y);
        TOMkpShapeXY(dpad.id[index][2], x, y);
        TOMkpShapeXY(dpad.id[index][3], x, y);
    }
    if ((u32)(index - 0x10) < 0x7F1) {
        TOMkpShapeXY(buttons.id[index - 0x10], x, y);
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
            TOMkpShapeXYC2(buf[i] - '0' + MENU_SHAPE_RATIO_0, x, y, rgba, rgba);
        }
        if (buf[i] == '.') {
            TOMkpShapeXYC2(MENU_SHAPE_RATIO_POINT, x, y, rgba, rgba);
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
            TOMkpShapeXYC2(buf[i] - '0' + MENU_SHAPE_COUNTER_0, x, y, rgba, rgba);
        }
    }
    TOCtrlPkt();
}


extern s32 g_TOMkpDBuffIndex;

void TOMkpSetFrameBase(void)
{
    SgDBuffDc *buffers = Sg_GetDBuffDC(&g_TOMkpDBuffIndex);

    if (g_TOMkpDBuffIndex & 1) {
        g_TODrawFbp = buffers->page[1].draw[0].bits.frame.FBP;
    } else {
        g_TODrawFbp = buffers->page[0].draw[0].bits.frame.FBP;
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
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 5);
    GIF_CUR()->ul64[1] = TO_REGS_SPRITE;
    GIF_NEXT();
    TOGsWords4(0x80, 0x80, 0x80, alpha);
    TOGsXY2(u0, v0);
    TOGsXYZ2Offset(x0, y0);
    TOGsXY2(u1, v1);
    TOGsXYZ2Offset(x1, y1);
    TOCtrlPkt();
}

void TOMkpUiPrimLine(UiPrim *prim)
{
    u32 color0 = prim->col0;
    u32 color1 = prim->col1;
    int r0 = color0 & 0xFF;
    int g0 = (color0 >> 8) & 0xFF;
    int b0 = (color0 >> 16) & 0xFF;
    int alpha0 = color0 >> 24;
    int r1 = color1 & 0xFF;
    int g1 = (color1 >> 8) & 0xFF;
    int b1 = (color1 >> 16) & 0xFF;
    int alpha1 = color1 >> 24;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_LINE | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV, 0, 6);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(2, TO_REGS_COLORED_PAIR);
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    TOGsWords4(r0, g0, b0, alpha0);
    TOGsXYZOffset(prim->x, prim->y, 1);
    TOGsWords4(r1, g1, b1, alpha1);
    TOGsXYZOffset(prim->x2, prim->y2, 1);
    TOCtrlPkt();
}

void TOSeqDrawRect(UiPrim *prim)
{
    u32 color0 = prim->col0;
    u32 color1 = prim->col1;
    int r0 = color0 & 0xFF;
    int g0 = (color0 >> 8) & 0xFF;
    int b0 = (color0 >> 16) & 0xFF;
    int alpha0 = color0 >> 24;
    int r1 = color1 & 0xFF;
    int g1 = (color1 >> 8) & 0xFF;
    int b1 = (color1 >> 16) & 0xFF;
    int alpha1 = color1 >> 24;

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV, 0, 10);
    GIF_CUR()->ul64[1] = TO_REGS_SETUP(2, TO_REGS_COLORED_QUAD);
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    TOGsWords4(r0, g0, b0, alpha0);
    TOGsXYZOffset(prim->x, prim->y, 1);
    TOGsWords4(r1, g1, b1, alpha1);
    TOGsXYZOffset(prim->x + prim->x2, prim->y, 1);
    TOGsWords4(r0, g0, b0, alpha0);
    TOGsXYZOffset(prim->x, prim->y + prim->y2, 1);
    TOGsWords4(r1, g1, b1, alpha1);
    TOGsXYZOffset(prim->x + prim->x2, prim->y + prim->y2, 1);
    TOCtrlPkt();
}

/* For layout primitives x2 and y2 are independent scale percentages. */
void TOMakePktSeqPrimLayout(UiPrim *prim)
{
    MenuShape *shape;
    MenuShapePart *part;
    int tbp, cbp;
    u32 color;
    int r, g, b, a;
    u32 i;

    if (prim->layout.u < MENU_SHAPE_SHEET_A2) {
        shape = TOGetWindowLayoutBank0(prim->layout.u);
        part = shape->parts;
        tbp = TO_VRAM_MENU;
        cbp = TO_CLUT_MENU;
    }
    if (prim->layout.u >= MENU_SHAPE_SHEET_A2 && prim->layout.u < MENU_SHAPE_SHEET_B) {
        shape = TOGetWindowLayoutBank0(prim->layout.u - MENU_SHAPE_SHEET_A2);
        part = shape->parts;
        tbp = TO_VRAM_MENU;
        cbp = TO_CLUT_MENU;
    }
    if (prim->layout.u >= MENU_SHAPE_SHEET_B && prim->layout.u < MENU_SHAPE_SHEET_C) {
        shape = TOGetWindowLayoutBank1(prim->layout.u - MENU_SHAPE_SHEET_B);
        part = shape->parts;
        tbp = TO_VRAM_BTL_MENU;
        cbp = TO_CLUT_BTL_MENU;
    }
    color = prim->col0;
    r = color & 0xFF;
    g = (color >> 8) & 0xFF;
    b = (color >> 16) & 0xFF;
    a = color >> 24;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    GIF_CUR()->ul64[1] = SHAPE_SETUP_REGS;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(tbp, 4, SCE_GS_PSMT8, 8, 8, 1, 0, cbp, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    for (i = 0; i < shape->count; i++, part++) {
        double dx0, dx1, dy0, dy1;
        int x0, x1, y0, y1;

        GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6);
        GIF_CUR()->ul64[1] = TO_REGS_SHADED_SPRITE;
        GIF_NEXT();
        dx0 = part->dx;
        dx1 = part->dx + part->w;
        dy0 = part->dy;
        dy1 = part->dy + part->h;
        if (prim->x2 != 100) {
            dx0 = (dx0 / 100.0) * prim->x2;
            dx1 = (dx1 / 100.0) * prim->x2;
        }
        if (prim->y2 != 100) {
            dy0 = (dy0 / 100.0) * prim->y2;
            dy1 = (dy1 / 100.0) * prim->y2;
        }
        if (part->flipX == 1) {
            x0 = (int)dx1 + prim->x;
            x1 = (int)dx0 + prim->x;
        } else {
            x0 = (int)dx0 + prim->x;
            x1 = (int)dx1 + prim->x;
        }
        if (part->flipY == 1) {
            y0 = (int)dy1 + prim->y;
            y1 = (int)dy0 + prim->y;
        } else {
            y0 = (int)dy0 + prim->y;
            y1 = (int)dy1 + prim->y;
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

void TOMakePktSeqPrimMes(UiPrim *prim)
{
    TOMkpEasyStrFontM(g_TOSeqPrimMesTestStr, prim->x, prim->y);
    TOCtrlPkt();
}

void TOMakePktSeqPrimFunc(UiPrim *prim)
{
    TOBtlDrawChangeSeqAnm0(prim->anim, prim->x, prim->y);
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

    if (id < EASY_SHAPE_LIMIT) {
        shape = TOGetWindowLayoutBank0(id);
    }
    if (id - MENU_SHAPE_SHEET_A2 < EASY_SHAPE_LIMIT) {
        shape = TOGetWindowLayoutBank0(id - MENU_SHAPE_SHEET_A2);
    }
    if (id - MENU_SHAPE_SHEET_B < EASY_SHAPE_LIMIT) {
        shape = TOGetWindowLayoutBank1(id - MENU_SHAPE_SHEET_B);
    }
    if (id - MENU_SHAPE_SHEET_C < PAD_SHAPE_LIMIT) {
        shape = TOGetWindowLayoutBank2(id - MENU_SHAPE_SHEET_C);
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
    p->reg = SHAPE_SETUP_REGS;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    return TOAdpTEX0(p, TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1);
}

GsAdPacket *TOAdpSetShapeSheetB(GsAdPacket *p)
{
    p->data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->reg = SHAPE_SETUP_REGS;
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    return TOAdpTEX0(p, TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 1);
}

GsAdPacket *TOAdpSetShapeSheetC(GsAdPacket *p)
{
    p->data = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 4);
    p->reg = GIF_REGS4(GIF_REG_AD, GIF_REG_AD, GIF_REG_AD, GIF_REG_AD);
    p = TOAdpALPHA(p + 1, 0, 1, 0, 1, 0x80);
    p = TOAdpTEST(p, 1, 7, 0, 0, 0, 0, 0, 0);
    p = TOAdpTEX0(p, TO_VRAM_ICON, 4, SCE_GS_PSMT8, 8, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 0, 2);
    return TOAdpTEX0(p, TO_VRAM_ICON, 4, SCE_GS_PSMT4, 8, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 2, 0);
}

/* Sets the texture of a shape number and finds its parts */
#define SELECT_SHAPE(p, shape, id) \
    { \
        if ((u32)id < EASY_SHAPE_LIMIT) { \
            p = (Qword *)TOAdpSetShapeSheetA_thunk((GsAdPacket *)p); \
            shape = TOGetWindowLayoutBank0(id); \
        } \
        if ((u32)(id - MENU_SHAPE_SHEET_A2) < EASY_SHAPE_LIMIT) { \
            p = (Qword *)TOAdpSetShapeSheetA((GsAdPacket *)p); \
            shape = TOGetWindowLayoutBank0(id - MENU_SHAPE_SHEET_A2); \
        } \
        if ((u32)(id - MENU_SHAPE_SHEET_B) < EASY_SHAPE_LIMIT) { \
            p = (Qword *)TOAdpSetShapeSheetB((GsAdPacket *)p); \
            shape = TOGetWindowLayoutBank1(id - MENU_SHAPE_SHEET_B); \
        } \
        if ((u32)(id - MENU_SHAPE_SHEET_C) < PAD_SHAPE_LIMIT) { \
            p = (Qword *)TOAdpSetShapeSheetC((GsAdPacket *)p); \
            shape = TOGetWindowLayoutBank2(id - MENU_SHAPE_SHEET_C); \
        } \
    }

void *TOAdpShapePartIndexXYWHC2(void *list, int id, int x, int y, int w, int h, int leftColor, int rightColor)
{
    Qword *p = list;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;
    int x0, x1, y0, y1;

    if (w == 0 || h == 0) {
        return p;
    }
    SELECT_SHAPE(p, shape, id);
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
        p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_QUAD, 0, 12);
        p->ul64[1] = TO_REGS_TEX_QUAD;
        p++;
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, leftColor);
        p->ui32[0] = (part->u << 4) + 8;
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, rightColor);
        p->ui32[0] = ((part->u + w - 1) << 4) + 8;
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, leftColor);
        p->ui32[0] = (part->u << 4) + 8;
        p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y1);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, rightColor);
        p->ui32[0] = ((part->u + w - 1) << 4) + 8;
        p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y1);
    }
    return p;
}

void TOMkpShapePartIndexXYWHC2(int id, int x, int y, int w, int h, int leftColor, int rightColor)
{
    g_TOPktCursor = TOAdpShapePartIndexXYWHC2(g_TOPktCursor, id, x, y, w, h, leftColor, rightColor);
    TOCtrlPkt();
}

void *TOAdpEasyShapeXYWHC2(void *list, int id, int x, int y, int w, int h, u32 leftColor, u32 rightColor)
{
    Qword *p = list;
    MenuShape *shape;
    MenuShapePart *part;
    int partW, partH;
    u32 i;
    int x0, x1, y0, y1;

    SELECT_SHAPE(p, shape, id);
    part = shape->parts;
    partW = w;
    partH = h;
    for (i = 0; i < shape->count; i++, part++) {
        if (w == 0) {
            partW = part->w;
        }
        if (h == 0) {
            partH = part->h;
        }
        if (part->flipX == 1) {
            x0 = part->dx + x + partW;
            x1 = part->dx + x;
        } else {
            x0 = part->dx + x;
            x1 = x0 + partW;
        }
        if (part->flipY == 1) {
            y0 = part->dy + y + partH;
            y1 = part->dy + y;
        } else {
            y0 = part->dy + y;
            y1 = y0 + partH;
        }
        p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_QUAD, 0, 12);
        p->ul64[1] = TO_REGS_TEX_QUAD;
        p++;
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, leftColor);
        p->ui32[0] = (part->u << 4) + 8;
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, rightColor);
        if (w == 0) {
            p->ui32[0] = ((part->u + part->w) << 4) + 8;
        } else {
            p->ui32[0] = ((part->u + part->w - 1) << 4) + 8;
        }
        p->ui32[1] = (part->v << 4) + 8;
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x1, y0);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, leftColor);
        p->ui32[0] = (part->u << 4) + 8;
        if (h == 0) {
            p->ui32[1] = ((part->v + part->h) << 4) + 8;
        } else {
            p->ui32[1] = ((part->v + part->h - 1) << 4) + 8;
        }
        p++;
        p = (Qword *)TOAdpXYZ2Offset((Quad32 *)p, x0, y1);
        p = (Qword *)TOAdpGsDirectRGBA((Quad32 *)p, rightColor);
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

void *TOAddPktShapeXYC2(void *list, int id, int x, int y, u32 leftColor, u32 rightColor)
{
    return TOAdpEasyShapeXYWHC2(list, id, x, y, 0, 0, leftColor, rightColor);
}

void *TOAddPktShapeXYWHC2(void *list, int id, int x, int y, int w, int h, u32 leftColor, u32 rightColor)
{
    return TOAdpEasyShapeXYWHC2(list, id, x, y, w, h, leftColor, rightColor);
}

void TOMkpShapeXY(int id, int x, int y)
{
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, id, x, y, 0, 0, 0x80808080, 0x80808080);
    TOCtrlPkt();
}

void TOMkpShapeXYC2(int id, int x, int y, int leftColor, int rightColor)
{
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, id, x, y, 0, 0, leftColor, rightColor);
    TOCtrlPkt();
}

void TOMkpShapeXYWHC2(int id, int x, int y, int w, int h, int leftColor, int rightColor)
{
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, id, x, y, w, h, leftColor, rightColor);
    TOCtrlPkt();
}

extern u32 g_TOCursorColorHand;
extern u32 g_TOCursorColorMode4;
extern u32 g_TOCursorColorMode5;

/* These two packet appenders use a binary selector and tint only the
 * first part. TOMakePktShapeCursor uses the full set of cursor modes. */
Qword *TOAdpShapeCursorId8Id9(Qword *p, int mode, int x, int y)
{
    u32 color = g_TOCursorColorHand;
    int r = color & 0xFF;
    int g = (color >> 8) & 0xFF;
    int b = (color >> 16) & 0xFF;
    int a = color >> 24;
    int id;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;

    if (mode == 0) {
        id = MENU_SHAPE_ALLY_CURSOR;
    }
    if (mode == 1) {
        id = MENU_SHAPE_ENEMY_CURSOR;
    }
    shape = TOGetWindowLayoutBank0(id);
    p->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->ul64[1] = SHAPE_SETUP_REGS;
    p++;
    p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    p->ul64[1] = GS_REG_ALPHA_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    p->ul64[1] = GS_REG_TEST_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1);
    p->ul64[1] = GS_REG_TEX0_1;
    p++;
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        Quad32 *vertex;

        p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6);
        p->ul64[1] = TO_REGS_SHADED_SPRITE;
        p++;
        if (i == 0) {
            vertex = TOAdpWords4((Quad32 *)p, r, g, b, a);
            vertex = TOAdpXY2(vertex, part->u, part->v);
            vertex = TOAdpXYZOffset(vertex, x + part->dx, y + part->dy, 1);
            vertex = TOAdpWords4(vertex, r, g, b, a);
            vertex = TOAdpXY2(vertex, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(vertex, x + part->dx + part->w, y + part->dy + part->h, 1);
        } else {
            vertex = TOAdpWords4((Quad32 *)p, 0x80, 0x80, 0x80, 0x80);
            vertex = TOAdpXY2(vertex, part->u, part->v);
            vertex = TOAdpXYZOffset(vertex, x + part->dx, y + part->dy, 1);
            vertex = TOAdpWords4(vertex, 0x80, 0x80, 0x80, 0x80);
            vertex = TOAdpXY2(vertex, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(vertex, x + part->dx + part->w, y + part->dy + part->h, 1);
        }
    }
    return p;
}

void *TOAdpShapeCursorId45Id9(void *pkt, int mode, int x, int y)
{
    Qword *p = pkt;
    u32 color = g_TOCursorColorHand;
    int r = color & 0xFF;
    int g = (color >> 8) & 0xFF;
    int b = (color >> 16) & 0xFF;
    int a = color >> 24;
    int id;
    MenuShape *shape;
    MenuShapePart *part;
    u32 i;

    if (mode == 0) {
        id = MENU_SHAPE_HAND_CURSOR;
    }
    if (mode == 1) {
        id = MENU_SHAPE_ENEMY_CURSOR;
    }
    shape = TOGetWindowLayoutBank0(id);
    p->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->ul64[1] = SHAPE_SETUP_REGS;
    p++;
    p->ul64[0] = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    p->ul64[1] = GS_REG_ALPHA_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    p->ul64[1] = GS_REG_TEST_1;
    p++;
    p->ul64[0] = SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1);
    p->ul64[1] = GS_REG_TEX0_1;
    p++;
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        Quad32 *vertex;

        p->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6);
        p->ul64[1] = TO_REGS_SHADED_SPRITE;
        p++;
        if (i == 0) {
            vertex = TOAdpWords4((Quad32 *)p, r, g, b, a);
            vertex = TOAdpXY2(vertex, part->u, part->v);
            vertex = TOAdpXYZOffset(vertex, x + part->dx, y + part->dy, 1);
            vertex = TOAdpWords4(vertex, r, g, b, a);
            vertex = TOAdpXY2(vertex, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(vertex, x + part->dx + part->w, y + part->dy + part->h, 1);
        } else {
            vertex = TOAdpWords4((Quad32 *)p, 0x80, 0x80, 0x80, 0x80);
            vertex = TOAdpXY2(vertex, part->u, part->v);
            vertex = TOAdpXYZOffset(vertex, x + part->dx, y + part->dy, 1);
            vertex = TOAdpWords4(vertex, 0x80, 0x80, 0x80, 0x80);
            vertex = TOAdpXY2(vertex, part->u + (part->w - 1), part->v + (part->h - 1));
            p = (Qword *)TOAdpXYZOffset(vertex, x + part->dx + part->w, y + part->dy + part->h, 1);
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

    if (mode == TO_CURSOR_HAND) {
        id = MENU_SHAPE_HAND_CURSOR;
        r = g_TOCursorColorHand & 0xFF;
        g = (g_TOCursorColorHand >> 8) & 0xFF;
        b = (g_TOCursorColorHand >> 16) & 0xFF;
        a = g_TOCursorColorHand >> 24;
        gsCoords = 0;
    }
    if (mode == TO_CURSOR_ALLY) {
        id = MENU_SHAPE_ALLY_CURSOR;
        if (x < CURSOR_WIDTH) {
            x = CURSOR_WIDTH;
        }
        if (y < CURSOR_HALF_HEIGHT) {
            y = CURSOR_HALF_HEIGHT;
        }
        if (x > MENU_SCREEN_W) {
            x = MENU_SCREEN_W;
        }
        if (y > MENU_SCREEN_H - CURSOR_HALF_HEIGHT) {
            y = MENU_SCREEN_H - CURSOR_HALF_HEIGHT;
        }
        r = g_TOCursorColorMode4 & 0xFF;
        g = (g_TOCursorColorMode4 >> 8) & 0xFF;
        b = (g_TOCursorColorMode4 >> 16) & 0xFF;
        a = g_TOCursorColorMode4 >> 24;
        gsCoords = 0;
    }
    if (mode == TO_CURSOR_ENEMY) {
        id = MENU_SHAPE_ENEMY_CURSOR;
        if (x < 0) {
            x = 0;
        }
        if (y < CURSOR_HALF_HEIGHT) {
            y = CURSOR_HALF_HEIGHT;
        }
        /* Snap back by the cursor width only after passing the screen edge. */
        if (x > MENU_SCREEN_W) {
            x = MENU_SCREEN_W - CURSOR_WIDTH;
        }
        if (y > MENU_SCREEN_H - CURSOR_HALF_HEIGHT) {
            y = MENU_SCREEN_H - CURSOR_HALF_HEIGHT;
        }
        r = g_TOCursorColorMode5 & 0xFF;
        g = (g_TOCursorColorMode5 >> 8) & 0xFF;
        b = (g_TOCursorColorMode5 >> 16) & 0xFF;
        a = g_TOCursorColorMode5 >> 24;
        gsCoords = 0;
    }
    shape = TOGetWindowLayoutBank0(id);
    TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    GIF_CUR()->ul64[1] = SHAPE_SETUP_REGS;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    part = shape->parts;
    for (i = 0; i < shape->count; i++, part++) {
        GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6);
        GIF_CUR()->ul64[1] = TO_REGS_SHADED_SPRITE;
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

    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    GIF_CUR()->ul64[1] = SHAPE_SETUP_REGS;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    if (id < MENU_SHAPE_SHEET_A2) {
        GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
        shape = TOGetWindowLayoutBank0(id);
    }
    if ((u32)(id - MENU_SHAPE_SHEET_A2) < MENU_SHAPE_SHEET_B - MENU_SHAPE_SHEET_A2) {
        GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
        shape = TOGetWindowLayoutBank0(id - MENU_SHAPE_SHEET_A2);
    }
    if (id >= MENU_SHAPE_SHEET_B) {
        GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
        shape = TOGetWindowLayoutBank1(id - MENU_SHAPE_SHEET_B);
    }
    TOMkpShapePartsGsXY(shape, x, y);
}

void TOMkpShapePartsGsXY(MenuShape *shape, int x, int y)
{
    MenuShapePart *part = shape->parts;
    u32 i;
    int x0, x1, y0, y1;

    for (i = 0; i < shape->count; i++, part++) {
        GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 6);
        GIF_CUR()->ul64[1] = TO_REGS_SHADED_SPRITE;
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
void *TOAdpShapePair(void *list, int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor)
{
    MenuShapePart *left = TOGetEasyShapeAdrs(leftId)->parts;

    list = TOAdpEasyShapeXYWHC2(list, leftId, x, y, 0, 0, leftColor, leftColor);
    return TOAdpEasyShapeXYWHC2(list, rightId, x + left->w, y, w - left->w, 0, leftColor, rightColor);
}

/* draw texture a stretched to width w minus texture b, then b at the right end */
void *TOAdpShapeLeftRight(void *list, int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor)
{
    MenuShapePart *right = TOGetEasyShapeAdrs(rightId)->parts;

    list = TOAdpEasyShapeXYWHC2(list, leftId, x, y, w - right->w, 0, leftColor, rightColor);
    return TOAdpEasyShapeXYWHC2(list, rightId, x + w - right->w, y, 0, 0, rightColor, rightColor);
}

void TOMkpShapePair(int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor)
{
    MenuShapePart *left = TOGetEasyShapeAdrs(leftId)->parts;

    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, leftId, x, y, 0, 0, leftColor, leftColor);
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, rightId, x + left->w, y, w - left->w, 0, leftColor, rightColor);
}

int TODrawMenuPlateXYWC2_Rfix(int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor)
{
    MenuShapePart *right = TOGetEasyShapeAdrs(rightId)->parts;

    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, leftId, x, y, w - right->w, 0, leftColor, rightColor);
    g_TOPktCursor = TOAdpEasyShapeXYWHC2(g_TOPktCursor, rightId, x + w - right->w, y, 0, 0, rightColor, rightColor);
    NO_RESULT;
}

void TOMkpSheetABoxXYWHC2(int x, int y, int w, int h, int leftColor, int rightColor)
{
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    GIF_CUR()->ul64[1] = SHAPE_SETUP_REGS;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_TRIANGLE_STRIP | GS_PRIM_GOURAUD | GS_PRIM_BLEND | GS_PRIM_UV, 0, 8);
    GIF_CUR()->ul64[1] = TO_REGS_COLORED_QUAD;
    GIF_NEXT();
    TOGsDirectRGBA(leftColor);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA(rightColor);
    TOGsXYZ2Offset(x + w, y);
    TOGsDirectRGBA(leftColor);
    TOGsXYZ2Offset(x, y + h);
    TOGsDirectRGBA(rightColor);
    TOGsXYZ2Offset(x + w, y + h);
    TOCtrlPkt();
}

void TOMkpPlateShape4And5XYWC2_Rfix(int x, int y, int w, int h, u32 leftColor, u32 rightColor)
{
    MenuShape *shape[2];
    MenuShapePart *part[2];

    shape[0] = TOGetWindowLayoutBank0(MENU_SHAPE_CHR_PLATE);
    part[0] = shape[0]->parts;
    shape[1] = TOGetWindowLayoutBank0(MENU_SHAPE_CHR_PLATE_BAR);
    part[1] = shape[1]->parts;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    GIF_CUR()->ul64[1] = SHAPE_SETUP_REGS;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 1, MENU_PRIM_QUAD, 0, 12);
    GIF_CUR()->ul64[1] = TO_REGS_TEX_QUAD;
    GIF_NEXT();
    TOGsDirectRGBA(leftColor);
    TOGsXY2(part[0]->u, part[0]->v);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA(rightColor);
    TOGsXY2(part[0]->u + part[0]->w, part[0]->v);
    TOGsXYZ2Offset(x + (w - part[1]->w), y);
    TOGsDirectRGBA(leftColor);
    TOGsXY2(part[0]->u, part[0]->v + part[0]->h);
    TOGsXYZ2Offset(x, y + part[0]->h);
    TOGsDirectRGBA(rightColor);
    TOGsXY2(part[0]->u + part[0]->w, part[0]->v + part[0]->h);
    TOGsXYZ2Offset(x + (w - part[1]->w), y + part[0]->h);
    x += w - part[1]->w;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_QUAD, 0, 12);
    GIF_CUR()->ul64[1] = TO_REGS_TEX_QUAD;
    GIF_NEXT();
    TOGsDirectRGBA(rightColor);
    TOGsXY2(part[1]->u, part[1]->v);
    TOGsXYZ2Offset(x, y);
    TOGsDirectRGBA(rightColor);
    TOGsXY2(part[1]->u + part[1]->w, part[1]->v);
    TOGsXYZ2Offset(x + part[1]->w, y);
    TOGsDirectRGBA(rightColor);
    TOGsXY2(part[1]->u, part[1]->v + part[1]->h);
    TOGsXYZ2Offset(x, y + part[1]->h);
    TOGsDirectRGBA(rightColor);
    TOGsXY2(part[1]->u + part[1]->w, part[1]->v + part[1]->h);
    TOGsXYZ2Offset(x + part[1]->w, y + part[1]->h);
    TOCtrlPkt();
}

#define DRAW_BTL_PICTURE(x, y, alpha) \
    { \
        GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(4, 1, 1, MENU_PRIM_QUAD, 0, 3); \
        GIF_CUR()->ul64[1] = TO_REGS_TEX_VERTEX; \
        GIF_NEXT(); \
        TOGsWords4(0x80, 0x80, 0x80, alpha); \
        TOGsXY2(0, 0); \
        TOGsXYZ2Offset(x, y); \
        TOGsWords4(0x80, 0x80, 0x80, alpha); \
        TOGsXY2(0xB2, 0); \
        TOGsXYZ2Offset(x + 0xB2, y); \
        TOGsWords4(0x80, 0x80, 0x80, alpha); \
        TOGsXY2(0, 0x41); \
        TOGsXYZ2Offset(x, y + 0x41); \
        TOGsWords4(0x80, 0x80, 0x80, alpha); \
        TOGsXY2(0xB2, 0x41); \
        TOGsXYZ2Offset(x + 0xB2, y + 0x41); \
        TOCtrlPkt(); \
    }

void TOMkpSheetBSprite178x65(int x, int y)
{
    setBtlMenuSheet();
    DRAW_BTL_PICTURE(x, y, 0x80);
}

void TOMkpSheetBSprite178x65Alpha(int x, int y, int alpha)
{
    setBtlMenuSheet();
    DRAW_BTL_PICTURE(x, y, alpha);
}

void TOMkpSheetBSprite178x65Scale(int x, int y, int scale, int alpha)
{
    float fx, fy, x0, y0, x1, y1, dw, dh;

    setBtlMenuSheet();
    fx = x;
    fy = y;
    dw = ((scale * 0xB2) / 100) * 0.5f;
    dh = ((scale * 0x41) / 100) * 0.5f;
    x0 = fx - dw;
    x1 = fx + dw;
    y0 = fy - dh;
    y1 = fy + dh;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 5);
    GIF_CUR()->ul64[1] = TO_REGS_SPRITE;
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
    TOTransImageHL((void *)TO_BUF_SMALL_FACE_ADDR, TO_VRAM_SMALL_FACE, SCE_GS_PSMT8, 0, 0, 0x100, 0x80);
}

void TOMenuTransFacePlyTex(void)
{
    TOTransImageHL((void *)TO_BUF_SUB0_ADDR, TO_VRAM_FACE, SCE_GS_PSMT8, 0, 0, 0x200, 0x100);
}

void TOMenuTransFaceSmnTex(void)
{
    TOTransImageHL((void *)TO_BUF_SUB1_ADDR, TO_VRAM_SUMMON_FACE, SCE_GS_PSMT8, 0, 0, 0x200, 0x100);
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
    p->data = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1);
    p->reg = GIF_REG_AD;
    p = TOAdpTEST(p + 1, 1, 7, 0, 0, 0, 0, 0, 0);
    p = TOAdpTEX0(p, TO_VRAM_SMALL_FACE, 4, SCE_GS_PSMT8, 8, 7, 1, 0, TO_CLUT_SMALL_FACE, SCE_GS_PSMCT32, 0, 0, 2);
    p->data = SCE_GIF_SET_TAG(1, 1, 1, GS_PRIM_SPRITE | GS_PRIM_GOURAUD | GS_PRIM_TEXTURED | GS_PRIM_UV, 0, 5);
    p->reg = TO_REGS_SPRITE;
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
extern int AtelGetScenarioFlag(void);

/* The party sheet has four columns with an extra portrait for Rikku.
 * The five-column aeon sheet starts at Valefor. */
void *TOAdpFacePlySmnSprite(void *list, int id, int x, int y, int r, int g, int b, int a)
{
    GsAdPacket *p = list;
    int u, v;

    if ((u32)id >= BTL_PLAYER_SLOTS) {
        return p;
    }
    p->data = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 7);
    p->reg = TO_REGS_SETUP(2, TO_REGS_SPRITE);
    p++;
    p->data = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    p->reg = GS_REG_TEST_1;
    p++;
    if ((u32)id < BTL_MAIN_PARTY) {
        p = TOAdpTEX0(p, TO_VRAM_FACE, 8, SCE_GS_PSMT8, 9, 8, 1, 0, TO_CLUT_FACE, SCE_GS_PSMCT32, 0, 0, 2);
#ifdef FFX_TARGET_JP
        if (id == BTL_RIKKU && AtelGetScenarioFlag() < SCENARIO_RIKKU_PORTRAIT_CHANGE) {
#else
        if (id == BTL_RIKKU && AtelGetAlbhedRikku() == 1) {
#endif
            id = FACE_EARLY_RIKKU;
        }
        p = (GsAdPacket *)TOAdpWords4((Quad32 *)p, r, g, b, a);
        u = (id % 4) * FACE_WIDTH;
        v = (id / 4) * FACE_HEIGHT;
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, u, v);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, u + FACE_WIDTH, v + FACE_HEIGHT);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x + FACE_WIDTH, y + FACE_HEIGHT);
    } else {
        p = TOAdpTEX0(p, TO_VRAM_SUMMON_FACE, 8, SCE_GS_PSMT8, 9, 8, 1, 0, TO_CLUT_SUMMON_FACE, SCE_GS_PSMCT32, 0, 0, 2);
        id -= BTL_VALEFOR;
        p = (GsAdPacket *)TOAdpWords4((Quad32 *)p, r, g, b, a);
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, (id % 5) * FACE_WIDTH, (id / 5) * FACE_HEIGHT);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x, y);
        p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, (id % 5) * FACE_WIDTH + FACE_WIDTH, (id / 5) * FACE_HEIGHT + FACE_HEIGHT);
        p = (GsAdPacket *)TOAdpXYZ2Offset((Quad32 *)p, x + FACE_WIDTH, y + FACE_HEIGHT);
    }
    return p;
}

void TOMkpUIPicture(int x, int y, int leftColor, int rightColor)
{
    g_TOPktCursor = TODrawUIPicture(g_TOPktCursor, x, y, leftColor, rightColor);
}

void *TODrawUIPicture(void *list, int x, int y, int leftColor, int rightColor)
{
    GsAdPacket *p = list;

    p[0].data = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_QUAD, 0, 15);
    p[0].reg = TO_REGS_SETUP(3, TO_REGS_TEX_QUAD);
    p[1].data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    p[1].reg = GS_REG_ALPHA_1;
    p[2].data = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    p[2].reg = GS_REG_TEST_1;
    p = TOAdpTEX0(p + 3, TO_VRAM_SUMMON_FACE, 8, SCE_GS_PSMT8, 9, 9, 1, 0, TO_CLUT_PICTURE, SCE_GS_PSMCT32, 0, 0, 2);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, leftColor);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0, 0);
    p = (GsAdPacket *)TOAdpXYZWOffset((Quad32 *)p, x, y, 0x400, 0xC8);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, rightColor);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0x200, 0);
    p = (GsAdPacket *)TOAdpXYZWOffset((Quad32 *)p, x + 0x200, y, 0x400, 0xC8);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, leftColor);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0, 0x200);
    p = (GsAdPacket *)TOAdpXYZOffset((Quad32 *)p, x, y + 0x200, 0x400);
    p = (GsAdPacket *)TOAdpGsDirectRGBA((Quad32 *)p, rightColor);
    p = (GsAdPacket *)TOAdpXY2((Quad32 *)p, 0x200, 0x1A0);
    return TOAdpXYZOffset((Quad32 *)p, x + 0x200, y + 0x1A0, 0x400);
}
