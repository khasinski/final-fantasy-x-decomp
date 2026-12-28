/* tu_228 0x207648-0x207f50: medium; ~TOValueToMesFontL (config/tu_map.tsv) */
/* Input side of the message windows, and numbers as message text. Three pad handlers, installed by meswin_main.c, turn
 * the page, move the choice cursor and confirm it, or edit a number digit by digit; the last two write into the input
 * record of the window. Two converters turn a number into message characters, padded with blanks or zeros. Small
 * queries report the entered value and the decided choice of window 7. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/op_pad.h"

extern char g_TOValueWidthFmtFmt[];
extern char g_TOValueToMesFmt[];

void TOValueToMesFontL(int value, void *out, int width)
{
    char fmt[16];
    char buf[32];
    u8 *dst = (u8 *)out;
    int i;

    if (width > 0) {
        sprintf(fmt, g_TOValueWidthFmtFmt, width);
        sprintf(buf, fmt, value);
    } else {
        sprintf(buf, g_TOValueToMesFmt, value);
    }
    for (i = 0; (u32)i < strlen(buf); i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            *dst++ = buf[i];
        } else if (buf[i] == ' ') {
#ifdef FFX_MSG_EARLY
            if (TO_USE_JAPANESE_FONT()) {
                *dst = 0x5E;
#else
            if (TOGetFFXLang() == 0) {
                if (MsGetSaveConfigEnglish() == 0) {
                    *dst = 0x5E;
                } else {
                    *dst = 0xFE;
                }
#endif
            } else {
                *dst = 0xFE;
            }
            dst++;
        }
    }
    *dst = 0;
}

extern s32 g_TOPowersOfTen[];

int TOIntToMes(int value, u8 *dst, int width, int mode)
{
    int max;
    int len;
    char buf[16];
    int i;

    value = value < 0 ? 0 : value;

    if (mode == 0) {
        sprintf(buf, g_TOValueToMesFmt, value);
        len = strlen(buf);
        if (len > width) {
            max = g_TOPowersOfTen[width];
            value %= max;
            sprintf(buf, g_TOValueToMesFmt, value);
            len = strlen(buf);
        }
        for (; len < width; len++) {
            if (TO_USE_JAPANESE_FONT()) {
                *dst = 0x5D;
            } else {
                *dst = 0xFE;
            }
            dst++;
        }
        for (i = len - width; i < len; i++) {
            *dst++ = buf[i];
        }
    }
    if (mode == 1) {
        max = g_TOPowersOfTen[width] - 1;
        value = value > max ? max : value < 0 ? 0 : value;
        sprintf(buf, g_TOValueToMesFmt, value);
        len = strlen(buf);
        for (; len < width; len++) {
            *dst++ = '0';
        }
        for (i = 0; i < len; i++) {
            *dst++ = buf[i];
        }
    }
    *dst = 0;
    return value;
}

void TOSetMessageChoice(int id, int count, int x, int y, int width)
{
    int i;
    g_TOMsgWindows[id]->inputMode = MESSAGE_INPUT_NUMBER;
    g_TOMsgSelects[id]->state = 0;
    g_TOMsgSelects[id]->first = 0;
    g_TOMsgSelects[id]->limit = count;
    g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->cursor > count - 1 ? count - 1 : g_TOMsgSelects[id]->cursor < 0 ? 0 : g_TOMsgSelects[id]->cursor;
    g_TOMsgSelects[id]->cancelCursor = g_TOMsgSelects[id]->cancelCursor > count - 1 ? count - 1 : g_TOMsgSelects[id]->cancelCursor < 0 ? 0 : g_TOMsgSelects[id]->cancelCursor;
    width /= count;
    for (i = 0; i < count; i++) {
        g_TOMsgSelects[id]->entries[i].flag = 1;
        g_TOMsgSelects[id]->entries[i].width = width;
        g_TOMsgSelects[id]->entries[i].x = x;
        g_TOMsgSelects[id]->entries[i].y = y;
        x += width;
    }
}

int TOGetMessageInputValue(int id)
{
    return g_TOMsgSelects[id]->value;
}

void TOFuncPadMessageNewPage(int id)
{
    if (g_TOMenuPadTrigger & OP_PAD_CIRCLE) {
        TOSetNewPageMessage(id);
    }
}

void TOFuncPadMessageSelect(int id)
{
    int previous = g_TOMsgSelects[id]->cursor;
    if (toPad.trigger & OP_PAD_CROSS) {
        if (g_TOMsgSelects[id]->cursor != g_TOMsgSelects[id]->cancelCursor) {
            g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->cancelCursor;
            SndPlayClick(4);
        }
        return;
    }
    if (toPad.trigger & OP_PAD_CIRCLE) {
        g_TOMsgSelects[id]->choices[g_TOMsgSelects[id]->choiceCount++] = g_TOMsgSelects[id]->cursor;
        if (g_TOMsgSelects[id]->choiceCount == g_TOMsgSelects[id]->requiredChoices)
            g_TOMsgSelects[id]->state = 2;
        SndPlayClick(1);
        return;
    }
    {
        if (toPad.repeat & (OP_PAD_RIGHT | OP_PAD_DOWN)) g_TOMsgSelects[id]->cursor++;
        if (toPad.repeat & (OP_PAD_UP | OP_PAD_LEFT)) g_TOMsgSelects[id]->cursor--;
        if (g_TOMsgSelects[id]->cursor >= g_TOMsgSelects[id]->limit)
            g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->first;
        if (g_TOMsgSelects[id]->cursor < g_TOMsgSelects[id]->first)
            g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->limit - 1;
        if (g_TOMsgSelects[id]->cursor != previous) SndPlayClick(1);
    }
}

void TOFuncPadMessageInputValue(int id)
{
    s8 digits[16];
    int value;
    int i;

    memset(digits, 0, 16);
    value = g_TOMsgSelects[id]->value;
    for (i = 7; i >= 0; i--) {
        digits[i] = value / g_TOPowersOfTen[i];
        value %= g_TOPowersOfTen[i];
    }
    if (toPad.repeat & OP_PAD_RIGHT) {
        g_TOMsgSelects[id]->cursor++;
        SndPlayClick(1);
    }
    if (toPad.repeat & OP_PAD_LEFT) {
        g_TOMsgSelects[id]->cursor--;
        SndPlayClick(1);
    }
    if (toPad.repeat & OP_PAD_UP) {
        int pos = g_TOMsgSelects[id]->cursor + 1;
        int idx = g_TOMsgSelects[id]->limit - pos;

        if (digits[idx] == 9) {
            g_TOMsgSelects[id]->value -= g_TOPowersOfTen[idx] * 9;
        } else {
            g_TOMsgSelects[id]->value += g_TOPowersOfTen[idx];
        }
        SndPlayClick(1);
    }
    if (toPad.repeat & OP_PAD_DOWN) {
        int pos = g_TOMsgSelects[id]->cursor + 1;
        int idx = g_TOMsgSelects[id]->limit - pos;

        if (digits[idx] == 0) {
            g_TOMsgSelects[id]->value += g_TOPowersOfTen[idx] * 9;
        } else {
            g_TOMsgSelects[id]->value -= g_TOPowersOfTen[idx];
        }
        SndPlayClick(1);
    }
    g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->cursor > g_TOMsgSelects[id]->limit - 1
        ? (s8)(g_TOMsgSelects[id]->cursor - (g_TOMsgSelects[id]->limit - g_TOMsgSelects[id]->first))
        : (g_TOMsgSelects[id]->cursor < g_TOMsgSelects[id]->first
            ? (s8)(g_TOMsgSelects[id]->cursor + (g_TOMsgSelects[id]->limit - g_TOMsgSelects[id]->first))
            : g_TOMsgSelects[id]->cursor);
    if (toPad.trigger & OP_PAD_CROSS) {
        g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->cancelCursor;
        g_TOMsgSelects[id]->value = g_TOMsgSelects[id]->initialValue;
        SndPlayClick(4);
    }
    if (toPad.trigger & OP_PAD_CIRCLE) {
        g_TOMsgSelects[id]->state = 2;
        SndPlayClick(1);
    }
}

int TOIsMessageStatus3Pressed(int id)
{
    if (TOGetMessageStatus(id) == 3) {
        if (g_TOMenuPadTrigger & OP_PAD_CIRCLE) {
            return 1;
        }
    }
    return 0;
}

int TOGetMessage7DecidedCursor(void)
{
    if (TOGetTableKind(7) == 2) {
        return g_TOMsgSelectBufA7Cursor;
    }
    return -1;
}

#ifndef FFX_PARTIAL_EE
/* TOFuncPadMessageInputValue edits one decimal place at a time.
 * TOIntToMes also uses these weights to limit the number to its width. */
s32 g_TOPowersOfTen[] PAL_DATA("decimal_weights") = {
    1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000
};
#endif
