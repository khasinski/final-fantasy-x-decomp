/* tu_229 0x207f50-0x208448: low; ~TOGetButtonIconWidth (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"
extern u8 g_TOGlyphInfo[];


void TODrawPlainTextDefault(u8 *name, int x, int y)
{
    TODrawPlainText(name, x, y, 0, 0x80);
}

void TODrawPlainTextStyle(u8 *text, int b, int c, u8 d)
{
    TODrawPlainText(text, b, c, d, 0x80);
}

extern TextItem g_TOTextItem;
void TOMakePktFont1612(void *p, void *q);

void TODrawPlainText(u8 *str, int x, int y, u8 a3, u8 a4)
{
    TextItem *p = &g_TOTextItem;
    u8 *q = g_TOGlyphInfo;

    func_002EF0D0(q, 0, 0x20);
    func_002EF0D0(p, 0, 0x14);
    p->box.x0 = x;
    p->box.y0 = y;
    p->col.c[0] = 0x80;
    p->col.c[1] = 0x80;
    p->col.c[2] = 0x80;
    p->col.c[3] = a4;
    p->f12 = 0;
    p->f13 = a3;
    while (*str != 0) {
        str = TOGetFontInfo(str, q);
        TOMakePktFont1612(p, q);
    }
}

int TOGetLineFeedHeight(void)
{
    return 20;
}

u8 *TOStdGetItemName(int id)
{
    u8 *base;
    BattleItemData *e = MsGetRomItem(id, &base);

    return base + e->action.name.parts[0].offset;
}

u8 *TOStdGetWeaponName(int id)
{
    return MsGetSaveWeaponName(id);
}

u8 *TOGetComName(int id)
{
    u8 *base;
    BattleActionData *e = MsGetComData(id, &base);

    return base + e->name.parts[0].offset;
}

u8 *TOGetAbilityName(int a)
{
    u8 *pos;
    BattleAutoAbility *t = MsGetRomAbility(a, &pos);

    return pos + t->name.parts[0].offset;
}

void TODrawMacroExpansion(s32 arg0, u8 *arg1, TextItem *arg2);

void TODrawMacroMessageText(s32 a0, u8 *s, int x, int y, int b13)
{
    TextItem *p = &g_TOTextItem;
    u8 *q = g_TOGlyphInfo;

    func_002EF0D0(q, 0, 0x20);
    func_002EF0D0(p, 0, 0x14);
    p->box.x0 = x;
    p->box.y0 = y;
    g_TOTextItem.col.c[0] = 0x80;
    p->col.c[1] = 0x80;
    p->col.c[2] = 0x80;
    p->col.c[3] = 0x80;
    p->f13 = b13;
    p->f12 = 0;
    while (*s != 0) {
        switch (TOGetGroup(*s)) {
        case 4:
            TOGetFontInfo(s, q);
            TOMakePktFont1612(p, q);
            break;
        case 2:
            if (*s == 0x10 && (u32)(s[1] - 0x50) < 8) {
                TODrawMacroExpansion(a0, s, p);
            } else if (*s == 0x0B) {
                TOMakePktButtonIconBox(s[1], p->box.x0, p->box.y0);
                p->box.x0 += TOGetButtonIconWidth(s[1]);
            }
            break;
        case 3:
            TODrawMacroExpansion(a0, s, p);
            break;
        }
        s = (u8 *)TOSkipCode(s);
    }
}

void TODrawMacroExpansion(s32 arg0, u8 *arg1, TextItem *arg2) {
    u8 *p;

    func_002EF0D0(g_TOGlyphInfo, 0, 0x20);
    p = TOGetChangeMacroAddress(arg0, arg1);
    if (p != 0) {
        while (*p != 0) {
            if (*p == 7) {
                if ((u32)((p[1] + 0x20) & 0xFF) < 0x10U) {
                    arg2->box.x0 += p[1] + 0xFF20;
                }
            } else if (TOGetGroup(*p) == 3) {
                { u8 *_a1 = p; __asm__("" : "+r"(_a1)); TODrawMacroExpansion(arg0, _a1, arg2); } /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            } else {
                TOGetFontInfo(p, g_TOGlyphInfo);
                TOMakePktFont1612(arg2, g_TOGlyphInfo);
            }
            p = TOSkipCode(p);
        }
    }
}

int TOGetButtonIconWidth(u32 id)
{
    int r = 0;

    if (id - 0x40 <= 15) {
        r = 0x11;
    }
    if (id - 0x30 <= 3) {
        r = 0x12;
    }
    if (id - 0x34 <= 3) {
        r = 0x14;
    }
    if (id - 0x38 <= 1) {
        r = 0x2A;
    }
    if (id == 0x60) {
        r = 0x37;
    }
    return r + 2;
}
