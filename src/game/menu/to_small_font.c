/* tu_235 0x20e248-0x20e8a0: low; unk_20E248 (config/tu_map.tsv) */
/* Text helpers of the menu code. The main group belongs to the small 8 pixel high font: it converts ASCII text and
 * numbers to the codes of this font, finds the texture rectangle of a character and draws or measures a string;
 * to_text_packet.c draws its small-font strings with it. The others give the width of texts with fixed 12 or 10 pixel
 * characters. A queue of numbers is drawn and emptied each time the message windows are drawn. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

void TOAsciiToFontCodes(s8 *text, u8 *out)
{
    while (*text != 0) {
        if (*text >= 0x20 && *text < 0x7B) {
            int index = *text - 0x20;

            if (U3_CHARMAP[index][0] == 0) {
                *out++ = U3_CHARMAP[index][1];
            } else {
                out[0] = U3_CHARMAP[index][0];
                out[1] = U3_CHARMAP[index][1];
                out += 2;
            }
        }
        text++;
    }
    *out = 0;
}

int TOTextWidthGlyphs(u8 *text)
{
    TOGlyphInfo glyph;
    int width = 0;

    while (*text != 0) {
        TOFontGlyphSprite(text, &glyph);
        width += 1 + glyph.width;
        if (glyph.marks != 0) {
            width += 5;
        }
        text = TOSkipCode(text);
    }
    return width;
}

void TONumberQueueClear(void)
{
    memset(g_TONumberQueue, 0, 0x180);
    g_TONumberQueueCount = 0;
}

void TODrawFontString(u8 *text, s16 x, s16 y)
{
    TODrawFontStringEx(text, x, y, 0);
}

void TODrawFontStringEx(u8 *text, s16 x, s16 y, int clut)
{
    TOGlyphInfo glyph;
    TextItem item;

    memset(&glyph, 0, sizeof(glyph));
    memset(&item, 0, sizeof(item));
    item.box.x0 = x;
    item.box.y0 = y;
    item.col.c[0] = 0x80;
    item.col.c[1] = 0x80;
    item.col.c[2] = 0x80;
    item.col.c[3] = 0x80;
    item.clut = clut;
    TOMkpPlainDrawRegs();
    while (*text) {
        TOFontGlyphSprite(text, &glyph);
        TOGlyphAdvance(&item, &glyph);
        text = TOSkipCode(text);
    }
}

extern u8 g_TOFontGlyphTable[][4];

u8 *TOFontGlyphSprite(u8 *text, TOGlyphInfo *out)
{
    int glyph;
    int width;
    int u;
    int v;

    if (text[0] < 0x30) {
        glyph = text[1] + 0xA0;
    } else {
        glyph = text[0] - 0x30;
    }
    out->psm = SCE_GS_PSMT4;
    width = g_TOFontGlyphTable[glyph][3];
    out->height = 8;
    out->width = width;
    u = g_TOFontGlyphTable[glyph][0];
    out->u0 = u;
    v = g_TOFontGlyphTable[glyph][1];
#ifdef FFX_MSG_EARLY
    out->u1 = out->u0 + out->width;
#else
    out->u1 = u + width;
#endif
    out->v0 = v;
    out->v1 = v + 8;
    out->marks = g_TOFontGlyphTable[glyph][2];
    out->clut = (u64)(g_TOFontGlyphTable[glyph][2] & 8) >> 3;
    return text;
}

void TONumberFontString(const char *text, u8 *out)
{
    V4Rgba4 symbols = g_TOFontNumberSymbolChars;

    while (*text != 0) {
        if ((u8)(*text - '0') < 10) {
            *out++ = *text++;
        } else if (*text == ' ') {
            *out++ = ':';
            text++;
        } else if ((u8)(*text - '-') < 3) {
            *out++ = symbols.c[*text++ - '-'];
        }
    }
    *out = 0;
}

void TONumberQueuePush(int x, int y, int value)
{
    int index = g_TONumberQueueCount;

    g_TONumberQueueCount = index + 1;
    g_TONumberQueue[index].active = 1;
    g_TONumberQueue[index].x = x;
    g_TONumberQueue[index].y = y;
    g_TONumberQueue[index].value = value;
}

void TODrawNumberQueue(void)
{
    char text[0x20];
    u8 codes[0x20];
    int i;

    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    for (i = 0; i < g_TONumberQueueCount; i++) {
        sprintf(text, g_TONumberQueueFmt, g_TONumberQueue[i].value);
        TONumberFontString(text, codes);
        TOMkpFont3d80String(codes, g_TONumberQueue[i].x, g_TONumberQueue[i].y);
    }
    TONumberQueueClear();
}

GsAdPacket *TOMakePktTexAlphaState(GsAdPacket *packet)
{
    packet[0].data = SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1);
    packet[0].reg = 0xE;
    packet[1].data = 0;
    packet[1].reg = GS_REG_TEXFLUSH;
    packet[2].data = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    packet[2].reg = GS_REG_ALPHA_1;
    packet[3].data = SCE_GS_SET_TEST(1, 7, 0, 0, 0, 0, 0, 0);
    packet[3].reg = GS_REG_TEST_1;
    packet[4].data = SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0);
    packet[4].reg = GS_REG_TEX1_1;
    packet[5].data = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    packet[5].reg = GS_REG_CLAMP_1;
    return packet + 6;
}

int TOTextWidth12Raw(u8 *text)
{
    int width = 0;

    while (*text) {
        width += 12;
        text = TOSkipCode(text);
    }
    return width;
}

int TOTextWidth12Out(u8 *text, int *out)
{
    int width = 0;

    while (*text) {
        width += 12;
        text = TOSkipCode(text);
    }
    width -= 2;
    *out = width;
    return 0;
}

int TOTextWidth12(u8 *text)
{
    int width = 0;

    while (*text) {
        width += 12;
        text = TOSkipCode(text);
    }
    return width - 2;
}

int TOStrWidth12(const char *text)
{
    return strlen(text) * 12;
}

int TOStrWidth10(const char *text)
{
    return strlen(text) * 10;
}

int TOStrWidth10_2(const char *text)
{
    return strlen(text) * 10;
}

#ifndef FFX_PARTIAL_EE
/* TOAsciiToFontCodes indexes this map by ASCII minus space. A zero prefix
 * emits just the second byte. Letters use the two-byte alphabet on page
 * 0x2c. The split label g_TOAsciiFontCodeTableByte1 points at byte one. */
#define SINGLE(code) { 0, (code) }
#define LETTER(index) { 0x2c, 0x30 + (index) }
u8 g_TOAsciiFontCodeTable['z' - ' ' + 1][2] PAL_DATA("ascii_codes") = {
    /* 0x20 through 0x2f */
    SINGLE(0x3a), SINGLE(0x3b), SINGLE(0x3a), SINGLE(0x3a),
    SINGLE(0x3a), SINGLE(0x3f), SINGLE(0x40), SINGLE(0x3a),
    SINGLE(0x42), SINGLE(0x43), SINGLE(0x44), SINGLE(0x45),
    SINGLE(0x46), SINGLE(0x47), SINGLE(0x48), SINGLE(0x49),
    /* 0x30 through 0x40 */
    SINGLE('0'), SINGLE('1'), SINGLE('2'), SINGLE('3'), SINGLE('4'),
    SINGLE('5'), SINGLE('6'), SINGLE('7'), SINGLE('8'), SINGLE('9'),
    SINGLE(0x4a), SINGLE(0x4b), SINGLE(0x3a), SINGLE(0x4d),
    SINGLE(0x3a), SINGLE(0x4f), SINGLE(0x3a),
    /* A through Z */
    LETTER(0),  LETTER(1),  LETTER(2),  LETTER(3),  LETTER(4),  LETTER(5),
    LETTER(6),  LETTER(7),  LETTER(8),  LETTER(9),  LETTER(10), LETTER(11),
    LETTER(12), LETTER(13), LETTER(14), LETTER(15), LETTER(16), LETTER(17),
    LETTER(18), LETTER(19), LETTER(20), LETTER(21), LETTER(22), LETTER(23),
    LETTER(24), LETTER(25),
    /* 0x5b through 0x60 */
    SINGLE(0x4c), SINGLE(0x3a), SINGLE(0x4e), SINGLE(0x3a), SINGLE(0x3a), SINGLE(0x3a),
    /* a through z */
    LETTER(26), LETTER(27), LETTER(28), LETTER(29), LETTER(30), LETTER(31),
    LETTER(32), LETTER(33), LETTER(34), LETTER(35), LETTER(36), LETTER(37),
    LETTER(38), LETTER(39), LETTER(40), LETTER(41), LETTER(42), LETTER(43),
    LETTER(44), LETTER(45), LETTER(46), LETTER(47), LETTER(48), LETTER(49),
    LETTER(50), LETTER(51)
};
#undef LETTER
#undef SINGLE
#endif
