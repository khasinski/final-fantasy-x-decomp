#ifndef FFX_MENU_DRAW_H
#define FFX_MENU_DRAW_H

#include "ffx/types.h"

/* Each command returns the next free position in the display list. */
void *TOAdpMenuIconWeaponName2(void *list, SaveEquipment *it, int x, int y, int d);
void *TOAddPktBaseMesFontRGBA(void *list, void *a, int b, int c, int d, int e, int f, int g, int h);
void *func_001F4350(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i);
void *TOAdpShapeByKind(void *list, int a, int b, int sel);
void *func_001F5918(void *list, u8 *s, int x, int y, int a, int b, int c, int d, int e);
void *func_001F7798(void *list, u8 *a, int b, int c);
void *func_001F7898(void *list, u8 *a, int b, int c);
void *func_001F78F8(void *list, u8 *a, int b, int c, int d, int e);
void *func_001F7B38(void *list, int a, u8 *b, int c, int d);
void *func_001F8138(void *list, int number, int x, int y, int style);
void *func_001F8258(void *list, int number, int x, int y, int style);
void *func_001F8390(void *list, int v, int x, int y, int d);
void *func_001F87D8(void *list, int a, int b, int c);
void *func_001F8800(void *list, int x, int y);
void *TOMkpWindow1612Frame(void *list, int x, int y, int w, int h);
void *func_001F8BD8(void *list, int x, int y, int w);
void *func_001F8ED8(void *list, int id, int x, int y, int d);
void *func_001F9350(void *list, int a, int b, int c);
void *func_001FA320(void *list, int x, int y, int w, int h, u32 c0, u32 c1);
void *func_001FF020(void *list, int a, int b, int x, int y, int w, u32 c0, u32 c1);
void *func_001FF0F8(void *list, int a, int b, int x, int y, int w, u32 c0, u32 c1);
void *func_00201250(void *list, int a, int b, int c, int d);
void *func_00201410(void *list, int a, int b, int c, int d);
void *func_00201A68(void *list, int a, int x, int y);

#endif
