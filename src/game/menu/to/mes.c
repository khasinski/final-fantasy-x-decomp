/* Core of the eight message windows of field, battle and menu. It opens, steps, draws and closes a window through its
 * handlers, sets its text, type and area, and measures the text to place the choices and number fields. It looks up
 * font glyphs, fills in the variable parts (macros) from arguments, names and the macro dictionary file, and reads
 * the pad for the windows. meswin_main.c calls it every frame. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_vram.h"
#include "ffx/op_pad.h"
#include "ffx/disc_ptr.h"
#include "ffx/message_codes.h"

/* MenuMacroArg.type. Codes 0x13 through 0x23 expand another message code. */
enum {
    MACRO_UNSET = -1, MACRO_TEXT = 0, MACRO_NUMBER = 1, MACRO_GROUPED_NUMBER = 2,
    MACRO_ONE_DIGIT = 0x2B, MACRO_EIGHT_DIGITS = 0x32,
    MACRO_ITEM_NAME = 0x33, MACRO_WEAPON_NAME, MACRO_COMMAND_NAME,
    MACRO_ABILITY_NAME, MACRO_FIELD_REWARD
};

/* The first 32 operands of MESSAGE_MACRO_COMMAND refer to window arguments.
 * The following operands index a table of pairs of text offsets. */
enum { MACRO_FIRST_ARG = 0x30, MACRO_FIRST_TABLE = MACRO_FIRST_ARG + TO_MACRO_SLOTS };
/* A struct around the pair switches the PAL offset load from v0 to v1. */
typedef u16 MacroTextOffsets[2];

u8 *TOSkipWords(u8 *text, int count)
{
    while (count != 0) {
        u8 code = *text;

        if (code <= 2) {
            count--;
        }
        if (code >= 0x26) {
            count--;
        }
        text = TOSkipCode(text);
    }
    return text;
}

void *TOMessageGetBuildDateString(void)
{
    return &g_TOMessageBuildDateString;
}

void TOApplyMacroCommandBaseType(int id)
{
    int j;

    for (j = 0; j < TO_MACRO_SLOTS; j++) {
        g_TOMacroCmds[id][j]->type = g_TOMacroCmds[id][j]->baseType;
    }
    for (j = 0; j < TO_MACRO_SLOTS; j++) {
        g_TOMacroCmds[id][j]->baseType = MACRO_UNSET;
    }
}

void TOInitMessage(int id)
{
    int j;

    memset(g_TOMsgWindows[id], 0, sizeof(TOMsgWindow));
    memset(g_TOMsgSelects[id], 0, sizeof(MessageInput));
    g_TOMsgWindows[id]->slot = g_TOMsgSelects[id];
    for (j = 0; j < TO_MACRO_SLOTS; j++) {
        g_TOMacroCmds[id][j]->type = g_TOMacroCmds[id][j]->baseType;
    }
}

extern TOMsgWindow g_TOMsgWindowBufA[];
extern TOMsgWindow g_TOMsgWindowBufB[];
extern MessageInput g_TOMsgSelectBufA[TO_MESSAGE_SLOTS];
extern MessageInput g_TOMsgSelectBufB[TO_MESSAGE_SLOTS];
extern MenuMacroArg g_TOMacroCmdBufA[][TO_MACRO_SLOTS];
extern MenuMacroArg g_TOMacroCmdBufB[][TO_MACRO_SLOTS];

void TOSetExeMessageArea(s32 area)
{
    int i, j;

    if (area == TO_AREA_FIELD) {
        for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
            g_TOMsgWindows[i] = &g_TOMsgWindowBufA[i];
            g_TOMsgSelects[i] = &g_TOMsgSelectBufA[i];
        }
        for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
            for (j = 0; j < TO_MACRO_SLOTS; j++) {
                g_TOMacroCmds[i][j] = &g_TOMacroCmdBufA[i][j];
            }
        }
    } else {
        for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
            g_TOMsgWindows[i] = &g_TOMsgWindowBufB[i];
            g_TOMsgSelects[i] = &g_TOMsgSelectBufB[i];
        }
        for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
            for (j = 0; j < TO_MACRO_SLOTS; j++) {
                g_TOMacroCmds[i][j] = &g_TOMacroCmdBufB[i][j];
            }
        }
    }
}

void TOInitMacroCmd(int id)
{
    int index;

    for (index = 0; index < TO_MACRO_SLOTS; index++) {
        g_TOMacroCmds[id][index]->baseType = MACRO_UNSET;
        g_TOMacroCmds[id][index]->type = MACRO_UNSET;
        g_TOMacroCmds[id][index]->value = -1;
    }
}

TOMsgWindow *_TOGetMessageStructAdrs(s32 id)
{
    return g_TOMsgWindows[id];
}

MessageInput *_TOGetSelectStructAdrs(s32 id)
{
    return g_TOMsgSelects[id];
}

void TOOpenMessage(int id)
{
    g_TOMsgWindows[id]->open = 1;
    g_TOMsgWindows[id]->state = TO_MSG_IDLE;
    g_TOMsgWindows[id]->fn[TO_MSG_IDLE](g_TOMsgWindows[id]);
    g_TOMsgWindows[id]->fn[TO_MSG_ACTIVE_FN] = g_TOMsgWindows[id]->fn[TO_MSG_OPENING];
    g_TOMsgWindows[id]->initWindow(g_TOMsgWindows[id]);
}

int TOControlMessage(int id)
{
    TOMsgWindow *window = g_TOMsgWindows[id];

    if (window->open != 1) {
        return 0;
    }
    if (window->fn[TO_MSG_ACTIVE_FN] == 0) {
        return 0;
    }
    return window->fn[TO_MSG_ACTIVE_FN](window);
}

void TOCloseMessage(int id)
{
    TOMsgWindow *window = g_TOMsgWindows[id];

    if (window->open != 0) {
        window->state = TO_MSG_CLOSING;
        window->fn[TO_MSG_ACTIVE_FN] = window->fn[TO_MSG_CLOSING];
    }
}

void TODrawSelectCursor(int);
void TODrawMessage(int id)
{
    if (g_TOMsgWindows[id]->open == 0) {
        return;
    }
#ifndef FFX_MSG_LEGACY
    if (g_TOMsgWindows[id]->hidden == 1) {
        return;
    }
#endif
    {
        /* Digit highlighting sits behind the text, the choice cursor in front. */
        if (g_TOMsgWindows[id]->hasInput == 1 && TOGetWindowStatus(id) == TO_MSG_OPEN && g_TOMsgWindows[id]->inputMode == MESSAGE_INPUT_NUMBER) {
            TODrawSelectCursor(id);
        }
        if (TOGetMessageWindowMode() == TO_MSG_MOVIE) {
            _TODrawMovieMessageWaitNamesp(g_TOMsgWindows[id]);
        } else {
            g_TOMsgWindows[id]->draw(g_TOMsgWindows[id]);
        }
        if (g_TOMsgWindows[id]->hasInput == 1 && TOGetWindowStatus(id) == TO_MSG_OPEN && g_TOMsgWindows[id]->inputMode == MESSAGE_INPUT_CHOICE) {
            TODrawSelectCursor(id);
        }
    }
}

void TODrawBoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1);

void TODrawSelectCursor(int id)
{
    TextItem *item = &g_TOTextItem;

    memset(item, 0, sizeof(*item));
    if (g_TOMsgWindows[id]->state == TO_MSG_OPEN) {
        if (g_TOMsgSelects[id]->state == TO_INPUT_IDLE) {
            g_TOMsgSelects[id]->state = TO_INPUT_ACTIVE;
        }
    }
    if (g_TOMsgSelects[id]->state == TO_INPUT_ACTIVE) {
        item->col.c[0] = 0x70;
        item->col.c[1] = 0x70;
        item->col.c[2] = 0x10;
        item->col.c[3] = 0x80;
        item->box.x0 = g_TOMsgWindows[id]->box.x0 + g_TOMsgSelects[id]->entries[g_TOMsgSelects[id]->cursor].x;
        item->box.y0 = g_TOMsgWindows[id]->box.y0 + g_TOMsgSelects[id]->entries[g_TOMsgSelects[id]->cursor].y - 2;
        item->box.x1 = item->box.x0 + g_TOMsgSelects[id]->entries[g_TOMsgSelects[id]->cursor].width;
        item->box.y1 = item->box.y0 + 2;
        if (g_TOMsgWindows[id]->inputMode == MESSAGE_INPUT_NUMBER) {
#ifndef FFX_MSG_EARLY
            if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
#endif
                TODrawBoxXYWHC2(item->box.x0, item->box.y0 - 0x12, 0xC, 0x16, 0x80008080, 0x80008080);
#ifndef FFX_MSG_EARLY
            } else {
                TODrawBoxXYWHC2(item->box.x0, item->box.y0 - 0x12, 8, 0x14, 0x80008080, 0x80008080);
            }
#endif
        } else {
            TOMakePktShapeCursor(TO_CURSOR_HAND, item->box.x0, item->box.y0 - 0x14);
        }
    }
}

void TOInitMessageCallBack(TOMsgWindow *m);

int TOSetMessageType(int id, int flags)
{
    g_TOMsgWindows[id]->type = flags & TO_MSG_TYPE_MASK;
    if (flags & TO_MSG_AL_BHED) {
        g_TOMsgWindows[id]->albhed = TO_MSG_AL_BHED;
    } else {
        g_TOMsgWindows[id]->albhed = 0;
    }
    if (flags & TO_MSG_EDGE) {
#ifdef FFX_TARGET_JP
        g_TOMsgWindows[id]->fontMode = TO_FONT_EDGE;
#else
        if (flags & TO_MSG_ITALIC) {
            g_TOMsgWindows[id]->fontMode = TO_FONT_ITALIC;
        } else {
            g_TOMsgWindows[id]->fontMode = TO_FONT_EDGE;
        }
#endif
    } else {
        g_TOMsgWindows[id]->fontMode = TO_FONT_SHADOW;
    }
    if (flags & TO_MSG_ALWAYS_DRAW) {
        g_TOMsgWindows[id]->alwaysDraw = 1;
    } else {
        g_TOMsgWindows[id]->alwaysDraw = 0;
    }
#ifndef FFX_MSG_LEGACY
    if (flags & TO_MSG_AUTO_PAGE) {
        g_TOMsgWindows[id]->autoPage = 1;
    } else {
        g_TOMsgWindows[id]->autoPage = 0;
    }
#endif
    if (!((MsGetSaveMenu()->options.flags >> 8) & 1)) {
        g_TOMsgWindows[id]->alwaysDraw = 1;
    }
    /* Row 3 of g_TOMessageCallbackTable always outlines the speaker text. */
    if (g_TOMsgWindows[id]->type == 3) {
#ifdef FFX_ATEL_SHORT_WINDOW
        g_TOMsgWindows[id]->fontMode = TO_FONT_EDGE;
#else
        if (flags & TO_MSG_ITALIC) {
            g_TOMsgWindows[id]->fontMode = TO_FONT_ITALIC;
        } else {
            g_TOMsgWindows[id]->fontMode = TO_FONT_EDGE;
        }
#endif
    }
    TOInitMessageCallBack(g_TOMsgWindows[id]);
    return 0;
}

void TOSetMessageFunc(s32 id, s32 func)
{
    TOMsgWindow *window = g_TOMsgWindows[id];

    if (window->open != 0) {
        if (window->fn[func] != 0) {
            window->fn[TO_MSG_ACTIVE_FN] = window->fn[func];
        }
    }
}

int TOGetWordCount(int id, u8 *text)
{
    int count = 0;
    while (*text >= MESSAGE_NEWLINE) {
        switch (TOGetGroup(*text)) {
        case MESSAGE_GROUP_CHARACTER:
            count++;
            break;
        case MESSAGE_GROUP_CONTROL:
            if (*text == MESSAGE_INPUT && (unsigned)(text[1] - MESSAGE_INPUT_ONE_DIGIT) < 0x10)
                count += TOGetChangeMacroWordCount(id, text);
            if (*text == MESSAGE_BUTTON) count++;
#ifndef FFX_MSG_LEGACY
            if (*text == MESSAGE_WAIT && text[1] >= 0xC0) count++;
#endif
            break;
        case MESSAGE_GROUP_MACRO:
            count += TOGetChangeMacroWordCount(id, text);
            break;
        }
        text = TOSkipCode(text);
    }
    return count;
}

int TOGetWordCountLimit(int id, u8 *text, int limit)
{
    int count = 0;
    while (*text > limit) {
        switch (TOGetGroup(*text)) {
        case MESSAGE_GROUP_CHARACTER:
            count++;
            break;
        case MESSAGE_GROUP_CONTROL:
            if (*text == MESSAGE_INPUT && (unsigned)(text[1] - MESSAGE_INPUT_ONE_DIGIT) < 0x10)
                count += TOGetChangeMacroWordCount(id, text);
            if (*text == MESSAGE_BUTTON) count++;
#ifndef FFX_MSG_LEGACY
            if (*text == MESSAGE_WAIT && text[1] >= 0xC0) count++;
#endif
            break;
        case MESSAGE_GROUP_MACRO:
            count += TOGetChangeMacroWordCount(id, text);
            break;
        }
        text = TOSkipCode(text);
    }
    return count;
}

u8 *TOGetPageEndAddress(u8 *text)
{
    while (*text > MESSAGE_PAGE_2) {
        text = TOSkipCode(text);
    }
    return text;
}

void TOSetNewPageMessage(int id)
{
    TOMsgWindow *window = g_TOMsgWindows[id];

    if (*window->text != 0) {
        window->initWindow(window);
    }
}

/* Two characters share a texture cell. The low bit picks their palette. */
#define TO_GLYPH_CELL(glyph, index, rows) \
    (glyph)->height = (rows); \
    (glyph)->u0 = (((index) % 0x12) / 2) * 0xE; \
    (glyph)->v0 = ((index) / 0x12) * 0x12; \
    (glyph)->u1 = (glyph)->u0 + (glyph)->width; \
    (glyph)->v1 = (glyph)->v0 + 0x12; \
    (glyph)->clut = (index) & 1

u8 *TOGetFontInfo(u8 *text, void *out)
{
    TOGlyphInfo *glyph = out;
    int index = 0;
#ifdef FFX_MSG_EARLY
    if (TO_USE_JAPANESE_FONT() && (*text == 0x59 || *text == 0x5A || *text == 0x5B || *text == 0x5C || *text == 0x5D || *text == 0x5E)) {
#else
    s16 base;

    if (g_TOMenuOpenFlag == 1) {
#ifdef FFX_MSG_US
        base = MsGetSaveConfigEnglish() != 0 ? TO_VRAM_FONT_ALT : TO_VRAM_FONT;
#else
        if (TOGetFFXLang() == 0) {
            base = MsGetSaveConfigEnglish() != 0 ? TO_VRAM_FONT_ALT : TO_VRAM_FONT;
        } else {
            base = TO_VRAM_FONT;
        }
#endif
    } else {
        base = TO_VRAM_FONT;
    }
#ifdef FFX_MSG_US
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0 && (*text == 0x59 || *text == 0x5A || *text == 0x5B || *text == 0x5C || *text == 0x5D || *text == 0x5E)) {
#else
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && (*text == 0x5C || *text == 0x5D || *text == 0x5E)) {
#endif
#endif
        index = 0xA;
#ifdef FFX_MSG_EARLY
        glyph->tbp = TO_VRAM_FONT;
        glyph->psm = SCE_GS_PSMT4;
#else
        glyph->psm = SCE_GS_PSMT4;
        glyph->tbp = base;
#endif
        glyph->height = 0x12;
#ifndef FFX_MSG_EARLY
        glyph->offsetY = 0;
#endif
        glyph->width = index;
        glyph->u0 = ((index % 0x12) / 2) * 0xE;
        glyph->v0 = (index / 0x12) * 0x12;
        glyph->u1 = glyph->u0 + 0xA;
        glyph->v1 = glyph->v0 + 0x12;
        glyph->clut = 0;
        return text + 1;
    } else if (*text >= 0x2C) {
#ifndef FFX_MSG_EARLY
        u8 *widths = TOGetFontWidthTblAdrs(TOGetInternationalBaseDicType());
#endif
        if (*text < 0x30) {
            index = (*text++ - 0x2B) * 0xD0;
        }
        index += *text - 0x30;
#ifdef FFX_MSG_EARLY
        glyph->tbp = TO_VRAM_FONT;
#else
        glyph->tbp = base;
#endif
        glyph->psm = SCE_GS_PSMT4;
#ifndef FFX_MSG_EARLY
        if ((u32)(index - 0xEA) < 0x1A) {
            glyph->offsetY = 2;
        } else {
            glyph->offsetY = 0;
        }
        glyph->width = (s8)widths[index];
#else
        glyph->width = g_TOFont0Widths[index];
#endif
        TO_GLYPH_CELL(glyph, index, 0x12);
        return text + 1;
    } else if (*text == 0x2A || *text == 0x2B) {
#ifndef FFX_MSG_EARLY
        u8 *widths = TOGetFontWidthTblAdrs(1);
#endif
        index = (*text - 0x2A) * 0xD0;
        index += text[1] - 0x30;
        glyph->tbp = TO_VRAM_FONT_EXTRA;
#ifndef FFX_MSG_EARLY
        glyph->offsetY = 0;
#endif
        glyph->psm = SCE_GS_PSMT4;
#ifdef FFX_MSG_EARLY
        glyph->width = g_TOFont1Widths[index];
#else
        glyph->width = (s8)widths[index];
#endif
        TO_GLYPH_CELL(glyph, index, 0x12);
        return text + 2;
    } else if (*text == 0x28 || *text == 0x29) {
#ifndef FFX_MSG_EARLY
        u8 *widths = TOGetFontWidthTblAdrs(2);
#endif
        index = (*text - 0x28) * 0xD0;
        index += text[1] - 0x30;
        glyph->tbp = TO_VRAM_FONT_EXTRA;
#ifndef FFX_MSG_EARLY
        glyph->offsetY = 0;
#endif
        glyph->psm = SCE_GS_PSMT4;
#ifdef FFX_MSG_EARLY
        glyph->width = g_TOFont2Widths[index];
#else
        glyph->width = (s8)widths[index];
#endif
        TO_GLYPH_CELL(glyph, index, 0x12);
        return text + 2;
    } else if (*text == 0x26 || *text == 0x27) {
#ifndef FFX_MSG_EARLY
        u8 *widths = TOGetFontWidthTblAdrs(3);
#endif
        index = (*text - 0x26) * 0xD0;
        index += text[1] - 0x30;
        glyph->tbp = TO_VRAM_FONT_EXTRA;
#ifndef FFX_MSG_EARLY
        glyph->offsetY = 0;
#endif
        glyph->psm = SCE_GS_PSMT4;
#ifdef FFX_MSG_EARLY
        glyph->width = g_TOFont3Widths[index];
#else
        glyph->width = (s8)widths[index];
#endif
        TO_GLYPH_CELL(glyph, index, 0x12);
        return text + 2;
    }
    return text;
}

#ifdef FFX_MSG_EARLY
/* The small menu font uses 12 screen pixels from each 18-pixel texture cell. */
u8 *TOGetFontInfo12(u8 *text, void *out)
{
    TOGlyphInfo *glyph = out;
    int index = 0;

    if (*text >= 0x2C) {
        if (*text < 0x30) {
            index = (*text++ - 0x2B) * 0xD0;
        }
        index += *text - 0x30;
        glyph->tbp = TO_VRAM_FONT;
        glyph->psm = SCE_GS_PSMT4;
        glyph->width = g_TOFont0Widths[index];
        TO_GLYPH_CELL(glyph, index, 0xC);
        return text + 1;
    } else if (*text == 0x2A || *text == 0x2B) {
        index = (*text - 0x2A) * 0xD0;
        index += text[1] - 0x30;
        glyph->tbp = TO_VRAM_FONT_EXTRA;
        glyph->psm = SCE_GS_PSMT4;
        glyph->width = g_TOFont1Widths[index];
        TO_GLYPH_CELL(glyph, index, 0xC);
        return text + 2;
    } else if (*text == 0x28 || *text == 0x29) {
        index = (*text - 0x28) * 0xD0;
        index += text[1] - 0x30;
        glyph->tbp = TO_VRAM_FONT_EXTRA;
        glyph->psm = SCE_GS_PSMT4;
        glyph->width = g_TOFont2Widths[index];
        TO_GLYPH_CELL(glyph, index, 0xC);
        return text + 2;
    }
    return text;
}
#endif

#undef TO_GLYPH_CELL

#ifndef FFX_MSG_EARLY
u8 *TOGetFontInfoInterMode(u8 *text, void *out, int mode)
{
    TOGlyphInfo *glyph = out;
    int index = 0;

#ifdef FFX_MSG_US
    if (mode == 0) {
        if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 0 && (*text == 0x59 || *text == 0x5A || *text == 0x5B || *text == 0x5C || *text == 0x5D || *text == 0x5E)) {
#else
    if (TOGetFFXLang() == 0 && mode == 0) {
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && (*text == 0x5C || *text == 0x5D || *text == 0x5E)) {
#endif
            index = 0xA;
            glyph->tbp = TO_VRAM_FONT;
            glyph->psm = SCE_GS_PSMT4;
            glyph->height = 0x12;
            glyph->offsetY = 0;
            glyph->width = index;
            glyph->u0 = ((index % 0x12) / 2) * 0xE;
            glyph->v0 = (index / 0x12) * 0x12;
            glyph->u1 = glyph->u0 + index;
            glyph->v1 = glyph->v0 + 0x12;
            glyph->clut = index & 1;
            return text + 1;
        } else if (*text >= 0x2C) {
            u8 *widths = TOGetFontWidthTblAdrs(0);
            if (*text < 0x30) {
                index = (*text++ - 0x2B) * 0xD0;
            }
            index += *text - 0x30;
            glyph->tbp = TO_VRAM_FONT;
            glyph->psm = SCE_GS_PSMT4;
            if (index >= 0xEA && index < 0x104) {
                glyph->offsetY = 2;
            } else {
                glyph->offsetY = 0;
            }
            glyph->width = (s8)widths[index];
            glyph->height = 0x12;
            glyph->u0 = ((index % 0x12) / 2) * 0xE;
            glyph->v0 = (index / 0x12) * 0x12;
            glyph->u1 = glyph->u0 + glyph->width;
            glyph->v1 = glyph->v0 + 0x12;
            glyph->clut = index & 1;
            return text + 1;
        }
    } else if (*text >= 0x2C) {
        u8 *widths = TOGetFontWidthTblAdrs(4);
        index = *text - 0x30;
        glyph->tbp = TO_VRAM_FONT_ALT;
        glyph->psm = SCE_GS_PSMT4;
        glyph->width = (s8)widths[index];
        glyph->height = 0x12;
        glyph->u0 = ((index % 0x12) / 2) * 0xE;
        glyph->v0 = (index / 0x12) * 0x12;
        glyph->u1 = glyph->u0 + glyph->width;
        glyph->v1 = glyph->v0 + 0x12;
        glyph->clut = index & 1;
        return text + 1;
    }
    return text;
}

u8 *TOGetFontWidthInterMode(u8 *text, int flags, int *width)
{
    return TOGetFontWidth(text, flags, width, TOGetInternationalBaseDicType());
}

u8 *TOGetFontWidthForLang(u8 *text, int flags, int *width, int mode)
{
    if (TOGetFFXLang() == 0 && mode == 0) {
        return TOGetFontWidth(text, flags, width, 0);
    }
    return TOGetFontWidth(text, flags, width, 4);
}

u8 *TOGetFontWidth(u8 *text, int flags, int *width, int dict)
{
#define FONT_WIDTHS(n) ((s8 *)TOGetFontWidthTblAdrs(n))
    typedef s8 Width;
#else
u8 *TOGetFontWidthInterMode(u8 *text, int flags, int *width)
{
#define FONT_WIDTHS(n) g_TOFont##n##Widths
    typedef u8 Width;
#endif
    int glyphWidth;

    if (*text >= 0x30) {
#ifdef FFX_MSG_EARLY
        glyphWidth = g_TOFont0Widths[*text - 0x30];
#else
        glyphWidth = ((s8 *)TOGetFontWidthTblAdrs(dict))[*text - 0x30];
#endif
    }
    if (*text >= 0x2C && *text < 0x30) {
        Width *widths = FONT_WIDTHS(0);
        int index = (*text - 0x2B) * 0xD0;
        index -= 0x30;
        widths += index + text[1];
        glyphWidth = *widths;
    }
    if (*text >= 0x2A && *text < 0x2C) {
        Width *widths = FONT_WIDTHS(1);
        int index = (*text - 0x2A) * 0xD0;
        index -= 0x30;
        widths += index + text[1];
        glyphWidth = *widths;
    }
    if (*text >= 0x28 && *text < 0x2A) {
        Width *widths = FONT_WIDTHS(2);
        int index = (*text - 0x28) * 0xD0;
        index -= 0x30;
        widths += index + text[1];
        glyphWidth = *widths;
    }
    if (*text >= 0x26 && *text < 0x28) {
        Width *widths = FONT_WIDTHS(3);
        int index = (*text - 0x26) * 0xD0;
        index -= 0x30;
        widths += index + text[1];
        glyphWidth = *widths;
    }
    if (flags == TO_FONT_SHADOW) {
        glyphWidth += 2;
    }
#ifdef FFX_TARGET_JP
    if (flags == TO_FONT_EDGE) {
#else
    if (flags == TO_FONT_EDGE || flags == TO_FONT_ITALIC) {
#endif
        glyphWidth += 4;
    }
    *width = glyphWidth;
    if (*text >= 0x30) {
        text += 1;
    } else {
        text += 2;
    }
    return text;
}

#undef FONT_WIDTHS

int TOCountMessageInputFields(u8 *text)
{
    int count = 0;

    while (*text) {
        if (*text == MESSAGE_INPUT && text[1] != MESSAGE_INPUT_END) {
            count++;
        }
        text = TOSkipCode(text);
    }
    return count;
}

s32 TOSetMessageAuto(s32 id, u8 *text, u8 *alternateText)
{
#ifdef FFX_MSG_EARLY
    u8 *selected;

    if (MsGetSaveConfigHiragana() == 1) {
        g_TOMsgWindows[id]->macroColumn = 1;
        selected = alternateText;
    } else {
        g_TOMsgWindows[id]->macroColumn = 0;
        selected = text;
    }
#else
#if !defined(FFX_TARGET_OCT26) && !defined(FFX_TARGET_JP_INTL)
    s32 swapFlag;
#endif
#ifndef FFX_MSG_US
#ifdef FFX_TARGET_JP_INTL
    if (g_TOLangSwapFlag == 1 && MsGetSaveConfigEnglish() == 1) {
#else
    swapFlag = TOGetFFXLangSwapFlag();
    if (swapFlag == 1 && MsGetSaveConfigEnglish() == swapFlag) {
#endif
        if (g_TkMenuTutoActive == 1) {
            alternateText = text;
        }
    }
#endif
    g_TOMsgWindows[id]->primaryText = text;
    g_TOMsgWindows[id]->alternateText = alternateText;
    g_TOMsgWindows[id]->primaryPage = text;
    g_TOMsgWindows[id]->alternatePage = alternateText;
#ifdef FFX_TARGET_USA
    swapFlag = g_TOLangSwapFlag;
    if (swapFlag == 1 && MsGetSaveConfigEnglish() == swapFlag) {
#elif defined(FFX_TARGET_OCT26)
    if (FFXGetLang() == 0 && MsGetSaveConfigEnglish() == 1) {
#else
#ifdef FFX_TARGET_JP_INTL
    if (g_TOLangSwapFlag == 1 && MsGetSaveConfigEnglish() == 1) {
#else
    swapFlag = TOGetFFXLangSwapFlag();
    if (swapFlag == 1 && MsGetSaveConfigEnglish() == swapFlag) {
#endif
        g_TOMsgWindows[id]->messageStart = g_TOMsgWindows[id]->alternateText;
#endif
        g_TOMsgWindows[id]->pageStart = g_TOMsgWindows[id]->alternatePage;
    } else {
#ifndef FFX_MSG_LEGACY
        g_TOMsgWindows[id]->messageStart = g_TOMsgWindows[id]->primaryText;
#endif
        g_TOMsgWindows[id]->pageStart = g_TOMsgWindows[id]->primaryPage;
    }
    g_TOMsgWindows[id]->macroColumn = 0;
#endif
    if (MsGetSaveConfigCreditName() == 1) {
        g_TOMsgWindows[id]->creditName = 1;
    } else {
        g_TOMsgWindows[id]->creditName = 0;
    }
#ifdef FFX_MSG_EARLY
    g_TOMsgWindows[id]->pageStart = selected;
#endif
    return g_TOMsgWindows[id]->initText(g_TOMsgWindows[id]);
}

int TOGetMessageWindowMode(void);
int TOGetChangeMacroWidth(int id, u8 *code, int flags);

#ifndef FFX_MSG_EARLY
#ifdef FFX_MSG_US
void TOSwapInternationalMessageWindow(void)
{
    int i;

    for (i = 0; i < TO_MESSAGE_SLOTS; i++) {
        TOMsgWindow *message = g_TOMsgWindows[i];

        if ((unsigned)((u16)message->state - 1) < 3 && message->pageStart != 0) {
            if (MsGetSaveConfigEnglish() == 0) {
                g_TOMsgWindows[i]->pageStart = g_TOMsgWindows[i]->primaryPage;
                g_TOMsgWindows[i]->text = g_TOMsgWindows[i]->primaryEnd;
            } else {
                g_TOMsgWindows[i]->pageStart = g_TOMsgWindows[i]->alternatePage;
                g_TOMsgWindows[i]->text = g_TOMsgWindows[i]->alternateEnd;
            }
            TOSwapRenewMessage(g_TOMsgWindows[i]);
        }
    }
}
#endif

int TOSwapRenewMessage(TOMsgWindow *window)
{
#ifndef FFX_MSG_LEGACY
    s16 prefixW = 0;
    s16 prefixH = 0;
    u8 *text;
#endif

    window->initText(window);
#ifndef FFX_MSG_LEGACY
    text = window->pageStart;
    if (window->type == 0)
#endif
    {
        int words;
        s16 boxX, boxY;

#ifndef FFX_MSG_LEGACY
        window->hidden = 0;
        words = TOGetWordCount(window->id, text);
#else
        words = TOGetWordCount(window->id, window->pageStart);
#endif
        window->pageWords = words;
        window->shownWords = words;
        window->drawnWords = words;
#ifdef FFX_MSG_US
        _TOGetMessageWH(window->id, window->pageStart, &window->textW, &window->textH, window->fontMode, 1);
#else
        _TOGetMessageWH(window->id, text, &window->textW, &window->textH, window->fontMode, 1);
#endif
        if (TOGetMessageWindowMode() == TO_MSG_MOVIE) {
            boxX = window->x + (window->w - window->textW) / 2;
            boxY = 1;
        } else {
            boxX = window->x + (window->w - window->textW) / 2;
            boxY = window->y + (window->h - window->textH) / 2;
        }
        TOSetRectDirect(&window->box.x0, boxX, boxY, window->textW, window->textH);
        if (window->hasInput == 1) {
            _TOScanSelecterWH(window->id, window->pageStart, window->fontMode, 1);
        }
#ifndef FFX_MSG_LEGACY
    } else {
        window->prefixWords = TOGetWordCountLimit(window->id, text, 3);
        window->totalWords = window->prefixWords;
        if (window->prefixWords > 0) {
            window->totalWords += TOGetWordCountLimit(window->id, g_TONameSeparatorMacro, 0);
        }
        if (window->creditName == 1) {
            text = _TOGetMessageWH(window->id, text, &prefixW, &prefixH, window->fontMode, window->albhed | 3);
            if (prefixW > 0) {
                prefixW += TOGetChangeMacroWidth(window->id, g_TONameSeparatorMacro, window->fontMode);
            }
            window->prefixWidth = prefixW;
            _TOGetMessageWH(window->id, text, &window->textW, &window->textH, window->fontMode, window->albhed | 1);
            window->textW += prefixW;
            window->shownWords = window->totalWords;
        } else {
            text = _TOGetMessageWH(window->id, text, &prefixW, &prefixH, window->fontMode, window->albhed | 3);
            _TOGetMessageWH(window->id, text, &window->textW, &window->textH, window->fontMode, window->albhed | 1);
        }
        TOSetRectDirect(&window->box.x0, (s16)(window->x + (window->w - window->textW) / 2), (s16)(window->y + (window->h - window->textH) / 2), window->textW, window->textH);
        window->pageWords = TOGetWordCount(window->id, window->pageStart);
        if (window->creditName == 1 && window->prefixWords > 0) {
            window->pageWords += TOGetWordCount(0, TOGetChangeMacroAddress(0, g_TONameSeparatorMacro));
        }
        if (window->prefixWords > 0) {
            if (window->creditName == 1) {
                if (window->pageWords == window->totalWords) {
                    window->hidden = 1;
                }
            } else {
                if (window->pageWords == window->prefixWords) {
                    window->hidden = 1;
                }
            }
        }
        window->shownWords = window->pageWords;
        window->drawnWords = window->pageWords;
        if (window->hasInput == 1) {
            _TOScanSelecterWH(window->id, window->pageStart, window->fontMode, 1);
        }
#endif
    }
    return 0;
}
#endif

void TOSetMessageText(int id, u8 *text)
{
    g_TOMsgWindows[id]->pageStart = text;
    g_TOMsgWindows[id]->text = TOGetPageEndAddress(text);
}

void TOSetMessageArea(int id, int x, int y, int w, int h)
{
    TOMsgWindow *window = g_TOMsgWindows[id];

    window->w = w;
    window->h = h;
    window->x = x;
    window->y = y;
    window->x1 = x + w;
    window->y1 = y + h;
}

void TOSetRectDirect(s16 *rect, int x, int y, int w, int h)
{
    rect[0] = x;
    rect[1] = y;
    rect[2] = x + w;
    rect[3] = y + h;
}

int TOGetTableKind2Byte7(int id)
{
    MessageInput *input = g_TOMsgSelects[id];

    if (input->state != TO_INPUT_DONE) {
        return -1;
    }
    return input->choiceCount;
}

u8 *TOGetTableKind2Data(int id)
{
    MessageInput *input = g_TOMsgSelects[id];

    if (input->state != TO_INPUT_DONE) {
        return 0;
    }
    return input->choices;
}

/* Digital directions take priority over the stick. Repeat starts after
 * seven frames and recurs every three, except on Start and Select. */
void TOGetPadStatus(void)
{
    int i;
    u16 mask;
    u16 *hold;
    u16 *trigger;
    u16 *repeat;
    u16 previousHold = toPad.hold;
    u16 previousStickHold = toPad.stickHold;

    toPad.hold = 0;
    toPad.trigger = 0;
    toPad.repeat = 0;
    toPad.stickHold = 0;
    toPad.stickTrigger = 0;
    toPad.stickRepeat = 0;
    if (toPad.scanRequest == 0 && toPad.b1 == 0) {
        return;
    }
    toPad.hold = TkGetControlerHist(0, 0, 0);
    toPad.trigger = toPad.hold & (previousHold ^ toPad.hold);
    toPad.leftX = TkGetControlerAnalogHist(0, 0, OP_PAD_LEFT_X, 0);
    toPad.leftY = TkGetControlerAnalogHist(0, 0, OP_PAD_LEFT_Y, 0);
    toPad.stickHold = toPad.hold & ~OP_PAD_DIRECTIONS;
    if (toPad.leftY < MENU_STICK_LOW) {
        toPad.stickHold |= OP_PAD_UP;
    }
    if (toPad.leftY >= MENU_STICK_HIGH) {
        toPad.stickHold |= OP_PAD_DOWN;
    }
    if (toPad.leftX < MENU_STICK_LOW) {
        toPad.stickHold |= OP_PAD_LEFT;
    }
    if (toPad.leftX >= MENU_STICK_HIGH) {
        toPad.stickHold |= OP_PAD_RIGHT;
    }
    toPad.stickTrigger = toPad.stickHold & (previousStickHold ^ toPad.stickHold);
    if ((toPad.hold & OP_PAD_DIRECTIONS) == 0) {
        hold = &toPad.stickHold;
        trigger = &toPad.stickTrigger;
        repeat = &toPad.stickRepeat;
    } else {
        hold = &toPad.hold;
        trigger = &toPad.trigger;
        repeat = &toPad.repeat;
    }
    for (i = 0; i < 16; i++) {
        mask = 1 << i;
        if (mask == OP_PAD_START || mask == OP_PAD_SELECT) {
            continue;
        }
        if ((*trigger & mask) && toPad.repeatTimer[i] == 0) {
            *repeat |= mask;
        }
        if (!(*trigger & mask)) {
            toPad.repeatTimer[i]++;
        }
        if (!(*hold & mask)) {
            toPad.repeatTimer[i] = 0;
        }
        if (toPad.repeatTimer[i] == 7) {
            *repeat |= mask;
            toPad.repeatTimer[i] = 4;
        }
    }
    if ((toPad.hold & OP_PAD_DIRECTIONS) == 0) {
        toPad.hold = toPad.stickHold;
        toPad.trigger = toPad.stickTrigger;
        toPad.repeat = toPad.stickRepeat;
    } else {
        toPad.stickHold = toPad.hold;
        toPad.stickTrigger = toPad.trigger;
        toPad.stickRepeat = toPad.repeat;
    }
    toPad.scanRequest = 0;
}

void TOGetControlPadStatus(int id)
{
    TOMsgWindow *window = g_TOMsgWindows[id];

    if (window->state == TO_MSG_OPEN) {
        window->handlePad(id);
    }
}

int TOGetMessageStatus(int id)
{
    return g_TOMsgWindows[id]->status;
}

void TOSetMessageStatus(s32 id, s16 status)
{
    g_TOMsgWindows[id]->status = status;
}

int TOGetTableKind(int id)
{
    return g_TOMsgSelects[id]->state;
}

void func_00205DD8(void) {
}

int TOGetMessageSizePackedStub(const char *text)
{
    return 0x640064;
}

int TOGetTextWidthInterMode(u8 *text)
{
    int total = 0;
    int glyphWidth;

    while (*text) {
        text = TOGetFontWidthInterMode(text, 0, &glyphWidth);
        total += glyphWidth;
    }
    return total;
}

int TOGetMessageSizePackedFont(int id, u8 *text)
{
    s16 size[2];

    _TOGetMessageWH(id, text, &size[0], &size[1], 0, 0);
    return (size[1] << 16) | size[0];
}

#ifndef FFX_MSG_EARLY
int TOGetTextWidth(u8 *text, int mode)
{
    int total = 0;
    int glyphWidth;

    while (*text) {
        text = TOGetFontWidthForLang(text, 0, &glyphWidth, mode);
        total += glyphWidth;
    }
    return total;
}

#endif

int TOGetMessageSizePacked(u8 *text)
{
    s16 size[2];

#ifdef FFX_MSG_EARLY
    _TOGetMessageWH(-1, text, &size[0], &size[1], 0, 0);
#else
    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
#endif
    return (size[1] << 16) | size[0];
}

int TOGetMessageSizePackedFont2(int id, u8 *text)
{
    s16 size[2];

    _TOGetMessageWH(id, text, &size[0], &size[1], 0, 0);
    return (size[1] << 16) | size[0];
}

int TOGetEasyMesWHFontL(u8 *text, int *w, int *h)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    *w = size[0];
    *h = size[1];
    return 0;
}

/* Outlined glyphs need two more pixels between lines. */
static inline int msgLineGap(int fontMode)
{
    if (fontMode == TO_FONT_EDGE || fontMode == TO_FONT_ITALIC) {
        return 4;
    }
    return 2;
}

/* Start of a line of this width in the middle of the window */
static inline int msgCenterX(TOMsgWindow *window, int width)
{
    return (window->box.x1 - window->box.x0 - width) / 2;
}

static inline void msgFindWidestChoice(int id)
{
    int i;

    g_TOMsgSelects[id]->maxWidth = 0;
    for (i = 0; i < g_TOMsgSelects[id]->limit; i++) {
        if (g_TOMsgSelects[id]->entries[i].width > g_TOMsgSelects[id]->maxWidth) {
            g_TOMsgSelects[id]->maxWidth = g_TOMsgSelects[id]->entries[i].width;
        }
    }
}

s32 TOConvAlbhedWord(u8 *s, u8 *buf);
void TOSetMessageChoice(int id, int count, int x, int y, int width);

/* Earlier text scanners always receive a window index. */
#if defined(FFX_MSG_LEGACY) || defined(FFX_TARGET_JP_INTL)
#define MESSAGE_HAS_WINDOW(id) 1
#else
#define MESSAGE_HAS_WINDOW(id) ((id) >= 0)
#endif

u8 *_TOGetMessageWH(int id, u8 *text, s16 *outW, s16 *outH, int fontMode, int scanMode)
{
    u8 buf[0x10];
    u8 numBuf[0x20];
    s16 subW;
    s16 subH;
    int charW;
    int maxW = 0;
    int maxH = 0;
    int curW = 0;
    int lineGap;
    int flags = scanMode & 0xFF00;
    int running = 1;
    int curH;
#ifndef FFX_TARGET_JP
    int padFlag;
#endif

    scanMode &= 0xF; /* from here on where to stop, 0: at the end of the text, 1: of the page, 3: of the line */
#ifdef FFX_TARGET_JP
    lineGap = fontMode == TO_FONT_EDGE ? 4 : 2;
#else
    lineGap = msgLineGap(fontMode);
#endif
    curH = lineGap + 18;
#ifndef FFX_TARGET_JP
    padFlag = (fontMode == TO_FONT_ITALIC);
#endif
    do {
        switch (TOGetGroup(*text)) {
        case MESSAGE_GROUP_CHARACTER:
#ifdef FFX_MSG_EARLY
            if (flags & TO_MSG_AL_BHED) {
#else
            if (MESSAGE_HAS_WINDOW(id) && g_TOMsgWindows[id]->albhed == TO_MSG_AL_BHED) {
#endif
                TOConvAlbhedWord(text, buf);
                TOGetFontWidthInterMode(buf, fontMode, &charW);
            } else {
                TOGetFontWidthInterMode(text, fontMode, &charW);
            }
            curW += charW;
            break;
        case MESSAGE_GROUP_BREAK:
#ifndef FFX_TARGET_JP
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
            if (padFlag == 1) {
#else
            if (padFlag == 1 && curW > 0) {
#endif
                curW += 5;
            }
#endif
            if (curW > maxW) {
                maxW = curW;
            }
            curW = 0;
            switch (*text) {
            case MESSAGE_END:
                if (curH > maxH) {
                    maxH = curH;
                }
                running = 0;
                break;
            case MESSAGE_PAGE:
            case MESSAGE_PAGE_2:
                if (curH > maxH) {
                    maxH = curH;
                }
                curH = lineGap + 18;
                if (scanMode != MESSAGE_SCAN_TEXT) {
                    running = 0;
                }
                break;
            case MESSAGE_NEWLINE:
                curH += 18 + lineGap;
                if (scanMode == MESSAGE_SCAN_LINE) {
                    if (curH > maxH) {
                        maxH = curH;
                        running = 0;
                    }
                }
                break;
            }
            break;
        case MESSAGE_GROUP_CONTROL:
            if (*text == MESSAGE_POSITION) {
                if (MESSAGE_HAS_WINDOW(id) && text[1] == MESSAGE_POSITION_CENTER_FIRST && g_TOMsgWindows[id]->prefixWords == 0) {
                    g_TOMsgWindows[id]->centered = 1;
                }
                if ((s8)(text[1] - 0x40) >= 0) {
                    curW = (text[1] - 0x40) * 4;
                }
                if ((u8)(text[1] + 0x1F) < 0xF) {
                    curW += text[1] - 0xE0;
                }
            } else {
#ifndef FFX_TARGET_JP
                if (*text == MESSAGE_FONT) {
                    if (text[1] == MESSAGE_FONT_ITALIC && padFlag == 0) {
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
                        curW += 5;
#endif
                        padFlag = 1;
                    }
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
                    if (text[1] == MESSAGE_FONT_EDGE) {
#else
                    if (text[1] == MESSAGE_FONT_EDGE && padFlag == 1 && curW > 0) {
                        curW += 5;
#endif
                        padFlag = 0;
                    }
                }
#endif
                if (*text == MESSAGE_BUTTON) {
                    curW += TOGetButtonIconWidth(text[1]);
                }
                if (*text == MESSAGE_INPUT && MESSAGE_HAS_WINDOW(id)) {
                    if (text[1] >= MESSAGE_INPUT_ONE_DIGIT && text[1] < 0x60) {
                        TOIntToMes(g_TOMsgSelects[id]->value, numBuf, text[1] - MESSAGE_INPUT_ONE_DIGIT + 1, 1);
                        _TOGetMessageWH(id, numBuf, &subW, &subH, fontMode, 0);
                        g_TOMsgWindows[id]->hasInput = 1;
                        curW += subW;
                    }
                    if (!(flags & 0x100) && text[1] != MESSAGE_INPUT_END) {
                        g_TOMsgWindows[id]->hasInput = 1;
                    }
                }
            }
            break;
        case MESSAGE_GROUP_MACRO:
            curW += TOGetChangeMacroWidth(id, text, fontMode);
            break;
        }
        text = TOSkipCode(text);
    } while (running != 0);
    *outW = maxW;
    *outH = maxH - lineGap;
    return text;
}

#undef MESSAGE_HAS_WINDOW

void _TOScanSelecterWH(int id, u8 *text, int fontMode, int scanFlags)
{
    u8 numBuf[0x20];
    u8 buf[0x10];
    s16 subW;
    s16 subH;
    int charW;
    int maxH = 0;
    int lineGap;
#ifdef FFX_MSG_EARLY
    int flags = scanFlags & 0xFF00;
#endif
    int curW = 0;
    MessageInputEntry *entry = 0;
    int running = 1;
    int curH;

    scanFlags &= 0xF;
#ifdef FFX_TARGET_JP
    lineGap = fontMode == TO_FONT_EDGE ? 4 : 2;
#else
    lineGap = msgLineGap(fontMode);
#endif
    g_TOMsgSelects[id]->first = 0;
    g_TOMsgSelects[id]->limit = 0;
    curH = lineGap + 18;
    do {
        switch (TOGetGroup(*text)) {
        case MESSAGE_GROUP_CHARACTER:
#ifdef FFX_MSG_EARLY
            if (flags & TO_MSG_AL_BHED) {
#else
            if (g_TOMsgWindows[id]->albhed == TO_MSG_AL_BHED) {
#endif
                TOConvAlbhedWord(text, buf);
                TOGetFontWidthInterMode(buf, fontMode, &charW);
            } else {
                TOGetFontWidthInterMode(text, fontMode, &charW);
            }
            curW += charW;
            break;
        case MESSAGE_GROUP_BREAK:
            if (entry != 0) {
                entry->width = curW - (u16)entry->x;
                entry = 0;
            }
            curW = 0;
            if (g_TOMsgWindows[id]->centered == 1) {
                _TOGetMessageWH(id, text + 1, &subW, &subH, fontMode, 3);
                curW = msgCenterX(g_TOMsgWindows[id], subW);
            }
            switch (*text) {
            case MESSAGE_END:
                running = 0;
                break;
            case MESSAGE_PAGE:
            case MESSAGE_PAGE_2:
                curH = lineGap + 18;
                if (scanFlags != MESSAGE_SCAN_TEXT) {
                    running = 0;
                }
                break;
            case MESSAGE_NEWLINE:
                curH += 18 + lineGap;
                if (scanFlags == MESSAGE_SCAN_LINE) {
                    if (curH > maxH) {
                        maxH = curH;
                        running = 0;
                    }
                }
                break;
            }
            break;
        case MESSAGE_GROUP_CONTROL:
            if (*text == MESSAGE_POSITION) {
                _TOGetMessageWH(id, text + 2, &subW, &subH, fontMode, 3);
                if (text[1] == MESSAGE_POSITION_CENTER_FIRST) {
                    curW = msgCenterX(g_TOMsgWindows[id], subW);
                } else {
                    if (text[1] == MESSAGE_POSITION_CENTER) {
                        curW = msgCenterX(g_TOMsgWindows[id], subW);
                    }
                    if ((s8)(text[1] - 0x40) >= 0) {
                        curW = (text[1] - 0x40) * 4;
                    }
                    if ((u8)(text[1] + 0x1F) < 0xF) {
                        curW += text[1] - 0xE0;
                    }
                }
            } else {
                if (*text == MESSAGE_BUTTON) {
                    curW += TOGetButtonIconWidth(text[1]);
                }
                if (*text == MESSAGE_INPUT) {
                    if (text[1] >= MESSAGE_INPUT_ONE_DIGIT && text[1] < 0x60) {
                        TOIntToMes(g_TOMsgSelects[id]->value, numBuf, text[1] - MESSAGE_INPUT_ONE_DIGIT + 1, 1);
                        _TOGetMessageWH(id, numBuf, &subW, &subH, fontMode, 0);
                        TOSetMessageChoice(id, text[1] - MESSAGE_INPUT_ONE_DIGIT + 1, curW, curH, subW);
                        curW += subW;
                    } else {
                        if (entry != 0) {
                            entry->width = curW - (u16)entry->x;
                            entry = 0;
                        }
                        if (text[1] != MESSAGE_INPUT_END) {
                            g_TOMsgSelects[id]->limit++;
                            entry = &g_TOMsgSelects[id]->entries[text[1] - MESSAGE_INPUT_FIRST_CHOICE];
                            entry->flag = 1;
                            entry->width = 0;
                            entry->x = curW;
                            entry->y = curH;
                        }
                    }
                }
            }
            break;
        case MESSAGE_GROUP_MACRO:
            curW += TOGetChangeMacroWidth(id, text, fontMode);
            break;
        }
        text = TOSkipCode(text);
    } while (running != 0);
    msgFindWidestChoice(id);
}

void TOSetMacroCommandBaseType(int id, int index, int type)
{
    g_TOMacroCmds[id][index]->baseType = type;
}

void TOSetMacroCommandNumber(int id, int index, MenuMacroValue value)
{
    g_TOMacroCmds[id][index]->value = value;
}

void TOBtlSetMacroCommandType(int id, int index, int type)
{
    g_TOMacroCmds[id][index]->baseType = type;
    g_TOMacroCmds[id][index]->type = type;
}

void TOBtlSetMacroCommandValue(int id, int index, MenuMacroValue value)
{
    g_TOMacroCmds[id][index]->value = value;
}

void TOMenuSetMacroCommandType(int id, int index, int type)
{
    g_TOMacroCmds[id][index]->type = type;
}

void TOMenuSetMacroCommandValue(int id, int index, MenuMacroValue value)
{
    g_TOMacroCmds[id][index]->value = value;
}

sptr TOGetMacroCommandValue(int id, int index)
{
    return g_TOMacroCmds[id][index]->value;
}

#ifdef FFX_MSG_EARLY
int TODVDFileGetSize(int id);
void TOReadMessageFile(int id, void *buf, int unused);
extern char g_TOMesSrcFileName[];

/* Source lines recorded with the dictionary allocation in mes.c. */
#if defined(FFX_TARGET_JP)
#define MACRO_DIC_LINE 2218
#elif defined(FFX_TARGET_OPM)
#define MACRO_DIC_LINE 2245
#elif defined(FFX_TARGET_SEP28)
#define MACRO_DIC_LINE 2259
#else
#define MACRO_DIC_LINE 2243
#endif
#endif

int MacroDic_Load(void)
{
    int i;

#ifdef FFX_MSG_EARLY
    g_TOMacroDicFile = user_malloc(TODVDFileGetSize(TO_FILE_DICTIONARY), MEM_OWNER_TONI, g_TOMesSrcFileName, MACRO_DIC_LINE);
    if (!g_TOMacroDicFile) {
        NO_RESULT;
    }
    TOReadMessageFile(TO_FILE_DICTIONARY, g_TOMacroDicFile, 0);
#else
    g_TOMacroDicFile = TODVDFileReadAuto(TO_GROUP_DEFAULT, TO_FILE_DICTIONARY);
#endif
    g_TOMacroDic[0] = g_TOMacroDicFile;
    for (i = 0; i < 16; i++) {
        if (g_TOMacroDicFile->sections[i] > 0) {
            g_TOMacroDic[0]->sections[i] = DISC_ADDR(g_TOMacroDicFile) + g_TOMacroDicFile->sections[i];
        } else {
            g_TOMacroDic[0]->sections[i] = 0;
        }
    }
#ifndef FFX_MSG_EARLY
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_TARGET_USA)
    if (g_TOLangSwapFlag == 1) {
#elif defined(FFX_TARGET_OCT26)
    if (FFXGetLang() == 0) {
#else
    if (TOGetFFXLangSwapFlag() == 1) {
#endif
        g_TOMacroDicFile = TODVDFileReadAuto(TO_GROUP_ENGLISH, TO_FILE_DICTIONARY);
        g_TOMacroDic[1] = g_TOMacroDicFile;
        for (i = 0; i < 16; i++) {
            if (g_TOMacroDicFile->sections[i] > 0) {
                *(g_TOMacroDic[1]->sections + i) = DISC_ADDR(g_TOMacroDicFile) + g_TOMacroDicFile->sections[i];
            } else {
                *(g_TOMacroDic[1]->sections + i) = 0;
            }
        }
    }
#endif
    NO_RESULT;
}

#ifdef FFX_MSG_EARLY
void TOLoadChangeMacroTable(void)
{
    g_TOChangeMacroTablePtr = user_malloc(TODVDFileGetSize(TO_FILE_MACROS), MEM_OWNER_TONI, g_TOMesSrcFileName, MACRO_DIC_LINE + 45);
    if (g_TOChangeMacroTablePtr) {
        TOReadMessageFile(TO_FILE_MACROS, g_TOChangeMacroTablePtr, 0);
    }
}

void *TOGetSjisConvTable(void)
{
    return g_TOSjisConvTable;
}
#endif

extern u8 g_TOMacroFallbackText[];
extern u8 g_TOMacroTextBuf[];
char *TOFuncMacroCmdValue(MenuMacroArg *arg);

u8 *TOGetChangeMacroAddress(int id, u8 *code)
{
    u8 macroCode[16];
    u8 *textBase;
    u8 *ret HOST_ONLY(= 0); /* unset for unsupported dictionary commands */
    u8 *table;
    u16 offset;
    u8 index = code[1] - MACRO_FIRST_ARG;

#ifdef FFX_MSG_EARLY
    int command = code[0];

    /* DEBT(REG): without this, Sep28 swaps a3 (command) and t0 (index). */
    __asm__("" : "+r"(command));
    switch (command) {
#else
    switch (code[0]) {
#endif
    case MESSAGE_MACRO_COMMAND:
        if (code[1] < MACRO_FIRST_TABLE) {
            if (g_TOMacroCmds[id][index]->type == MACRO_UNSET) {
                return g_TOMacroFallbackText;
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_TEXT) {
                ret = (u8 *)g_TOMacroCmds[id][index]->value;
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_NUMBER) {
                ret = (u8 *)TOFuncMacroCmdValue(g_TOMacroCmds[id][index]);
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_GROUPED_NUMBER) {
                ret = (u8 *)TOFuncMacroCmdValue(g_TOMacroCmds[id][index]);
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_ITEM_NAME) {
                ret = TOStdGetItemName(g_TOMacroCmds[id][index]->value);
                break;
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_WEAPON_NAME) {
                ret = TOStdGetWeaponName(g_TOMacroCmds[id][index]->value);
                break;
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_COMMAND_NAME) {
                ret = TOGetComName(g_TOMacroCmds[id][index]->value);
                break;
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_ABILITY_NAME) {
                ret = TOGetAbilityName(g_TOMacroCmds[id][index]->value);
                break;
            }
            if (g_TOMacroCmds[id][index]->type == MACRO_FIELD_REWARD) {
                BattleRewards *rewards;
                s16 total;

                MsFieldItemGetMes(g_TOMacroCmds[id][index]->value);
                rewards = &btlgetdata_mes;
                total = 0;
                if (rewards->gil > 0) {
                    total++;
                }
                total += rewards->itemCount;
                total += rewards->hasKeyItem;
                total += rewards->equipmentCount;
                if (total != 1) {
                    return g_TOMacroFallbackText;
                }
                if (rewards->gil > 0) {
                    TOIntToMes(rewards->gil, g_TOMacroTextBuf, 0, 0);
                    ret = g_TOMacroTextBuf;
                    break;
                }
                if (rewards->itemCount > 0) {
                    ret = TOStdGetItemName(rewards->itemIds[0]);
                    break;
                }
                if (rewards->hasKeyItem > 0) {
                    ret = MsImportantName(rewards->keyItemId);
                    break;
                }
                if (rewards->equipmentCount > 0) {
                    ret = TOStdGetWeaponName(rewards->equipmentIds[0]);
                    break;
                }
            }
            if ((u8)g_TOMacroCmds[id][index]->type >= MESSAGE_MACRO_CHARACTER && (u8)g_TOMacroCmds[id][index]->type <= MESSAGE_MACRO_KEY_ITEM) {
                g_TOMacroCmds[id][index]->type += g_TOMacroCmds[id][index]->value / 0xD0;
                g_TOMacroCmds[id][index]->value %= 0xD0;
                macroCode[0] = g_TOMacroCmds[id][index]->type;
                macroCode[1] = g_TOMacroCmds[id][index]->value + 0x30;
                macroCode[2] = 0;
                ret = TOGetChangeMacroAddress(id, macroCode);
            }
            if ((u8)g_TOMacroCmds[id][index]->type >= MACRO_ONE_DIGIT && (u8)g_TOMacroCmds[id][index]->type <= MACRO_EIGHT_DIGITS) {
                TOIntToMes(g_TOMacroCmds[id][index]->value, g_TOMacroTextBuf, g_TOMacroCmds[id][index]->type - MACRO_ONE_DIGIT + 1, 0);
                ret = g_TOMacroTextBuf;
            }
        } else {
            table = g_TOChangeMacroTablePtr;
            offset = ((MacroTextOffsets *)table)[code[1] - MACRO_FIRST_TABLE][g_TOMsgWindows[id]->macroColumn];
            ret = table + offset;
        }
        break;
    case MESSAGE_MACRO_CHARACTER:
#ifdef FFX_MSG_EARLY
        ret = (u8 *)MsGetSaveChrName(index);
#else
        ret = TOGetSaveChrName(index);
#endif
        break;
#ifdef FFX_MSG_EARLY
    case MESSAGE_MACRO_ITEM_2:
    case 0x1E:
    case 0x1F:
#endif
    case 0x14:
    case 0x15:
    case 0x18:
        break;
    case MESSAGE_MACRO_ITEM:
#ifndef FFX_MSG_EARLY
    case MESSAGE_MACRO_ITEM_2:
#endif
    {
        BattleItemData *item = MsGetRomItem(index, &textBase);
        ret = (u8 *)(textBase + (u16)item->action.name.parts[0].offset);
        break;
    }
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
#ifndef FFX_MSG_EARLY
    case 0x1E:
    case 0x1F:
#endif
    case 0x20:
    case 0x21:
    case 0x22:
        /* Bias the base before indexing. Subtracting from the index instead
         * changes the PAL register saves and adds 16 bytes on Sep28. */
#ifdef FFX_MSG_EARLY
        table = DISC_PTR(u8, (g_TOMacroDic[0]->sections - MESSAGE_MACRO_CHARACTER)[command]);
#else
        table = DISC_PTR(u8, (g_TOMacroDic[MsGetSaveConfigEnglish()]->sections - MESSAGE_MACRO_CHARACTER)[code[0]]);
#endif
        offset = ((MacroTextOffsets *)table)[index][g_TOMsgWindows[id]->macroColumn];
        ret = table + offset;
        break;
    case MESSAGE_MACRO_KEY_ITEM:
        ret = MsImportantName(index);
        break;
    case MESSAGE_INPUT:
        if ((u8)(code[1] - MESSAGE_INPUT_ONE_DIGIT) < MESSAGE_INPUT_DIGITS) {
            g_TOMsgSelects[id]->value = TOIntToMes(g_TOMsgSelects[id]->value, g_TOMacroTextBuf, code[1] - MESSAGE_INPUT_ONE_DIGIT + 1, 1);
            ret = g_TOMacroTextBuf;
        } else {
            ret = 0;
        }
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

u16 *MacroDic_Section(int section, int lang)
{
#ifdef FFX_MSG_EARLY
    lang = 0;
#endif
    return DISC_PTR(u16, (g_TOMacroDic[lang]->sections - MESSAGE_MACRO_CHARACTER)[section]);
}

u16 *MacroDic_SaveDicSection(int lang)
{
#ifdef FFX_MSG_EARLY
    lang = 0;
#endif
    return DISC_PTR(u16, g_TOMacroDic[lang]->sections[11]);
}

int TOGetChangeMacroWordCount(int id, u8 *code)
{
    int count = 0;
    u8 *text = TOGetChangeMacroAddress(id, code);

    if (text == 0) {
        return 0;
    }
    while (*text != 0) {
        if (TOGetGroup(*text) == MESSAGE_GROUP_MACRO) {
            count += TOGetChangeMacroWordCount(id, text);
        }
        if (*text >= 0x26) {
            count++;
        }
        text = TOSkipCode(text);
    }
    return count;
}

int TOGetChangeMacroWidth(int id, u8 *code, int flags)
{
    int glyphWidth = 0;
    int width = 0;
    u8 *text = TOGetChangeMacroAddress(id, code);

    if (text == 0) {
        return 0;
    }
    while (*text != 0) {
        if (TOGetGroup(*text) == MESSAGE_GROUP_MACRO) {
            width += TOGetChangeMacroWidth(id, text, flags);
            text = TOSkipCode(text);
        } else if (*text == MESSAGE_POSITION && (u8)(text[1] - 0xE1) < 0xF) { /* 0xE1..0xEF */
            width += text[1] - 0xE0;
            text = TOSkipCode(text);
        } else {
            text = TOGetFontWidthInterMode(text, flags, &glyphWidth);
            width += glyphWidth;
        }
    }
    return width;
}

int TODrawChangeMacroLimit(int id, u8 *text, TextItem *item, int count, int limit)
{
    memset(&g_TOGlyphInfo, 0, sizeof(TOGlyphInfo));
    text = TOGetChangeMacroAddress(id, text);
    if (text == 0) {
        return 0;
    }
    while (*text != 0 && count < limit) {
        if (*text == MESSAGE_POSITION) {
            if (text[1] >= 0xE0 && text[1] < 0xF0) {
                item->box.x0 += text[1] - 0xE0;
            }
            text = TOSkipCode(text);
        } else if (TOGetGroup(*text) == MESSAGE_GROUP_MACRO) {
            count = TODrawChangeMacroLimit(id, text, item, count, limit);
            text = TOSkipCode(text);
        } else {
            TOGetFontInfo(text, &g_TOGlyphInfo);
            count++;
            TOMakePktFont1612(item, &g_TOGlyphInfo);
            text = TOSkipCode(text);
        }
    }
    return count;
}

void TODrawChangeMacro2(TOMsgWindow *window, u8 *text, TextItem *item)
{
    memset(&g_TOGlyphInfo, 0, sizeof(TOGlyphInfo));
    text = TOGetChangeMacroAddress(window->id, text);
    if (text == 0) {
        return;
    }
    while (*text != 0 && window->wordIndex < window->shownWords) {
        if (*text == MESSAGE_POSITION) {
            if (text[1] >= 0xE0 && text[1] < 0xF0) {
                item->box.x0 += text[1] - 0xE0;
            }
            text = TOSkipCode(text);
        } else if (TOGetGroup(*text) == MESSAGE_GROUP_MACRO) {
            TODrawChangeMacro2(window, text, item);
            text = TOSkipCode(text);
        } else {
            TOGetFontInfo(text, &g_TOGlyphInfo);
            TOMakePktFont1612(item, &g_TOGlyphInfo);
            text = TOSkipCode(text);
            window->wordIndex++;
            if (window->wait == 0 && window->speed == 0 && window->shownWords < window->pageWords) {
                window->shownWords++;
            }
        }
    }
}

void TODrawMovieChangeMacro2(TOMsgWindow *window, u8 *text, TextItem *item)
{
    memset(&g_TOGlyphInfo, 0, sizeof(TOGlyphInfo));
    text = TOGetChangeMacroAddress(window->id, text);
    if (text == 0) {
        return;
    }
    while (*text != 0 && window->wordIndex < window->shownWords) {
        if (*text == MESSAGE_POSITION) {
            if (text[1] >= 0xE0 && text[1] < 0xF0) {
                item->box.x0 += text[1] - 0xE0;
            }
            text = TOSkipCode(text);
        } else if (TOGetGroup(*text) == MESSAGE_GROUP_MACRO) {
            TODrawChangeMacro2(window, text, item);
            text = TOSkipCode(text);
        } else {
            TOGetFontInfo(text, &g_TOGlyphInfo);
            TOMakePktMovieFont1612(item, &g_TOGlyphInfo);
            text = TOSkipCode(text);
            window->wordIndex++;
            if (window->wait == 0 && window->speed == 0 && window->shownWords < window->pageWords) {
                window->shownWords++;
            }
        }
    }
}

char *TOFuncMacroCmdValue(MenuMacroArg *arg)
{
    char buf[0x20];
    char *in;
    char *out;
    int left;
    int i;

    sprintf(buf, g_TOMacroCmdValueFmt, (s32)arg->value);
    left = strlen(buf);
    in = buf;
    out = g_TONumberFmtBuf;
    for (i = 0; left > 0; i++, left--) {
        if (left % 3 == 0 && i > 0 && arg->type == MACRO_GROUPED_NUMBER) {
            *out++ = 0x46;
        }
        *out++ = *in++;
    }
    *out = 0;
    return g_TONumberFmtBuf;
}

int TOGetMessageInputCursor(int id)
{
    if (g_TOMsgWindows[id]->hasInput == 1) {
        MessageInput *input = g_TOMsgSelects[id];

        if (input->state > 0) {
            return input->cursor;
        }
    }
    return -1;
}

#ifndef FFX_PARTIAL_EE
/* TOGetChangeMacroAddress returns this terminated text when the macro
 * has no value. */
u8 g_TOMacroFallbackText[] PAL_DATA("macro_fallback") = { 0x3b, 0x3b, 0x3b, 0 };
#endif
