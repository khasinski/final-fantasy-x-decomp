/* tu_219 0x1f3280-0x1f4818: low; ~TOBtlDrawWeaponAbilityWindow (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"

void TODrawScissorXYWH(int x, int y, int w, int h);
void func_001FA7D0(int x, int y, int w, int h);
void *TOAddPktMenuIcon(void *list, int x, int y, u8 icon);
void func_001F37C8(void *a, int b, int c);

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
    func_001FA7D0(x, y, maxW + 0x2A, w->slots * 20 + 6);
    for (i = 0; i < w->slots; i++) {
        if (w->abilities[i] == 0xFF) {
            func_001F37C8(MsMenuGetText(1, 0x1005, 0), x + 0xD, i * 20 + y + 7);
        } else {
            BattleAutoAbility *ab = MsGetRomAbility(w->abilities[i], &base.bytes);
            void *str = base.bytes + ab->name.parts[0].offset;

            InvokedFromSelectCursor = TOAddPktMenuIcon(InvokedFromSelectCursor, x + 0xD, i * 20 + y + 5, ab->icon);
            InvokedFromSelectCursor = TOAddPktBaseMesFont(InvokedFromSelectCursor, str, x + 0x20, i * 20 + y + 4, 0);
        }
    }
}

void func_001F34A8(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F8ED8(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F34F0(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F3DE8(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F3538(int a, int b, int c, int d)
{
    InvokedFromSelectCursor = func_001F3C58(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F3580(int a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F3F28(InvokedFromSelectCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void func_001F35D0(int a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F40A0(InvokedFromSelectCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void TOMkpEasyMesFontLCenter(u8 *a, int b, int c)
{
    s16 v[2];

    _TOGetMessageWH(0, a, &v[0], &v[1], 0, 0);
    InvokedFromSelectCursor = TOAddPktBaseMesFontPlain(InvokedFromSelectCursor, a, b - v[0] / 2, c);
    TOCtrlPkt();
}

void func_001F36B8(u8 *a, int b, int c)
{
    s16 v[2];

    _TOGetMessageWH(0, a, &v[0], &v[1], 0, 0);
    InvokedFromSelectCursor = TOAddPktBaseMesFontPlain(InvokedFromSelectCursor, a, b - v[0], c);
    TOCtrlPkt();
}

void func_001F3738(u8 *a, int b, int c, int d)
{
    s16 v[2];

    _TOGetMessageWH(0, a, &v[0], &v[1], 0, 0);
    InvokedFromSelectCursor = TOAddPktBaseMesFont(InvokedFromSelectCursor, a, b - v[0], c, d);
    TOCtrlPkt();
}

void func_001F37C8(void *a, int b, int c)
{
    InvokedFromSelectCursor = TOAddPktBaseMesFontPlain(InvokedFromSelectCursor, a, b, c);
    TOCtrlPkt();
}

void TOMkpBaseMesFont(void *a, int b, int c, int d)
{
    InvokedFromSelectCursor = TOAddPktBaseMesFont(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F3850(void *a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F4210(InvokedFromSelectCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void func_001F38A0(void *a, int b, int c, int d, int e, int f, int g, int h)
{
    InvokedFromSelectCursor = TOAddPktBaseMesFontRGBA(InvokedFromSelectCursor, a, b, c, d, e, f, g, h);
    TOCtrlPkt();
}

void func_001F3910(int a, void *b, int c, int d)
{
    InvokedFromSelectCursor = func_001F42B8(InvokedFromSelectCursor, a, b, c, d);
    TOCtrlPkt();
}

void func_001F3958(int a, void *b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F42F0(InvokedFromSelectCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void func_001F39A8(int a, void *b, int c, int d, int e, int f)
{
    InvokedFromSelectCursor = func_001F4320(InvokedFromSelectCursor, a, b, c, d, e, f);
    TOCtrlPkt();
}

void func_001F3A00(int a, void *b, int c, int d, int e, int f, int g, int h, int i)
{
    InvokedFromSelectCursor = func_001F4350(InvokedFromSelectCursor, a, b, c, d, e, f, g, h, i);
    TOCtrlPkt();
}

void func_001F3A80(int a, void *b, int c, int d, int e, int f, int g, int h, int i, int j)
{
    InvokedFromSelectCursor = TOAddPktBaseMesFontLClutTypeRGBA(InvokedFromSelectCursor, a, b, c, d, e, f, g, h, i, j);
    TOCtrlPkt();
}

void func_001F3B10(void *a, int b, int c, int d, int e)
{
    InvokedFromSelectCursor = func_001F46A0(InvokedFromSelectCursor, a, b, c, d, e);
    TOCtrlPkt();
}

void *func_001F3B60(void *list, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *func_001F3C58(void *list, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F3D30(void *list, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *func_001F3DE8(void *list, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, 0);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F3E70(void *list, int a, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *func_001F3F28(void *list, int a, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F3FB0(void *list, int a, int id, int x, int y, int d, int e, int f, int g, int h)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
        x -= func_002F0840(buf) * 12;
    } else {
        x -= func_002F0840(buf) * 9;
    }
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, buf, x, y, d, 0, e, f, g, h);
}

void *func_001F40A0(void *list, int a, int id, int x, int y, int d)
{
    char buf[32];

    TOValueToMesFontL(id, buf, a);
    if (TOGetFFXLang() == 0 && func_001BD360() == 0) {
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

void *func_001F4210(void *list, void *a, int b, int c, int d, int e)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, a, b, c, d, 0, 0x80, 0x80, 0x80, e);
}

void *TOAddPktBaseMesFontRGBA(void *list, void *a, int b, int c, int d, int e, int f, int g, int h)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, -1, a, b, c, d, 0, e, f, g, h);
}

void *func_001F42B8(void *list, int a, void *b, int c, int d)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, 0, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F42F0(void *list, int a, void *b, int c, int d, int e)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, 0x80, 0x80, 0x80, 0x80);
}

void *func_001F4320(void *list, int a, void *b, int c, int d, int e, int f)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, 0x80, 0x80, 0x80, f);
}

void *func_001F4350(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, f, g, h, i);
}

void *func_001F4388(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i)
{
    return TOAddPktBaseMesFontLClutTypeRGBA(list, a, b, c, d, e, 0, f, g, h, i);
}

extern R4CharInfo D_00323930;
extern TextItem D_00323918;
struct TextItem;
void *TOAddPktChangeMacro(int a0, u8 *s, struct TextItem *it);

void *TOAddPktBaseMesFontLClutTypeRGBA(void *list, int win, void *str_arg, int x, int y, int clut, int f12, int r, int g, int b, int a)
{
    u8 *str = (u8 *)str_arg;
    R4CharInfo *glyph = &D_00323930;
    TextItem *it = &D_00323918;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(it, 0, 0x14);
    InvokedFromSelectCursor = list;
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
                func_001F1630(it, glyph);
                func_001F0EC0(it, glyph);
                it->box.x0 += glyph->h10 + 4;
            } else {
                func_001F11E0(it, glyph);
                func_001F0EC0(it, glyph);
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
                    InvokedFromSelectCursor = func_001F9D78(InvokedFromSelectCursor, str[1], it->box.x0, it->box.y0, (u8)r, (u8)g, (u8)b, (u8)a);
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
    return InvokedFromSelectCursor;
}

void *func_001F46A0(void *list, u8 *a, int b, int c, int d, int e)
{
    return func_001F46D0(list, a, b, c, d, 0x80, 0x80, 0x80, 0x80, e);
}

u8 *TOGetFontInfoInterMode(u8 *s, void *out, int mode);

void *func_001F46D0(void *list, u8 *str, int x, int y, int clut, int r, int g, int b, int a, int inter)
{
    R4CharInfo *glyph = &D_00323930;
    TextItem *it = &D_00323918;

    func_002EF0D0(glyph, 0, 0x20);
    func_002EF0D0(it, 0, 0x14);
    InvokedFromSelectCursor = list;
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
        func_001F11E0(it, glyph);
        func_001F0EC0(it, glyph);
        it->box.x0 += glyph->h10 + 2;
        str = TOSkipCode(str);
    }
    return InvokedFromSelectCursor;
}
