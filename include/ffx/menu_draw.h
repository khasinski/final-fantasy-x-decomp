#ifndef FFX_MENU_DRAW_H
#define FFX_MENU_DRAW_H

#include "ffx/types.h"

/* Each command returns the next free position in the display list. */
void *TOAdpMenuIconWeaponName2(void *list, SaveEquipment *it, int x, int y, int d);
void *TOAddPktBaseMesFontRGBA(void *list, void *a, int b, int c, int d, int e, int f, int g, int h);
void *TOAddPktBaseMesFontLClutRGBA(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i);
void *TOAdpShapeByKind(void *list, int x, int y, int kind);
void *TOAdpStrFontMCode(void *list, u8 *s, int x, int y, int a, int b, int c, int d, int e);
void *TOAddPktMesFontLChar(void *list, u8 *a, int b, int c);
void *TOAddPktMesFontL(void *list, u8 *a, int b, int c);
void *TOAddPktMesFontLStyleAlpha(void *list, u8 *a, int b, int c, int d, int e);
void *TOAddPktMesFontLKey(void *list, int a, u8 *b, int c, int d);
void *TOAdpValueFontS(void *list, int number, int x, int y, int style);
void *TOAdpValueFontSRight(void *list, int number, int x, int y, int style);
void *TOAdpValueFontLRight(void *list, int v, int x, int y, int d);
void *TOAdpBarCapsDefault(void *list, int a, int b, int c);
void *TOAdpIconSpriteTriple(void *list, int x, int y);
void *TOAdpWindow1612Frame(void *list, int x, int y, int w, int h);
void *TOAdpThreePartBarH14(void *list, int x, int y, int w);
void *TOAddPktMenuWeaponNameIcon(void *list, int id, int x, int y, int d);
void *TOAddPktMenuActionNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style);
void *TOAddPktMenuItemNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style);
void *TOAddPktMenuAbilityNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style);
void *TOAddPktMenuKeyItemNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style);
void *TOAdpThreePartBarH18(void *list, int a, int b, int c);
void *TOAdpWindowFrame(void *list, int x, int y, int w, int h, u32 c0, u32 c1);
void *TOAdpShapePair(void *list, int a, int b, int x, int y, int w, u32 c0, u32 c1);
void *TOAdpShapeLeftRight(void *list, int a, int b, int x, int y, int w, u32 c0, u32 c1);
void *TOMenuDrawChrHpMpPlate(void *list, int a, int b, int c, int d);
void *TOMenuDrawChrNamePlate(void *list, int a, int b, int c, int d);
void *TOAddPktSheetCellPlate(void *list, int cell, int x, int y);

#endif
