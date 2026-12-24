/* tu_222 0x1f8418-0x1fa0e8: medium; ~TOAddPktMenuIcon (config/tu_map.tsv) */
/* Adds small 2D pieces of the menus and battle windows to a GS packet list: the cursor, bars, a window frame, battle
 * icons and damage digits, pad button icons and the menu icons. On top of these it draws an icon followed by the name
 * of a command, item, weapon or armor, auto-ability, key item or character. Nearly all functions take the list and
 * return its new end; most are called through the packet wrappers in tk_2454C0.c and to_1F1EB8.c. */
#include "common.h"
#include "ffx/menu_vram.h"
#include "ffx/gs_regs.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_track.h"
#include "ffx/menu_screens.h"

void *TOAdpCursorFlipRGBA(void *list, int x, int y, int flip, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 8);
    GIF_CUR()->ul64[1] = 0x43431EEEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    TOGsWords4(r, g, b, a);
    if (flip == 0) {
        TOGsXY2(0x40, 0);
        TOGsXYZ2Offset(x - 0x24, y);
        TOGsXY2(0x62, 0x12);
        TOGsXYZ2Offset(x - 2, y + 0x12);
    }
    if (flip == 1) {
        TOGsXY2(0x62, 0);
        TOGsXYZ2Offset(x, y);
        TOGsXY2(0x40, 0x12);
        TOGsXYZ2Offset(x + 0x22, y + 0x12);
    }
    return g_TOPktCursor;
}

void *TOAdpCursorFlip(void *list, int x, int y, int flip)
{
    return TOAdpCursorFlipRGBA(list, x, y, flip, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpBarCaps(void *list, int x, int y, int w, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(3, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 5);
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x67, 0);
    TOGsXYZ2Offset(x - 0xE, y - 3);
    TOGsXY2(0x75, 0x13);
    TOGsXYZ2Offset(x, y + 0x10);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x75, 0);
    TOGsXYZ2Offset(x, y - 3);
    TOGsXY2(0x78, 0x13);
    TOGsXYZ2Offset(x + w, y + 0x10);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x79, 0);
    TOGsXYZ2Offset(x + w, y - 3);
    TOGsXY2(0x85, 0x13);
    TOGsXYZ2Offset(x + w + 0xC, y + 0x10);
    return g_TOPktCursor;
}

void *TOAdpBarCapsDefault(void *list, int x, int y, int w)
{
    return TOAdpBarCaps(list, x, y, w, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpIconSpriteTriple(void *list, int x, int y)
{
    list = TOAdpIconSprite(list, x, y, 8);
    list = TOAdpIconSprite(list, x - 0x14, y + 3, 3);
    return TOAdpIconSprite(list, x - 0x10, y + 4, 2);
}

void *TOAdpWindow1612Frame(void *list, int x, int y, int w, int h)
{
    w -= 0x16;
    h -= 9;
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(9, 1, 1, MENU_PRIM_SPRITE, 0, 5);
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xD8, 0x28);
    TOGsXYZ2Offset(x, y);
    TOGsXY2(0xE3, 0x2C);
    TOGsXYZ2Offset(x + 0xB, y + 4);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xE3, 0x28);
    TOGsXYZ2Offset(x + 0xB, y);
    TOGsXY2(0xE6, 0x2C);
    TOGsXYZ2Offset(x + 0xB + w, y + 4);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xE7, 0x28);
    TOGsXYZ2Offset(x + 0xB + w, y);
    TOGsXY2(0xF2, 0x2C);
    TOGsXYZ2Offset(x + 0xB + w + 0xB, y + 4);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xD8, 0x2C);
    TOGsXYZ2Offset(x, y + 4);
    TOGsXY2(0xE3, 0x2F);
    TOGsXYZ2Offset(x + 0xB, y + 4 + h);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xE3, 0x2C);
    TOGsXYZ2Offset(x + 0xB, y + 4);
    TOGsXY2(0xE6, 0x2F);
    TOGsXYZ2Offset(x + 0xB + w, y + 4 + h);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xE7, 0x2C);
    TOGsXYZ2Offset(x + 0xB + w, y + 4);
    TOGsXY2(0xF2, 0x2F);
    TOGsXYZ2Offset(x + 0xB + w + 0xB, y + 4 + h);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xD8, 0x30);
    TOGsXYZ2Offset(x, y + 4 + h);
    TOGsXY2(0xE2, 0x35);
    TOGsXYZ2Offset(x + 0xB, y + 4 + h + 5);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xE3, 0x30);
    TOGsXYZ2Offset(x + 0xB, y + 4 + h);
    TOGsXY2(0xE6, 0x35);
    TOGsXYZ2Offset(x + 0xB + w, y + 4 + h + 5);

    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xE7, 0x30);
    TOGsXYZ2Offset(x + 0xB + w, y + 4 + h);
    TOGsXY2(0xF2, 0x35);
    TOGsXYZ2Offset(x + 0xB + w + 0xB, y + 4 + h + 5);

    return g_TOPktCursor;
}

void *TOAdpThreePartBarH14(void *list, int x, int y, int w)
{
    int middleW;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 0);
    GIF_CUR()->ul64[1] = 0x434314343143431EUL;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    middleW = w - 0xA;
    if (middleW < 0) {
        middleW = 0;
    }
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x90, 0x28);
    TOGsXYZ2Offset(x, y);
    TOGsXY2(0x97, 0x36);
    TOGsXYZ2Offset(x + 7, y + 0xE);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0x97, 0x28);
    TOGsXYZ2Offset(x + 5, y);
    TOGsXY2(0xC9, 0x36);
    TOGsXYZ2Offset(x + 7 + middleW, y + 0xE);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xCA, 0x28);
    TOGsXYZ2Offset(x + 5 + middleW, y);
    TOGsXY2(0xD1, 0x36);
    TOGsXYZ2Offset(x + 7 + middleW + 7, y + 0xE);
    return g_TOPktCursor;
}

void *TOAddPktMenuActionNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut)
{
    u8 *texts;
    BattleActionData *action = MsGetComData(id, &texts);
    u8 *text = texts + action->name.parts[0].offset;

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, action->icon);
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, text, x + 0x16, y, clut);
    return g_TOPktCursor;
}

void *TOAddPktMenuItemNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut)
{
    u8 *texts;
    BattleItemData *item = MsGetRomItem(id, &texts);
    u8 *text = texts + item->action.name.parts[0].offset;

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, item->action.icon);
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, text, x + 0x16, y, clut);
    return g_TOPktCursor;
}

void *TOAddPktMenuWeaponNameIcon(void *list, int id, int x, int y, int clut)
{
    u8 *texts;
    SaveEquipment *weapon = MsGetSaveWeapon(id, &texts);
    u8 *text = MsGetSaveWeaponName(id);

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, weapon->kind + weapon->owner * 2 + 1);
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, text, x + 0x16, y, clut);
    if (weapon->owner == weapon->equippedBy) {
        g_TOPktCursor = TOAddPktMenuIcon(g_TOPktCursor, x + 3, y + 1, 0x31);
    }
    return g_TOPktCursor;
}

void *TOAddPktMenuAbilityNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut)
{
    u8 *texts;
    BattleAutoAbility *ability = MsGetRomAbility(id, &texts);
    u8 *text = texts + ability->name.parts[0].offset;

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, ability->icon);
    g_TOPktCursor = TOAddPktMesFontLStyle(g_TOPktCursor, text, x + 0x16, y, clut);
    return g_TOPktCursor;
}

void *TOAddPktMenuKeyItemNameIcon(void *list, s32 id, s32 x, s32 y, s32 clut)
{
    u8 *texts;
    KeyItemData *item = MsImportantPtr(id, &texts);
    u8 *text = texts + item->name.parts[0].offset;

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, item->icon);
    g_TOPktCursor = TOAddPktMesFontLStyle(g_TOPktCursor, text, x + 0x16, y, clut);
    return g_TOPktCursor;
}

void *TOAddPktChrNameIcon(void *list, int id, int x, int y, int clut)
{
    u8 *name = TOGetSaveChrName(id);

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, 0x13);
    g_TOPktCursor = TOAddPktMesFontLStyle(g_TOPktCursor, name, x + 0x16, y, clut);
    return g_TOPktCursor;
}

void *TOAdpBlackBarXYWDefault(void *list, int x, int y, int w)
{
    return TOAdpBlackBarXYW(list, x, y, w, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpBlackBarXYW(void *list, int x, int y, int w, int r, int g, int b, u8 a) /* the colour is not used */
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(2, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_BOX_UV, 0, 5);
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(0, 0, 0, 0x80);
    TOGsXYZ2Offset(x, y);
    TOGsXYZ2Offset(x + w, y + 0x13);
    return g_TOPktCursor;
}

void *TOAdpThreePartBarH18(void *list, int x, int y, int w)
{
    return TOAdpThreePartBarH18RGBA(list, x, y, w, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpThreePartBarH18RGBA(void *list, int x, int y, int w, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 0);
    GIF_CUR()->ul64[1] = 0x434314343143431EUL;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    w -= 0x18;
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x70, 0x28);
    TOGsXYZ2Offset(x, y);
    TOGsXY2(0x7C, 0x3A);
    TOGsXYZ2Offset(x + 0xC, y + 0x12);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x7C, 0x28);
    TOGsXYZ2Offset(x + 0xC, y);
    TOGsXY2(0x7F, 0x3A);
    TOGsXYZ2Offset(x + 0xC + w, y + 0x12);
    TOGsWords4(r, g, b, a);
    TOGsXY2(0x80, 0x28);
    TOGsXYZ2Offset(x + 0xC + w, y);
    TOGsXY2(0x8C, 0x3A);
    TOGsXYZ2Offset(x + 0xC + w + 0xC, y + 0x12);
    return g_TOPktCursor;
}

typedef struct {
    s16 v[13][4];
} IconBox13;
extern IconBox13 g_TOIconSpriteRects;


void *TOAdpIconSprite(void *list, int x, int y, int idx)
{
    IconBox13 rects = g_TOIconSpriteRects;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 6);
    GIF_CUR()->ul64[1] = 0x43431EUL;
    GIF_NEXT();
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_MENU, SCE_GS_PSMCT32, 0, 0, 1), GS_REG_TEX0_1);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(rects.v[idx][0], rects.v[idx][1]);
    TOGsXYZOffset(x, y, 1);
    TOGsXY2(rects.v[idx][0] + rects.v[idx][2], rects.v[idx][1] + rects.v[idx][3]);
    TOGsXYZ2Offset(x + rects.v[idx][2], y + rects.v[idx][3]);
    return g_TOPktCursor;
}


void *TOAddPktMenuIcon(void *list, int x, int y, u8 icon)
{
    return TOAddPktMenuIconRGBA(list, x, y, icon, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMenuIconRGBA(void *list, int x, int y, u8 icon, u8 r, u8 g, u8 b, u8 a)
{
    int csa;
    int u;
    int v;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE_GOURAUD, 0, 7);
    GIF_CUR()->ul64[1] = 0x43431EEUL;
    GIF_NEXT();
    csa = icon & 0xF;
    TOGsTEX0(TO_VRAM_ICON, 4, SCE_GS_PSMT8, 8, 7, 1, 0, TO_CLUT_MENU_ICON + (icon / 16) * 4, SCE_GS_PSMCT32, 0, 0, 2);
    TOGsTEX0(TO_VRAM_ICON, 4, SCE_GS_PSMT4, 8, 7, 1, 0, TO_CLUT_MENU_ICON, SCE_GS_PSMCT32, 0, csa, 0);
    TOGsWords4(r, g, b, a);
    TOGsXY2((icon % 17U) * 0xF, (icon / 17U) * 0x12);
    TOGsXYZ2Offset(x, y);
    u = (icon % 17U) * 0xF;
    v = (icon / 17U) * 0x12;
    __asm__(""); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
    TOGsXY2(u + 0xF, v + 0x12);
    TOGsXYZ2Offset(x + 0xF, y + 0x12);
    return g_TOPktCursor;
}

void *TOAdpBtlIcon(void *list, int icon, int x, int y)
{
    return TOAdpBtlIconRGBA(list, icon, x, y, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpBtlDamageNumRGBA(void *list, int digit, int x, int y, u8 r, u8 g, u8 b, u8 a)
{
    int u = (digit % 5) * 0xC + 0x70;
    int v = (digit / 5) * 0x10 + 0x40;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(6, 0, 0, 0, 0, 1);
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    TOGsTEXFLUSH();
    GIF_AD(SCE_GS_SET_SCISSOR(0, MENU_SCREEN_W - 1, 0, MENU_SCREEN_H - 1), GS_REG_SCISSOR_1);
    GIF_AD(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), GS_REG_CLAMP_1);
    GIF_AD(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), GS_REG_ALPHA_1);
    GIF_AD(SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0), GS_REG_TEST_1);
    GIF_AD(SCE_GS_SET_TEX0(TO_VRAM_BTL_MENU, 4, SCE_GS_PSMT8, 8, 8, 1, 0, TO_CLUT_BTL_MENU, SCE_GS_PSMCT32, 0, 0, 2), GS_REG_TEX0_1);
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 5);
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(r, g, b, a);
    TOGsXY2(u, v);
    TOGsXYZ2Offset(x, y);
    TOGsXY2(u + 0xC, v + 0x10);
    TOGsXYZ2Offset(x + 0xC, y + 0x10);
    return g_TOPktCursor;
}


typedef struct {
    s16 v[4][4];
} IconBox4;
extern IconBox4 g_TOBtlIconUvRects;

void *TOAdpBtlIconRGBA(void *list, int icon, int x, int y, u8 r, u8 g, u8 b, u8 a)
{
    IconBox4 rects;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = SCE_GIF_SET_TAG(1, 1, 1, MENU_PRIM_SPRITE, 0, 8);
    GIF_CUR()->ul64[1] = 0x43431EEEUL;
    GIF_NEXT();
    rects = g_TOBtlIconUvRects;
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEX0(TO_VRAM_ICON, 4, SCE_GS_PSMT8, 8, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 0, 2);
    TOGsTEX0(TO_VRAM_ICON, 4, SCE_GS_PSMT4, 8, 7, 1, 0, TO_CLUT_ICON, SCE_GS_PSMCT32, 0, 0xD - icon, 0);
    TOGsWords4(r, g, b, a);
    TOGsXY2(rects.v[icon][0], rects.v[icon][1]);
    TOGsXYZ2Offset(x, y);
    TOGsXY2(rects.v[icon][2], rects.v[icon][3]);
    TOGsXYZ2Offset(x + rects.v[icon][2] - rects.v[icon][0], y + rects.v[icon][3] - rects.v[icon][1]);
    return g_TOPktCursor;
}

void *TOAdpButtonIcon(void *list, int id, int x, int y)
{
    return TOAdpButtonIconRGBA(list, id, x, y, 0x80, 0x80, 0x80, 0x80);
}

#define RGBA32(r, g, b, a) ((r) | ((g) << 8) | ((b) << 16) | ((a) << 24))
void *TOAdpButtonIconRGBA(void *list, int id, int x, int y, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = list;
    if (id >= 0x40 && id < 0x50) {
        id &= 0xF;
        if (id & 1) {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_UP_ON, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        } else {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_UP, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        }
        if (id & 2) {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_RIGHT_ON, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        } else {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_RIGHT, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        }
        if (id & 4) {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_DOWN_ON, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        } else {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_DOWN, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        }
        if (id & 8) {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_LEFT_ON, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        } else {
            TOMkpShapeXYC2(MENU_SHAPE_PAD_LEFT, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        }
    }
    if (id >= 0x30 && id < 0x3A) {
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 1) {
            if (id >= 0x31 && id <= 0x32) {
                if (id == 0x31) {
                    TOMkpShapeXYC2(MENU_SHAPE_PAD_CROSS, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
                }
                if (id == 0x32) {
                    TOMkpShapeXYC2(MENU_SHAPE_PAD_CIRCLE, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
                }
            } else {
                TOMkpShapeXYC2(id - 0x30 + MENU_SHAPE_PAD_TRIANGLE, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
            }
        } else {
            TOMkpShapeXYC2(id - 0x30 + MENU_SHAPE_PAD_TRIANGLE, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
        }
    }
    if (id == 0x60) {
        TOMkpShapeXYC2(0x270, x, y, RGBA32(r, g, b, a), RGBA32(r, g, b, a));
    }
    return g_TOPktCursor;
}


void TOMkpIconSpriteTriple(int x, int y)
{
    g_TOPktCursor = TOAdpIconSpriteTriple(g_TOPktCursor, x, y);
    TOCtrlPkt();
}
