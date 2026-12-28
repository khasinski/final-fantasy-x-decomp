/* tu_241 0x216fa0-0x2180a0: low; ~inputSetInputInfoToCurrentFrame (config/tu_map.tsv) */
/* Message bars and small drawing helpers of the battle screen. The bar at the top shows the name of an action and
 * system messages: stolen items or gil, first strike, captured monster, learned Overdrive command or mode;
 * ms_motion_event.c opens most of them from its message queue. Other functions open message windows for the texts of battle
 * scripts, collect the digits of damage numbers for to_btl_target.c, and draw the Overdrive gauge of a character. */
#include "common.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/globals.h"
#include "ffx/menu_screens.h"




void TOBtlInitSimpleHelpMes(int index)
{
    g_TOBtlSimpleHelpMes[index].visible = 0;
    g_TOBtlSimpleHelpMes[index].font = 7;
    g_TOBtlSimpleHelpMes[index].text = 0;
    g_TOBtlSimpleHelpMes[index].width = 0;
    g_TOBtlSimpleHelpMes[index].height = 0;
}

void TOBtlCtrlSimpleHelpMesNop(int index) {
}

void TOBtlDrawSimpleHelpMes(int index)
{
    if (g_TOBtlSimpleHelpMes[index].visible != 0) {
        TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_HELP_WINDOW, MENU_SHAPE_HELP_WINDOW_BAR, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
        TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_HELP_PLATE, MENU_SHAPE_HELP_PLATE_BAR, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, 0x40000000, 0x40000000);
        TOMkpShapeXY(MENU_SHAPE_HELP_LABEL, g_TOHelpWinX + 0x50, g_TOHelpWinY);
        TOMkpBaseMesFontLClutTypeRGBA(g_TOBtlSimpleHelpMes[index].font, g_TOBtlSimpleHelpMes[index].text, (MENU_SCREEN_W - g_TOBtlSimpleHelpMes[index].width) / 2, 0xC, 0, 1, 0x80, 0x80, 0x80, 0x80);
    }
}

int TOBtlOpenSimpleHelpMes(int index, u8 *text)
{
    TOBtlInitSimpleHelpMes(index);
    g_TOBtlSimpleHelpMes[index].visible = 1;
    g_TOBtlSimpleHelpMes[index].font = 7;
    g_TOBtlSimpleHelpMes[index].text = text;
    _TOGetMessageWH(7, text, &g_TOBtlSimpleHelpMes[index].width, &g_TOBtlSimpleHelpMes[index].height, 1, 0);
    return 1;
}

void TOBtlHideSimpleHelpMes(int index)
{
    g_TOBtlSimpleHelpMes[index].visible = 0;
}

void TOBtlCloseSimpleHelpMes(void)
{
    TOBtlHideSimpleHelpMes(0);
}

int TOBtlOpenSignWindow(u16 id)
{
    u8 *texts;
    BattleActionData *action = MsGetComData(id, &texts);

    if (!((action->flags >> 2) & 1)) {
        return 0;
    }
    TOBtlOpenSimpleHelpMes(1, texts + action->name.parts[0].offset);
    return 1;
}

void TOBtlCloseSignWindow(void)
{
    TOBtlHideSimpleHelpMes(1);
}

int TOBtlDrawStdChrNameMessageWindow(int chr, int textId)
{
    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)TOGetSaveChrName(chr));
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(textId, 0));
    return 7;
}

int TOBtlDrawGetLimitTypeMessageWindow(int chr, int mode)
{
    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)TOGetSaveChrName(chr));
    TOBtlSetMacroCommandType(7, 1, 0);
    TOBtlSetMacroCommandValue(7, 1, (sptr)MsMenuGetText(1, mode + 0x1033, 0));
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(0x300F, 0));
    return 7;
}

int TOBtlDrawGetItemMessageWindow(int item, int count)
{
    u8 *text;

    TOBtlSetMacroCommandType(7, 0, 0x33);
    TOBtlSetMacroCommandValue(7, 0, item);
    TOBtlSetMacroCommandType(7, 1, 1);
    TOBtlSetMacroCommandValue(7, 1, count);
    if (count == -1) {
        text = MsGetRomBtlText(0x3007, 0);
    }
    if (count == 0) {
        text = MsGetRomBtlText(0x3008, 0);
    }
    if (count == 1) {
        text = MsGetRomBtlText(0x3005, 0);
    }
    if (count >= 2) {
        text = MsGetRomBtlText(0x3006, 0);
    }
    TOBtlOpenSimpleHelpMes(0, text);
    return 7;
}

int TOBtlDrawGetMoneyMessageWindow(int gil)
{
    u8 *text;

    TOBtlSetMacroCommandType(7, 0, 1);
    TOBtlSetMacroCommandValue(7, 0, gil);
    if (gil < 0) {
        text = MsGetRomBtlText(0x301A, 0);
    }
    if (gil == 0) {
        text = MsGetRomBtlText(0x3019, 0);
    }
    if (gil > 0) {
        text = MsGetRomBtlText(0x3018, 0);
    }
    TOBtlOpenSimpleHelpMes(0, text);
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

int TOBtlDrawCaptureMonsterMessageWindow(int monster, int textId)
{
    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)MsGetRamChrName(monster));
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(textId, 0));
    return 7;
}

int TOBtlDrawLearningMessageWindow(int chr, int command)
{
    u8 *texts;
    BattleActionData *action;
    sptr name;

    TOBtlSetMacroCommandType(7, 0, 0);
    TOBtlSetMacroCommandValue(7, 0, (sptr)TOGetSaveChrName(chr));
    action = MsGetComData(command, &texts);
    name = (sptr)texts + action->name.parts[0].offset;
    TOBtlSetMacroCommandType(7, 1, 0);
    TOBtlSetMacroCommandValue(7, 1, name);
    TOBtlOpenSimpleHelpMes(0, MsGetRomBtlText(0x300D, 0));
    return 7;
}

void TODrawAMES(int window, u8 *text, int x, int y, int align)
{
    TOInitMessageWindow(window);
    TOSetMessageWindowType(window, 0, 0);
    TOSetMessageAuto(window, text, text);
    TOSetMessageWindowPosition(window, align, x, y);
    TOSetMessageWindowPriority(window, 4);
    TOSetMessageWindowFocus(window);
    TOOpenMessageWindow(window);
}

void TODrawAMES_EVJIMAKU(int window, u8 *text)
{
    TOInitMessageWindow(window);
    TOSetMessageWindowType(window, 1, 0x2002);
    TOSetMessageAuto(window, text, text);
    TOSetMessageWindowPosition(window, 4, 0x100, 0x1C0);
    TOSetMessageWindowPriority(window, 4);
    TOSetMessageWindowFocus(window);
    TOOpenMessageWindow(window);
}

void TODrawAMES_CENTERMES(int window, u8 *text)
{
    TOInitMessageWindow(window);
#ifdef FFX_MSG_LEGACY
    TOSetMessageWindowType(window, 1, 0x2002);
#else
    TOSetMessageWindowType(window, 1, 0x2402);
#endif
    TOSetMessageAuto(window, text, text);
    TOSetMessageWindowPosition(window, 4, 0x100, 0xE0);
    TOSetMessageWindowPriority(window, 4);
    TOSetMessageWindowFocus(window);
    TOOpenMessageWindow(window);
}

void TODrawAMES_EVJIMAKU_ALBHED(int window, u8 *text)
{
    TOInitMessageWindow(window);
    TOSetMessageWindowType(window, 1, 0x6002);
    TOSetMessageAuto(window, text, text);
    TOSetMessageWindowPosition(window, 4, 0x100, 0x1C0);
    TOSetMessageWindowPriority(window, 4);
    TOSetMessageWindowFocus(window);
    TOOpenMessageWindow(window);
}

void TODrawAMES_AREA_XY(int window, u8 *text, int x, int y)
{
    TOInitMessageWindow(window);
    TOSetMessageWindowType(window, 10, 0x2000);
    TOSetMessageAuto(window, text, text);
    TOSetMessageArea(window, 0, 12, 0x200, 12);
    TOSetMessageWindowPosition(window, 4, x, y);
    TOSetMessageWindowPriority(window, 4);
    TOSetMessageWindowFocus(window);
    TOOpenMessageWindow(window);
}

typedef struct {
    u8 c[5][4][4];
} BtlBarPal;

extern BtlBarPal g_TOBtlBarPal;

void TOBtlDrawGradientBarTwoPart(int x, int y, int w, int h, int palette)
{
    R4Quad quad;
    BtlBarPal colors = g_TOBtlBarPal;
    s16 rightW = w - 0x3C;
    int rightX;

    TOSetPolyG4A_XYWH(&quad, x, y, 0x3C, h);
    TOSetPolyG4A_RGBA(&quad, 0, colors.c[palette][0][0], colors.c[palette][0][1], colors.c[palette][0][2], colors.c[palette][0][3]);
    TOSetPolyG4A_RGBA(&quad, 1, colors.c[palette][1][0], colors.c[palette][1][1], colors.c[palette][1][2], colors.c[palette][1][3]);
    TOSetPolyG4A_RGBA(&quad, 2, colors.c[palette][0][0], colors.c[palette][0][1], colors.c[palette][0][2], colors.c[palette][0][3]);
    TOSetPolyG4A_RGBA(&quad, 3, colors.c[palette][1][0], colors.c[palette][1][1], colors.c[palette][1][2], colors.c[palette][1][3]);
    TODrawPolyG4A(&quad);

    rightX = x + 0x3C;
    TOSetPolyG4A_XYWH(&quad, rightX, y, rightW, h);
    TOSetPolyG4A_RGBA(&quad, 0, colors.c[palette][1][0], colors.c[palette][1][1], colors.c[palette][1][2], colors.c[palette][1][3]);
    TOSetPolyG4A_RGBA(&quad, 1, colors.c[palette][2][0], colors.c[palette][2][1], colors.c[palette][2][2], colors.c[palette][2][3]);
    TOSetPolyG4A_RGBA(&quad, 2, colors.c[palette][1][0], colors.c[palette][1][1], colors.c[palette][1][2], colors.c[palette][1][3]);
    TOSetPolyG4A_RGBA(&quad, 3, colors.c[palette][2][0], colors.c[palette][2][1], colors.c[palette][2][2], colors.c[palette][2][3]);
    TODrawPolyG4A(&quad);
}

int TOBtlSetDamageValue(s16 x, s16 y, int code, u8 r, u8 g, u8 b, u8 a)
{
    BattleDamageGlyph *glyph;

    if (g_TOBtlDamageGlyphCount >= 0x3F) {
        return -1;
    }
    glyph = &g_TOBtlDamageGlyphs[g_TOBtlDamageGlyphCount];
    glyph->color.c[3] = a;
    glyph->x = x;
    glyph->y = y;
    glyph->color.c[0] = r;
    glyph->color.c[1] = g;
    glyph->color.c[2] = b;
    glyph->code = code;
    return g_TOBtlDamageGlyphCount = g_TOBtlDamageGlyphCount + 1;
}

int TOBtlSetDamageGlyph(s16 x, s16 y, int w4, int code, u8 r, u8 g, u8 b, u8 a)
{
    BattleDamageGlyph *glyph;

    if (g_TOBtlDamageGlyphCount >= 0x3F) {
        return -1;
    }
    glyph = &g_TOBtlDamageGlyphs[g_TOBtlDamageGlyphCount];
    glyph->color.c[3] = a;
    glyph->x = x;
    glyph->y = y;
    glyph->color.c[0] = r;
    glyph->color.c[1] = g;
    glyph->color.c[2] = b;
    glyph->code = code;
    glyph->w4 = w4;
    return g_TOBtlDamageGlyphCount = g_TOBtlDamageGlyphCount + 1;
}

/* Draws the collected glyphs and empties the list. A code is a digit 0 to 9 or an ASCII letter; in the font the letters
 * alternate between upper and lower case, from G on behind the lead byte 0x23. */
void TOBtlDrawDamageGlyphs(void)
{
    TOGlyphInfo info;
    TextItem item;
    u8 str[4];
    s16 i;

    memset(str, 0, 4);
    TOMkpPlainDrawRegs();
    for (i = 0; i < g_TOBtlDamageGlyphCount; i++) {
        BattleDamageGlyph *glyph = &g_TOBtlDamageGlyphs[i];
        item.clut = 0;
        item.box.x0 = glyph->x;
        item.box.y0 = glyph->y;
        item.col.c[0] = glyph->color.c[0];
        item.col.c[1] = glyph->color.c[1];
        item.col.c[2] = glyph->color.c[2];
        item.col.c[3] = glyph->color.c[3];
        if (glyph->code >= 0 && glyph->code <= 9) {
            str[0] = glyph->code + 0x30;
        }
        if (glyph->code >= 'A' && glyph->code <= 'Z') {
            if (glyph->code >= 'G') {
                str[0] = 0x23;
                str[1] = (glyph->code - 'G') * 2 + 0x30;
                str[2] = 0;
            } else {
                str[1] = 0;
                str[0] = (glyph->code - 'A') * 2 - 0xC;
            }
        }
        /* i[...]: written the usual way the operands of an addu change places */
        if (i[g_TOBtlDamageGlyphs].code >= 'a' && i[g_TOBtlDamageGlyphs].code <= 'z') {
            if (i[g_TOBtlDamageGlyphs].code >= 'g') {
                str[2] = 0;
                str[0] = 0x23;
                str[1] = (i[g_TOBtlDamageGlyphs].code - 'g') * 2 + 0x31;
            } else {
                str[1] = 0;
                str[0] = (i[g_TOBtlDamageGlyphs].code - 'a') * 2 - 0xB;
            }
        }
        TOFontGlyphSprite(str, &info);
        TOGlyphAdvance(&item, &info);
    }
    g_TOBtlDamageGlyphCount = 0;
}

void TODrawBoxXYWHC2FW(int x, int y, int w, int h, u32 c0, u32 c1, int maxw);

void TOBtlDrawLimitGauge(int chr, int x, int y)
{
    s16 frameRect[4];
    s16 fillRect[4];
    double max;
    double gauge;

    frameRect[0] = x;
    frameRect[1] = y;
    frameRect[2] = g_TOBtlGaugeFrameW;
    frameRect[3] = g_TOBtlGaugeFrameH;
    fillRect[0] = g_TOBtlGaugeFillOfsX + x - 1;
    fillRect[1] = g_TOBtlGaugeFillOfsY + y;
    fillRect[2] = g_TOBtlGaugeFillW;
    fillRect[3] = g_TOBtlGaugeFillH;
    TOMakePktBoxXYWHRGBA(frameRect[0], frameRect[1], frameRect[2], frameRect[3], 0, 0, 0, 0x80);
    max = (double)MsGetChrLimitGaugeMax(chr);
    gauge = (double)MsGetChrLimitGauge(chr);
    if (max != 0.0 && gauge != 0.0) {
        if (gauge >= max) {
            TOMakePktBoxXYWHRGBA(fillRect[0], fillRect[1], fillRect[2], fillRect[3], 0xF7, 0x79, 0x2E, 0x80);
        } else {
            int w = fillRect[2];
            double ratio = gauge * (double)w / max;

            TODrawBoxXYWHC2FW(fillRect[0], fillRect[1], (int)ratio, fillRect[3], 0x808AF8FF, 0x801777E3, w);
        }
    }
}
