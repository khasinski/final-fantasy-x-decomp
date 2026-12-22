/* tu_241 0x216fa0-0x2180a0: low; ~inputSetInputInfoToCurrentFrame (config/tu_map.tsv) */
#define TODrawMenuPlateXYWC2_Rfix _hdr_TODrawMenuPlateXYWC2_Rfix
#define TOBtlInitSimpleHelpMes _hdr_TOBtlInitSimpleHelpMes
#include "common.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/globals.h"
#undef TODrawMenuPlateXYWC2_Rfix
#undef TOBtlInitSimpleHelpMes

int TODrawMenuPlateXYWC2_Rfix(int a, int b, int x, int y, int w, u32 c0, u32 c1);



void TOBtlInitSimpleHelpMes(int i)
{
    g_TOBtlSimpleHelpMes[i].visible = 0;
    g_TOBtlSimpleHelpMes[i].font = 7;
    g_TOBtlSimpleHelpMes[i].text = 0;
    g_TOBtlSimpleHelpMes[i].width = 0;
    g_TOBtlSimpleHelpMes[i].height = 0;
}

void TOBtlCtrlSimpleHelpMesNop(int a) {
}

void TOBtlDrawSimpleHelpMes(int i)
{
    if (g_TOBtlSimpleHelpMes[i].visible != 0) {
        TODrawMenuPlateXYWC2_Rfix(0x45, 0x46, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
        TODrawMenuPlateXYWC2_Rfix(6, 7, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, 0x40000000, 0x40000000);
        TOMkpShapeXY(0x3E, g_TOHelpWinX + 0x50, g_TOHelpWinY);
        TOMkpBaseMesFontLClutTypeRGBA(g_TOBtlSimpleHelpMes[i].font, (int)g_TOBtlSimpleHelpMes[i].text, (0x200 - g_TOBtlSimpleHelpMes[i].width) / 2, 0xC, 0, 1, 0x80, 0x80, 0x80, 0x80);
    }
}

int TOBtlOpenSimpleHelpMes(int i, u8 *text)
{
    TOBtlInitSimpleHelpMes(i);
    g_TOBtlSimpleHelpMes[i].visible = 1;
    g_TOBtlSimpleHelpMes[i].font = 7;
    g_TOBtlSimpleHelpMes[i].text = text;
    _TOGetMessageWH(7, text, &g_TOBtlSimpleHelpMes[i].width, &g_TOBtlSimpleHelpMes[i].height, 1, 0);
    return 1;
}

void TOBtlHideSimpleHelpMes(int i)
{
    g_TOBtlSimpleHelpMes[i].visible = 0;
}

void TOBtlCloseSimpleHelpMes(void)
{
    TOBtlHideSimpleHelpMes(0);
}

int TOBtlOpenSignWindow(u16 id)
{
    u8 *base;
    BattleActionData *t = MsGetComData(id, &base);

    if (!((t->flags >> 2) & 1)) {
        return 0;
    }
    TOBtlOpenSimpleHelpMes(1, base + t->name.parts[0].offset);
    return 1;
}

void TOBtlCloseSignWindow(void)
{
    TOBtlHideSimpleHelpMes(1);
}

int TOBtlDrawStdChrNameMessageWindow(int a, int b)
{
    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)TOGetSaveChrName(a));
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(b, 0));
    return 7;
}

int TOBtlDrawGetLimitTypeMessageWindow(int a, int b)
{
    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)TOGetSaveChrName(a));
    TOBtlSetMacroCommandType(7, 1, 0);
    TOBtlSetMacroCommandValue(7, 1, (sptr)MsMenuGetText(1, b + 0x1033, 0));
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(0x300F, 0));
    return 7;
}

int TOBtlDrawGetItemMessageWindow(int a, int n)
{
    u8 *text;

    TOBtlSetMacroCommandType(7, 0, 0x33);
    TOBtlSetMacroCommandValue(7, 0, a);
    TOBtlSetMacroCommandType(7, 1, 1);
    TOBtlSetMacroCommandValue(7, 1, n);
    if (n == -1) {
        text = MsGetRomBtlText(0x3007, 0);
    }
    if (n == 0) {
        text = MsGetRomBtlText(0x3008, 0);
    }
    if (n == 1) {
        text = MsGetRomBtlText(0x3005, 0);
    }
    if (n >= 2) {
        text = MsGetRomBtlText(0x3006, 0);
    }
    TOBtlOpenSimpleHelpMes(0, text);
    return 7;
}

int TOBtlDrawGetMoneyMessageWindow(int a)
{
    u8 *s;

    TOBtlSetMacroCommandType(7, 0, 1);
    TOBtlSetMacroCommandValue(7, 0, a);
    if (a < 0) {
        s = MsGetRomBtlText(0x301A, 0);
    }
    if (a == 0) {
        s = MsGetRomBtlText(0x3019, 0);
    }
    if (a > 0) {
        s = MsGetRomBtlText(0x3018, 0);
    }
    TOBtlOpenSimpleHelpMes(0, s);
    return 7;
}

int TOBtlDrawFirstStrikePlayerMessageWindow(void)
{
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(0x3002, 0));
    return 7;
}

int TOBtlDrawFirstStrikeEnemyMessageWindow(void)
{
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(0x3003, 0));
    return 7;
}

int TOBtlDrawCaptureMonsterMessageWindow(int a, int b)
{
    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)MsGetRamChrName(a));
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(b, 0));
    return 7;
}

int TOBtlDrawLearningMessageWindow(int a, int b)
{
    u8 *base;
    BattleActionData *t;
    int ofs;

    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)TOGetSaveChrName(a));
    t = MsGetComData(b, &base);
    ofs = (int)base + t->name.parts[0].offset;
    TOBtlSetMacroCommandType(7, 1, 0);
    TOBtlSetMacroCommandValue(7, 1, ofs);
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(0x300D, 0));
    return 7;
}

void TODrawAMES(int w, u8 *x, int px, int py, int align)
{
    TOInitMessageWindow(w);
    TOSetMessageWindowType(w, 0, 0);
    TOSetMessageAuto(w, x, x);
    TOSetMessageWindowPosition(w, align, px, py);
    TOSetMessageWindowPriority(w, 4);
    TOSetMessageWindowFocus(w);
    TOOpenMessageWindow(w);
}

void TODrawAMES_EVJIMAKU(int w, u8 *x)
{
    TOInitMessageWindow(w);
    TOSetMessageWindowType(w, 1, 0x2002);
    TOSetMessageAuto(w, x, x);
    TOSetMessageWindowPosition(w, 4, 0x100, 0x1C0);
    TOSetMessageWindowPriority(w, 4);
    TOSetMessageWindowFocus(w);
    TOOpenMessageWindow(w);
}

void TODrawAMES_CENTERMES(int w, u8 *x)
{
    TOInitMessageWindow(w);
    TOSetMessageWindowType(w, 1, 0x2402);
    TOSetMessageAuto(w, x, x);
    TOSetMessageWindowPosition(w, 4, 0x100, 0xE0);
    TOSetMessageWindowPriority(w, 4);
    TOSetMessageWindowFocus(w);
    TOOpenMessageWindow(w);
}

void TODrawAMES_EVJIMAKU_ALBHED(int w, u8 *x)
{
    TOInitMessageWindow(w);
    TOSetMessageWindowType(w, 1, 0x6002);
    TOSetMessageAuto(w, x, x);
    TOSetMessageWindowPosition(w, 4, 0x100, 0x1C0);
    TOSetMessageWindowPriority(w, 4);
    TOSetMessageWindowFocus(w);
    TOOpenMessageWindow(w);
}

void TODrawAMES_AREA_XY(int w, u8 *a, int b, int c)
{
    TOInitMessageWindow(w);
    TOSetMessageWindowType(w, 10, 0x2000);
    TOSetMessageAuto(w, a, a);
    TOSetMessageArea(w, 0, 12, 0x200, 12);
    TOSetMessageWindowPosition(w, 4, b, c);
    TOSetMessageWindowPriority(w, 4);
    TOSetMessageWindowFocus(w);
    TOOpenMessageWindow(w);
}

typedef struct {
    u8 c[5][4][4];
} BtlBarPal;

extern BtlBarPal g_TOBtlBarPal;

void TOBtlDrawGradientBarTwoPart(int x, int y, int w, int h, int col)
{
    R4Quad q;
    BtlBarPal pal = g_TOBtlBarPal;
    s16 mid = w - 0x3C;
    int x2;

    TOSetPolyG4A_XYWH(&q, x, y, 0x3C, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][0][0], pal.c[col][0][1], pal.c[col][0][2], pal.c[col][0][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][0][0], pal.c[col][0][1], pal.c[col][0][2], pal.c[col][0][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TODrawPolyG4A(&q);

    x2 = x + 0x3C;
    TOSetPolyG4A_XYWH(&q, x2, y, mid, h);
    TOSetPolyG4A_RGBA(&q, 0, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 1, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TOSetPolyG4A_RGBA(&q, 2, pal.c[col][1][0], pal.c[col][1][1], pal.c[col][1][2], pal.c[col][1][3]);
    TOSetPolyG4A_RGBA(&q, 3, pal.c[col][2][0], pal.c[col][2][1], pal.c[col][2][2], pal.c[col][2][3]);
    TODrawPolyG4A(&q);
}

int TOBtlSetDamageValue(s16 x, s16 y, int code, u8 c0, u8 c1, u8 c2, u8 c3)
{
    BattleDamageGlyph *e;

    if (g_TOBtlDamageGlyphCount >= 0x3F) {
        return -1;
    }
    e = &g_TOBtlDamageGlyphs[g_TOBtlDamageGlyphCount];
    e->color.c[3] = c3;
    e->x = x;
    e->y = y;
    e->color.c[0] = c0;
    e->color.c[1] = c1;
    e->color.c[2] = c2;
    e->code = code;
    return g_TOBtlDamageGlyphCount = g_TOBtlDamageGlyphCount + 1;
}

int TOBtlSetDamageGlyph(s16 x, s16 y, int w4, int code, u8 c0, u8 c1, u8 c2, u8 c3)
{
    BattleDamageGlyph *e;

    if (g_TOBtlDamageGlyphCount >= 0x3F) {
        return -1;
    }
    e = &g_TOBtlDamageGlyphs[g_TOBtlDamageGlyphCount];
    e->color.c[3] = c3;
    e->x = x;
    e->y = y;
    e->color.c[0] = c0;
    e->color.c[1] = c1;
    e->color.c[2] = c2;
    e->code = code;
    e->w4 = w4;
    return g_TOBtlDamageGlyphCount = g_TOBtlDamageGlyphCount + 1;
}

void TOBtlDrawDamageGlyphs(void)
{
    R4CharInfo glyph;
    TextItem item;
    u8 str[4];
    s16 i;

    func_002EF0D0(str, 0, 4);
    TOMkpPlainDrawRegs();
    for (i = 0; i < g_TOBtlDamageGlyphCount; i++) {
        BattleDamageGlyph *e = &g_TOBtlDamageGlyphs[i];
        item.f13 = 0;
        item.box.x0 = e->x;
        item.box.y0 = e->y;
        item.col.c[0] = e->color.c[0];
        item.col.c[1] = e->color.c[1];
        item.col.c[2] = e->color.c[2];
        item.col.c[3] = e->color.c[3];
        if (e->code >= 0 && e->code <= 9) {
            str[0] = e->code + 0x30;
        }
        if (e->code >= 0x41 && e->code <= 0x5A) {
            if (e->code >= 0x47) {
                str[0] = 0x23;
                str[1] = (e->code - 0x47) * 2 + 0x30;
                str[2] = 0;
            } else {
                str[1] = 0;
                str[0] = (e->code - 0x41) * 2 - 0xC;
            }
        }
        if (i[g_TOBtlDamageGlyphs].code >= 0x61 && i[g_TOBtlDamageGlyphs].code <= 0x7A) {
            if (i[g_TOBtlDamageGlyphs].code >= 0x67) {
                str[2] = 0;
                str[0] = 0x23;
                str[1] = (i[g_TOBtlDamageGlyphs].code - 0x67) * 2 + 0x31;
            } else {
                str[1] = 0;
                str[0] = (i[g_TOBtlDamageGlyphs].code - 0x61) * 2 - 0xB;
            }
        }
        TOFontGlyphSprite(str, &glyph);
        TOGlyphAdvance(&item, &glyph);
    }
    g_TOBtlDamageGlyphCount = 0;
}

void TODrawBoxXYWHC2FW(int x, int y, int w, int h, u32 c0, u32 c1, int maxw);

void TOBtlDrawLimitGauge(int id, int x, int y)
{
    s16 r0[4];
    s16 r1[4];
    double gmax;
    double gcur;

    r0[0] = x;
    r0[1] = y;
    r0[2] = g_TOBtlGaugeFrameW;
    r0[3] = g_TOBtlGaugeFrameH;
    r1[0] = g_TOBtlGaugeFillOfsX + x - 1;
    r1[1] = g_TOBtlGaugeFillOfsY + y;
    r1[2] = g_TOBtlGaugeFillW;
    r1[3] = g_TOBtlGaugeFillH;
    TOMakePktBoxXYWHRGBA(r0[0], r0[1], r0[2], r0[3], 0, 0, 0, 0x80);
    gmax = (double)MsGetChrLimitGaugeMax(id);
    gcur = (double)MsGetChrLimitGauge(id);
    if (gmax != 0.0 && gcur != 0.0) {
        if (gcur >= gmax) {
            TOMakePktBoxXYWHRGBA(r1[0], r1[1], r1[2], r1[3], 0xF7, 0x79, 0x2E, 0x80);
        } else {
            int w = r1[2];
            double ratio = gcur * (double)w / gmax;

            TODrawBoxXYWHC2FW(r1[0], r1[1], (int)ratio, r1[3], 0x808AF8FF, 0x801777E3, w);
        }
    }
}
