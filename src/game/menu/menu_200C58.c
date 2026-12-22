/* tu_225 0x200c58-0x201760: low; unk_200C58 (config/tu_map.tsv) */
#define TODrawMenuPlateXYWC2_Rfix _hdr_TODrawMenuPlateXYWC2_Rfix
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_caption.h"
#undef TODrawMenuPlateXYWC2_Rfix

extern void TODrawMenuPlateXYWC2_Rfix(int, int, int, int, int, int, int);
extern void TOMkpBaseMesFont(void *a, int b, int c, int d);
extern void TOMkpValueFontMClutRight(int, int, int, int);
extern s16 g_TOChrPlateWidth, g_TOChrPlateNameX, g_TOChrPlateNameY, g_TOChrPlateHpIconX, g_TOChrPlateHpIconY;
extern s16 g_TOChrPlateHpX, g_TOChrPlateHpY, g_TOChrPlateMpIconX, g_TOChrPlateMpIconY, g_TOChrPlateMpX, g_TOChrPlateMpY;
extern s16 g_TOChrPlateApBaseX, g_TOChrPlateApBaseY, g_TOChrPlateSLvValueDX, g_TOChrPlateSLvValueDY;
extern s32 g_TOChrPlateColor0, g_TOChrPlateColor1, g_TOChrPlateAltColor0, g_TOChrPlateAltColor1;
extern char g_TOMenuHpFmt[], g_TOMenuMpFmt[];

void *TOMenuDrawChrStatusPlate(void *list, int a, int b, int c)
{
    char buf[0x20];
    int w = g_TOChrPlateWidth;

    g_TOPktCursor = list;
    if (a >= 0 && a < 8) {
        TODrawMenuPlateXYWC2_Rfix(4, 5, b, c, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpBaseMesFont(TOGetSaveChrName(a), b + g_TOChrPlateNameX, c + g_TOChrPlateNameY, MenuPlayer_DamageClass(a));
        TOMkpShapeXY(0x21, b + g_TOChrPlateHpIconX, c + g_TOChrPlateHpIconY);
        func_002F0008(buf, g_TOMenuHpFmt, TkMenuGetHP(a), TkMenuGetMaxHP(a));
        TOMkpFont3d80StringColour(buf, b + g_TOChrPlateHpX, c + g_TOChrPlateHpY, 0x25);
        TOMkpShapeXY(0x22, b + g_TOChrPlateMpIconX, c + g_TOChrPlateMpIconY);
        func_002F0008(buf, g_TOMenuMpFmt, TkMenuGetMP(a), TkMenuGetMaxMP(a));
        TOMkpFont3d80StringColour(buf, b + g_TOChrPlateMpX, c + g_TOChrPlateMpY, 0x25);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0x107, b + g_TOChrPlateApBaseX + 0x68, c + g_TOChrPlateApBaseY);
        TOMkpValueFontMClutRight(func_00242468(a), b + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX, c + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
        TOMkpValueFont3d80(MsGetNextAP(a) - func_001BE5C0(a), b + g_TOChrPlateApBaseX + 0x8B, c + g_TOChrPlateApBaseY - 0xD, 0x25);
    } else {
        TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpShapeXY(0xE9, b + g_TOChrPlateHpIconX, c + g_TOChrPlateHpIconY);
        TOMkpShapeXY(0xEA, b + g_TOChrPlateMpIconX, c + g_TOChrPlateMpIconY);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0x107, b + g_TOChrPlateApBaseX + 0x68, c + g_TOChrPlateApBaseY);
    }
    return g_TOPktCursor;
}

void *TOMenuDrawChrSmallPlate(void *list, int a, int b, int c)
{
    char buf[0x20];
    int w = g_TOChrPlateWidth;

    g_TOPktCursor = list;
    if (a >= 0 && a < 8) {
        TODrawMenuPlateXYWC2_Rfix(4, 5, b, c, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpBaseMesFont(TOGetSaveChrName(a), b + g_TOChrPlateNameX, c + g_TOChrPlateNameY, MenuPlayer_DamageClass(a));
        TOMkpShapeXY(0x21, b + g_TOChrPlateHpIconX, c + g_TOChrPlateHpIconY);
        func_002F0008(buf, g_TOMenuHpFmt, TkMenuGetHP(a), TkMenuGetMaxHP(a));
        TOMkpFont3d80StringColour(buf, b + g_TOChrPlateHpX, c + g_TOChrPlateHpY, 0x25);
        TOMkpShapeXY(0x22, b + g_TOChrPlateMpIconX, c + g_TOChrPlateMpIconY);
        func_002F0008(buf, g_TOMenuMpFmt, TkMenuGetMP(a), TkMenuGetMaxMP(a));
        TOMkpFont3d80StringColour(buf, b + g_TOChrPlateMpX, c + g_TOChrPlateMpY, 0x25);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
    } else {
        TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
        TOMkpShapeXY(0xE9, b + g_TOChrPlateHpIconX, c + g_TOChrPlateHpIconY);
        TOMkpShapeXY(0xEA, b + g_TOChrPlateMpIconX, c + g_TOChrPlateMpIconY);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
    }
    return g_TOPktCursor;
}

void *TOMenuDrawChrHpMpPlateStd(void *list, int a, int b, int c)
{
    return TOMenuDrawChrHpMpPlate(list, a, b, c, 0);
}

void *TOMenuDrawChrNamePlateStd(void *list, int a, int b, int c)
{
    return TOMenuDrawChrNamePlate(list, a, b, c, 1);
}

void *TOMenuDrawChrHpMpPlate(void *list, int a, int b, int c, int d)
{
    char buf[0x20];

    g_TOPktCursor = list;
    TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, g_TOChrPlateWidth, g_TOChrPlateAltColor0, g_TOChrPlateAltColor1);
    TOMkpBaseMesFont(TOGetSaveChrName(a), b + g_TOChrPlateNameX, c + g_TOChrPlateNameY, d);
    TOMkpShapeXY(0xE9, b + g_TOChrPlateHpIconX, c + g_TOChrPlateHpIconY);
    func_002F0008(buf, g_TOMenuHpFmt, TkMenuGetHP(a), TkMenuGetMaxHP(a));
    TOMkpFont3d80StringColour(buf, b + g_TOChrPlateHpX, c + g_TOChrPlateHpY, 0x25);
    TOMkpShapeXY(0xEA, b + g_TOChrPlateMpIconX, c + g_TOChrPlateMpIconY);
    func_002F0008(buf, g_TOMenuMpFmt, TkMenuGetMP(a), TkMenuGetMaxMP(a));
    TOMkpFont3d80StringColour(buf, b + g_TOChrPlateMpX, c + g_TOChrPlateMpY, 0x25);
    TOMkpShapeXYWHC2(0xE7, b, c, 0x200, 0, 0x80808080, 0x80808080);
    return g_TOPktCursor;
}

void *TOMenuDrawChrNamePlate(void *list, int a, int b, int c, int d)
{
    char buf[0x20];

    g_TOPktCursor = list;
    TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, g_TOChrPlateWidth, g_TOChrPlateAltColor0, g_TOChrPlateAltColor1);
    TOMkpBaseMesFont(TOGetSaveChrName(a), b + g_TOChrPlateNameX, c + g_TOChrPlateNameY, d);
    TOMkpShapeXYWHC2(0xE7, b, c, 0x200, 0, 0x80808080, 0x80808080);
    return g_TOPktCursor;
}

void TOMenuDrawStatusPlayerPlate(int a, int b, int c)
{
    char buf[0x20];
    int w = g_TOChrPlateWidth;

    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(4, 5, b, c, w, g_TOChrPlateColor0, g_TOChrPlateColor1);
    TOMkpBaseMesFont(TOGetSaveChrName(a), b + g_TOChrPlateNameX, c + g_TOChrPlateNameY, MenuPlayer_DamageClass(a));
    TOMkpShapeXY(0x21, b + g_TOChrPlateHpIconX, c + g_TOChrPlateHpIconY);
    func_002F0008(buf, g_TOMenuHpFmt, TkMenuGetHP(a), TkMenuGetMaxHP(a));
    TOMkpFont3d80StringColour(buf, b + g_TOChrPlateHpX, c + g_TOChrPlateHpY, 0x25);
    TOMkpShapeXY(0x22, b + g_TOChrPlateMpIconX, c + g_TOChrPlateMpIconY);
    func_002F0008(buf, g_TOMenuMpFmt, TkMenuGetMP(a), TkMenuGetMaxMP(a));
    TOMkpFont3d80StringColour(buf, b + g_TOChrPlateMpX, c + g_TOChrPlateMpY, 0x25);
    TOMakePktBoxXYWHRGBA(0, c + 0x21, 0x200, 3, 0, 0, 0, 0x80);
    TOMkpShapeXY(0x107, b + g_TOChrPlateApBaseX + 0x68, c + g_TOChrPlateApBaseY);
    TOMkpValueFontMClutRight(func_00242468(a), b + g_TOChrPlateApBaseX + g_TOChrPlateSLvValueDX, c + g_TOChrPlateApBaseY + g_TOChrPlateSLvValueDY, 0);
    TOMkpValueFont3d80(MsGetNextAP(a) - func_001BE5C0(a), b + g_TOChrPlateApBaseX + 0x8B, c + g_TOChrPlateApBaseY - 0xD, 0x25);
    TOMenuDrawKickTmp();
}
