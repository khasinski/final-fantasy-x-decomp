/* tu_236 0x20e8a0-0x20ec90: medium; ~TODapsInit (config/tu_map.tsv) */
/* Text buffer for debug output on the screen. The battle debug status, the shop debug page and the language reload
 * write positions, strings and formatted text into it. The September build draws the buffer before clearing it.
 * Other builds only clear it. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_screens.h"

void TODapsInit(void)
{
    memset(g_TODapsBuf, 0, 0x800);
    g_TODapsBufPos = 0;
    g_TODapsPosX = 10;
    g_TODapsPosY = 10;
}

void TODapsSetPos(int x, int y)
{
    if (g_TODapsBufPos < 0x7C0) {
        g_TODapsBuf[g_TODapsBufPos++] = 8; /* control code: locate */
        g_TODapsBuf[g_TODapsBufPos++] = x / 100;
        g_TODapsBuf[g_TODapsBufPos++] = x % 100;
        g_TODapsBuf[g_TODapsBufPos++] = y / 100;
        g_TODapsBuf[g_TODapsBufPos++] = y % 100;
    }
}

void TODapsString(char *text)
{
    int length = strlen(text);

    if (length != 0 && g_TODapsBufPos + length < 0x7C0) {
        strcpy(g_TODapsBuf + g_TODapsBufPos, text);
        g_TODapsBufPos += length;
    }
}

void TODapsInteger(int value)
{
    char buf[0x20];

    sprintf(buf, g_TODapsIntegerFmt, value);
    TODapsString(buf);
}

void TODapsPrintf(char *fmt, ...)
{
    char buf[256];
    va_list ap;

    R4_VA_START(ap, fmt);
    vsprintf(buf, fmt, ap);
    TODapsString(buf);
}

void TODapsMakePkt(void)
{
    char ch;
    int x = g_TODapsPosX;
    int y = g_TODapsPosY;
    s16 column = 0;
    char *text;

    TOMkpSetEnvSubFont();
    if (Sg_GetDispMode() != 4) {
        TOMakePktScissor(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    } else {
        TOMakePktScissor(0, 0, 0x27F, 0x19F);
    }
    text = g_TODapsBuf;
    while (*text != 0) {
        switch (*text) {
        case 8:
            text++;
            g_TODapsPosX = *text++ * 100;
            g_TODapsPosX += *text++;
            x = g_TODapsPosX;
            column = 0;
            g_TODapsPosY = *text++ * 100;
            g_TODapsPosY += *text++;
            y = g_TODapsPosY;
            break;
        case 9:
            column = (column + 4) / 4 * 4;
            x = g_TODapsPosX + column * 12;
            text++;
            break;
        case 10:
            x = g_TODapsPosX;
            y += 14;
            column = 0;
            text++;
            break;
        default:
            if ((u8)(*text - 0x20) < 0x5F) {
                if ((u8)(*text - 0x61) < 0x1A) {
                    ch = *text - 0x20;
                } else {
                    ch = *text;
                }
                TOMkpFontM_ASCII(&ch, x, y);
                x += 12;
            }
            column++;
            text++;
            break;
        }
    }
}

#ifdef FFX_TARGET_SEP28
void *TOGetFreeBuffAdrs(void);
#endif

void TODapsDraw(void)
{
#ifdef FFX_TARGET_SEP28
    if (g_TODapsBufPos == 0) {
        return;
    }
    TOSetAddPkt();
    TOSetPktBuffAdrs((sptr)TOGetFreeBuffAdrs(), 0x4000, 0x1800);
    TOOpenPktbuff();
    TODapsMakePkt();
    TOClosePktbuff();
    TODrawKick();
    TOInitAddPkt();
#endif
    TODapsInit();
}
