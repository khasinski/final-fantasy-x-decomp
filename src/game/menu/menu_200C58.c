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
extern s16 D_00324208, D_00324214, D_00324216, D_00324218, D_0032421A;
extern s16 D_0032421C, D_0032421E, D_00324220, D_00324222, D_00324224, D_00324226;
extern s16 D_00324228, D_0032422A, D_0032422C, D_0032422E;
extern s32 D_0032420C, D_00324210, D_003242E4, D_003242E8;
extern char D_005700A0[], D_005700A8[];

void *TOMenuDrawChrStatusPlate(void *list, int a, int b, int c)
{
    char buf[0x20];
    int w = D_00324208;

    g_TOPktCursor = list;
    if (a >= 0 && a < 8) {
        TODrawMenuPlateXYWC2_Rfix(4, 5, b, c, w, D_0032420C, D_00324210);
        TOMkpBaseMesFont(TOGetSaveChrName(a), b + D_00324214, c + D_00324216, MenuPlayer_DamageClass(a));
        TOMkpShapeXY(0x21, b + D_00324218, c + D_0032421A);
        func_002F0008(buf, D_005700A0, TkMenuGetHP(a), TkMenuGetMaxHP(a));
        TOMkpFont3d80StringColour(buf, b + D_0032421C, c + D_0032421E, 0x25);
        TOMkpShapeXY(0x22, b + D_00324220, c + D_00324222);
        func_002F0008(buf, D_005700A8, TkMenuGetMP(a), TkMenuGetMaxMP(a));
        TOMkpFont3d80StringColour(buf, b + D_00324224, c + D_00324226, 0x25);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0x107, b + D_00324228 + 0x68, c + D_0032422A);
        TOMkpValueFontMClutRight(func_00242468(a), b + D_00324228 + D_0032422C, c + D_0032422A + D_0032422E, 0);
        TOMkpValueFont3d80(MsGetNextAP(a) - func_001BE5C0(a), b + D_00324228 + 0x8B, c + D_0032422A - 0xD, 0x25);
    } else {
        TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, w, D_0032420C, D_00324210);
        TOMkpShapeXY(0xE9, b + D_00324218, c + D_0032421A);
        TOMkpShapeXY(0xEA, b + D_00324220, c + D_00324222);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
        TOMkpShapeXY(0x107, b + D_00324228 + 0x68, c + D_0032422A);
    }
    return g_TOPktCursor;
}

void *TOMenuDrawChrSmallPlate(void *list, int a, int b, int c)
{
    char buf[0x20];
    int w = D_00324208;

    g_TOPktCursor = list;
    if (a >= 0 && a < 8) {
        TODrawMenuPlateXYWC2_Rfix(4, 5, b, c, w, D_0032420C, D_00324210);
        TOMkpBaseMesFont(TOGetSaveChrName(a), b + D_00324214, c + D_00324216, MenuPlayer_DamageClass(a));
        TOMkpShapeXY(0x21, b + D_00324218, c + D_0032421A);
        func_002F0008(buf, D_005700A0, TkMenuGetHP(a), TkMenuGetMaxHP(a));
        TOMkpFont3d80StringColour(buf, b + D_0032421C, c + D_0032421E, 0x25);
        TOMkpShapeXY(0x22, b + D_00324220, c + D_00324222);
        func_002F0008(buf, D_005700A8, TkMenuGetMP(a), TkMenuGetMaxMP(a));
        TOMkpFont3d80StringColour(buf, b + D_00324224, c + D_00324226, 0x25);
        TOMkpShapeXYWHC2(0xE7, 0, c, 0x200, 0, 0x80808080, 0x80808080);
    } else {
        TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, w, D_0032420C, D_00324210);
        TOMkpShapeXY(0xE9, b + D_00324218, c + D_0032421A);
        TOMkpShapeXY(0xEA, b + D_00324220, c + D_00324222);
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
    TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, D_00324208, D_003242E4, D_003242E8);
    TOMkpBaseMesFont(TOGetSaveChrName(a), b + D_00324214, c + D_00324216, d);
    TOMkpShapeXY(0xE9, b + D_00324218, c + D_0032421A);
    func_002F0008(buf, D_005700A0, TkMenuGetHP(a), TkMenuGetMaxHP(a));
    TOMkpFont3d80StringColour(buf, b + D_0032421C, c + D_0032421E, 0x25);
    TOMkpShapeXY(0xEA, b + D_00324220, c + D_00324222);
    func_002F0008(buf, D_005700A8, TkMenuGetMP(a), TkMenuGetMaxMP(a));
    TOMkpFont3d80StringColour(buf, b + D_00324224, c + D_00324226, 0x25);
    TOMkpShapeXYWHC2(0xE7, b, c, 0x200, 0, 0x80808080, 0x80808080);
    return g_TOPktCursor;
}

void *TOMenuDrawChrNamePlate(void *list, int a, int b, int c, int d)
{
    char buf[0x20];

    g_TOPktCursor = list;
    TODrawMenuPlateXYWC2_Rfix(0xCC, 0xCD, b, c, D_00324208, D_003242E4, D_003242E8);
    TOMkpBaseMesFont(TOGetSaveChrName(a), b + D_00324214, c + D_00324216, d);
    TOMkpShapeXYWHC2(0xE7, b, c, 0x200, 0, 0x80808080, 0x80808080);
    return g_TOPktCursor;
}

void TOMenuDrawStatusPlayerPlate(int a, int b, int c)
{
    char buf[0x20];
    int w = D_00324208;

    TOMenuOpenPktBuffTmp();
    TODrawMenuPlateXYWC2_Rfix(4, 5, b, c, w, D_0032420C, D_00324210);
    TOMkpBaseMesFont(TOGetSaveChrName(a), b + D_00324214, c + D_00324216, MenuPlayer_DamageClass(a));
    TOMkpShapeXY(0x21, b + D_00324218, c + D_0032421A);
    func_002F0008(buf, D_005700A0, TkMenuGetHP(a), TkMenuGetMaxHP(a));
    TOMkpFont3d80StringColour(buf, b + D_0032421C, c + D_0032421E, 0x25);
    TOMkpShapeXY(0x22, b + D_00324220, c + D_00324222);
    func_002F0008(buf, D_005700A8, TkMenuGetMP(a), TkMenuGetMaxMP(a));
    TOMkpFont3d80StringColour(buf, b + D_00324224, c + D_00324226, 0x25);
    TOMakePktBoxXYWHRGBA(0, c + 0x21, 0x200, 3, 0, 0, 0, 0x80);
    TOMkpShapeXY(0x107, b + D_00324228 + 0x68, c + D_0032422A);
    TOMkpValueFontMClutRight(func_00242468(a), b + D_00324228 + D_0032422C, c + D_0032422A + D_0032422E, 0);
    TOMkpValueFont3d80(MsGetNextAP(a) - func_001BE5C0(a), b + D_00324228 + 0x8B, c + D_0032422A - 0xD, 0x25);
    TOMenuDrawKickTmp();
}
