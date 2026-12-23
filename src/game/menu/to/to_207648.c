/* tu_228 0x207648-0x207f50: medium; ~TOValueToMesFontL (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"

extern char g_TOValueWidthFmtFmt[];
extern char g_TOValueToMesFmt[];

void TOValueToMesFontL(int val, void *out, int width)
{
    char fmt[16];
    char buf[32];
    u8 *dst = (u8 *)out;
    int i;

    if (width > 0) {
        func_002F0008(fmt, g_TOValueWidthFmtFmt, width);
        func_002F0008(buf, fmt, val);
    } else {
        func_002F0008(buf, g_TOValueToMesFmt, val);
    }
    for (i = 0; (u32)i < func_002F0840(buf); i++) {
        if (buf[i] >= '0' && buf[i] <= '9') {
            *dst++ = buf[i];
        } else if (buf[i] == ' ') {
            if (TOGetFFXLang() == 0) {
                if (MsGetSaveConfigEnglish() == 0) {
                    *dst = 0x5E;
                } else {
                    *dst = 0xFE;
                }
            } else {
                *dst = 0xFE;
            }
            dst++;
        }
    }
    *dst = 0;
}

extern s32 g_TOPowersOfTen[];

int TOIntToMes(int val, u8 *dst_arg, int width_arg, int mode_arg)
{
    int width = width_arg;
    u8 *dst = dst_arg;
    int mode = mode_arg;
    int len;
    char buf[16];
    int i;

    val = val < 0 ? 0 : val;

    if (mode == 0) {
        func_002F0008(buf, g_TOValueToMesFmt, val);
        len = func_002F0840(buf);
        if (len > width) {
            register int off __asm__("$3") = width << 2; /* DEBT(REG): pin to match ee-gcc allocation */
            register int div __asm__("$3") = *(s32 *)((u8 *)g_TOPowersOfTen + off); /* DEBT(REG): pin to match ee-gcc allocation */
            int rem;
            __asm__("" : "+r"(mode)); /* DEBT(ORDER): barrier to match ee-gcc scheduling */
            rem = val % div;
            val = rem;
            func_002F0008(buf, g_TOValueToMesFmt, val);
            len = func_002F0840(buf);
        }
        if (len < width) {
            register int c5d __asm__("$21") = 0x5D; /* DEBT(REG): pin to match ee-gcc allocation */
            register int cfe __asm__("$20") = 0xFE; /* DEBT(REG): pin to match ee-gcc allocation */
            len = width - len;
            do {
                if (TOGetFFXLang() == 0) {
                    if (MsGetSaveConfigEnglish() == 0) {
                        *dst = c5d;
                    } else {
                        *dst = cfe;
                    }
                } else {
                    *dst = cfe;
                }
                dst++;
                len--;
            } while (len != 0);
            len = width;
        }
        for (i = len - width; i < len; i++) {
            *dst++ = buf[i];
        }
    }
    if (mode == 1) {
        s32 *tp = &g_TOPowersOfTen[width];
        register int raw __asm__("$4") = *tp; /* DEBT(REG): pin to match ee-gcc allocation */
        register int max __asm__("$3") = raw - 1; /* DEBT(REG): pin to match ee-gcc allocation */
        val = val > max ? max : val < 0 ? 0 : val;
        func_002F0008(buf, g_TOValueToMesFmt, val);
        len = func_002F0840(buf);
        if (len < width) {
            len = width - len;
            do {
                *dst++ = '0';
                len--;
            } while (len != 0);
            len = width;
        }
        for (i = 0; i < len; i++) {
            *dst++ = buf[i];
        }
    }
    *dst = 0;
    return val;
}

void TOSetMessageChoice(int id, int count, int x, int y, int width)
{
    int i;
    D_00668740[id]->inputMode = MESSAGE_INPUT_NUMBER;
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

int TOGetMessageInputValue(int i)
{
    return g_TOMsgSelects[i]->value;
}

void TOFuncPadMessageNewPage(int id)
{
    if (g_TOMenuPadTrigger & 0x20) {
        TOSetNewPageMessage(id);
    }
}

void TOFuncPadMessageSelect(int id)
{
    int previous = g_TOMsgSelects[id]->cursor;
    if (D_003238D0.trigger & 0x40) {
        if (g_TOMsgSelects[id]->cursor != g_TOMsgSelects[id]->cancelCursor) {
            g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->cancelCursor;
            SndPlayClick(4);
        }
        return;
    }
    if (D_003238D0.trigger & 0x20) {
        g_TOMsgSelects[id]->choices[g_TOMsgSelects[id]->choiceCount++] = g_TOMsgSelects[id]->cursor;
        if (g_TOMsgSelects[id]->choiceCount == g_TOMsgSelects[id]->requiredChoices)
            g_TOMsgSelects[id]->state = 2;
        SndPlayClick(1);
        return;
    }
    {
        if (D_003238D0.repeat & 0x6000) g_TOMsgSelects[id]->cursor++;
        if (D_003238D0.repeat & 0x9000) g_TOMsgSelects[id]->cursor--;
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
    int val;
    int i;

    func_002EF0D0(digits, 0, 16);
    val = g_TOMsgSelects[id]->value;
    for (i = 7; i >= 0; i--) {
        digits[i] = val / g_TOPowersOfTen[i];
        val %= g_TOPowersOfTen[i];
    }
    if (D_003238D0.repeat & 0x2000) {
        g_TOMsgSelects[id]->cursor++;
        SndPlayClick(1);
    }
    if (D_003238D0.repeat & 0x8000) {
        g_TOMsgSelects[id]->cursor--;
        SndPlayClick(1);
    }
    if (D_003238D0.repeat & 0x1000) {
        int pos = g_TOMsgSelects[id]->cursor + 1;
        int idx = g_TOMsgSelects[id]->limit - pos;

        if (digits[idx] == 9) {
            g_TOMsgSelects[id]->value -= g_TOPowersOfTen[idx] * 9;
        } else {
            g_TOMsgSelects[id]->value += g_TOPowersOfTen[idx];
        }
        SndPlayClick(1);
    }
    if (D_003238D0.repeat & 0x4000) {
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
    if (D_003238D0.trigger & 0x40) {
        g_TOMsgSelects[id]->cursor = g_TOMsgSelects[id]->cancelCursor;
        g_TOMsgSelects[id]->value = g_TOMsgSelects[id]->initialValue;
        SndPlayClick(4);
    }
    if (D_003238D0.trigger & 0x20) {
        g_TOMsgSelects[id]->state = 2;
        SndPlayClick(1);
    }
}

int TOIsMessageStatus3Pressed(int a)
{
    a = TOGetMessageStatus(a);
    if (a == 3) {
        if (g_TOMenuPadTrigger & 0x20) {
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
