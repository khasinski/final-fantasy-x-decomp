/* tu_229 0x207f50-0x208448: low; ~TOGetButtonIconWidth (config/tu_map.tsv) */
/* Draws a message string directly at a screen position, without a message window. A second version also puts a plain
 * colored box in the place of each button icon and fills in macros, which may contain further macros. Beside that the
 * file returns the names of items, equipment, commands and auto-abilities, used for the macros in to_204080.c, and
 * the width of a button icon in a text. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"
#include "ffx/message_text.h"

static inline void initPlainText(TextItem *item, int x, int y, int clut, int alpha)
{
    item->box.x0 = x;
    item->box.y0 = y;
    item->col.c[0] = 0x80;
    item->col.c[1] = 0x80;
    item->col.c[2] = 0x80;
    item->col.c[3] = alpha;
    item->clut = clut;
    item->fontMode = 0;
}

void TODrawPlainTextDefault(u8 *name, int x, int y)
{
    TODrawPlainText(name, x, y, 0, 0x80);
}

void TODrawPlainTextStyle(u8 *text, int x, int y, u8 clut)
{
    TODrawPlainText(text, x, y, clut, 0x80);
}

void TODrawPlainText(u8 *text, int x, int y, u8 clut, u8 alpha)
{
    TextItem *item = &g_TOTextItem;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;

    memset(glyph, 0, sizeof(TOGlyphInfo));
    memset(item, 0, 0x14);
    initPlainText(item, x, y, clut, alpha);
    while (*text != 0) {
        text = TOGetFontInfo(text, glyph);
        TOMakePktFont1612(item, glyph);
    }
}

int TOGetLineFeedHeight(void)
{
    return 20;
}

u8 *TOStdGetItemName(int id)
{
    u8 *base;
    BattleItemData *item = MsGetRomItem(id, &base);

    return base + item->action.name.parts[0].offset;
}

u8 *TOStdGetWeaponName(int id)
{
    return MsGetSaveWeaponName(id);
}

u8 *TOGetComName(int id)
{
    u8 *base;
    BattleActionData *command = MsGetComData(id, &base);

    return base + command->name.parts[0].offset;
}

u8 *TOGetAbilityName(int id)
{
    u8 *base;
    BattleAutoAbility *ability = MsGetRomAbility(id, &base);

    return base + ability->name.parts[0].offset;
}

void TODrawMacroExpansion(s32 id, u8 *code, TextItem *item);

void TODrawMacroMessageText(s32 id, u8 *text, int x, int y, int clut)
{
    TextItem *item = &g_TOTextItem;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;

    memset(glyph, 0, sizeof(TOGlyphInfo));
    memset(item, 0, 0x14);
    initPlainText(item, x, y, clut, 0x80);
    while (*text != 0) {
        switch (TOGetGroup(*text)) {
        case MESSAGE_GROUP_CHARACTER:
            TOGetFontInfo(text, glyph);
            TOMakePktFont1612(item, glyph);
            break;
        case MESSAGE_GROUP_CONTROL:
            if (*text == MESSAGE_INPUT && (u32)(text[1] - 0x50) < 8) {
                TODrawMacroExpansion(id, text, item);
            } else if (*text == MESSAGE_BUTTON) {
                TOMakePktButtonIconBox(text[1], item->box.x0, item->box.y0);
                item->box.x0 += TOGetButtonIconWidth(text[1]);
            }
            break;
        case MESSAGE_GROUP_MACRO:
            TODrawMacroExpansion(id, text, item);
            break;
        }
        text = (u8 *)TOSkipCode(text);
    }
}

void TODrawMacroExpansion(s32 id, u8 *code, TextItem *item) {
    u8 *text;

    memset(&g_TOGlyphInfo, 0, sizeof(TOGlyphInfo));
    text = TOGetChangeMacroAddress(id, code);
    if (text != 0) {
        while (*text != 0) {
            if (*text == MESSAGE_POSITION) {
                if ((u32)((text[1] + 0x20) & 0xFF) < 0x10U) {
                    item->box.x0 += text[1] + 0xFF20;
                }
            } else if (TOGetGroup(*text) == MESSAGE_GROUP_MACRO) {
                TODrawMacroExpansion(id, text, item);
                text = TOSkipCode(text);
                continue;
            } else {
                TOGetFontInfo(text, &g_TOGlyphInfo);
                TOMakePktFont1612(item, &g_TOGlyphInfo);
            }
            text = TOSkipCode(text);
        }
    }
}

int TOGetButtonIconWidth(u32 id)
{
    int width = 0;

    if (id - 0x40 <= 15) {
        width = 0x11;
    }
    if (id - 0x30 <= 3) {
        width = 0x12;
    }
    if (id - 0x34 <= 3) {
        width = 0x14;
    }
    if (id - 0x38 <= 1) {
        width = 0x2A;
    }
    if (id == 0x60) {
        width = 0x37;
    }
    return width + 2;
}

#ifndef FFX_PARTIAL_EE
/* The caption renderer reuses one text item and one glyph descriptor. */
TextItem g_TOTextItem PAL_DATA("menu_text_item") = { 0 };
TOGlyphInfo g_TOGlyphInfo PAL_DATA("menu_glyph") = { 0 };
#endif
