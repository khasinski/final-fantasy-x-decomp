/* tu_227 0x2021e8-0x207648: medium; ~TOGetFFXToAlbhedTblAdrs (config/tu_map.tsv) */
/* Text state handlers of the message windows: start, reveal character by character, wait for the page, close, clear,
 * draw and turn the page. There is a normal set, a no-wait set, and a set for texts whose first line is the speaker
 * name, drawn only if the save option for names is on; one more draw function serves the movie mode. The file also
 * classifies and skips control codes, and swaps letters of Al Bhed texts while their primer is not learned. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"
#include "ffx/message_text.h"
extern TOGlyphInfo g_TOGlyphInfo;

int TOGetChangeMacroWidth(int id, u8 *s, int flags);
int _TODrawMovieMessageWaitNamesp(TOMsgWindow *win);

void *TOGetFFXToAlbhedTblAdrs(void)
{
    return g_TOFFXToAlbhedTable;
}



s32 TOConvAlbhedWord(u8 *src, u8 *dst)
{
    s32 ret;

    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        if (*src >= 0xAF) {
            dst[0] = *src;
            dst[1] = 0;
            return 0;
        } else if (*src >= 0x5F && *src < 0xAF) {
            if ((g_TOAlbhedFlg >> g_TOFFXToAlbhedTable[*src - 0x5F].primer) & 1) {
                *dst++ = *src;
                ret = 2;
            } else {
                *dst++ = g_TOFFXToAlbhedTable[*src - 0x5F].letter;
                ret = 1;
            }
            *dst = 0;
        } else {
            if (*src < 0x30) {
                *dst++ = *src;
                src++;
            }
            *dst = *src;
            dst[1] = 0;
            ret = (g_TOAlbhedFlg == 0x3FFFFFF) ? 2 : 0;
        }
    } else {
        if ((*src >= 0x50 && *src < 0x6A) || (*src >= 0x70 && *src < 0x8A)) {
            if ((g_TOAlbhedFlg >> g_TOFFXToAlbhedTable[*src - 0x50].primer) & 1) {
                *dst++ = *src;
                ret = 2;
            } else {
                *dst++ = g_TOFFXToAlbhedTable[*src - 0x50].letter;
                ret = 1;
            }
            *dst = 0;
        } else {
            *dst = *src;
            dst[1] = 0;
            ret = (g_TOAlbhedFlg == 0x3FFFFFF) ? 2 : 0;
        }
    }
    return ret;
}

void TOSetAlbhedFlg(int primer)
{
    if (primer == -1) {
        g_TOAlbhedFlg = 0;
    } else if ((u32)primer < 0x1A) {
        g_SaveData.menu.alBhedFlags |= 1 << primer;
    } else if (primer == 0xFF) {
        g_TOAlbhedFlg = 0x3FFFFFF;
    }
}

s32 TOGetAlbhedFlg(void)
{
    return g_TOAlbhedFlg;
}

void *TOMesTextGetBuildDateString(void)
{
    return &g_TOMesTextBuildDateString;
}

int TOGetGroup(u8 code)
{
    switch (code) {
    case MESSAGE_END:
    case MESSAGE_PAGE:
    case MESSAGE_PAGE_2:
    case MESSAGE_NEWLINE:
        return MESSAGE_GROUP_BREAK;
    case MESSAGE_POSITION:
    case 8:
    case MESSAGE_WAIT:
    case MESSAGE_COLOR:
    case MESSAGE_BUTTON:
    case 13:
    case MESSAGE_FONT:
    case MESSAGE_INPUT:
        return MESSAGE_GROUP_CONTROL;
    case MESSAGE_MACRO_COMMAND:
    case MESSAGE_MACRO_CHARACTER:
    case 20:
    case 21:
    case MESSAGE_MACRO_ITEM:
    case MESSAGE_MACRO_ITEM_2:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case MESSAGE_MACRO_KEY_ITEM:
        return MESSAGE_GROUP_MACRO;
    default:
        return MESSAGE_GROUP_CHARACTER;
    }
}

u8 *TOSkipCode(u8 *text)
{
    switch (*text) {
    case MESSAGE_END:
        break;
    case MESSAGE_POSITION:
    case 8:
    case MESSAGE_WAIT:
    case MESSAGE_COLOR:
    case MESSAGE_BUTTON:
    case 13:
    case MESSAGE_FONT:
    case MESSAGE_INPUT:
    case MESSAGE_MACRO_COMMAND:
    case MESSAGE_MACRO_CHARACTER:
    case 20:
    case 21:
    case MESSAGE_MACRO_ITEM:
    case MESSAGE_MACRO_ITEM_2:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case MESSAGE_MACRO_KEY_ITEM:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
        text += 2;
        break;
    default:
        text += 1;
        break;
    }
    return text;
}

void TOScanDrawInfo(u8 *text, TOMsgWindow *win, TextItem *out)
{
    s16 size[2];

    switch (text[0]) {
    case MESSAGE_POSITION:
        if ((u8)(text[1] + 0x20) < 0x10) {
            out->box.x0 += text[1] - 0xE0;
        } else {
            _TOGetMessageWH(win->id, text + 2, &size[0], &size[1], win->fontMode, 0x103);
            if (text[1] == MESSAGE_POSITION_CENTER) {
                out->box.x0 = win->box.x0 + (win->box.x1 - win->box.x0 - size[0]) / 2;
            }
            if (text[1] == MESSAGE_POSITION_RIGHT) {
                out->box.x0 = win->box.x1 - size[0];
            }
            if ((s8)(text[1] - 0x40) >= 0) {
                out->box.x0 = win->box.x0 + (text[1] - 0x40) * 4;
            }
        }
        break;
    case 8:
    case MESSAGE_WAIT:
    case MESSAGE_COLOR:
        break;
    case MESSAGE_BUTTON:
        out->box.x0 += TOGetButtonIconWidth(text[1]);
        break;
    case 12:
    case 13:
    case MESSAGE_FONT:
    case 15:
    case MESSAGE_INPUT:
        break;
    }
}

void TOSetDrawInfo(u8 *text, TOMsgWindow *win, TextItem *out)
{
    s16 size[2];

    switch (text[0]) {
    case MESSAGE_POSITION:
        if ((u8)(text[1] + 0x20) < 0x10) {
            out->box.x0 += text[1] - 0xE0;
        } else {
            _TOGetMessageWH(win->id, text + 2, &size[0], &size[1], win->fontMode, 0x103);
            if (text[1] == MESSAGE_POSITION_CENTER_FIRST && win->prefixWords == 0) {
                TOAlignMessageCenter(win, win->cursor + 2, out);
            }
            if (text[1] == MESSAGE_POSITION_CENTER) {
                TOAlignMessageCenter(win, win->cursor + 2, out);
            }
            if (text[1] == MESSAGE_POSITION_RIGHT) {
                out->box.x0 = win->box.x1 - size[0];
            }
            if ((s8)(text[1] - 0x40) >= 0) {
                out->box.x0 = win->box.x0 + (text[1] - 0x40) * 4;
            }
        }
        break;
    case MESSAGE_WAIT:
        if (text[1] == 0x30) {
            win->speed = 0;
        }
        if (text[1] < 0xC0) {
            if (text[1] != 0x30) {
                win->speed = text[1] - 0x30;
            }
        }
        if (text[1] >= 0xC0) {
            win->wait = text[1] - 0xC0;
        }
        break;
    case MESSAGE_COLOR:
        messageSetColor(out, text);
        break;
    case MESSAGE_BUTTON:
        TOMkpButtonIcon(text[1], out->box.x0, out->box.y0);
        win->wordIndex++;
        if (win->speed == 0 && win->shownWords < win->pageWords) {
            win->shownWords++;
        }
        out->box.x0 += TOGetButtonIconWidth(text[1]);
        break;
    case MESSAGE_FONT:
        if ((u8)(text[1] - 0x30) < 4) {
            out->fontMode = text[1] - 0x30;
        }
        if (out->fontMode == 3 && text[1] == 0x41) {
            out->box.x0 += 5;
        }
        if (text[1] == 0x40) {
            out->fontMode = 3;
        }
        if (text[1] == 0x41) {
            out->fontMode = 1;
        }
        break;
    case 8:
    case 12:
    case 13:
    case 15:
    case MESSAGE_INPUT:
        break;
    }
}

void TOInitMessageCallBack(TOMsgWindow *win)
{
    win->fn[0] = g_TOMessageCallbackTable[win->type].fn[0];
    win->fn[1] = g_TOMessageCallbackTable[win->type].fn[1];
    win->fn[2] = g_TOMessageCallbackTable[win->type].fn[2];
    win->fn[3] = g_TOMessageCallbackTable[win->type].fn[3];
    win->fn[4] = g_TOMessageCallbackTable[win->type].fn[4];
    if (TOGetMessageWindowMode() == 1) {
        win->draw = _TODrawMovieMessageWaitNamesp;
    } else {
        win->draw = g_TOMessageCallbackTable[win->type].draw;
    }
    win->initText = g_TOMessageCallbackTable[win->type].initText;
    win->initWindow = g_TOMessageCallbackTable[win->type].initWindow;
}

int _TONopMessage(TOMsgWindow *win)
{
    return 0;
}

int _TOShiftUpMessageRestart(TOMsgWindow *win)
{
    win->box.y0 -= 12;
    win->state = 1;
    win->fn[5] = win->fn[1];
    return 0;
}

static inline void resetTextColor(TOMsgWindow *win)
{
    win->color.c[0] = 0x80;
    win->color.c[1] = 0x80;
    win->color.c[2] = 0x80;
    win->color.c[3] = 0x80;
}

int _TOInitMessageWaitNormal(TOMsgWindow *win)
{
    win->shownWords = 0;
    win->wait = 0;
    switch (TOGetFFXLang()) {
    case 0:
    case 1:
    case 16:
    case 17:
    case 18:
        win->speed = 30;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        win->speed = 25;
        break;
    }
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    win->fn[6] = _TOInitMessageWaitNormal;
    resetTextColor(win);
    win->status = 1;
    return 0;
}

static inline s32 clamp_0(s32 value, s32 max) {
    if (value > max) {
        return max;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}

s32 TOTextScrollStepLang(TOMsgWindow *win) {
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
    if (win->shownWords >= win->pageWords) {
        win->status = win->state = 2;
        if (*win->text == 0) {
            win->status = 3;
        }
        win->fn[5] = _TOWaitMessageWaitNormal;
        win->fn[7] = TOTextScrollStepLang;
    }
    TOTextScrollTick(win);
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
    return 0;
}

s32 _TOWaitMessageWaitNormal(TOMsgWindow *win)
{
    win->fn[8] = _TOWaitMessageWaitNormal;
    if (win->autoPage == 1) {
        TOSetNewPageMessage(win->id);
    }
    return 0;
}

s32 _TOCloseMessageWaitNormal(TOMsgWindow *win)
{
    win->state = 4;
    win->fn[9] = _TOCloseMessageWaitNormal;
    return 0;
}

int _TOClearMessageWaitNormal(TOMsgWindow *win)
{
    win->open = 0;
    win->state = 0;
    win->status = 0;
    return 0;
}

/* The next character counts; without a speed the text goes on by one more. */
static inline void showNextWord(TOMsgWindow *win)
{
    win->wordIndex++;
    if (win->wait == 0 && win->speed == 0 && win->shownWords < win->pageWords) {
        win->shownWords++;
    }
}

int _TODrawMessageWaitNormal(TOMsgWindow *win)
{
    TOGlyphInfo glyph;
    TextItem item;
    u8 albhed_buf[0x10];

    win->cursor = win->pageStart;
    item = win->pageItem;
    item.box = win->box;
    item.col = win->color;
    item.fontMode = win->fontMode;
    win->wordIndex = 0;
    while (win->wordIndex < win->shownWords) {
        switch (TOGetGroup(*win->cursor)) {
        case MESSAGE_GROUP_CHARACTER:
            showNextWord(win);
            if (win->albhed == 0x4000) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case 0:
                    item.clut = 0x60;
                    break;
                case 1:
                    item.clut = 0x60;
                    break;
                case 2:
                    item.clut = 0x56;
                    break;
                }
                TOGetFontInfo(albhed_buf, &glyph);
            } else {
                TOGetFontInfo(win->cursor, &glyph);
            }
            TOMakePktFont1612(&item, &glyph);
            break;
        case MESSAGE_GROUP_BREAK:
            item.box.x0 = win->box.x0;
            if (win->fontMode == 1 || win->fontMode == 3) {
                item.box.y0 += 0x16;
            } else {
                item.box.y0 += 0x14;
            }
            if (win->centered == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, &item);
            }
            break;
        case MESSAGE_GROUP_CONTROL:
            if (win->cursor[0] == MESSAGE_INPUT && (u8)(win->cursor[1] - 0x50) < 8) {
                TODrawChangeMacro2(win, win->cursor, &item);
            } else if (win->cursor[0] == MESSAGE_WAIT) {
                if (win->cursor[1] >= 0xC0) {
                    if (win->shownWords != win->drawnWords) {
                        if (win->wordIndex + 1 == win->shownWords) {
                            TOSetDrawInfo(win->cursor, win, &item);
                        }
                    }
                    win->wordIndex++;
                } else if (win->wordIndex >= win->drawnWords) {
                    TOSetDrawInfo(win->cursor, win, &item);
                }
            } else {
                TOSetDrawInfo(win->cursor, win, &item);
            }
            break;
        case MESSAGE_GROUP_MACRO:
            if (win->albhed == 0x4000) {
                item.clut = 0x56;
            }
            TODrawChangeMacro2(win, win->cursor, &item);
            break;
        }
        win->cursor = (u8 *)TOSkipCode(win->cursor);
    }
    win->drawnWords = win->shownWords;
    win->nextItem = item;
    return 0;
}

int TOFirstInitMessageNormal(TOMsgWindow *win)
{
    _TOGetMessageWH(win->id, win->messageStart, &win->w, &win->h, win->fontMode, 0x100);
    return 0;
}

static inline void nextPageStart(TOMsgWindow *win)
{
    if (win->text != 0) {
        win->pageStart = win->text + 1;
    }
    win->text = (u8 *)TOGetPageEndAddress(win->pageStart);
}

/* The same page of the two other texts of the window */
static inline void nextPrimaryAlternatePage(TOMsgWindow *win)
{
    if (win->primaryEnd != 0) {
        win->primaryPage = win->primaryEnd + 1;
    }
    win->primaryEnd = (u8 *)TOGetPageEndAddress(win->primaryPage);
    if (win->alternateEnd != 0) {
        win->alternatePage = win->alternateEnd + 1;
    }
    win->alternateEnd = (u8 *)TOGetPageEndAddress(win->alternatePage);
}

int _TOSetNewPageMessageNormal(TOMsgWindow *win)
{
    s16 x;
    s16 y;

    nextPageStart(win);
    nextPrimaryAlternatePage(win);
    win->shownWords = 0;
    win->drawnWords = 0;
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    if (win->speed == 0) {
        win->shownWords++;
    }
    _TOGetMessageWH(win->id, win->pageStart, &win->textW, &win->textH, win->fontMode, 1);
    if (TOGetMessageWindowMode() == 1) {
        x = win->x + (win->w - win->textW) / 2;
        y = 1;
    } else {
        x = win->x + (win->w - win->textW) / 2;
        y = win->y + (win->h - win->textH) / 2;
    }
    TOSetRectDirect(&win->box.x0, x, y, win->textW, win->textH);
    if (win->hasInput == 1) {
        _TOScanSelecterWH(win->id, win->pageStart, win->fontMode, 1);
    }
    win->state = 1;
    win->status = 1;
    win->fn[5] = win->fn[7];
    win->pageItem = win->nextItem;
    return 0;
}

s32 _TOInitMessageNoWaitNormal(TOMsgWindow *win)
{
    win->shownWords = 0;
    if (TOGetFFXVideoMode()) {
        win->speed = 0x19;
    } else {
        win->speed = 0x1E;
    }
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    win->fn[6] = _TOInitMessageNoWaitNormal;
    return 0;
}

int _TOOpenMessageNoWaitNormal(TOMsgWindow *win)
{
    win->state = 2;
    win->shownWords = win->pageWords;
    win->fn[5] = _TONopMessage;
    win->fn[7] = TOTextScrollStepLang;
    return 0;
}

s32 _TOWaitMessageNoWaitNormal(TOMsgWindow *win)
{
    win->status = 2;
    if (*win->text == 0) {
        win->status = 3;
    }
    win->fn[8] = _TOWaitMessageNoWaitNormal;
    return 0;
}

s32 _TOCloseMessageNoWaitNormal(TOMsgWindow *win)
{
    win->state = 4;
    win->fn[9] = _TOCloseMessageNoWaitNormal;
    return 0;
}

s32 _TOClearMessageNoWaitNormal(TOMsgWindow *win)
{
    win->open = 0;
    win->state = 0;
    return 0;
}

int _TODrawMessageNoWaitNormal(void)
{
    return 0;
}

int _TOFirstInitMessageNamesp(TOMsgWindow *win)
{
    s16 w = 0;
    s16 h = 0;
    u8 *text;
    s16 prefixWidth;

    win->w = 0;
    win->h = 0;
    win->textW = 0;
    win->textH = 0;
    text = win->messageStart;
    while (*text != 0) {
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 3);
        if (win->creditName == 1) {
            if (w > 0) {
                w += TOGetChangeMacroWidth(0, g_TONameSeparatorMacro, win->fontMode);
            }
            prefixWidth = w;
            h = 0;
        } else {
            h = 0;
            prefixWidth = 0;
        }
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 1);
        if (win->w < prefixWidth + w) {
            win->w = prefixWidth + w;
        }
        if (win->h < h) {
            win->h = h;
        }
    }
    return 0;
}

int _TOInitMessageWaitNamesp(TOMsgWindow *win)
{
    win->shownWords = 0;
    win->revealTime = 0;
    win->wait = 0;
    if (TOGetFFXVideoMode() != 0) {
        win->speed = 0x19;
    } else {
        win->speed = 0x1E;
    }
    win->fn[6] = _TOInitMessageWaitNormal;
    resetTextColor(win);
    win->status = 1;
    return 0;
}

s32 TOTextScrollStep(TOMsgWindow *win)
{
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
    if (win->shownWords >= win->pageWords && win->wait == 0) {
        win->status = win->state = 2;
        if (*win->text == 0) {
            win->status = 3;
        }
        win->fn[5] = _TOWaitMessageWaitNormal;
        win->fn[7] = TOTextScrollStep;
    }
    TOTextScrollTick(win);
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
    return 0;
}

extern TextItem g_TOTextItem;

int _TODrawMessageWaitNamesp(TOMsgWindow *win)
{
    /* DEBT(PADDING): the original frame has 64 unused bytes here, the size of the two locals of _TODrawMessageWaitNormal */
    TOGlyphInfo unusedGlyph;
    TextItem unusedItem;
    u8 albhed_buf[0x10];
    int line = 0;
    s16 start_x;
    u8 *macro;
    TextItem *it = &g_TOTextItem;
    TOGlyphInfo *glyph = &g_TOGlyphInfo;

    win->cursor = win->pageStart;
    g_TOTextItem = win->pageItem;
    it->box = win->box;
    g_TOTextItem.col = win->color;
    it->fontMode = win->fontMode;
    win->wordIndex = 0;
    start_x = win->box.x0;
    while (win->wordIndex < win->shownWords) {
        switch (TOGetGroup(*win->cursor)) {
        case MESSAGE_GROUP_CHARACTER:
            showNextWord(win);
            if (line == 0) {
                if (win->creditName != 1) {
                    break;
                }
                if (win->albhed == 0x4000) {
                    it->clut = 0;
                }
                TOGetFontInfo(win->cursor, glyph);
            } else if (win->albhed == 0x4000) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case 0:
                    it->clut = 0x60;
                    break;
                case 1:
                    it->clut = 0x60;
                    break;
                case 2:
                    it->clut = 0x56;
                    break;
                }
                TOGetFontInfo(albhed_buf, glyph);
            } else {
                TOGetFontInfo(win->cursor, glyph);
            }
            TOMakePktFont1612(it, glyph);
            break;
        case MESSAGE_GROUP_BREAK:
            if (line == 0) {
                if (win->creditName == 1 && win->prefixWords > 0) {
                    macro = g_TONameSeparatorMacro;
                    TODrawChangeMacro2(win, macro, it);
                }
                start_x = it->box.x0;
            } else {
                it->box.x0 = start_x;
                if (win->fontMode == 1) {
                    it->box.y0 += 0x16;
                } else {
                    it->box.y0 += 0x14;
                }
            }
            line++;
            if (win->centered == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, it);
            }
            break;
        case MESSAGE_GROUP_CONTROL:
            if (win->cursor[0] == MESSAGE_WAIT) {
                if (win->cursor[1] >= 0xC0) {
                    if (win->wordIndex >= win->drawnWords) {
                        TOSetDrawInfo(win->cursor, win, it);
                        win->shownWords = ++win->wordIndex;
                    } else {
                        win->wordIndex++;
                    }
                } else if (win->wordIndex >= win->drawnWords) {
                    TOSetDrawInfo(win->cursor, win, it);
                }
            } else {
                TOSetDrawInfo(win->cursor, win, it);
            }
            break;
        case MESSAGE_GROUP_MACRO:
            if (line == 0 && win->creditName == 0) {
                win->wordIndex += TOGetChangeMacroWordCount(win->id, win->cursor);
            } else {
                if (win->albhed == 0x4000 && line > 0) {
                    it->clut = 0x56;
                }
                macro = win->cursor;
                TODrawChangeMacro2(win, macro, it);
            }
            break;
        }
        win->cursor = (u8 *)TOSkipCode(win->cursor);
    }
    win->drawnWords = win->shownWords;
    win->nextItem = *it;
    return 0;
}

s32 _TOCloseMessageWaitNamesp(TOMsgWindow *win)
{
    win->fn[9] = _TOCloseMessageWaitNormal;
    win->color.c[3] -= 0x10;
    win->state = 4;
    return 0;
}

int _TODrawMovieMessageWaitNamesp(TOMsgWindow *win)
{
    TOGlyphInfo glyph_buf;
    TextItem item;
    /* DEBT(PADDING): the original frame has 64 unused bytes here, as in _TODrawMessageWaitNamesp */
    TOGlyphInfo unusedGlyph;
    TextItem unusedItem;
    u8 albhed_buf[0x10];
    int line = 0;
    s16 start_x;
    TextItem *it = &item;
    TOGlyphInfo *glyph = &glyph_buf;

    win->cursor = win->pageStart;
    item = win->pageItem;
    item.box = win->box;
    item.col = win->color;
    it->fontMode = win->fontMode;
    win->wordIndex = 0;
    start_x = win->box.x0;
    while (win->wordIndex < win->shownWords) {
        switch (TOGetGroup(*win->cursor)) {
        case MESSAGE_GROUP_CHARACTER:
            showNextWord(win);
            if (line == 0) {
                if (win->creditName != 1) {
                    break;
                }
                if (win->albhed == 0x4000) {
                    it->clut = 0;
                }
                TOGetFontInfo(win->cursor, glyph);
            } else if (win->albhed == 0x4000) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case 0:
                    it->clut = 0x60;
                    break;
                case 1:
                    it->clut = 0x60;
                    break;
                case 2:
                    it->clut = 0x56;
                    break;
                }
                TOGetFontInfo(albhed_buf, glyph);
            } else {
                TOGetFontInfo(win->cursor, glyph);
            }
            TOMakePktMovieFont1612(it, glyph);
            break;
        case MESSAGE_GROUP_BREAK:
            if (line == 0) {
                if (win->creditName == 1 && win->prefixWords > 0) {
                    TODrawChangeMacro2(win, g_TONameSeparatorMacro, it);
                }
                start_x = it->box.x0;
            } else {
                it->box.x0 = start_x;
                if (win->fontMode == 1 || win->fontMode == 3) {
                    it->box.y0 += 0x16;
                } else {
                    it->box.y0 += 0x16;
                }
            }
            line++;
            if (win->centered == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, it);
            }
            break;
        case MESSAGE_GROUP_CONTROL:
            if (win->cursor[0] == MESSAGE_WAIT) {
                if (win->cursor[1] >= 0xC0) {
                    if (win->wordIndex >= win->drawnWords) {
                        TOSetDrawInfo(win->cursor, win, it);
                        win->shownWords = ++win->wordIndex;
                    } else {
                        win->wordIndex++;
                    }
                } else if (win->wordIndex >= win->drawnWords) {
                    TOSetDrawInfo(win->cursor, win, it);
                }
            } else {
                TOSetDrawInfo(win->cursor, win, it);
            }
            break;
        case MESSAGE_GROUP_MACRO:
            if (line == 0 && win->creditName == 0) {
                win->wordIndex += TOGetChangeMacroWordCount(win->id, win->cursor);
            } else {
                if (win->albhed == 0x4000 && line > 0) {
                    it->clut = 0x56;
                }
                TODrawMovieChangeMacro2(win, win->cursor, it);
            }
            break;
        }
        win->cursor = (u8 *)TOSkipCode(win->cursor);
    }
    win->drawnWords = win->shownWords;
    win->nextItem = *it;
    return 0;
}

int _TOSetNewPageMessageNamesp(TOMsgWindow *win)
{
    s16 w = 0;
    s16 h = 0;
    u8 *text;
    s16 x;
    s16 y;

    nextPageStart(win);
    text = win->pageStart;
    nextPrimaryAlternatePage(win);
    win->prefixWords = TOGetWordCountLimit(win->id, text, 3);
    win->totalWords = win->prefixWords;
    if (win->prefixWords > 0) {
        win->totalWords += TOGetWordCountLimit(win->id, g_TONameSeparatorMacro, 0);
    }
    if (win->creditName == 1) {
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 3);
        if (w > 0) {
            w += TOGetChangeMacroWidth(win->id, g_TONameSeparatorMacro, win->fontMode);
        }
        win->prefixWidth = w;
        _TOGetMessageWH(win->id, text, &win->textW, &win->textH, win->fontMode, win->albhed | 1);
        win->textW += w;
        win->shownWords = win->totalWords;
    } else {
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 3);
        _TOGetMessageWH(win->id, text, &win->textW, &win->textH, win->fontMode, win->albhed | 1);
        win->shownWords = win->totalWords;
    }
    if (win->speed == 0) {
        win->shownWords++;
    }
    win->drawnWords = 0;
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    if (win->creditName == 1) {
        if (win->prefixWords > 0) {
            win->pageWords += TOGetWordCount(0, TOGetChangeMacroAddress(0, g_TONameSeparatorMacro));
        }
    }
    if (win->prefixWords > 0) {
        s16 count = win->prefixWords;
        if (win->creditName == 1) {
            count = win->totalWords;
        }
        if (win->pageWords == count) {
            win->hidden = 1;
        }
    }
    x = win->x + (win->w - win->textW) / 2;
    y = win->y + (win->h - win->textH) / 2;
    TOSetRectDirect(&win->box.x0, x, y, win->textW, win->textH);
    if (win->totalWords > 0) {
        win->centered = 0;
    }
    if (win->hasInput == 1 && win->inputMode > 0) {
        _TOScanSelecterWH(win->id, win->pageStart, win->fontMode, 1);
    }
    win->state = 1;
    win->status = 1;
    win->fn[5] = win->fn[7];
    win->pageItem = win->nextItem;
    return 0;
}

void TOAlignMessageCenter(TOMsgWindow *win, u8 *text, TextItem *out)
{
    s16 size[2];

    _TOGetMessageWH(win->id, text, &size[0], &size[1], win->fontMode, 0x103);
    out->box.x0 = win->box.x0 + (win->box.x1 - win->box.x0 - size[0]) / 2;
}

void TOAlignMessageLeft(TOMsgWindow *win, int unused, TextItem *out)
{
    out->box.x0 = win->box.x0;
}

void TOAlignMessageRight(TOMsgWindow *win, u8 *text, TextItem *out)
{
    s16 size[2];

    _TOGetMessageWH(win->id, text, &size[0], &size[1], win->fontMode, 3);
    out->box.x0 = win->box.x1 - size[0];
}
