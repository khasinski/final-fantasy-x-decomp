/* tu_227 0x2021e8-0x207648: medium; ~TOGetFFXToAlbhedTblAdrs (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"
extern u8 g_TOGlyphInfo[];

int TOGetChangeMacroWidth(int a, u8 *b, int c);
int _TODrawMovieMessageWaitNamesp(TOMsgWindow *win);

void *TOGetFFXToAlbhedTblAdrs(void)
{
    return &g_TOFFXToAlbhedTable;
}

typedef struct AlbhedTbl {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} AlbhedTbl;

extern AlbhedTbl _albhed_g_TOFFXToAlbhedTable[] __asm__("g_TOFFXToAlbhedTable");

s32 TOConvAlbhedWord(u8 *src, u8 *dst)
{
    s32 ret;
    int c;

    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
        c = *src;
        __asm__("" : : : "memory");
        if ((u8)c >= 0xAF) {
            dst[0] = c;
            dst[1] = 0;
            return 0;
        } else if ((u32)(c - 0x5F) < 0x50) {
            if ((g_TOAlbhedFlg >> _albhed_g_TOFFXToAlbhedTable[*src - 0x5F].f2) & 1) {
                *dst++ = *src;
                ret = 2;
            } else {
                *dst++ = _albhed_g_TOFFXToAlbhedTable[*src - 0x5F].f1;
                ret = 1;
            }
            *dst = 0;
            return ret;
        } else {
            if ((u8)c < 0x30) {
                *dst++ = c;
                c = src[1];
            }
            *dst = c;
        }
    } else {
        c = *src;
        __asm__("" : : : "memory");
        if ((c >= 0x50 && c < 0x6A) || (c >= 0x70 && c < 0x8A)) {
            if ((g_TOAlbhedFlg >> _albhed_g_TOFFXToAlbhedTable[*src - 0x50].f2) & 1) {
                *dst++ = *src;
                ret = 2;
            } else {
                *dst++ = _albhed_g_TOFFXToAlbhedTable[*src - 0x50].f1;
                ret = 1;
            }
            *dst = 0;
            goto done; /* DEBT(GOTO): preserve ee-gcc CFG */
        } else {
            *dst = c;
        }
    }
    {
        u8 *d = dst;
        __asm__("" : "+r"(d));
        d[1] = 0;
    }
    ret = (g_TOAlbhedFlg == 0x3FFFFFF) ? 2 : 0;
done:
    return ret;
}

void TOSetAlbhedFlg(int v)
{
    if (v == -1) {
        g_TOAlbhedFlg = 0;
    } else if ((u32)v < 0x1A) {
        g_SaveData.menu.alBhedFlags |= 1 << v;
    } else if (v == 0xFF) {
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

int TOGetGroup(u8 c)
{
    switch (c) {
    case 0:
    case 1:
    case 2:
    case 3:
        return 1;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
    case 16:
        return 2;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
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
    case 35:
        return 3;
    default:
        return 4;
    }
}

u8 *TOSkipCode(u8 *s)
{
    switch (*s) {
    case 0:
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 13:
    case 14:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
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
    case 35:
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
        s += 2;
        break;
    default:
        s += 1;
        break;
    }
    return s;
}

void TOScanDrawInfo(u8 *text, TOMsgWindow *win, TextItem *out)
{
    s16 size[2];

    switch (text[0]) {
    case 7:
        if ((u8)(text[1] + 0x20) < 0x10) {
            out->box.x0 += text[1] - 0xE0;
        } else {
            _TOGetMessageWH(win->id, text + 2, &size[0], &size[1], win->h1A, 0x103);
            if (text[1] == 0x31) {
                out->box.x0 = win->box.x0 + (win->box.x1 - win->box.x0 - size[0]) / 2;
            }
            if (text[1] == 0x32) {
                out->box.x0 = win->box.x1 - size[0];
            }
            if ((s8)(text[1] - 0x40) >= 0) {
                out->box.x0 = win->box.x0 + (text[1] - 0x40) * 4;
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        break;
    case 11:
        out->box.x0 += TOGetButtonIconWidth(text[1]);
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        break;
    }
}

void TOSetDrawInfo(u8 *text, TOMsgWindow *win, TextItem *out)
{
    s16 size[2];

    switch (text[0]) {
    case 7:
        if ((u8)(text[1] + 0x20) < 0x10) {
            out->box.x0 += text[1] - 0xE0;
        } else {
            _TOGetMessageWH(win->id, text + 2, &size[0], &size[1], win->h1A, 0x103);
            if (text[1] == 0x38 && win->prefixWords == 0) {
                TOAlignMessageCenter(win, win->cursor + 2, out);
            }
            if (text[1] == 0x31) {
                TOAlignMessageCenter(win, win->cursor + 2, out);
            }
            if (text[1] == 0x32) {
                out->box.x0 = win->box.x1 - size[0];
            }
            if ((s8)(text[1] - 0x40) >= 0) {
                out->box.x0 = win->box.x0 + (text[1] - 0x40) * 4;
            }
        }
        break;
    case 9:
        if (text[1] == 0x30) {
            win->x9C = 0;
        }
        if (text[1] < 0xC0) {
            if (text[1] != 0x30) {
                win->x9C = text[1] - 0x30;
            }
        }
        if (text[1] >= 0xC0) {
            win->xA4 = text[1] - 0xC0;
        }
        break;
    case 10:
        if ((text[1] & 0xF) != 0) {
            out->f13 = (out->f13 & 0xF0) | ((text[1] & 0xF) - 1);
        }
        if ((text[1] & 0xF0) >= 0x40) {
            out->f13 = (out->f13 & 0xF) | ((text[1] & 0xF0) - 0x40);
        }
        break;
    case 11:
        TOMkpButtonIcon(text[1], out->box.x0, out->box.y0);
        win->x8C++;
        if (win->x9C == 0 && win->x90 < win->x98) {
            win->x90++;
        }
        out->box.x0 += TOGetButtonIconWidth(text[1]);
        break;
    case 14:
        if ((u8)(text[1] - 0x30) < 4) {
            out->f12 = text[1] - 0x30;
        }
        if (out->f12 == 3 && text[1] == 0x41) {
            out->box.x0 += 5;
        }
        if (text[1] == 0x40) {
            out->f12 = 3;
        }
        if (text[1] == 0x41) {
            out->f12 = 1;
        }
        break;
    case 8:
    case 12:
    case 13:
    case 15:
    case 16:
        break;
    }
}

/* DEBT(ORDER): the handlers go through temporaries so all loads come before the stores */
void TOInitMessageCallBack(TOMsgWindow *m)
{
    MessageHandler f0 = g_TOMessageCallbackTable[m->x08].fn[0];
    MessageHandler f1 = g_TOMessageCallbackTable[m->x08].fn[1];
    MessageHandler f2 = g_TOMessageCallbackTable[m->x08].fn[2];
    MessageHandler f3 = g_TOMessageCallbackTable[m->x08].fn[3];
    MessageHandler f4 = g_TOMessageCallbackTable[m->x08].fn[4];

    m->fn[0] = f0;
    m->fn[1] = f1;
    m->fn[2] = f2;
    m->fn[3] = f3;
    m->fn[4] = f4;
    if (TOGetMessageWindowMode() == 1) {
        m->draw = _TODrawMovieMessageWaitNamesp;
    } else {
        m->draw = g_TOMessageCallbackTable[m->x08].draw;
    }
    {
        MessageHandler f5 = g_TOMessageCallbackTable[m->x08].initText;
        MessageHandler f6 = g_TOMessageCallbackTable[m->x08].initWindow;

        m->initWindow = f6;
        m->initText = f5;
    }
}

int _TONopMessage(TOMsgWindow *window)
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

int _TOInitMessageWaitNormal(TOMsgWindow *win)
{
    win->x90 = 0;
    win->xA4 = 0;
    switch (TOGetFFXLang()) {
    case 0:
    case 1:
    case 16:
    case 17:
    case 18:
        win->x9C = 30;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        win->x9C = 25;
        break;
    }
    win->x98 = TOGetWordCount(win->id, win->pageStart);
    win->fn[6] = _TOInitMessageWaitNormal;
    win->color.c[0] = 0x80;
    win->color.c[1] = 0x80;
    win->color.c[2] = 0x80;
    win->color.c[3] = 0x80;
    win->sub = 1;
    return 0;
}

static inline s32 clamp_0(s32 x, s32 hi) {
    if (x > hi) {
        return hi;
    }
    if (x < 0) {
        return 0;
    }
    return x;
}

s32 TOTextScrollStepLang(TOMsgWindow *arg0) {
    arg0->x90 = clamp_0(arg0->x90, arg0->x98);
    if (arg0->x90 >= arg0->x98) {
        arg0->sub = arg0->state = 2;
        if (*arg0->text == 0) {
            arg0->sub = 3;
        }
        arg0->fn[5] = _TOWaitMessageWaitNormal;
        arg0->fn[7] = TOTextScrollStepLang;
    }
    TOTextScrollTick(arg0);
    arg0->x90 = clamp_0(arg0->x90, arg0->x98);
    return 0;
}

s32 _TOWaitMessageWaitNormal(TOMsgWindow *m)
{
    m->fn[8] = _TOWaitMessageWaitNormal;
    if (m->w12 == 1) {
        TOSetNewPageMessage(m->id);
    }
    return 0;
}

s32 _TOCloseMessageWaitNormal(TOMsgWindow *m)
{
    m->state = 4;
    m->fn[9] = _TOCloseMessageWaitNormal;
    return 0;
}

int _TOClearMessageWaitNormal(TOMsgWindow *win)
{
    win->w00 = 0;
    win->state = 0;
    win->sub = 0;
    return 0;
}

int _TODrawMessageWaitNormal(TOMsgWindow *win)
{
    u8 font_buf[0x20];
    TextItem item;
    u8 albhed_buf[0x10];

    win->cursor = win->pageStart;
    item = win->pageItem;
    item.box = win->box;
    item.col = win->color;
    item.f12 = win->h1A;
    win->x8C = 0;
    while (win->x8C < win->x90) {
        switch (TOGetGroup(*win->cursor)) {
        case 4:
            win->x8C++;
            if (win->xA4 == 0 && win->x9C == 0 && win->x90 < win->x98) {
                win->x90++;
            }
            if (win->h10 == 0x4000) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case 0:
                    item.f13 = 0x60;
                    break;
                case 1:
                    item.f13 = 0x60;
                    break;
                case 2:
                    item.f13 = 0x56;
                    break;
                }
                TOGetFontInfo(albhed_buf, font_buf);
            } else {
                TOGetFontInfo(win->cursor, font_buf);
            }
            TOMakePktFont1612(&item, font_buf);
            break;
        case 1:
            item.box.x0 = win->box.x0;
            if (win->h1A == 1 || win->h1A == 3) {
                item.box.y0 += 0x16;
            } else {
                item.box.y0 += 0x14;
            }
            if (win->h0E == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, &item);
            }
            break;
        case 2:
            if (win->cursor[0] == 0x10 && (u8)(win->cursor[1] - 0x50) < 8) {
                TODrawChangeMacro2(win, win->cursor, &item);
            } else if (win->cursor[0] == 9) {
                if (win->cursor[1] >= 0xC0) {
                    if (win->x90 != win->x94) {
                        if (win->x8C + 1 == win->x90) {
                            TOSetDrawInfo(win->cursor, win, &item);
                        }
                    }
                    win->x8C++;
                } else if (win->x8C >= win->x94) {
                    TOSetDrawInfo(win->cursor, win, &item);
                }
            } else {
                TOSetDrawInfo(win->cursor, win, &item);
            }
            break;
        case 3:
            if (win->h10 == 0x4000) {
                item.f13 = 0x56;
            }
            TODrawChangeMacro2(win, win->cursor, &item);
            break;
        }
        win->cursor = (u8 *)TOSkipCode(win->cursor);
    }
    win->x94 = win->x90;
    win->nextItem = item;
    return 0;
}

int TOFirstInitMessageNormal(TOMsgWindow *win)
{
    _TOGetMessageWH(win->id, win->messageStart, &win->w, &win->h, win->h1A, 0x100);
    return 0;
}

int _TOSetNewPageMessageNormal(TOMsgWindow *win)
{
    s16 x;
    s16 y;

    if (win->text != 0) {
        win->pageStart = win->text + 1;
    }
    win->text = (u8 *)TOGetPageEndAddress(win->pageStart);
    if (win->primaryEnd != 0) {
        win->primaryPage = win->primaryEnd + 1;
    }
    win->primaryEnd = (u8 *)TOGetPageEndAddress(win->primaryPage);
    if (win->alternateEnd != 0) {
        win->alternatePage = win->alternateEnd + 1;
    }
    win->alternateEnd = (u8 *)TOGetPageEndAddress(win->alternatePage);
    win->x90 = 0;
    win->x94 = 0;
    win->x98 = TOGetWordCount(win->id, win->pageStart);
    if (win->x9C == 0) {
        win->x90++;
    }
    _TOGetMessageWH(win->id, win->pageStart, &win->h3C, &win->h3E, win->h1A, 1);
    if (TOGetMessageWindowMode() == 1) {
        x = win->x + (win->w - win->h3C) / 2;
        y = 1;
    } else {
        x = win->x + (win->w - win->h3C) / 2;
        y = win->y + (win->h - win->h3E) / 2;
    }
    TOSetRectDirect(&win->box.x0, x, y, win->h3C, win->h3E);
    if (win->w1E == 1) {
        _TOScanSelecterWH(win->id, win->pageStart, win->h1A, 1);
    }
    win->state = 1;
    win->sub = 1;
    win->fn[5] = win->fn[7];
    win->pageItem = win->nextItem;
    return 0;
}

s32 _TOInitMessageNoWaitNormal(TOMsgWindow *m)
{
    m->x90 = 0;
    if (TOGetFFXVideoMode()) {
        m->x9C = 0x19;
    } else {
        m->x9C = 0x1E;
    }
    m->x98 = TOGetWordCount(m->id, m->pageStart);
    m->fn[6] = _TOInitMessageNoWaitNormal;
    return 0;
}

int _TOOpenMessageNoWaitNormal(TOMsgWindow *m)
{
    m->state = 2;
    m->x90 = m->x98;
    m->fn[5] = _TONopMessage;
    m->fn[7] = TOTextScrollStepLang;
    return 0;
}

s32 _TOWaitMessageNoWaitNormal(TOMsgWindow *m)
{
    m->sub = 2;
    if (*m->text == 0) {
        m->sub = 3;
    }
    m->fn[8] = _TOWaitMessageNoWaitNormal;
    return 0;
}

s32 _TOCloseMessageNoWaitNormal(TOMsgWindow *m)
{
    m->state = 4;
    m->fn[9] = _TOCloseMessageNoWaitNormal;
    return 0;
}

s32 _TOClearMessageNoWaitNormal(TOMsgWindow *m)
{
    m->w00 = 0;
    m->state = 0;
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
    u8 *p;
    s16 w0;

    win->w = 0;
    win->h = 0;
    win->h3C = 0;
    win->h3E = 0;
    p = win->messageStart;
    while (*p != 0) {
        p = _TOGetMessageWH(win->id, p, &w, &h, win->h1A, win->h10 | 3);
        if (win->creditName == 1) {
            if (w > 0) {
                w += TOGetChangeMacroWidth(0, D_00323910, win->h1A);
            }
            w0 = w;
            h = 0;
        } else {
            h = 0;
            w0 = 0;
        }
        p = _TOGetMessageWH(win->id, p, &w, &h, win->h1A, win->h10 | 1);
        if (win->w < w0 + w) {
            win->w = w0 + w;
        }
        if (win->h < h) {
            win->h = h;
        }
    }
    return 0;
}

int _TOInitMessageWaitNamesp(TOMsgWindow *o)
{
    o->x90 = 0;
    o->xA0 = 0;
    o->xA4 = 0;
    if (TOGetFFXVideoMode() != 0) {
        o->x9C = 0x19;
    } else {
        o->x9C = 0x1E;
    }
    o->fn[6] = _TOInitMessageWaitNormal;
    o->color.c[0] = 0x80;
    o->color.c[1] = 0x80;
    o->color.c[2] = 0x80;
    o->color.c[3] = 0x80;
    o->sub = 1;
    return 0;
}

s32 TOTextScrollStep(TOMsgWindow *m)
{
    m->x90 = (m->x90 > m->x98) ? m->x98 : (m->x90 < 0) ? 0 : m->x90;
    if (m->x90 >= m->x98 && m->xA4 == 0) {
        m->sub = m->state = 2;
        if (*m->text == 0) {
            m->sub = 3;
        }
        m->fn[5] = _TOWaitMessageWaitNormal;
        m->fn[7] = TOTextScrollStep;
    }
    TOTextScrollTick(m);
    m->x90 = (m->x90 > m->x98) ? m->x98 : (m->x90 < 0) ? 0 : m->x90;
    return 0;
}

extern TextItem g_TOTextItem;

int _TODrawMessageWaitNamesp(TOMsgWindow *win)
{
    u8 pad[0x40];
    u8 albhed_buf[0x10];
    int line = 0;
    s16 start_x;
    TextItem *p = &g_TOTextItem;
    u8 *buf = g_TOGlyphInfo;

    win->cursor = win->pageStart;
    g_TOTextItem = win->pageItem;
    p->box = win->box;
    g_TOTextItem.col = win->color;
    p->f12 = win->h1A;
    win->x8C = 0;
    start_x = win->box.x0;
    while (win->x8C < win->x90) {
        switch (TOGetGroup(*win->cursor)) {
        case 4:
            win->x8C++;
            if (win->xA4 == 0 && win->x9C == 0 && win->x90 < win->x98) {
                win->x90++;
            }
            if (line == 0) {
                if (win->creditName != 1) {
                    break;
                }
                if (win->h10 == 0x4000) {
                    p->f13 = 0;
                }
                TOGetFontInfo(win->cursor, buf);
            } else if (win->h10 == 0x4000) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case 0:
                    p->f13 = 0x60;
                    break;
                case 1:
                    p->f13 = 0x60;
                    break;
                case 2:
                    p->f13 = 0x56;
                    break;
                }
                TOGetFontInfo(albhed_buf, buf);
            } else {
                TOGetFontInfo(win->cursor, buf);
            }
            TOMakePktFont1612(p, buf);
            break;
        case 1:
            if (line == 0) {
                if (win->creditName == 1 && win->prefixWords > 0) {
                    u8 *macro = D_00323910;
                    __asm__("" : "+r"(macro), "+r"(p));
                    TODrawChangeMacro2(win, macro, p);
                }
                start_x = p->box.x0;
            } else {
                p->box.x0 = start_x;
                if (win->h1A == 1) {
                    p->box.y0 += 0x16;
                } else {
                    p->box.y0 += 0x14;
                }
            }
            line++;
            if (win->h0E == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, p);
            }
            break;
        case 2:
            if (win->cursor[0] == 9) {
                if (win->cursor[1] >= 0xC0) {
                    if (win->x8C >= win->x94) {
                        TOSetDrawInfo(win->cursor, win, p);
                        win->x90 = ++win->x8C;
                    } else {
                        win->x8C++;
                    }
                } else if (win->x8C >= win->x94) {
                    TOSetDrawInfo(win->cursor, win, p);
                }
            } else {
                TOSetDrawInfo(win->cursor, win, p);
            }
            break;
        case 3:
            if (line == 0 && win->creditName == 0) {
                win->x8C += TOGetChangeMacroWordCount(win->id, win->cursor);
            } else {
                if (win->h10 == 0x4000 && line > 0) {
                    p->f13 = 0x56;
                }
                TODrawChangeMacro2(win, win->cursor, p);
            }
            break;
        }
        win->cursor = (u8 *)TOSkipCode(win->cursor);
    }
    win->x94 = win->x90;
    win->nextItem = *p;
    return 0;
}

s32 _TOCloseMessageWaitNamesp(TOMsgWindow *m)
{
    m->fn[9] = _TOCloseMessageWaitNormal;
    m->color.c[3] -= 0x10;
    m->state = 4;
    return 0;
}

int _TODrawMovieMessageWaitNamesp(TOMsgWindow *win)
{
    u8 font_buf[0x20];
    TextItem item;
    u8 pad[0x40];
    u8 albhed_buf[0x10];
    int line = 0;
    s16 start_x;
    TextItem *p = &item;
    u8 *buf = font_buf;

    win->cursor = win->pageStart;
    item = win->pageItem;
    item.box = win->box;
    item.col = win->color;
    p->f12 = win->h1A;
    win->x8C = 0;
    start_x = win->box.x0;
    while (win->x8C < win->x90) {
        switch (TOGetGroup(*win->cursor)) {
        case 4:
            win->x8C++;
            if (win->xA4 == 0 && win->x9C == 0 && win->x90 < win->x98) {
                win->x90++;
            }
            if (line == 0) {
                if (win->creditName != 1) {
                    break;
                }
                if (win->h10 == 0x4000) {
                    p->f13 = 0;
                }
                TOGetFontInfo(win->cursor, buf);
            } else if (win->h10 == 0x4000) {
                switch (TOConvAlbhedWord(win->cursor, albhed_buf)) {
                case 0:
                    p->f13 = 0x60;
                    break;
                case 1:
                    p->f13 = 0x60;
                    break;
                case 2:
                    p->f13 = 0x56;
                    break;
                }
                TOGetFontInfo(albhed_buf, buf);
            } else {
                TOGetFontInfo(win->cursor, buf);
            }
            TOMakePktMovieFont1612(p, buf);
            break;
        case 1:
            if (line == 0) {
                if (win->creditName == 1 && win->prefixWords > 0) {
                    TODrawChangeMacro2(win, D_00323910, p);
                }
                start_x = p->box.x0;
            } else {
                p->box.x0 = start_x;
                if (win->h1A == 1 || win->h1A == 3) {
                    p->box.y0 += 0x16;
                } else {
                    p->box.y0 += 0x16;
                }
            }
            line++;
            if (win->h0E == 1) {
                TOAlignMessageCenter(win, win->cursor + 1, p);
            }
            break;
        case 2:
            if (win->cursor[0] == 9) {
                if (win->cursor[1] >= 0xC0) {
                    if (win->x8C >= win->x94) {
                        TOSetDrawInfo(win->cursor, win, p);
                        win->x90 = ++win->x8C;
                    } else {
                        win->x8C++;
                    }
                } else if (win->x8C >= win->x94) {
                    TOSetDrawInfo(win->cursor, win, p);
                }
            } else {
                TOSetDrawInfo(win->cursor, win, p);
            }
            break;
        case 3:
            if (line == 0 && win->creditName == 0) {
                win->x8C += TOGetChangeMacroWordCount(win->id, win->cursor);
            } else {
                if (win->h10 == 0x4000 && line > 0) {
                    p->f13 = 0x56;
                }
                TODrawMovieChangeMacro2(win, win->cursor, p);
            }
            break;
        }
        win->cursor = (u8 *)TOSkipCode(win->cursor);
    }
    win->x94 = win->x90;
    win->nextItem = *p;
    return 0;
}

int _TOSetNewPageMessageNamesp(TOMsgWindow *win)
{
    s16 w = 0;
    s16 h = 0;
    u8 *p;
    s16 x;
    s16 y;

    if (win->text != 0) {
        win->pageStart = win->text + 1;
    }
    win->text = (u8 *)TOGetPageEndAddress(win->pageStart);
    p = win->pageStart;
    if (win->primaryEnd != 0) {
        win->primaryPage = win->primaryEnd + 1;
    }
    win->primaryEnd = (u8 *)TOGetPageEndAddress(win->primaryPage);
    if (win->alternateEnd != 0) {
        win->alternatePage = win->alternateEnd + 1;
    }
    win->alternateEnd = (u8 *)TOGetPageEndAddress(win->alternatePage);
    win->prefixWords = TOGetWordCountLimit(win->id, p, 3);
    win->totalWords = win->prefixWords;
    if (win->prefixWords > 0) {
        win->totalWords += TOGetWordCountLimit(win->id, D_00323910, 0);
    }
    if (win->creditName == 1) {
        p = _TOGetMessageWH(win->id, p, &w, &h, win->h1A, win->h10 | 3);
        if (w > 0) {
            w += TOGetChangeMacroWidth(win->id, D_00323910, win->h1A);
        }
        win->prefixWidth = w;
        _TOGetMessageWH(win->id, p, &win->h3C, &win->h3E, win->h1A, win->h10 | 1);
        win->h3C += w;
        win->x90 = win->totalWords;
    } else {
        p = _TOGetMessageWH(win->id, p, &w, &h, win->h1A, win->h10 | 3);
        _TOGetMessageWH(win->id, p, &win->h3C, &win->h3E, win->h1A, win->h10 | 1);
        win->x90 = win->totalWords;
    }
    if (win->x9C == 0) {
        win->x90++;
    }
    win->x94 = 0;
    win->x98 = TOGetWordCount(win->id, win->pageStart);
    if (win->creditName == 1) {
        if (win->prefixWords > 0) {
            win->x98 += TOGetWordCount(0, TOGetChangeMacroAddress(0, D_00323910));
        }
    }
    if (win->prefixWords > 0) {
        s16 cnt = win->prefixWords;
        if (win->creditName == 1) {
            cnt = win->totalWords;
        }
        if (win->x98 == cnt) {
            win->h02 = 1;
        }
    }
    x = win->x + (win->w - win->h3C) / 2;
    y = win->y + (win->h - win->h3E) / 2;
    TOSetRectDirect(&win->box.x0, x, y, win->h3C, win->h3E);
    if (win->totalWords > 0) {
        win->h0E = 0;
    }
    if (win->w1E == 1 && win->inputMode > 0) {
        _TOScanSelecterWH(win->id, win->pageStart, win->h1A, 1);
    }
    win->state = 1;
    win->sub = 1;
    win->fn[5] = win->fn[7];
    win->pageItem = win->nextItem;
    return 0;
}

void TOAlignMessageCenter(TOMsgWindow *win, u8 *text, TextItem *out)
{
    s16 size[2];

    _TOGetMessageWH(win->id, text, &size[0], &size[1], win->h1A, 0x103);
    out->box.x0 = win->box.x0 + (win->box.x1 - win->box.x0 - size[0]) / 2;
}

void TOAlignMessageLeft(TOMsgWindow *win, int unused, TextItem *out)
{
    out->box.x0 = win->box.x0;
}

void TOAlignMessageRight(TOMsgWindow *win, u8 *text, TextItem *out)
{
    s16 size[2];

    _TOGetMessageWH(win->id, text, &size[0], &size[1], win->h1A, 3);
    out->box.x0 = win->box.x1 - size[0];
}
