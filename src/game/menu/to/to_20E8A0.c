/* tu_236 0x20e8a0-0x20ec90: medium; ~TODapsInit (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"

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

void TODapsString(char *s)
{
    int length = strlen(s);

    if (length != 0 && g_TODapsBufPos + length < 0x7C0) {
        strcpy(g_TODapsBuf + g_TODapsBufPos, s);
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
    char *p;

    TOMkpSetEnvSubFont();
    if (Sg_GetDispMode() != 4) {
        TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    } else {
        TOMakePktScissor(0, 0, 0x27F, 0x19F);
    }
    p = g_TODapsBuf;
    while (*p != 0) {
        switch (*p) {
        case 8:
            p++;
            g_TODapsPosX = *p++ * 100;
            g_TODapsPosX += *p++;
            x = g_TODapsPosX;
            column = 0;
            g_TODapsPosY = *p++ * 100;
            g_TODapsPosY += *p++;
            y = g_TODapsPosY;
            break;
        case 9:
            column = (column + 4) / 4 * 4;
            x = g_TODapsPosX + column * 12;
            p++;
            break;
        case 10:
            x = g_TODapsPosX;
            y += 14;
            column = 0;
            p++;
            break;
        default:
            if ((u8)(*p - 0x20) < 0x5F) {
                if ((u8)(*p - 0x61) < 0x1A) {
                    ch = *p - 0x20;
                } else {
                    ch = *p;
                }
                TOMkpFontM_ASCII(&ch, x, y);
                x += 12;
            }
            column++;
            p++;
            break;
        }
    }
}

void TODapsDraw(void)
{
    TODapsInit();
}
