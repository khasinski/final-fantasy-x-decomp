/* tu_235 0x20e248-0x20e8a0: low; unk_20E248 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_track.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

void TOAsciiToFontCodes(s8 *s, u8 *d)
{
    while (*s != 0) {
        if (*s >= 0x20 && *s < 0x7B) {
            int k = *s - 0x20;

            if (U3_CHARMAP[k][0] == 0) {
                *d++ = U3_CHARMAP[k][1];
            } else {
                d[0] = U3_CHARMAP[k][0];
                d[1] = U3_CHARMAP[k][1];
                d += 2;
            }
        }
        s++;
    }
    *d = 0;
}

int TOTextWidthGlyphs(u8 *s)
{
    TOGlyphInfo info;
    int w = 0;

    while (*s != 0) {
        TOFontGlyphSprite(s, &info);
        w += 1 + info.width;
        if (info.marks != 0) {
            w += 5;
        }
        s = TOSkipCode(s);
    }
    return w;
}

void TONumberQueueClear(void)
{
    func_002EF0D0(g_TONumberQueue, 0, 0x180);
    g_TONumberQueueCount = 0;
}

void TODrawFontString(u8 *s, s16 x, s16 y)
{
    TODrawFontStringEx(s, x, y, 0);
}

void TODrawFontStringEx(u8 *s, s16 x, s16 y, int a)
{
    TOGlyphInfo ci;
    TextItem it;

    func_002EF0D0(&ci, 0, sizeof(ci));
    func_002EF0D0(&it, 0, sizeof(it));
    it.box.x0 = x;
    it.box.y0 = y;
    it.col.c[0] = 0x80;
    it.col.c[1] = 0x80;
    it.col.c[2] = 0x80;
    it.col.c[3] = 0x80;
    it.f13 = a;
    EE_PROTO(int (*)(void), TOMkpPlainDrawRegs)();
    while (*s) {
        TOFontGlyphSprite(s, &ci);
        TOGlyphAdvance(&it, &ci);
        s = TOSkipCode(s);
    }
}

extern u8 g_TOFontGlyphTable[][4];

u8 *TOFontGlyphSprite(u8 *s, TOGlyphInfo *out)
{
    int c;
    int w;
    int u;
    int v;

    if (s[0] < 0x30) {
        c = s[1] + 0xA0;
    } else {
        c = s[0] - 0x30;
    }
    out->psm = 0x14;
    w = g_TOFontGlyphTable[c][3];
    out->height = 8;
    out->width = w;
    u = g_TOFontGlyphTable[c][0];
    out->u0 = u;
    v = g_TOFontGlyphTable[c][1];
    out->u1 = u + w;
    out->v0 = v;
    out->v1 = v + 8;
    out->marks = g_TOFontGlyphTable[c][2];
    out->clut = (u64)(g_TOFontGlyphTable[c][2] & 8) >> 3;
    return s;
}

void TONumberFontString(const char *s, u8 *d)
{
    V4Rgba4 rep = g_TOFontNumberSymbolChars;

    while (*s != 0) {
        if ((u8)(*s - '0') < 10) {
            *d++ = *s++;
        } else if (*s == ' ') {
            *d++ = ':';
            s++;
        } else if ((u8)(*s - '-') < 3) {
            *d++ = rep.c[*s++ - '-'];
        }
    }
    *d = 0;
}

void TONumberQueuePush(int a, int b, int c)
{
    int n = g_TONumberQueueCount;

    g_TONumberQueueCount = n + 1;
    g_TONumberQueue[n].h0 = 1;
    g_TONumberQueue[n].h4 = a;
    g_TONumberQueue[n].h6 = b;
    g_TONumberQueue[n].w8 = c;
}

void TODrawNumberQueue(void)
{
    char buf[0x20];
    u8 work[0x20];
    int i;

    TOMakePktScissor(0, 0, 0x1FF, 0x19F);
    for (i = 0; i < g_TONumberQueueCount; i++) {
        func_002F0008(buf, g_TONumberQueueFmt, g_TONumberQueue[i].w8);
        TONumberFontString(buf, work);
        TOMkpFont3d80String(work, g_TONumberQueue[i].h4, g_TONumberQueue[i].h6);
    }
    TONumberQueueClear();
}

GsAdPacket *TOMakePktTexAlphaState(GsAdPacket *p)
{
    p[0].data = SCE_GIF_SET_TAG(5, 1, 0, 0, 0, 1);
    p[0].reg = 0xE;
    p[1].data = 0;
    p[1].reg = GS_REG_TEXFLUSH;
    p[2].data = 0x8000000044;
    p[2].reg = GS_REG_ALPHA_1;
    p[3].data = 0xF;
    p[3].reg = GS_REG_TEST_1;
    p[4].data = 0x60;
    p[4].reg = GS_REG_TEX1_1;
    p[5].data = 5;
    p[5].reg = GS_REG_CLAMP_1;
    return p + 6;
}

int TOTextWidth12Raw(u8 *s)
{
    int w = 0;

    while (*s) {
        w += 12;
        s = TOSkipCode(s);
    }
    return w;
}

int TOTextWidth12Out(u8 *s, int *out)
{
    int w = 0;

    while (*s) {
        w += 12;
        s = TOSkipCode(s);
    }
    w -= 2;
    *out = w;
    return 0;
}

int TOTextWidth12(u8 *s)
{
    int w = 0;

    while (*s) {
        w += 12;
        s = TOSkipCode(s);
    }
    return w - 2;
}

int TOStrWidth12(const char *s)
{
    return func_002F0840(s) * 12;
}

int TOStrWidth10(const char *s)
{
    return func_002F0840(s) * 10;
}

int TOStrWidth10_2(const char *s)
{
    return func_002F0840(s) * 10;
}
