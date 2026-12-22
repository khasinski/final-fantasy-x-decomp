/* tu_219 0x1f3280-0x1f4818: low; ~TOBtlDrawWeaponAbilityWindow (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"

void TODrawScissorXYWH(int x, int y, int w, int h);
void TOMkpBtlWindowFrame(int x, int y, int w, int h);
void *TOAddPktMenuIcon(void *list, int x, int y, u8 icon);
void TOMkpBaseMesFontPlain(void *a, int b, int c);

void TOBtlDrawWeaponAbilityWindow(int id, int x, int y)
{
    s16 w_val;
    s16 h_val;
    ExcelTextBase base;
    SaveEquipment *w = MsGetSaveWeapon(id, &base.address);
    int maxW;
    int i;

    if (w->slots == 0) {
        return;
    }
    maxW = 0;
    for (i = 0; i < w->slots; i++) {
        if (w->abilities[i] != 0xFF) {
            BattleAutoAbility *ab = MsGetRomAbility(w->abilities[i], &base.bytes);
            _TOGetMessageWH(0, base.bytes + ab->name.parts[0].offset, &w_val, &h_val, 0, 0);
            if (maxW < w_val) {
                maxW = w_val;
            }
        }
    }
    if (maxW <= 0x69) {
        maxW = 0x6A;
    }
    y -= 3;
    y -= w->slots * 10;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TOMkpBtlWindowFrame(x, y, maxW + 0x2A, w->slots * 20 + 6);
    for (i = 0; i < w->slots; i++) {
        if (w->abilities[i] == 0xFF) {
            TOMkpBaseMesFontPlain(MsMenuGetText(1, 0x1005, 0), x + 0xD, i * 20 + y + 7);
        } else {
            BattleAutoAbility *ab = MsGetRomAbility(w->abilities[i], &base.bytes);
            void *str = base.bytes + ab->name.parts[0].offset;

            g_TOPktCursor = TOAddPktMenuIcon(g_TOPktCursor, x + 0xD, i * 20 + y + 5, ab->icon);
            g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, str, x + 0x20, i * 20 + y + 4, 0);
        }
    }
}

void TOMkpMenuWeaponNameIcon(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAddPktMenuWeaponNameIcon(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpMesValue(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAddPktMesValue(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpValueFontLClutRight(int a, int b, int c, int d)
{
    g_TOPktCursor = TOAdpValueFontLClutRight(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpMesValueType(int a, int b, int c, int d, int e)
{
    g_TOPktCursor = TOAddPktMesValueType(g_TOPktCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void TOMkpValueFontLClutRightType(int a, int b, int c, int d, int e)
{
    g_TOPktCursor = TOAdpValueFontLClutRightType(g_TOPktCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void TOMkpEasyMesFontLCenter(u8 *a, int b, int c)
{
    s16 v[2];

    _TOGetMessageWH(0, a, &v[0], &v[1], 0, 0);
    g_TOPktCursor = TOAddPktBaseMesFontPlain(g_TOPktCursor, a, b - v[0] / 2, c);
    TOCtrlPkt();
}

void TOMkpBaseMesFontPlainRight(u8 *a, int b, int c)
{
    s16 v[2];

    _TOGetMessageWH(0, a, &v[0], &v[1], 0, 0);
    g_TOPktCursor = TOAddPktBaseMesFontPlain(g_TOPktCursor, a, b - v[0], c);
    TOCtrlPkt();
}

void TOMkpBaseMesFontRight(u8 *a, int b, int c, int d)
{
    s16 v[2];

    _TOGetMessageWH(0, a, &v[0], &v[1], 0, 0);
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, a, b - v[0], c, d);
    TOCtrlPkt();
}

void TOMkpBaseMesFontPlain(void *a, int b, int c)
{
    g_TOPktCursor = TOAddPktBaseMesFontPlain(g_TOPktCursor, a, b, c);
    TOCtrlPkt();
}

void TOMkpBaseMesFont(void *a, int b, int c, int d)
{
    g_TOPktCursor = TOAddPktBaseMesFont(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpBaseMesFontAlpha(void *a, int b, int c, int d, int e)
{
    g_TOPktCursor = TOAddPktBaseMesFontAlpha(g_TOPktCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void TOMkpBaseMesFontRGBA(void *a, int b, int c, int d, int e, int f, int g, int h)
{
    g_TOPktCursor = TOAddPktBaseMesFontRGBA(g_TOPktCursor, a, b, c, d, e, f, g, h);
    TOCtrlPkt();
}

void TOMkpBaseMesFontL(int a, void *b, int c, int d)
{
    g_TOPktCursor = TOAddPktBaseMesFontL(g_TOPktCursor, a, b, c, d);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClut(int a, void *b, int c, int d, int e)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClut(g_TOPktCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClutAlpha(int a, void *b, int c, int d, int e, int f)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClutAlpha(g_TOPktCursor, a, b, c, d, e, f);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClutRGBA(int a, void *b, int c, int d, int e, int f, int g, int h, int i)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClutRGBA(g_TOPktCursor, a, b, c, d, e, f, g, h, i);
    TOCtrlPkt();
}

void TOMkpBaseMesFontLClutTypeRGBA(int a, void *b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    g_TOPktCursor = TOAddPktBaseMesFontLClutTypeRGBA(g_TOPktCursor, a, b, c, d, e, f, g, h, i, j);
    TOCtrlPkt();
}

void TOMkpMesFont1612Grey(void *a, int b, int c, int d, int e)
{
    g_TOPktCursor = TOAddPktMesFont1612Grey(g_TOPktCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void *TOAdpValueFontLClutRightRGBA(void *list, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *TOAdpValueFontLClutRight(void *list, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesValueRGBA(void *list, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *TOAddPktMesValue(void *list, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktMesValueTypeRGBA(void *list, int a, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *TOAddPktMesValueType(void *list, int a, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAdpValueFontLClutRightTypeRGBA(void *list, int a, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *TOAdpValueFontLClutRightType(void *list, int a, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontPlain(void *list, void *a, int b, int c)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, 0, a, b, c, 0, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFont(void *list, void *a, int b, int c, int d)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, a, b, c, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontAlpha(void *list, void *a, int b, int c, int d, int e)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, a, b, c, d, 0, 0x80, 0x80, 0x80, e);
}

void *TOAddPktBaseMesFontRGBA(void *list, void *a, int b, int c, int d, int e, int f, int g, int h)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, a, b, c, d, 0, e, f, g, h);
}

void *TOAddPktBaseMesFontL(void *list, int a, void *b, int c, int d)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, 0, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontLClut(void *list, int a, void *b, int c, int d, int e)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, 0x80, 0x80, 0x80, 0x80);
}

void *TOAddPktBaseMesFontLClutAlpha(void *list, int a, void *b, int c, int d, int e, int f)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, 0x80, 0x80, 0x80, f);
}

void *TOAddPktBaseMesFontLClutRGBA(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, f, g, h, i);
}

void *TOAddPktBaseMesFontLClutRGBA_copy(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, f, g, h, i);
}

extern R4CharInfo g_TOGlyphInfo;
extern TextItem g_TOTextItem;
struct TextItem;
void *TOAddPktChangeMacro(int a0, u8 *s, struct TextItem *it);

void *TOAddPktBaseMesFontLClutTypeRGBA(void *list, int win, void *str_arg, int x, int y, int clut, int f12, int r, int g, int b, int a)
{
    u8 *str = (u8 *)str_arg;
    R4CharInfo *glyph = &g_TOGlyphInfo;
    TextItem *it = &g_TOTextItem;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(it, 0, 0x14);
    g_TOPktCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->f12 = f12;
    it->f13 = clut;
    while (*str != 0) {
        switch (TOGetGroup(*str)) {
        case 4:
            TOGetFontInfo(str, glyph);
            if (it->f12 == 1) {
                _TOMakePktFont1612Edge(it, glyph);
                _TOMakePktFont1612Font(it, glyph);
                it->box.x0 += glyph->h10 + 4;
            } else {
                _TOMakePktFont1612Shadow(it, glyph);
                _TOMakePktFont1612Font(it, glyph);
                it->box.x0 += glyph->h10 + 2;
            }
            break;
        case 1:
            it->box.x0 = x;
            if (it->f12 == 0) {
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
                        it->f13 = (it->f13 & 0xF0) | ((str[1] & 0xF) - 1);
                    }
                    if ((str[1] & 0xF0) >= 0x40) {
                        it->f13 = (it->f13 & 0xF) | ((str[1] & 0xF0) - 0x40);
                    }
                }
                if (*str == 0xB) {
                    g_TOPktCursor = TOAdpButtonIconRGBA(g_TOPktCursor, str[1], it->box.x0, it->box.y0, (u8)r, (u8)g, (u8)b, (u8)a);
                    it->box.x0 += TOGetButtonIconWidth(str[1]);
                }
            }
            break;
        case 3:
            if (win != -1) {
                TOAddPktChangeMacro(win, str, it);
            }
            break;
        }
        str = TOSkipCode(str);
    }
    return g_TOPktCursor;
}

void *TOAddPktMesFont1612Grey(void *list, u8 *a, int b, int c, int d, int e)
{
    return TOAddPktMesFont1612(list, a, b, c, d, 0x80, 0x80, 0x80, 0x80, e);
}

u8 *TOGetFontInfoInterMode(u8 *s, void *out, int mode);

void *TOAddPktMesFont1612(void *list, u8 *str, int x, int y, int clut, int r, int g, int b, int a, int inter)
{
    R4CharInfo *glyph = &g_TOGlyphInfo;
    TextItem *it = &g_TOTextItem;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(it, 0, 0x14);
    g_TOPktCursor = list;
    it->box.x0 = x;
    it->box.y0 = y;
    it->col.c[0] = r;
    it->col.c[1] = g;
    it->col.c[2] = b;
    it->col.c[3] = a;
    it->f12 = 0;
    it->f13 = clut;
    while (*str != 0) {
        TOGetFontInfoInterMode(str, glyph, inter);
        _TOMakePktFont1612Shadow(it, glyph);
        _TOMakePktFont1612Font(it, glyph);
        it->box.x0 += glyph->h10 + 2;
        str = TOSkipCode(str);
    }
    return g_TOPktCursor;
}
