/* tu_219 0x1f3280-0x1f4818: low; ~TOBtlDrawWeaponAbilityWindow (config/tu_map.tsv) */
/* Text and numbers in the large message font for menus and battle windows. The main routine draws a string with its
 * control codes for color, line break, button icons and inserted words; the other functions are variants with fixed
 * color, transparency, centering or right alignment, either into a given packet or into the current one. The first
 * function draws the ability list of the equipment under the cursor of the battle weapon window. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"

void TODrawScissorXYWH(int x, int y, int w, int h);
void TOMkpBtlWindowFrame(int x, int y, int w, int h);
void *TOAddPktMenuIcon(void *list, int x, int y, u8 icon);

void TOBtlDrawWeaponAbilityWindow(int id, int x, int y)
{
    s16 textW;
    s16 textH;
    ExcelTextBase base;
    SaveEquipment *weapon = MsGetSaveWeapon(id, &base.bytes);
    int maxW;
    int i;

    if (weapon->slots == 0) {
        return;
    }
    maxW = 0;
    for (i = 0; i < weapon->slots; i++) {
        if (weapon->abilities[i] != 0xFF) {
            BattleAutoAbility *ab = MsGetRomAbility(weapon->abilities[i], &base.bytes);
            _TOGetMessageWH(0, base.bytes + ab->name.parts[0].offset, &textW, &textH, 0, 0);
            if (maxW < textW) {
                maxW = textW;
            }
        }
    }
    if (maxW <= 0x69) {
        maxW = 0x6A;
    }
    y -= 3;
    y -= weapon->slots * 10;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpBtlWindowFrame(x, y, maxW + 0x2A, weapon->slots * 20 + 6);
    for (i = 0; i < weapon->slots; i++) {
        if (weapon->abilities[i] == 0xFF) {
            TOMkpBaseMesFontPlain(MsMenuGetText(1, 0x1005, 0), x + 0xD, i * 20 + y + 7);
        } else {
            BattleAutoAbility *ab = MsGetRomAbility(weapon->abilities[i], &base.bytes);
            void *str = base.bytes + ab->name.parts[0].offset;

            g_TOPktCursor = TOAddPktMenuIcon(g_TOPktCursor, x + 0xD, i * 20 + y + 5, ab->icon);
            g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, str, x + 0x20, i * 20 + y + 4, 0);
        }
    }
}

void TOMkpMenuWeaponNameIcon(int id, int x, int y, int clut)
{
    g_TOPktCursor = TOAddPktMenuWeaponNameIcon(g_TOPktCursor, id, x, y, clut);
    TOCtrlPkt();
}

void TOMkpMesValue(int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAddPktMesValue(g_TOPktCursor, value, x, y, clut);
    TOCtrlPkt();
}

void TOMkpValueFontLClutRight(int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpValueFontLClutRight(g_TOPktCursor, value, x, y, clut);
    TOCtrlPkt();
}

void TOMkpMesValueType(int digits, int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAddPktMesValueType(g_TOPktCursor, digits, value, x, y, clut);
    TOCtrlPkt();
}

void TOMkpValueFontLClutRightType(int digits, int value, int x, int y, int clut)
{
    g_TOPktCursor = TOAdpValueFontLClutRightType(g_TOPktCursor, digits, value, x, y, clut);
    TOCtrlPkt();
}

void TOMkpEasyMesFontLCenter(u8 *text, int x, int y)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    g_TOPktCursor = TOAddPktBaseMesFontPlain(g_TOPktCursor, text, x - size[0] / 2, y);
    TOCtrlPkt();
}

void TOMkpBaseMesFontPlainRight(u8 *text, int x, int y)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    g_TOPktCursor = TOAddPktBaseMesFontPlain(g_TOPktCursor, text, x - size[0], y);
    TOCtrlPkt();
}

void TOMkpBaseMesFontRight(u8 *text, int x, int y, int clut)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, text, x - size[0], y, clut);
    TOCtrlPkt();
}

int TOMkpBaseMesFontPlain(void *text, int x, int y)
{
    g_TOPktCursor = TOAddPktBaseMesFontPlain(g_TOPktCursor, text, x, y);
    TOCtrlPkt();
    NO_RESULT;
}

void TOMkpBaseMesFont(void *text, int x, int y, int clut)
{
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, text, x, y, clut);
    TOCtrlPkt();
}

void TOMkpBaseMesFontAlpha(void *text, int x, int y, int clut, int alpha)
{
    g_TOPktCursor = TOAddPktBaseMesFontAlpha(g_TOPktCursor, text, x, y, clut, alpha);
    TOCtrlPkt();
}

void TOMkpBaseMesFontRGBA(void *text, int x, int y, int clut, int r, int g, int b, int a)
{
    g_TOPktCursor = TOAddPktBaseMesFontRGBA(g_TOPktCursor, text, x, y, clut, r, g, b, a);
    TOCtrlPkt();
}

void TOMkpBaseMesFontL(int id, void *text, int x, int y)
{
    g_TOPktCursor = TOAddPktBaseMesFontL(g_TOPktCursor, id, text, x, y);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClut(int id, void *text, int x, int y, int clut)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClut(g_TOPktCursor, id, text, x, y, clut);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClutAlpha(int id, void *text, int x, int y, int clut, int alpha)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClutAlpha(g_TOPktCursor, id, text, x, y, clut, alpha);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClutRGBA(int id, void *text, int x, int y, int clut, int r, int g, int b, int a)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClutRGBA(g_TOPktCursor, id, text, x, y, clut, r, g, b, a);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClutTypeRGBA(int id, void *text, int x, int y, int clut, int fontMode, int r, int g, int b, int a)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClutTypeRGBA(g_TOPktCursor, id, text, x, y, clut, fontMode, r, g, b, a);
    TOCtrlPkt();
}

void TOMkpMesFont1612Grey(void *text, int x, int y, int clut, int inter)
{
    g_TOPktCursor = TOAddPktMesFont1612Grey(g_TOPktCursor, text, x, y, clut, inter);
    TOCtrlPkt();
}

void *TOAdpValueFontLClutRightRGBA(void *list, int value, int x, int y, int clut, int r, int g, int b, int a)
{
    char buf[32];

    TOValueToMesFontL(value, buf, 0);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= strlen(buf) * 12;
    } else {
        x -= strlen(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, r, g, b, a);
}

void *TOAdpValueFontLClutRight(void *list, int value, int x, int y, int clut)
{
    char buf[32];

    TOValueToMesFontL(value, buf, 0);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= strlen(buf) * 12;
    } else {
        x -= strlen(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesValueRGBA(void *list, int value, int x, int y, int clut, int r, int g, int b, int a)
{
    char buf[32];

    TOValueToMesFontL(value, buf, 0);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, r, g, b, a);
}

void *TOAddPktMesValue(void *list, int value, int x, int y, int clut)
{
    char buf[32];

    TOValueToMesFontL(value, buf, 0);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesValueTypeRGBA(void *list, int digits, int value, int x, int y, int clut, int r, int g, int b, int a)
{
    char buf[32];

    TOValueToMesFontL(value, buf, digits);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, r, g, b, a);
}

void *TOAddPktMesValueType(void *list, int digits, int value, int x, int y, int clut)
{
    char buf[32];

    TOValueToMesFontL(value, buf, digits);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpValueFontLClutRightTypeRGBA(void *list, int digits, int value, int x, int y, int clut, int r, int g, int b, int a)
{
    char buf[32];

    TOValueToMesFontL(value, buf, digits);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= strlen(buf) * 12;
    } else {
        x -= strlen(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, r, g, b, a);
}

void *TOAdpValueFontLClutRightType(void *list, int digits, int value, int x, int y, int clut)
{
    char buf[32];

    TOValueToMesFontL(value, buf, digits);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= strlen(buf) * 12;
    } else {
        x -= strlen(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, clut, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontPlain(void *list, void *text, int x, int y)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, 0, text, x, y, 0, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFont(void *list, void *text, int x, int y, int clut)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, text, x, y, clut, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontAlpha(void *list, void *text, int x, int y, int clut, int alpha)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, text, x, y, clut, 0, 0x80, 0x80, 0x80, alpha);
}

void *TOAddPktBaseMesFontRGBA(void *list, void *text, int x, int y, int clut, int r, int g, int b, int a)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, text, x, y, clut, 0, r, g, b, a);
}

void *TOAddPktBaseMesFontL(void *list, int id, void *text, int x, int y)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, id, text, x, y, 0, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontLClut(void *list, int id, void *text, int x, int y, int clut)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, id, text, x, y, clut, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontLClutAlpha(void *list, int id, void *text, int x, int y, int clut, int alpha)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, id, text, x, y, clut, 0, 0x80, 0x80, 0x80, alpha);
}

void *TOAddPktBaseMesFontLClutRGBA(void *list, int id, void *text, int x, int y, int clut, int r, int g, int b, int a)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, id, text, x, y, clut, 0, r, g, b, a);
}

void *TOAddPktBaseMesFontLClutRGBA_copy(void *list, int id, void *text, int x, int y, int clut, int r, int g, int b, int a)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, id, text, x, y, clut, 0, r, g, b, a);
}

extern TOGlyphInfo g_TOGlyphInfo;
extern TextItem g_TOTextItem;
struct TextItem;
void *TOAddPktChangeMacro(int id, u8 *s, struct TextItem *it);

void *TOAddPktBaseMesFontLClutTypeRGBA(void *list, int id, void *text, int x, int y, int clut, int fontMode, int r, int g, int b, int a)
{
    u8 *str = (u8 *)text;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    TextItem *it = &g_TOTextItem;

    memset(glyph, 0, 0x20);
    memset(it, 0, 0x14);
    g_TOPktCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->fontMode = fontMode;
    it->clut = clut;
    while (*str != 0) {
        switch (TOGetGroup(*str)) {
        case 4:
            TOGetFontInfo(str, glyph);
            if (it->fontMode == 1) {
                _TOMakePktFont1612Edge(it, glyph);
                _TOMakePktFont1612Font(it, glyph);
                it->box.x0 += glyph->width + 4;
            } else {
                _TOMakePktFont1612Shadow(it, glyph);
                _TOMakePktFont1612Font(it, glyph);
                it->box.x0 += glyph->width + 2;
            }
            break;
        case 1:
            it->box.x0 = x;
            if (it->fontMode == 0) {
                it->box.y0 += 0x14;
            } else {
                it->box.y0 += 0x16;
            }
            break;
        case 2:
            if (*str == 7) {
                if ((u8)(str[1] + 0x1F) < 0xF) {
                    it->box.x0 += str[1] + 0xFF20;
                }
            } else {
                if (*str == 0xA) {
                    if ((str[1] & 0xF) != 0) {
                        it->clut = (it->clut & 0xF0) | ((str[1] & 0xF) - 1);
                    }
                    if ((str[1] & 0xF0) >= 0x40) {
                        it->clut = (it->clut & 0xF) | ((str[1] & 0xF0) - 0x40);
                    }
                }
                if (*str == 0xB) {
                    g_TOPktCursor = TOAdpButtonIconRGBA(g_TOPktCursor, str[1], it->box.x0, it->box.y0, (u8)r, (u8)g, (u8)b, (u8)a);
                    it->box.x0 += TOGetButtonIconWidth(str[1]);
                }
            }
            break;
        case 3:
            if (id != -1) {
                TOAddPktChangeMacro(id, str, it);
            }
            break;
        }
        str = TOSkipCode(str);
    }
    return g_TOPktCursor;
}

void *TOAddPktMesFont1612Grey(void *list, u8 *text, int x, int y, int clut, int inter)
{
    return TOAddPktMesFont1612(list, text, x, y, clut, 0x80, 0x80, 0x80, 0x80, inter);
}

u8 *TOGetFontInfoInterMode(u8 *s, void *out, int mode);

void *TOAddPktMesFont1612(void *list, u8 *str, int x, int y, int clut, int r, int g, int b, int a, int inter)
{
    TOGlyphInfo *glyph = &g_TOGlyphInfo;
    TextItem *it = &g_TOTextItem;

    memset(glyph, 0, 0x20);
    memset(it, 0, 0x14);
    g_TOPktCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->fontMode = 0;
    it->clut = clut;
    while (*str != 0) {
        TOGetFontInfoInterMode(str, glyph, inter);
        _TOMakePktFont1612Shadow(it, glyph);
        _TOMakePktFont1612Font(it, glyph);
        it->box.x0 += glyph->width + 2;
        str = TOSkipCode(str);
    }
    return g_TOPktCursor;
}
