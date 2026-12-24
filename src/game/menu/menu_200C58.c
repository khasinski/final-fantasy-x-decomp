/* tu_225 0x200c58-0x201760: low; unk_200C58 (config/tu_map.tsv) */
/* Draws the plates of one party member in the menus. The full plate has the name, HP, MP, sphere level (S.Lv) and the
 * AP still missing to the next one; smaller versions show name, HP and MP or only the name. For an invalid member
 * number the first two draw an empty plate. The tk_224930.c wrappers put the plates into the menu draw packet; the
 * version that sends its own packet is used by the Ability menu. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_caption.h"

extern s16 g_TOChrPlateWidth, g_TOChrPlateNameX, g_TOChrPlateNameY, g_TOChrPlateHpIconX, g_TOChrPlateHpIconY;
extern s16 g_TOChrPlateHpX, g_TOChrPlateHpY, g_TOChrPlateMpIconX, g_TOChrPlateMpIconY, g_TOChrPlateMpX, g_TOChrPlateMpY;
extern s16 g_TOChrPlateApBaseX, g_TOChrPlateApBaseY, g_TOChrPlateSLvValueDX, g_TOChrPlateSLvValueDY;
extern s32 g_TOChrPlateColor0, g_TOChrPlateColor1, g_TOChrPlateAltColor0, g_TOChrPlateAltColor1;
extern char g_TOMenuHpFmt[], g_TOMenuMpFmt[];

void *TOMenuDrawChrStatusPlate(void *list, int chr, int x, int y)
{
    char buf[0x20];
    int w = g_TOChrPlateWidth;

    g_TOPktCursor = list;
    if (chr >= 0 && chr < 8) {
        TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_CHR_PLATE, MENU_SHAPE_CHR_PLATE_BAR, x, y, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpBaseMesFont(TOGetSaveChrName(chr), x + g_TOChrPlateNameX, y + g_TOChrPlateNameY, MenuPlayer_DamageClass(chr));
        TOMkpShapeXY(MENU_SHAPE_HP, x + g_TOChrPlateHpIconX, y + g_TOChrPlateHpIconY);
        sprintf(buf, g_TOMenuHpFmt, TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
        TOMkpFont3d80StringColour(buf, x + g_TOChrPlateHpX, y + g_TOChrPlateHpY, 0x25);
        TOMkpShapeXY(MENU_SHAPE_MP, x + g_TOChrPlateMpIconX, y + g_TOChrPlateMpIconY);
        sprintf(buf, g_TOMenuMpFmt, TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
        TOMkpFont3d80StringColour(buf, x + g_TOChrPlateMpX, y + g_TOChrPlateMpY, 0x25);
        TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), 0, y, 0x200, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_SPHERE_LEVEL), x + g_TOChrPlateApBaseX + 0x68, y + g_TOChrPlateApBaseY);
        TOMkpValueFontMClutRight(TkMenuGetSP(chr), x + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX, y + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
        TOMkpValueFont3d80(MsGetNextAP(chr) - MsGetSaveNextAP(chr), x + g_TOChrPlateApBaseX + 0x8B, y + g_TOChrPlateApBaseY - 0xD, 0x25);
    } else {
        /* DEBT(TYPE): this call was compiled with a void prototype. The other five calls of this file fit void as well, and so
         * does the definition. The header says int because five other files match only with int or without a prototype. */
        EE_PROTO(void (*)(int, int, int, int, int, u32, u32), TODrawMenuPlateXYWC2_Rfix)(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE), MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_BAR), x, y, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), x + g_TOChrPlateHpIconX, y + g_TOChrPlateHpIconY);
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_MP), x + g_TOChrPlateMpIconX, y + g_TOChrPlateMpIconY);
        TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), 0, y, 0x200, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_SPHERE_LEVEL), x + g_TOChrPlateApBaseX + 0x68, y + g_TOChrPlateApBaseY);
    }
    return g_TOPktCursor;
}

void *TOMenuDrawChrSmallPlate(void *list, int chr, int x, int y)
{
    char buf[0x20];
    int w = g_TOChrPlateWidth;

    g_TOPktCursor = list;
    if (chr >= 0 && chr < 8) {
        TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_CHR_PLATE, MENU_SHAPE_CHR_PLATE_BAR, x, y, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpBaseMesFont(TOGetSaveChrName(chr), x + g_TOChrPlateNameX, y + g_TOChrPlateNameY, MenuPlayer_DamageClass(chr));
        TOMkpShapeXY(MENU_SHAPE_HP, x + g_TOChrPlateHpIconX, y + g_TOChrPlateHpIconY);
        sprintf(buf, g_TOMenuHpFmt, TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
        TOMkpFont3d80StringColour(buf, x + g_TOChrPlateHpX, y + g_TOChrPlateHpY, 0x25);
        TOMkpShapeXY(MENU_SHAPE_MP, x + g_TOChrPlateMpIconX, y + g_TOChrPlateMpIconY);
        sprintf(buf, g_TOMenuMpFmt, TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
        TOMkpFont3d80StringColour(buf, x + g_TOChrPlateMpX, y + g_TOChrPlateMpY, 0x25);
        TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), 0, y, 0x200, 0, 0x80808080, 0x80808080);
    } else {
        /* DEBT(TYPE): compiled with a void prototype, see TOMenuDrawChrStatusPlate */
        EE_PROTO(void (*)(int, int, int, int, int, u32, u32), TODrawMenuPlateXYWC2_Rfix)(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE), MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_BAR), x, y, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), x + g_TOChrPlateHpIconX, y + g_TOChrPlateHpIconY);
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_MP), x + g_TOChrPlateMpIconX, y + g_TOChrPlateMpIconY);
        TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), 0, y, 0x200, 0, 0x80808080, 0x80808080);
    }
    return g_TOPktCursor;
}

void *TOMenuDrawChrHpMpPlateStd(void *list, int chr, int x, int y)
{
    return TOMenuDrawChrHpMpPlate(list, chr, x, y, 0);
}

void *TOMenuDrawChrNamePlateStd(void *list, int chr, int x, int y)
{
    return TOMenuDrawChrNamePlate(list, chr, x, y, 1);
}

void *TOMenuDrawChrHpMpPlate(void *list, int chr, int x, int y, int clut)
{
    char buf[0x20];

    g_TOPktCursor = list;
    TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE), MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_BAR), x, y, g_TOChrPlateWidth, g_TOChrPlateAltColor0, g_TOChrPlateAltColor1);
    TOMkpBaseMesFont(TOGetSaveChrName(chr), x + g_TOChrPlateNameX, y + g_TOChrPlateNameY, clut);
    TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_HP), x + g_TOChrPlateHpIconX, y + g_TOChrPlateHpIconY);
    sprintf(buf, g_TOMenuHpFmt, TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
    TOMkpFont3d80StringColour(buf, x + g_TOChrPlateHpX, y + g_TOChrPlateHpY, 0x25);
    TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_MP), x + g_TOChrPlateMpIconX, y + g_TOChrPlateMpIconY);
    sprintf(buf, g_TOMenuMpFmt, TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
    TOMkpFont3d80StringColour(buf, x + g_TOChrPlateMpX, y + g_TOChrPlateMpY, 0x25);
    TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), x, y, 0x200, 0, 0x80808080, 0x80808080);
    return g_TOPktCursor;
}

void *TOMenuDrawChrNamePlate(void *list, int chr, int x, int y, int clut)
{
    char buf[0x20];

    g_TOPktCursor = list;
    TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE), MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_BAR), x, y, g_TOChrPlateWidth, g_TOChrPlateAltColor0, g_TOChrPlateAltColor1);
    TOMkpBaseMesFont(TOGetSaveChrName(chr), x + g_TOChrPlateNameX, y + g_TOChrPlateNameY, clut);
    TOMkpShapeXYWHC2(MENU_SHAPE_A2(MENU_SHAPE_CHR_PLATE_LINE), x, y, 0x200, 0, 0x80808080, 0x80808080);
    return g_TOPktCursor;
}

void TOMenuDrawStatusPlayerPlate(int chr, int x, int y)
{
    char buf[0x20];
    int w = g_TOChrPlateWidth;

    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_CHR_PLATE, MENU_SHAPE_CHR_PLATE_BAR, x, y, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
    TOMkpBaseMesFont(TOGetSaveChrName(chr), x + g_TOChrPlateNameX, y + g_TOChrPlateNameY, MenuPlayer_DamageClass(chr));
    TOMkpShapeXY(MENU_SHAPE_HP, x + g_TOChrPlateHpIconX, y + g_TOChrPlateHpIconY);
    sprintf(buf, g_TOMenuHpFmt, TkMenuGetHP(chr), TkMenuGetMaxHP(chr));
    TOMkpFont3d80StringColour(buf, x + g_TOChrPlateHpX, y + g_TOChrPlateHpY, 0x25);
    TOMkpShapeXY(MENU_SHAPE_MP, x + g_TOChrPlateMpIconX, y + g_TOChrPlateMpIconY);
    sprintf(buf, g_TOMenuMpFmt, TkMenuGetMP(chr), TkMenuGetMaxMP(chr));
    TOMkpFont3d80StringColour(buf, x + g_TOChrPlateMpX, y + g_TOChrPlateMpY, 0x25);
    TOMakePktBoxXYWHRGBA(0, y + 0x21, 0x200, 3, 0, 0, 0, 0x80);
    TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_SPHERE_LEVEL), x + g_TOChrPlateApBaseX + 0x68, y + g_TOChrPlateApBaseY);
    TOMkpValueFontMClutRight(TkMenuGetSP(chr), x + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX, y + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
    TOMkpValueFont3d80(MsGetNextAP(chr) - MsGetSaveNextAP(chr), x + g_TOChrPlateApBaseX + 0x8B, y + g_TOChrPlateApBaseY - 0xD, 0x25);
    TOMenuDrawKickTmp();
}
