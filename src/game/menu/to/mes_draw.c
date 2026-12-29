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

enum {
    PRIMER_COUNT = 26, ALL_PRIMERS = (1 << PRIMER_COUNT) - 1
};
enum { LETTER_UNCHANGED = 0, LETTER_SUBSTITUTED = 1, LETTER_LEARNED = 2 };
enum { CLUT_ALBHED = 0x60, CLUT_TRANSLATED = 0x56 };

int TOGetChangeMacroWidth(int id, u8 *s, int flags);
int _TODrawMovieMessageWaitNamesp(TOMsgWindow *win);

#ifdef FFX_MSG_EARLY
extern char g_TOAlbhedSrcFileName[];
int TODVDFileGetSize(int id);
void TOReadMessageFile(int id, void *buf, int unused);

void TOLoadAlbhedTable(void)
{
#ifdef FFX_TARGET_JP
    enum { allocLine = 132 };
#else
    enum { allocLine = 43 };
#endif
    AlbhedTbl *table = user_malloc(TODVDFileGetSize(TO_FILE_AL_BHED), MEM_OWNER_TONI, g_TOAlbhedSrcFileName, allocLine);
    if (table) {
        TOReadMessageFile(TO_FILE_AL_BHED, table, 0);
        g_TOFFXToAlbhedTable = table;
    }
}
#else
void *TOGetFFXToAlbhedTblAdrs(void)
{
    return g_TOFFXToAlbhedTable;
}
#endif

/* A learned letter keeps its spelling and takes the translated palette.
 * With all primers, punctuation can take that palette too. */
s32 TOConvAlbhedWord(u8 *src, u8 *dst)
{
    s32 ret;

    if (TO_USE_JAPANESE_FONT()) {
        if (*src >= 0xAF) {
            dst[0] = *src;
            dst[1] = 0;
            return LETTER_UNCHANGED;
        } else if (*src >= 0x5F && *src < 0xAF) {
            if ((g_TOAlbhedFlg >> g_TOFFXToAlbhedTable[*src - 0x5F].primer) & 1) {
                *dst++ = *src;
                ret = LETTER_LEARNED;
            } else {
                *dst++ = g_TOFFXToAlbhedTable[*src - 0x5F].letter;
                ret = LETTER_SUBSTITUTED;
            }
            *dst = 0;
        } else {
            if (*src < 0x30) {
                *dst++ = *src;
                src++;
            }
            *dst = *src;
            dst[1] = 0;
            ret = (g_TOAlbhedFlg == ALL_PRIMERS) ? LETTER_LEARNED : LETTER_UNCHANGED;
        }
    } else {
        if ((*src >= 0x50 && *src < 0x6A) || (*src >= 0x70 && *src < 0x8A)) {
            if ((g_TOAlbhedFlg >> g_TOFFXToAlbhedTable[*src - 0x50].primer) & 1) {
                *dst++ = *src;
                ret = LETTER_LEARNED;
            } else {
                *dst++ = g_TOFFXToAlbhedTable[*src - 0x50].letter;
                ret = LETTER_SUBSTITUTED;
            }
            *dst = 0;
        } else {
            *dst = *src;
            dst[1] = 0;
            ret = (g_TOAlbhedFlg == ALL_PRIMERS) ? LETTER_LEARNED : LETTER_UNCHANGED;
        }
    }
    return ret;
}

void TOSetAlbhedFlg(int primer)
{
    if (primer == -1) {
        g_TOAlbhedFlg = 0;
    } else if ((u32)primer < PRIMER_COUNT) {
        g_SaveData.menu.alBhedFlags |= 1 << primer;
    } else if (primer == 0xFF) {
        g_TOAlbhedFlg = ALL_PRIMERS;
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

/* E0 is a relative position only in the later message format. */
#ifdef FFX_MSG_LEGACY
#define MESSAGE_POSITION_MIN 0xE1
#else
#define MESSAGE_POSITION_MIN 0xE0
#endif

void TOScanDrawInfo(u8 *text, TOMsgWindow *win, TextItem *out)
{
    s16 size[2];

    switch (text[0]) {
    case MESSAGE_POSITION:
        if ((u8)(text[1] - MESSAGE_POSITION_MIN) < 0xF0 - MESSAGE_POSITION_MIN) {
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
        if ((u8)(text[1] - MESSAGE_POSITION_MIN) < 0xF0 - MESSAGE_POSITION_MIN) {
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
#ifdef FFX_TARGET_JP
        {
            /* DEBT(REG): without v1 JP tests a0 and loses the decrement in the branch delay slot. */
            register int color EE_ONLY(__asm__("$3")) = text[1] & 0xF;

            if (color != 0) {
                out->clut = (out->clut & 0xF0) | (color - 1);
            }
            if ((text[1] & 0xF0) >= 0x40) {
                out->clut = (out->clut & 0xF) | ((text[1] & 0xF0) - 0x40);
            }
        }
#else
        messageSetColor(out, text);
#endif
        break;
    case MESSAGE_BUTTON:
        TOMkpButtonIcon(text[1], out->box.x0, out->box.y0);
        win->wordIndex++;
        if (win->speed == 0 && win->shownWords < win->pageWords) {
            win->shownWords++;
        }
        out->box.x0 += TOGetButtonIconWidth(text[1]);
        break;
#ifndef FFX_TARGET_JP
    case MESSAGE_FONT:
        if ((u8)(text[1] - 0x30) < 4) {
            out->fontMode = text[1] - 0x30;
        }
        if (out->fontMode == TO_FONT_ITALIC && text[1] == MESSAGE_FONT_EDGE) {
            out->box.x0 += 5;
        }
        if (text[1] == MESSAGE_FONT_ITALIC) {
            out->fontMode = TO_FONT_ITALIC;
        }
        if (text[1] == MESSAGE_FONT_EDGE) {
            out->fontMode = TO_FONT_EDGE;
        }
        break;
#endif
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
    win->fn[TO_MSG_IDLE] = g_TOMessageCallbackTable[win->type].fn[TO_MSG_IDLE];
    win->fn[TO_MSG_OPENING] = g_TOMessageCallbackTable[win->type].fn[TO_MSG_OPENING];
    win->fn[TO_MSG_OPEN] = g_TOMessageCallbackTable[win->type].fn[TO_MSG_OPEN];
    win->fn[TO_MSG_CLOSING] = g_TOMessageCallbackTable[win->type].fn[TO_MSG_CLOSING];
    win->fn[TO_MSG_CLEAR] = g_TOMessageCallbackTable[win->type].fn[TO_MSG_CLEAR];
#ifdef FFX_MSG_EARLY
    win->draw = g_TOMessageCallbackTable[win->type].draw;
#endif
    if (TOGetMessageWindowMode() == TO_MSG_MOVIE) {
        win->draw = _TODrawMovieMessageWaitNamesp;
#ifndef FFX_MSG_EARLY
    } else {
        win->draw = g_TOMessageCallbackTable[win->type].draw;
#endif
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
    win->state = TO_MSG_OPENING;
    win->fn[TO_MSG_ACTIVE_FN] = win->fn[TO_MSG_OPENING];
    return 0;
}

static inline void resetTextColor(TOMsgWindow *win)
{
#ifdef FFX_MSG_EARLY
    win->drawColor.c[0] = 0x80;
    win->drawColor.c[1] = 0x80;
    win->drawColor.c[2] = 0x80;
    win->drawColor.c[3] = 0x80;
#else
    win->color.c[0] = 0x80;
    win->color.c[1] = 0x80;
    win->color.c[2] = 0x80;
    win->color.c[3] = 0x80;
#endif
}

static inline void initMessageSpeed(TOMsgWindow *win)
{
#ifdef FFX_MSG_LEGACY
    win->speed = 30;
#else
#ifdef FFX_TARGET_JP_INTL
    switch (FFXGetLang()) {
#else
    switch (TOGetFFXLang()) {
#endif
    case 0:
    case 1:
#ifndef FFX_TARGET_JP_INTL
    case 16:
    case 17:
    case 18:
#endif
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
#endif
}

int _TOInitMessageWaitNormal(TOMsgWindow *win)
{
    win->shownWords = 0;
    win->wait = 0;
    initMessageSpeed(win);
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    win->fn[TO_MSG_LAST_INIT] = _TOInitMessageWaitNormal;
    resetTextColor(win);
    win->status = TO_MSG_REVEALING;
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
        win->state = TO_MSG_OPEN;
        win->status = TO_MSG_WAITING;
        if (*win->text == 0) {
            win->status = TO_MSG_DONE;
        }
        win->fn[TO_MSG_ACTIVE_FN] = _TOWaitMessageWaitNormal;
        win->fn[TO_MSG_LAST_SCROLL] = TOTextScrollStepLang;
    }
    TOTextScrollTick(win);
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
    return 0;
}

s32 _TOWaitMessageWaitNormal(TOMsgWindow *win)
{
    win->fn[TO_MSG_LAST_WAIT] = _TOWaitMessageWaitNormal;
#ifndef FFX_MSG_LEGACY
    if (win->autoPage == 1) {
        TOSetNewPageMessage(win->id);
    }
#endif
    return 0;
}

s32 _TOCloseMessageWaitNormal(TOMsgWindow *win)
{
    win->state = TO_MSG_CLEAR;
    win->fn[TO_MSG_LAST_CLOSE] = _TOCloseMessageWaitNormal;
    return 0;
}

int _TOClearMessageWaitNormal(TOMsgWindow *win)
{
    win->open = 0;
    win->state = TO_MSG_IDLE;
    win->status = TO_MSG_INACTIVE;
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
#ifdef FFX_MSG_EARLY
    item.col = win->drawColor;
#else
    item.col = win->color;
#endif
    item.fontMode = win->fontMode;
    win->wordIndex = 0;
    while (win->wordIndex < win->shownWords) {
        switch (TOGetGroup(*win->cursor)) {
        case MESSAGE_GROUP_CHARACTER:
            showNextWord(win);
            if (win->albhed == TO_MSG_AL_BHED) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                /* Combining these two cases shortens the original switch. */
                case LETTER_UNCHANGED:
                    item.clut = CLUT_ALBHED;
                    break;
                case LETTER_SUBSTITUTED:
                    item.clut = CLUT_ALBHED;
                    break;
                case LETTER_LEARNED:
                    item.clut = CLUT_TRANSLATED;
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
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
            if (win->fontMode == TO_FONT_EDGE) {
#else
            if (win->fontMode == TO_FONT_EDGE || win->fontMode == TO_FONT_ITALIC) {
#endif
                item.box.y0 += 0x16;
            } else {
                item.box.y0 += 0x14;
            }
            if (win->centered == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, &item);
            }
            break;
        case MESSAGE_GROUP_CONTROL:
            if (win->cursor[0] == MESSAGE_INPUT && (u8)(win->cursor[1] - MESSAGE_INPUT_ONE_DIGIT) < MESSAGE_INPUT_DIGITS) {
                TODrawChangeMacro2(win, win->cursor, &item);
#ifdef FFX_MSG_LEGACY
            } else if (win->wordIndex >= win->drawnWords || win->cursor[0] != MESSAGE_WAIT) {
                TOSetDrawInfo(win->cursor, win, &item);
#else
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
#endif
            }
            break;
        case MESSAGE_GROUP_MACRO:
            if (win->albhed == TO_MSG_AL_BHED) {
                item.clut = CLUT_TRANSLATED;
            }
            TODrawChangeMacro2(win, win->cursor, &item);
            break;
        }
        win->cursor = TOSkipCode(win->cursor);
    }
    win->drawnWords = win->shownWords;
    win->nextItem = item;
    return 0;
}

int TOFirstInitMessageNormal(TOMsgWindow *win)
{
#ifdef FFX_MSG_LEGACY
    _TOGetMessageWH(win->id, win->pageStart, &win->w, &win->h, win->fontMode, 0x100);
#ifdef FFX_MSG_EARLY
    win->textW = win->w;
    win->textH = win->h;
#endif
#else
    _TOGetMessageWH(win->id, win->messageStart, &win->w, &win->h, win->fontMode, 0x100);
#endif
    return 0;
}

static inline void nextPageStart(TOMsgWindow *win)
{
    if (win->text != 0) {
        win->pageStart = win->text + 1;
    }
    win->text = TOGetPageEndAddress(win->pageStart);
}

#ifndef FFX_MSG_EARLY
/* The same page of the two other texts of the window */
static inline void nextPrimaryAlternatePage(TOMsgWindow *win)
{
    if (win->primaryEnd != 0) {
        win->primaryPage = win->primaryEnd + 1;
    }
    win->primaryEnd = TOGetPageEndAddress(win->primaryPage);
    if (win->alternateEnd != 0) {
        win->alternatePage = win->alternateEnd + 1;
    }
    win->alternateEnd = TOGetPageEndAddress(win->alternatePage);
}
#endif

int _TOSetNewPageMessageNormal(TOMsgWindow *win)
{
    s16 x;
    s16 y;

    nextPageStart(win);
#ifndef FFX_MSG_LEGACY
    nextPrimaryAlternatePage(win);
#endif
    win->shownWords = 0;
    win->drawnWords = 0;
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    if (win->speed == 0) {
        win->shownWords++;
    }
#ifdef FFX_MSG_US
    nextPrimaryAlternatePage(win);
#endif
    _TOGetMessageWH(win->id, win->pageStart, &win->textW, &win->textH, win->fontMode, 1);
    if (TOGetMessageWindowMode() == TO_MSG_MOVIE) {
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
    win->state = TO_MSG_OPENING;
    win->status = TO_MSG_REVEALING;
    win->fn[TO_MSG_ACTIVE_FN] = win->fn[TO_MSG_LAST_SCROLL];
    win->pageItem = win->nextItem;
    return 0;
}

s32 _TOInitMessageNoWaitNormal(TOMsgWindow *win)
{
    win->shownWords = 0;
#if defined(FFX_MSG_LEGACY) || defined(FFX_TARGET_JP_INTL)
    initMessageSpeed(win);
#else
    if (TOGetFFXVideoMode()) {
        win->speed = 25;
    } else {
        win->speed = 30;
    }
#endif
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    win->fn[TO_MSG_LAST_INIT] = _TOInitMessageNoWaitNormal;
    return 0;
}

int _TOOpenMessageNoWaitNormal(TOMsgWindow *win)
{
    win->state = TO_MSG_OPEN;
    win->shownWords = win->pageWords;
    win->fn[TO_MSG_ACTIVE_FN] = _TONopMessage;
    win->fn[TO_MSG_LAST_SCROLL] = TOTextScrollStepLang;
    return 0;
}

s32 _TOWaitMessageNoWaitNormal(TOMsgWindow *win)
{
    win->status = TO_MSG_WAITING;
    if (*win->text == 0) {
        win->status = TO_MSG_DONE;
    }
    win->fn[TO_MSG_LAST_WAIT] = _TOWaitMessageNoWaitNormal;
    return 0;
}

s32 _TOCloseMessageNoWaitNormal(TOMsgWindow *win)
{
    win->state = TO_MSG_CLEAR;
    win->fn[TO_MSG_LAST_CLOSE] = _TOCloseMessageNoWaitNormal;
    return 0;
}

s32 _TOClearMessageNoWaitNormal(TOMsgWindow *win)
{
    win->open = 0;
    win->state = TO_MSG_IDLE;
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

#ifdef FFX_MSG_EARLY
    text = win->pageStart;
#endif
    win->w = 0;
    win->h = 0;
    win->textW = 0;
    win->textH = 0;
#ifdef FFX_MSG_US
    text = win->pageStart;
#elif !defined(FFX_MSG_EARLY)
    text = win->messageStart;
#endif
    while (*text != 0) {
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 3);
        if (win->creditName == 1) {
            if (w > 0) {
                w += TOGetChangeMacroWidth(0, g_TONameSeparatorMacro, win->fontMode);
            }
            prefixWidth = w;
#ifndef FFX_MSG_LEGACY
            h = 0;
#endif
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
#if defined(FFX_MSG_LEGACY) || defined(FFX_TARGET_JP_INTL)
    initMessageSpeed(win);
#else
    if (TOGetFFXVideoMode() != 0) {
        win->speed = 25;
    } else {
        win->speed = 30;
    }
#endif
#ifdef FFX_MSG_EARLY
    win->draw44 = 0;
    win->revealStart = win->pageStart;
#endif
    win->fn[TO_MSG_LAST_INIT] = _TOInitMessageWaitNormal;
    resetTextColor(win);
    win->status = TO_MSG_REVEALING;
    return 0;
}

s32 TOTextScrollStep(TOMsgWindow *win)
{
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
#ifdef FFX_MSG_LEGACY
    if (win->shownWords >= win->pageWords) {
#else
    if (win->shownWords >= win->pageWords && win->wait == 0) {
#endif
        win->state = TO_MSG_OPEN;
        win->status = TO_MSG_WAITING;
        if (*win->text == 0) {
            win->status = TO_MSG_DONE;
        }
        win->fn[TO_MSG_ACTIVE_FN] = _TOWaitMessageWaitNormal;
#ifdef FFX_MSG_LEGACY
        win->fn[TO_MSG_LAST_SCROLL] = TOTextScrollStepLang;
#else
        win->fn[TO_MSG_LAST_SCROLL] = TOTextScrollStep;
#endif
    }
    TOTextScrollTick(win);
    win->shownWords = clamp_0(win->shownWords, win->pageWords);
    return 0;
}

int _TODrawMessageWaitNamesp(TOMsgWindow *win)
{
    /* DEBT(PADDING): the original frame has 64 unused bytes here, the size of the two locals of _TODrawMessageWaitNormal */
    u32 unusedGlyph[8];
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
#ifdef FFX_MSG_EARLY
    g_TOTextItem.col = win->drawColor;
#else
    g_TOTextItem.col = win->color;
#endif
    it->fontMode = win->fontMode;
#ifdef FFX_MSG_EARLY
    start_x = win->box.x0;
    win->draw44 = 0;
    win->wordIndex = 0;
#else
    win->wordIndex = 0;
    start_x = win->box.x0;
#endif
    while (win->wordIndex < win->shownWords) {
        switch (TOGetGroup(*win->cursor)) {
        case MESSAGE_GROUP_CHARACTER:
            showNextWord(win);
            if (line == 0) {
                if (win->creditName != 1) {
                    break;
                }
                if (win->albhed == TO_MSG_AL_BHED) {
                    it->clut = 0;
                }
                TOGetFontInfo(win->cursor, glyph);
            } else if (win->albhed == TO_MSG_AL_BHED) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case LETTER_UNCHANGED:
                    it->clut = CLUT_ALBHED;
                    break;
                case LETTER_SUBSTITUTED:
                    it->clut = CLUT_ALBHED;
                    break;
                case LETTER_LEARNED:
                    it->clut = CLUT_TRANSLATED;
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
#ifdef FFX_MSG_LEGACY
                    TODrawChangeMacro2(win, g_TONameSeparatorMacro, it);
#else
                    macro = g_TONameSeparatorMacro;
                    TODrawChangeMacro2(win, macro, it);
#endif
                }
                start_x = it->box.x0;
            } else {
                it->box.x0 = start_x;
                if (win->fontMode == TO_FONT_EDGE) {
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
#ifdef FFX_MSG_LEGACY
            if (win->wordIndex >= win->drawnWords || win->cursor[0] != MESSAGE_WAIT) {
                TOSetDrawInfo(win->cursor, win, it);
#else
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
#endif
            }
            break;
        case MESSAGE_GROUP_MACRO:
            if (line == 0 && win->creditName == 0) {
                win->wordIndex += TOGetChangeMacroWordCount(win->id, win->cursor);
            } else {
                if (win->albhed == TO_MSG_AL_BHED && line > 0) {
                    it->clut = CLUT_TRANSLATED;
                }
                macro = win->cursor;
                TODrawChangeMacro2(win, macro, it);
            }
            break;
        }
        win->cursor = TOSkipCode(win->cursor);
    }
    win->drawnWords = win->shownWords;
    win->nextItem = *it;
    return 0;
}

s32 _TOCloseMessageWaitNamesp(TOMsgWindow *win)
{
    win->fn[TO_MSG_LAST_CLOSE] = _TOCloseMessageWaitNormal;
#ifdef FFX_MSG_EARLY
    win->drawColor.c[3] -= 0x10;
#else
    win->color.c[3] -= 0x10;
#endif
    win->state = TO_MSG_CLEAR;
    return 0;
}

int _TODrawMovieMessageWaitNamesp(TOMsgWindow *win)
{
    TOGlyphInfo glyph_buf;
    TextItem item;
    /* DEBT(PADDING): the original frame has 64 unused bytes here, as in _TODrawMessageWaitNamesp */
    u32 unusedGlyph[8];
    TextItem unusedItem;
    u8 albhed_buf[0x10];
    int line = 0;
    s16 start_x;
    TextItem *it = &item;
    TOGlyphInfo *glyph = &glyph_buf;

    win->cursor = win->pageStart;
    item = win->pageItem;
    item.box = win->box;
#ifdef FFX_MSG_EARLY
    item.col = win->drawColor;
#else
    item.col = win->color;
#endif
    it->fontMode = win->fontMode;
#ifdef FFX_MSG_EARLY
    start_x = win->box.x0;
    win->draw44 = 0;
    win->wordIndex = 0;
#else
    win->wordIndex = 0;
    start_x = win->box.x0;
#endif
    while (win->wordIndex < win->shownWords) {
        switch (TOGetGroup(*win->cursor)) {
        case MESSAGE_GROUP_CHARACTER:
            showNextWord(win);
            if (line == 0) {
                if (win->creditName != 1) {
                    break;
                }
                if (win->albhed == TO_MSG_AL_BHED) {
                    it->clut = 0;
                }
                TOGetFontInfo(win->cursor, glyph);
            } else if (win->albhed == TO_MSG_AL_BHED) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case LETTER_UNCHANGED:
                    it->clut = CLUT_ALBHED;
                    break;
                case LETTER_SUBSTITUTED:
                    it->clut = CLUT_ALBHED;
                    break;
                case LETTER_LEARNED:
                    it->clut = CLUT_TRANSLATED;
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
#ifdef FFX_MSG_LEGACY
                    TODrawMovieChangeMacro2(win, g_TONameSeparatorMacro, it);
#else
                    TODrawChangeMacro2(win, g_TONameSeparatorMacro, it);
#endif
                }
                start_x = it->box.x0;
            } else {
                it->box.x0 = start_x;
                /* Both paths advance 22 pixels. Folding them drops three
                 * instructions from the PAL movie loop. */
#if defined(FFX_MSG_EARLY) && !defined(FFX_TARGET_SEP28)
                if (win->fontMode == TO_FONT_EDGE) {
#else
                if (win->fontMode == TO_FONT_EDGE || win->fontMode == TO_FONT_ITALIC) {
#endif
                    it->box.y0 += 22;
                } else {
                    it->box.y0 += 22;
                }
            }
            line++;
            if (win->centered == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, it);
            }
            break;
        case MESSAGE_GROUP_CONTROL:
#ifdef FFX_MSG_LEGACY
            if (win->wordIndex >= win->drawnWords || win->cursor[0] != MESSAGE_WAIT) {
                TOSetDrawInfo(win->cursor, win, it);
#else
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
#endif
            }
            break;
        case MESSAGE_GROUP_MACRO:
            if (line == 0 && win->creditName == 0) {
                win->wordIndex += TOGetChangeMacroWordCount(win->id, win->cursor);
            } else {
                if (win->albhed == TO_MSG_AL_BHED && line > 0) {
                    it->clut = CLUT_TRANSLATED;
                }
                TODrawMovieChangeMacro2(win, win->cursor, it);
            }
            break;
        }
        win->cursor = TOSkipCode(win->cursor);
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
#ifndef FFX_MSG_LEGACY
    nextPrimaryAlternatePage(win);
#endif
    win->prefixWords = TOGetWordCountLimit(win->id, text, 3);
#ifdef FFX_MSG_LEGACY
    if (win->prefixWords > 0) {
        win->prefixWords += TOGetWordCountLimit(win->id, g_TONameSeparatorMacro, 0);
    }
#else
    win->totalWords = win->prefixWords;
    if (win->prefixWords > 0) {
        win->totalWords += TOGetWordCountLimit(win->id, g_TONameSeparatorMacro, 0);
    }
#endif
    if (win->creditName == 1) {
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 3);
        if (w > 0) {
            w += TOGetChangeMacroWidth(win->id, g_TONameSeparatorMacro, win->fontMode);
        }
        win->prefixWidth = w;
        _TOGetMessageWH(win->id, text, &win->textW, &win->textH, win->fontMode, win->albhed | 1);
        win->textW += w;
#ifdef FFX_MSG_LEGACY
        win->shownWords = win->prefixWords;
#else
        win->shownWords = win->totalWords;
#endif
    } else {
        text = _TOGetMessageWH(win->id, text, &w, &h, win->fontMode, win->albhed | 3);
        _TOGetMessageWH(win->id, text, &win->textW, &win->textH, win->fontMode, win->albhed | 1);
#ifdef FFX_MSG_LEGACY
        win->shownWords = win->prefixWords;
#else
        win->shownWords = win->totalWords;
#endif
    }
#ifdef FFX_MSG_EARLY
    win->drawnWords = 0;
#endif
    if (win->speed == 0) {
        win->shownWords++;
    }
#ifndef FFX_MSG_EARLY
    win->drawnWords = 0;
#endif
    win->pageWords = TOGetWordCount(win->id, win->pageStart);
    if (win->creditName == 1) {
#ifdef FFX_MSG_LEGACY
        if (win->prefixWidth > 0) {
#else
        if (win->prefixWords > 0) {
#endif
            win->pageWords += TOGetWordCount(0, TOGetChangeMacroAddress(0, g_TONameSeparatorMacro));
        }
    }
#ifndef FFX_MSG_LEGACY
    if (win->prefixWords > 0) {
        s16 count = win->prefixWords;
        if (win->creditName == 1) {
            count = win->totalWords;
        }
        if (win->pageWords == count) {
            win->hidden = 1;
        }
    }
#endif
    x = win->x + (win->w - win->textW) / 2;
    y = win->y + (win->h - win->textH) / 2;
    TOSetRectDirect(&win->box.x0, x, y, win->textW, win->textH);
#ifdef FFX_MSG_LEGACY
    if (win->prefixWords > 0) {
#else
    if (win->totalWords > 0) {
#endif
        win->centered = 0;
    }
    if (win->hasInput == 1 && win->inputMode > 0) {
        _TOScanSelecterWH(win->id, win->pageStart, win->fontMode, 1);
    }
    win->state = TO_MSG_OPENING;
    win->status = TO_MSG_REVEALING;
    win->fn[TO_MSG_ACTIVE_FN] = win->fn[TO_MSG_LAST_SCROLL];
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

#ifndef FFX_PARTIAL_EE
/* Two message modes use the plain window and two include the speaker name. */
const V4MenuDef g_TOMessageCallbackTable[4] PAL_DATA("messages") = {
    {
        { _TOInitMessageWaitNormal, 0, TOTextScrollStepLang, _TOCloseMessageWaitNormal, _TOClearMessageWaitNormal },
        _TODrawMessageWaitNormal, TOFirstInitMessageNormal, _TOSetNewPageMessageNormal
    },
    {
        { _TOInitMessageWaitNormal, 0, TOTextScrollStepLang, _TOCloseMessageWaitNormal, _TOClearMessageWaitNormal },
        _TODrawMessageWaitNormal, TOFirstInitMessageNormal, _TOSetNewPageMessageNormal
    },
    {
        { _TOInitMessageWaitNamesp, 0, TOTextScrollStep, _TOCloseMessageWaitNamesp, _TOClearMessageWaitNormal },
        _TODrawMessageWaitNamesp, _TOFirstInitMessageNamesp, _TOSetNewPageMessageNamesp
    },
    {
        { _TOInitMessageWaitNamesp, 0, TOTextScrollStep, _TOCloseMessageWaitNamesp, _TOClearMessageWaitNormal },
        _TODrawMessageWaitNamesp, _TOFirstInitMessageNamesp, _TOSetNewPageMessageNamesp
    }
};
#endif
