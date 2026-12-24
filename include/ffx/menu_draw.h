#ifndef FFX_MENU_DRAW_H
#define FFX_MENU_DRAW_H

#include "ffx/types.h"

/* Each command returns the next free position in the display list. */
void *TOAdpMenuIconWeaponName2(void *list, SaveEquipment *it, int x, int y, int clut);
void *TOAddPktBaseMesFontRGBA(void *list, void *text, int x, int y, int clut, int r, int g, int b, int a);
void *TOAddPktBaseMesFontLClutRGBA(void *list, int id, void *text, int x, int y, int clut, int r, int g, int b, int a);
void *TOAdpShapeByKind(void *list, int x, int y, int kind);
void *TOAdpStrFontMCode(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int a);
void *TOAddPktMesFontLChar(void *list, u8 *text, int x, int y);
void *TOAddPktMesFontL(void *list, u8 *text, int x, int y);
void *TOAddPktMesFontLStyleAlpha(void *list, u8 *text, int x, int y, int clut, int alpha);
void *TOAddPktMesFontLKey(void *list, int id, u8 *text, int x, int y);
void *TOAdpValueFontS(void *list, int value, int x, int y, int clut);
void *TOAdpValueFontSRight(void *list, int value, int x, int y, int clut);
void *TOAdpValueFontLRight(void *list, int value, int x, int y, int clut);
void *TOAdpBarCapsDefault(void *list, int x, int y, int w);
void *TOAdpIconSpriteTriple(void *list, int x, int y);
void *TOAdpWindow1612Frame(void *list, int x, int y, int w, int h);
void *TOAdpThreePartBarH14(void *list, int x, int y, int w);
void *TOAddPktMenuWeaponNameIcon(void *list, int id, int x, int y, int clut);
void *TOAddPktMenuActionNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut);
void *TOAddPktMenuItemNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut);
void *TOAddPktMenuAbilityNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut);
void *TOAddPktMenuKeyItemNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut);
void *TOAdpThreePartBarH18(void *list, int x, int y, int w);
void *TOAdpWindowFrame(void *list, int x, int y, int w, int h, u32 leftColor, u32 rightColor);
void *TOAdpShapePair(void *list, int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor);
void *TOAdpShapeLeftRight(void *list, int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor);
void *TOMenuDrawChrHpMpPlate(void *list, int chr, int x, int y, int clut);
void *TOMenuDrawChrNamePlate(void *list, int chr, int x, int y, int clut);
void *TOAddPktSheetCellPlate(void *list, int cell, int x, int y);

#endif
