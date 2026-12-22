/* tu_222 0x1f8418-0x1fa0e8: medium; ~TOAddPktMenuIcon (config/tu_map.tsv) */
#include "common.h"
#define TOAdpCursorFlipRGBA _proto_TOAdpCursorFlipRGBA
#define TOAdpBarCaps _proto_TOAdpBarCaps
#define TOAdpThreePartBarH18RGBA _proto_TOAdpThreePartBarH18RGBA
#define TOAdpBtlIconRGBA _proto_TOAdpBtlIconRGBA
#define TOAdpButtonIconRGBA _proto_TOAdpButtonIconRGBA
#define TOAddPktMenuIconRGBA _proto_TOAddPktMenuIconRGBA
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#undef TOAdpCursorFlipRGBA
#undef TOAdpBarCaps
#undef TOAdpThreePartBarH18RGBA
#undef TOAdpBtlIconRGBA
#undef TOAdpButtonIconRGBA
#undef TOAddPktMenuIconRGBA
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_track.h"

void *TOAdpThreePartBarH18RGBA(void *list, int x, int y, int w, u8 r, u8 g, u8 b, u8 a);
void *TOAdpIconSprite(void *list, int x, int y, int idx);
void *TOAddPktMenuIconRGBA(void *list, int x, int y, u8 icon, u8 r, u8 g, u8 b, u8 a);
void *TOAdpBtlIconRGBA(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);
void *TOAdpButtonIconRGBA(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g);




void *TOAdpCursorFlipRGBA(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g)
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x80AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EEEUL;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x4005D40621313E00UL, 6);
    TOGsWords4(d, e, f, g);
    if (c == 0) {
        TOGsXY2(0x40, 0);
        TOGsXYZ2Offset(a - 0x24, b);
        TOGsXY2(0x62, 0x12);
        TOGsXYZ2Offset(a - 2, b + 0x12);
    }
    if (c == 1) {
        TOGsXY2(0x62, 0);
        TOGsXYZ2Offset(a, b);
        TOGsXY2(0x40, 0x12);
        TOGsXYZ2Offset(a + 0x22, b + 0x12);
    }
    return g_TOPktCursor;
}

void *TOAdpCursorFlip(void *list, int a, int b, int c)
{
    return TOAdpCursorFlipRGBA(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpBarCaps(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g)
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x3000000000000001UL;
    GIF_CUR()->ul64[1] = 0xEEE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x4005D40621313E00UL, 6);
    GIF_CUR()->ul64[0] = 0x50AF400000008003UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(d, e, f, g);
    TOGsXY2(0x67, 0);
    TOGsXYZ2Offset(a - 0xE, b - 3);
    TOGsXY2(0x75, 0x13);
    TOGsXYZ2Offset(a, b + 0x10);
    TOGsWords4(d, e, f, g);
    TOGsXY2(0x75, 0);
    TOGsXYZ2Offset(a, b - 3);
    TOGsXY2(0x78, 0x13);
    TOGsXYZ2Offset(a + c, b + 0x10);
    TOGsWords4(d, e, f, g);
    TOGsXY2(0x79, 0);
    TOGsXYZ2Offset(a + c, b - 3);
    TOGsXY2(0x85, 0x13);
    TOGsXYZ2Offset(a + c + 0xC, b + 0x10);
    return g_TOPktCursor;
}

void *TOAdpBarCapsDefault(void *list, int a, int b, int c)
{
    return TOAdpBarCaps(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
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
    GIF_CUR()->ul64[0] = 0x1000000000000001UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(0x4005D40621313E00UL, 6);
    GIF_CUR()->ul64[0] = 0x50AB400000008009UL;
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
    int ww;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x00AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x434314343143431EUL;
    GIF_NEXT();
    GIF_AD(0x4005D40621313E00UL, 6);
    ww = w - 0xA;
    if (ww < 0) {
        ww = 0;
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
    TOGsXYZ2Offset(x + 7 + ww, y + 0xE);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(0xCA, 0x28);
    TOGsXYZ2Offset(x + 5 + ww, y);
    TOGsXY2(0xD1, 0x36);
    TOGsXYZ2Offset(x + 7 + ww + 7, y + 0xE);
    return g_TOPktCursor;
}

void *TOAddPktMenuActionNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style)
{
    u8 *base;
    BattleActionData *table;
    u8 *text;
    u16 offset;
    void *list;

    table = MsGetComData(text_id, &base);
    offset = (u16)table->name.packed[0];
    g_TOPktCursor = draw_list;
    text = base + offset;
    list = TOAddPktMenuIcon(draw_list, x + 3, y + 1, table->icon);
    g_TOPktCursor = list;
    return g_TOPktCursor = TOAddPktBaseMesFont(list, text, x + 0x16, y, style);
}

void *TOAddPktMenuItemNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style)
{
    u8 *base;
    BattleItemData *table;
    u8 *text;
    u16 offset;
    void *list;

    table = MsGetRomItem(text_id, &base);
    offset = (u16)table->action.name.packed[0];
    g_TOPktCursor = draw_list;
    text = base + offset;
    list = TOAddPktMenuIcon(draw_list, x + 3, y + 1, table->action.icon);
    g_TOPktCursor = list;
    return g_TOPktCursor = TOAddPktBaseMesFont(list, text, x + 0x16, y, style);
}

void *TOAddPktMenuWeaponNameIcon(void *list, int id, int x, int y, int d)
{
    u8 *base;
    SaveEquipment *it = MsGetSaveWeapon(id, &base);
    u8 *text = MsGetSaveWeaponName(id);

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, it->kind + it->owner * 2 + 1);
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, text, x + 0x16, y, d);
    if (it->owner == it->equippedBy) {
        g_TOPktCursor = TOAddPktMenuIcon(g_TOPktCursor, x + 3, y + 1, 0x31);
    }
    return g_TOPktCursor;
}

void *TOAddPktMenuAbilityNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style)
{
    u8 *base;
    BattleAutoAbility *table;
    u8 *text;
    u16 offset;
    void *list;

    table = MsGetRomAbility(text_id, &base);
    offset = (u16)table->name.packed[0];
    g_TOPktCursor = draw_list;
    text = base + offset;
    list = TOAddPktMenuIcon(draw_list, x + 3, y + 1, table->icon);
    g_TOPktCursor = list;
    return g_TOPktCursor = TOAddPktMesFontLStyle(list, text, x + 0x16, y, style);
}

void *TOAddPktMenuKeyItemNameIcon(void *draw_list, s32 text_id, s32 x, s32 y, s32 style)
{
    u8 *base;
    KeyItemData *table;
    u8 *text;
    u16 offset;
    void *list;

    table = MsImportantPtr(text_id, &base);
    offset = (u16)table->name.packed[0];
    g_TOPktCursor = draw_list;
    text = base + offset;
    list = TOAddPktMenuIcon(draw_list, x + 3, y + 1, table->icon);
    g_TOPktCursor = list;
    return g_TOPktCursor = TOAddPktMesFontLStyle(list, text, x + 0x16, y, style);
}

void *TOAddPktChrNameIcon(void *list, int id, int x, int y, int d)
{
    u8 *name = TOGetSaveChrName(id);

    g_TOPktCursor = list;
    g_TOPktCursor = TOAddPktMenuIcon(list, x + 3, y + 1, 0x13);
    g_TOPktCursor = TOAddPktMesFontLStyle(g_TOPktCursor, name, x + 0x16, y, d);
    return g_TOPktCursor;
}

void *TOAdpBlackBarXYWDefault(void *list, int a, int b, int c)
{
    return TOAdpBlackBarXYW(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpBlackBarXYW(void *list, int x, int y, int w, int r, int g, int b, u8 a) /* colour arguments unused */
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x1000000000000002UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    GIF_AD(0x4005D40621313E00UL, 6);
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), 0x40);
    GIF_CUR()->ul64[0] = 0x50A3400000008001UL;
    GIF_CUR()->ul64[1] = 0x441EE;
    GIF_NEXT();
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEST(1, 7, 0, 0, 0, 0, 0, 0);
    TOGsWords4(0, 0, 0, 0x80);
    TOGsXYZ2Offset(x, y);
    TOGsXYZ2Offset(x + w, y + 0x13);
    return g_TOPktCursor;
}

void *TOAdpThreePartBarH18(void *list, int a, int b, int c)
{
    return TOAdpThreePartBarH18RGBA(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpThreePartBarH18RGBA(void *list, int x, int y, int w, u8 r, u8 g, u8 b, u8 a)
{
    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x00AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x434314343143431EUL;
    GIF_NEXT();
    GIF_AD(0x4005D40621313E00UL, 6);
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

#undef g_TOPktCursor

void *TOAdpIconSprite(void *list, int x, int y, int idx)
{
    IconBox13 tbl = g_TOIconSpriteRects;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x60AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EUL;
    GIF_NEXT();
    GIF_AD(0x2005D40621313E00UL, 6);
    TOGsWords4(0x80, 0x80, 0x80, 0x80);
    TOGsXY2(tbl.v[idx][0], tbl.v[idx][1]);
    TOGsXYZOffset(x, y, 1);
    TOGsXY2(tbl.v[idx][0] + tbl.v[idx][2], tbl.v[idx][1] + tbl.v[idx][3]);
    TOGsXYZ2Offset(x + tbl.v[idx][2], y + tbl.v[idx][3]);
    return g_TOPktCursor;
}
#undef g_TOPktCursor


void *TOAddPktMenuIcon(void *list, int a, int b, u8 c)
{
    return TOAddPktMenuIconRGBA(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMenuIconRGBA(void *list, int x, int y, u8 icon, u8 r, u8 g, u8 b, u8 a)
{
    int csa;
    int u;
    int v;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x70AF400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EEUL;
    GIF_NEXT();
    csa = icon & 0xF;
    TOGsTEX0(0x3DC0, 4, 0x13, 8, 7, 1, 0, 0x2EC0 + (icon / 16) * 4, 0, 0, 0, 2);
    TOGsTEX0(0x3DC0, 4, 0x14, 8, 7, 1, 0, 0x2EC0, 0, 0, csa, 0);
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

void *TOAdpBtlIcon(void *list, int a, int b, int c)
{
    return TOAdpBtlIconRGBA(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
}

#undef g_TOPktCursor
extern void *__g_g_TOPktCursor __asm__("g_TOPktCursor.NON_MATCHING");
#define g_TOPktCursor __g_g_TOPktCursor
void *TOAdpBtlDamageNumRGBA(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g)
{
    int u = (a % 5) * 0xC + 0x70;
    int v = (a / 5) * 0x10 + 0x40;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x1000000000000006UL;
    GIF_CUR()->ul64[1] = 0xE;
    GIF_NEXT();
    TOGsTEXFLUSH();
    GIF_AD(GS_SET_SCISSOR(0, 0x1FF, 0, 0x19F), 0x40);
    GIF_AD(0, 8);
    GIF_AD(0x8000000044UL, 0x42);
    GIF_AD(0xF, 0x47);
    GIF_AD(0x4005D48621313F00UL, 6);
    GIF_CUR()->ul64[0] = 0x50AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431;
    GIF_NEXT();
    TOGsWords4(d, e, f, g);
    TOGsXY2(u, v);
    TOGsXYZ2Offset(b, c);
    TOGsXY2(u + 0xC, v + 0x10);
    TOGsXYZ2Offset(b + 0xC, c + 0x10);
    return g_TOPktCursor;
}
#undef g_TOPktCursor


typedef struct {
    s16 v[4][4];
} IconBox4;
extern IconBox4 g_TOBtlIconUvRects;

void *TOAdpBtlIconRGBA(void *list, int a, int b, int c, u8 d, u8 e, u8 f, u8 g)
{
    IconBox4 tbl;

    g_TOPktCursor = list;
    GIF_CUR()->ul64[0] = 0x80AB400000008001UL;
    GIF_CUR()->ul64[1] = 0x43431EEEUL;
    GIF_NEXT();
    tbl = g_TOBtlIconUvRects;
    TOGsALPHA(0, 1, 0, 1, 0x80);
    TOGsTEX0(0x3DC0, 4, 0x13, 8, 7, 1, 0, 0x2ECC, 0, 0, 0, 2);
    TOGsTEX0(0x3DC0, 4, 0x14, 8, 7, 1, 0, 0x2ECC, 0, 0, 0xD - a, 0);
    TOGsWords4(d, e, f, g);
    TOGsXY2(tbl.v[a][0], tbl.v[a][1]);
    TOGsXYZ2Offset(b, c);
    TOGsXY2(tbl.v[a][2], tbl.v[a][3]);
    TOGsXYZ2Offset(b + tbl.v[a][2] - tbl.v[a][0], c + tbl.v[a][3] - tbl.v[a][1]);
    return g_TOPktCursor;
}
#undef g_TOPktCursor

void *TOAdpButtonIcon(void *list, int a, int b, int c)
{
    return TOAdpButtonIconRGBA(list, a, b, c, 0x80, 0x80, 0x80, 0x80);
}

extern void *__pktCursorAlias __asm__("g_TOPktCursor");
#define g_TOPktCursor __pktCursorAlias
#define RGBA32(r, g, b, a) ((r) | ((g) << 8) | ((b) << 16) | ((a) << 24))
void *TOAdpButtonIconRGBA(void *list, int a, int b, int c, u8 r, u8 g, u8 b_col, u8 a_col)
{
    g_TOPktCursor = list;
    if (a >= 0x40 && a < 0x50) {
        a &= 0xF;
        if (a & 1) {
            TOMkpShapeXYC2(0x259, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        } else {
            TOMkpShapeXYC2(0x258, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        }
        if (a & 2) {
            TOMkpShapeXYC2(0x25B, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        } else {
            TOMkpShapeXYC2(0x25A, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        }
        if (a & 4) {
            TOMkpShapeXYC2(0x25D, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        } else {
            TOMkpShapeXYC2(0x25C, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        }
        if (a & 8) {
            TOMkpShapeXYC2(0x25F, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        } else {
            TOMkpShapeXYC2(0x25E, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        }
    }
    if (a >= 0x30 && a < 0x3A) {
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 1) {
            if (a >= 0x31 && a <= 0x32) {
                if (a == 0x31) {
                    TOMkpShapeXYC2(0x262, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
                }
                if (a == 0x32) {
                    TOMkpShapeXYC2(0x261, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
                }
            } else {
                TOMkpShapeXYC2(a + 0x230, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
            }
        } else {
            TOMkpShapeXYC2(a + 0x230, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
        }
    }
    if (a == 0x60) {
        TOMkpShapeXYC2(0x270, b, c, RGBA32(r, g, b_col, a_col), RGBA32(r, g, b_col, a_col));
    }
    return g_TOPktCursor;
}
#undef g_TOPktCursor


void TOMkpIconSpriteTriple(int a, int b)
{
    g_TOPktCursor = TOAdpIconSpriteTriple(g_TOPktCursor, a, b);
    TOCtrlPkt();
}
