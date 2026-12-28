#ifndef FFX_MESSAGE_TEXT_H
#define FFX_MESSAGE_TEXT_H

/* Steps that the functions drawing a message text have in common (to_mes_font.c, to_text_packet.c, mes_draw.c, mes_plain.c).
 * How they were divided in the original is not known, only that the text is the same. */

#include "ffx/menu_caption.h"
#include "ffx/message_codes.h"

static inline void messageItemInit(TextItem *item, int x, int y, int r, int g, int b, int a, int fontMode, int clut)
{
    item->box.x0 = x;
    item->box.y0 = y;
    item->col.c[0] = r;
    item->col.c[1] = g;
    item->col.c[2] = b;
    item->col.c[3] = a;
    item->fontMode = fontMode;
    item->clut = clut;
}

/* MESSAGE_COLOR */
static inline void messageSetColor(TextItem *item, u8 *text)
{
    if ((text[1] & 0xF) != 0) {
        item->clut = (item->clut & 0xF0) | ((text[1] & 0xF) - 1);
    }
    if ((text[1] & 0xF0) >= 0x40) {
        item->clut = (item->clut & 0xF) | ((text[1] & 0xF0) - 0x40);
    }
}

/* A character with a shadow, and one with an edge around it. The next one starts behind it. */
static inline void messageAddChar(TextItem *item, TOGlyphInfo *glyph)
{
    _TOMakePktFont1612Shadow(item, glyph);
    _TOMakePktFont1612Font(item, glyph);
    item->box.x0 += glyph->width + 2;
}

static inline void messageAddEdgedChar(TextItem *item, TOGlyphInfo *glyph)
{
    _TOMakePktFont1612Edge(item, glyph);
    _TOMakePktFont1612Font(item, glyph);
    item->box.x0 += glyph->width + 4;
}

#endif /* FFX_MESSAGE_TEXT_H */
