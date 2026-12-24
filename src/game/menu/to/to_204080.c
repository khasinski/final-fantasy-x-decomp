#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_panel.h"
#include "ffx/menu_track.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#include "ffx/globals.h"
#include "ffx/disc_ptr.h"
extern u8 g_TOGlyphInfo[];

u8 *TOSkipWords(u8 *s, int n)
{
    while (n != 0) {
        u8 c = *s;

        if (c <= 2) {
            n--;
        }
        if (c >= 0x26) {
            n--;
        }
        s = TOSkipCode(s);
    }
    return s;
}

void *TOMessageGetBuildDateString(void)
{
    return &g_TOMessageBuildDateString;
}

void TOApplyMacroCommandBaseType(int i)
{
    int j;

    for (j = 0; j < 32; j++) {
        g_TOMacroCmds[i][j]->type = g_TOMacroCmds[i][j]->baseType;
    }
    for (j = 0; j < 32; j++) {
        g_TOMacroCmds[i][j]->baseType = -1;
    }
}

void TOInitMessage(int i)
{
    int j;

    memset(g_TOMsgWindows[i], 0, 0x110);
    memset(g_TOMsgSelects[i], 0, sizeof(MessageInput));
    g_TOMsgWindows[i]->slot = g_TOMsgSelects[i];
    for (j = 0; j < 32; j++) {
        g_TOMacroCmds[i][j]->type = g_TOMacroCmds[i][j]->baseType;
    }
}

extern TOMsgWindow g_TOMsgWindowBufA[];
extern TOMsgWindow g_TOMsgWindowBufB[];
extern MessageInput g_TOMsgSelectBufA[8];
extern MessageInput g_TOMsgSelectBufB[8];
extern MenuMacroArg g_TOMacroCmdBufA[][32];
extern MenuMacroArg g_TOMacroCmdBufB[][32];

void TOSetExeMessageArea(s32 a)
{
    int i, j;

    if (a == 0) {
        for (i = 0; i < 8; i++) {
            g_TOMsgWindows[i] = &g_TOMsgWindowBufA[i];
            g_TOMsgSelects[i] = &g_TOMsgSelectBufA[i];
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 32; j++) {
                g_TOMacroCmds[i][j] = &g_TOMacroCmdBufA[i][j];
            }
        }
    } else {
        for (i = 0; i < 8; i++) {
            g_TOMsgWindows[i] = &g_TOMsgWindowBufB[i];
            g_TOMsgSelects[i] = &g_TOMsgSelectBufB[i];
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 32; j++) {
                g_TOMacroCmds[i][j] = &g_TOMacroCmdBufB[i][j];
            }
        }
    }
}

void TOInitMacroCmd(int r)
{
    int c;

    for (c = 0; c < 32; c++) {
        g_TOMacroCmds[r][c]->baseType = -1;
        g_TOMacroCmds[r][c]->type = -1;
        g_TOMacroCmds[r][c]->value = -1;
    }
}

TOMsgWindow *_TOGetMessageStructAdrs(s32 idx)
{
    return g_TOMsgWindows[idx];
}

MessageInput *_TOGetSelectStructAdrs(s32 idx)
{
    return g_TOMsgSelects[idx];
}

void TOOpenMessage(int i)
{
    g_TOMsgWindows[i]->open = 1;
    g_TOMsgWindows[i]->state = 0;
    g_TOMsgWindows[i]->fn[0](g_TOMsgWindows[i]);
    g_TOMsgWindows[i]->fn[5] = g_TOMsgWindows[i]->fn[1];
    g_TOMsgWindows[i]->initWindow(g_TOMsgWindows[i]);
}

int TOControlMessage(int i)
{
    TOMsgWindow *c = g_TOMsgWindows[i];

    if (c->open != 1) {
        return 0;
    }
    if (c->fn[5] == 0) {
        return 0;
    }
    return c->fn[5](c);
}

void TOCloseMessage(int i)
{
    TOMsgWindow *m = g_TOMsgWindows[i];

    if (m->open != 0) {
        m->state = 3;
        m->fn[5] = m->fn[3];
    }
}

void TODrawSelectCursor(int);
void TODrawMessage(int id)
{
    if (g_TOMsgWindows[id]->open == 0) {
        return;
    }
    if (g_TOMsgWindows[id]->hidden == 1) {
        return;
    }
    {
        if (g_TOMsgWindows[id]->hasInput == 1 && TOGetWindowStatus(id) == 2 && g_TOMsgWindows[id]->inputMode == MESSAGE_INPUT_NUMBER) {
            TODrawSelectCursor(id);
        }
        if (TOGetMessageWindowMode() == 1) {
            _TODrawMovieMessageWaitNamesp(g_TOMsgWindows[id]);
        } else {
            g_TOMsgWindows[id]->draw(g_TOMsgWindows[id]);
        }
        if (g_TOMsgWindows[id]->hasInput == 1 && TOGetWindowStatus(id) == 2 && g_TOMsgWindows[id]->inputMode == MESSAGE_INPUT_CHOICE) {
            TODrawSelectCursor(id);
        }
    }
}

extern TextItem g_TOTextItem;
void TODrawBoxXYWHC2(int x, int y, int w, int h, u32 c0, u32 c1);

void TODrawSelectCursor(int i)
{
    TextItem *p = &g_TOTextItem;

    memset(p, 0, 0x14);
    if (g_TOMsgWindows[i]->state == 2) {
        if (g_TOMsgSelects[i]->state == 0) {
            g_TOMsgSelects[i]->state = 1;
        }
    }
    if (g_TOMsgSelects[i]->state == 1) {
        p->col.c[0] = 0x70;
        p->col.c[1] = 0x70;
        p->col.c[2] = 0x10;
        p->col.c[3] = 0x80;
        p->box.x0 = g_TOMsgWindows[i]->box.x0 + g_TOMsgSelects[i]->entries[g_TOMsgSelects[i]->cursor].x;
        p->box.y0 = g_TOMsgWindows[i]->box.y0 + g_TOMsgSelects[i]->entries[g_TOMsgSelects[i]->cursor].y - 2;
        p->box.x1 = p->box.x0 + g_TOMsgSelects[i]->entries[g_TOMsgSelects[i]->cursor].width;
        p->box.y1 = p->box.y0 + 2;
        if (g_TOMsgWindows[i]->inputMode == MESSAGE_INPUT_NUMBER) {
            if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                TODrawBoxXYWHC2(p->box.x0, p->box.y0 - 0x12, 0xC, 0x16, 0x80008080, 0x80008080);
            } else {
                TODrawBoxXYWHC2(p->box.x0, p->box.y0 - 0x12, 8, 0x14, 0x80008080, 0x80008080);
            }
        } else {
            TOMakePktShapeCursor(0, p->box.x0, p->box.y0 - 0x14);
        }
    }
}

void TOInitMessageCallBack(TOMsgWindow *m);

int TOSetMessageType(int i, int v)
{
    g_TOMsgWindows[i]->type = v & 0xF;
    if (v & 0x4000) {
        g_TOMsgWindows[i]->albhed = 0x4000;
    } else {
        g_TOMsgWindows[i]->albhed = 0;
    }
    if (v & 0x2000) {
        if (v & 0x8000) {
            g_TOMsgWindows[i]->fontMode = 3;
        } else {
            g_TOMsgWindows[i]->fontMode = 1;
        }
    } else {
        g_TOMsgWindows[i]->fontMode = 0;
    }
    if (v & 0x1000) {
        g_TOMsgWindows[i]->alwaysDraw = 1;
    } else {
        g_TOMsgWindows[i]->alwaysDraw = 0;
    }
    if (v & 0x400) {
        g_TOMsgWindows[i]->autoPage = 1;
    } else {
        g_TOMsgWindows[i]->autoPage = 0;
    }
    if (!((MsGetSaveMenu()->options.flags >> 8) & 1)) {
        g_TOMsgWindows[i]->alwaysDraw = 1;
    }
    if (g_TOMsgWindows[i]->type == 3) {
        if (v & 0x8000) {
            g_TOMsgWindows[i]->fontMode = 3;
        } else {
            g_TOMsgWindows[i]->fontMode = 1;
        }
    }
    TOInitMessageCallBack(g_TOMsgWindows[i]);
    return 0;
}

void TOSetMessageFunc(s32 i, s32 k)
{
    TOMsgWindow *m = g_TOMsgWindows[i];

    if (m->open != 0) {
        if (m->fn[k] != 0) {
            m->fn[5] = m->fn[k];
        }
    }
}

int TOGetWordCount(int id, u8 *s)
{
    int count = 0;
    while (*s >= 3) {
        switch (TOGetGroup(*s)) {
        case 4:
            count++;
            break;
        case 2:
            if (*s == 0x10 && (unsigned)(s[1] - 0x50) < 0x10)
                count += TOGetChangeMacroWordCount(id, s);
            if (*s == 0xB) count++;
            if (*s == 9 && s[1] >= 0xC0) count++;
            break;
        case 3:
            count += TOGetChangeMacroWordCount(id, s);
            break;
        }
        s = TOSkipCode(s);
    }
    return count;
}

int TOGetWordCountLimit(int id, u8 *s, int limit)
{
    int count = 0;
    while (*s > limit) {
        switch (TOGetGroup(*s)) {
        case 4:
            count++;
            break;
        case 2:
            if (*s == 0x10 && (unsigned)(s[1] - 0x50) < 0x10)
                count += TOGetChangeMacroWordCount(id, s);
            if (*s == 0xB) count++;
            if (*s == 9 && s[1] >= 0xC0) count++;
            break;
        case 3:
            count += TOGetChangeMacroWordCount(id, s);
            break;
        }
        s = TOSkipCode(s);
    }
    return count;
}

u8 *TOGetPageEndAddress(u8 *s)
{
    while (*s > 2) {
        s = TOSkipCode(s);
    }
    return s;
}

void TOSetNewPageMessage(int i)
{
    TOMsgWindow *m = g_TOMsgWindows[i];

    if (*m->text != 0) {
        m->initWindow(m);
    }
}

u8 *TOGetFontInfo(u8 *s, void *out)
{
    TOGlyphInfo *ci = out;
    int idx = 0;
    s16 base;

    if (g_TOMenuOpenFlag == 1) {
        if (TOGetFFXLang() == 0) {
            base = MsGetSaveConfigEnglish() != 0 ? 0x3D40 : 0x3C00;
        } else {
            base = 0x3C00;
        }
    } else {
        base = 0x3C00;
    }
    if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && (*s == 0x5C || *s == 0x5D || *s == 0x5E)) {
        idx = 0xA;
        ci->psm = 0x14;
        ci->tbp = base;
        ci->height = 0x12;
        ci->offsetY = 0;
        ci->width = idx;
        ci->u0 = ((idx % 0x12) / 2) * 0xE;
        ci->v0 = (idx / 0x12) * 0x12;
        ci->u1 = ci->u0 + 0xA;
        ci->v1 = ci->v0 + 0x12;
        ci->clut = 0;
        return s + 1;
    } else if (*s >= 0x2C) {
        u8 *tbl = TOGetFontWidthTblAdrs(TOGetInternationalBaseDicType());
        if (*s < 0x30) {
            idx = (*s++ - 0x2B) * 0xD0;
        }
        idx += *s - 0x30;
        ci->tbp = base;
        ci->psm = 0x14;
        if ((u32)(idx - 0xEA) < 0x1A) {
            ci->offsetY = 2;
        } else {
            ci->offsetY = 0;
        }
        ci->width = (s8)tbl[idx];
        ci->height = 0x12;
        ci->u0 = ((idx % 0x12) / 2) * 0xE;
        ci->v0 = (idx / 0x12) * 0x12;
        ci->u1 = ci->u0 + ci->width;
        ci->v1 = ci->v0 + 0x12;
        ci->clut = idx & 1;
        return s + 1;
    } else if (*s == 0x2A || *s == 0x2B) {
        u8 *tbl = TOGetFontWidthTblAdrs(1);
        idx = (*s - 0x2A) * 0xD0;
        idx += s[1] - 0x30;
        ci->tbp = 0x3D00;
        ci->offsetY = 0;
        ci->psm = 0x14;
        ci->width = (s8)tbl[idx];
        ci->height = 0x12;
        ci->u0 = ((idx % 0x12) / 2) * 0xE;
        ci->v0 = (idx / 0x12) * 0x12;
        ci->u1 = ci->u0 + ci->width;
        ci->v1 = ci->v0 + 0x12;
        ci->clut = idx & 1;
        return s + 2;
    } else if (*s == 0x28 || *s == 0x29) {
        u8 *tbl = TOGetFontWidthTblAdrs(2);
        idx = (*s - 0x28) * 0xD0;
        idx += s[1] - 0x30;
        ci->tbp = 0x3D00;
        ci->offsetY = 0;
        ci->psm = 0x14;
        ci->width = (s8)tbl[idx];
        ci->height = 0x12;
        ci->u0 = ((idx % 0x12) / 2) * 0xE;
        ci->v0 = (idx / 0x12) * 0x12;
        ci->u1 = ci->u0 + ci->width;
        ci->v1 = ci->v0 + 0x12;
        ci->clut = idx & 1;
        return s + 2;
    } else if (*s == 0x26 || *s == 0x27) {
        u8 *tbl = TOGetFontWidthTblAdrs(3);
        idx = (*s - 0x26) * 0xD0;
        idx += s[1] - 0x30;
        ci->tbp = 0x3D00;
        ci->offsetY = 0;
        ci->psm = 0x14;
        ci->width = (s8)tbl[idx];
        ci->height = 0x12;
        ci->u0 = ((idx % 0x12) / 2) * 0xE;
        ci->v0 = (idx / 0x12) * 0x12;
        ci->u1 = ci->u0 + ci->width;
        ci->v1 = ci->v0 + 0x12;
        ci->clut = idx & 1;
        return s + 2;
    }
    return s;
}

u8 *TOGetFontInfoInterMode(u8 *s, void *out, int mode)
{
    TOGlyphInfo *ci = out;
    int idx = 0;

    if (TOGetFFXLang() == 0 && mode == 0) {
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0 && (*s == 0x5C || *s == 0x5D || *s == 0x5E)) {
            idx = 0xA;
            ci->tbp = 0x3C00;
            ci->psm = 0x14;
            ci->height = 0x12;
            ci->offsetY = 0;
            ci->width = idx;
            ci->u0 = ((idx % 0x12) / 2) * 0xE;
            ci->v0 = (idx / 0x12) * 0x12;
            ci->u1 = ci->u0 + idx;
            ci->v1 = ci->v0 + 0x12;
            ci->clut = idx & 1;
            return s + 1;
        } else if (*s >= 0x2C) {
            u8 *tbl = TOGetFontWidthTblAdrs(0);
            if (*s < 0x30) {
                idx = (*s++ - 0x2B) * 0xD0;
            }
            idx += *s - 0x30;
            ci->tbp = 0x3C00;
            ci->psm = 0x14;
            if (idx >= 0xEA && idx < 0x104) {
                ci->offsetY = 2;
            } else {
                ci->offsetY = 0;
            }
            ci->width = (s8)tbl[idx];
            ci->height = 0x12;
            ci->u0 = ((idx % 0x12) / 2) * 0xE;
            ci->v0 = (idx / 0x12) * 0x12;
            ci->u1 = ci->u0 + ci->width;
            ci->v1 = ci->v0 + 0x12;
            ci->clut = idx & 1;
            return s + 1;
        }
    } else if (*s >= 0x2C) {
        u8 *tbl = TOGetFontWidthTblAdrs(4);
        idx = *s - 0x30;
        ci->tbp = 0x3D40;
        ci->psm = 0x14;
        ci->width = (s8)tbl[idx];
        ci->height = 0x12;
        ci->u0 = ((idx % 0x12) / 2) * 0xE;
        ci->v0 = (idx / 0x12) * 0x12;
        ci->u1 = ci->u0 + ci->width;
        ci->v1 = ci->v0 + 0x12;
        ci->clut = idx & 1;
        return s + 1;
    }
    return s;
}

u8 *TOGetFontWidthInterMode(u8 *s, int flags, int *width)
{
    return TOGetFontWidth(s, flags, width, TOGetInternationalBaseDicType());
}

u8 *TOGetFontWidthForLang(u8 *s, int flags, int *width, int d)
{
    if (TOGetFFXLang() == 0 && d == 0) {
        return TOGetFontWidth(s, flags, width, 0);
    }
    return TOGetFontWidth(s, flags, width, 4);
}

u8 *TOGetFontWidth(u8 *s, int flags, int *width, int dict)
{
    int w;

    if (*s >= 0x30) {
        w = ((s8 *)TOGetFontWidthTblAdrs(dict))[*s - 0x30];
    }
    if (*s >= 0x2C && *s < 0x30) {
        s8 *tbl = (s8 *)TOGetFontWidthTblAdrs(0);
        int idx = (*s - 0x2B) * 0xD0;
        idx -= 0x30;
        w = tbl[idx + s[1]];
    }
    if (*s >= 0x2A && *s < 0x2C) {
        s8 *tbl = (s8 *)TOGetFontWidthTblAdrs(1);
        int idx = (*s - 0x2A) * 0xD0;
        idx -= 0x30;
        w = tbl[idx + s[1]];
    }
    if (*s >= 0x28 && *s < 0x2A) {
        s8 *tbl = (s8 *)TOGetFontWidthTblAdrs(2);
        int idx = (*s - 0x28) * 0xD0;
        idx -= 0x30;
        w = tbl[idx + s[1]];
    }
    if (*s >= 0x26 && *s < 0x28) {
        s8 *tbl = (s8 *)TOGetFontWidthTblAdrs(3);
        int idx = (*s - 0x26) * 0xD0;
        idx -= 0x30;
        w = tbl[idx + s[1]];
    }
    if (flags == 0) {
        w += 2;
    }
    if (flags == 1 || flags == 3) {
        w += 4;
    }
    *width = w;
    if (*s >= 0x30) {
        s += 1;
    } else {
        s += 2;
    }
    return s;
}

int TOCountLineBreaks(u8 *s)
{
    int n = 0;

    while (*s) {
        if (*s == 0x10 && s[1] != 0xFF) {
            n++;
        }
        s = TOSkipCode(s);
    }
    return n;
}

s32 TOSetMessageAuto(s32 w, u8 *a, u8 *b) {
    TOMsgWindow **slot;
    TOMsgWindow *altWin;
    TOMsgWindow *win;
    TOMsgWindow *primaryWin;
    TOMsgWindow *initWin;
    s32 swapFlag;
    s32 swapFlag2;
    u8 *altText;

    altText = b;
    swapFlag = TOGetFFXLangSwapFlag();
    if ((swapFlag == 1) && (MsGetSaveConfigEnglish() == swapFlag)) {
        altText = ((g_TkMenuTutoActive ^ 1) == 0) ? a : altText;
    }
    slot = &g_TOMsgWindows[w];
    win = *slot;
    win->primaryText = a;
    win->alternateText = altText;
    win->primaryPage = a;
    win->alternatePage = altText;
    swapFlag2 = TOGetFFXLangSwapFlag();
    if ((swapFlag2 == 1) && (MsGetSaveConfigEnglish() == swapFlag2)) {
        altWin = *slot;
        altWin->messageStart = altWin->alternateText;
        altWin->pageStart = altWin->alternatePage;
    } else {
        primaryWin = g_TOMsgWindows[w];
        primaryWin->messageStart = primaryWin->primaryText;
        primaryWin->pageStart = primaryWin->primaryPage;
    }
    g_TOMsgWindows[w]->macroColumn = 0;
    if (MsGetSaveConfigCreditName() == 1) {
        g_TOMsgWindows[w]->creditName = 1;
    } else {
        g_TOMsgWindows[w]->creditName = 0;
    }
    initWin = g_TOMsgWindows[w];
    return initWin->initText(initWin);
}

int TOGetMessageWindowMode(void);
int TOGetChangeMacroWidth(int a, u8 *s, int b);
u8 *TOGetChangeMacroAddress(int a, u8 *s);

int TOSwapRenewMessage(TOMsgWindow *m)
{
    s16 w = 0;
    s16 h = 0;
    u8 *p;

    m->initText(m);
    p = m->pageStart;
    if (m->type == 0) {
        int cnt;
        s16 gx, gy;

        m->hidden = 0;
        cnt = TOGetWordCount(m->id, p);
        m->pageWords = cnt;
        m->shownWords = cnt;
        m->drawnWords = cnt;
        _TOGetMessageWH(m->id, p, &m->textW, &m->textH, m->fontMode, 1);
        if (TOGetMessageWindowMode() == 1) {
            gx = m->x + (m->w - m->textW) / 2;
            gy = 1;
        } else {
            gx = m->x + (m->w - m->textW) / 2;
            gy = m->y + (m->h - m->textH) / 2;
        }
        TOSetRectDirect(&m->box.x0, gx, gy, m->textW, m->textH);
        if (m->hasInput == 1) {
            _TOScanSelecterWH(m->id, m->pageStart, m->fontMode, 1);
        }
    } else {
        m->prefixWords = TOGetWordCountLimit(m->id, p, 3);
        m->totalWords = m->prefixWords;
        if (m->prefixWords > 0) {
            m->totalWords += TOGetWordCountLimit(m->id, g_TONameSeparatorMacro, 0);
        }
        if (m->creditName == 1) {
            p = _TOGetMessageWH(m->id, p, &w, &h, m->fontMode, m->albhed | 3);
            if (w > 0) {
                w += TOGetChangeMacroWidth(m->id, g_TONameSeparatorMacro, m->fontMode);
            }
            m->prefixWidth = w;
            _TOGetMessageWH(m->id, p, &m->textW, &m->textH, m->fontMode, m->albhed | 1);
            m->textW += w;
            m->shownWords = m->totalWords;
        } else {
            p = _TOGetMessageWH(m->id, p, &w, &h, m->fontMode, m->albhed | 3);
            _TOGetMessageWH(m->id, p, &m->textW, &m->textH, m->fontMode, m->albhed | 1);
        }
        TOSetRectDirect(&m->box.x0, (s16)(m->x + (m->w - m->textW) / 2), (s16)(m->y + (m->h - m->textH) / 2), m->textW, m->textH);
        m->pageWords = TOGetWordCount(m->id, m->pageStart);
        if (m->creditName == 1 && m->prefixWords > 0) {
            m->pageWords += TOGetWordCount(0, TOGetChangeMacroAddress(0, g_TONameSeparatorMacro));
        }
        if (m->prefixWords > 0) {
            if (m->creditName == 1) {
                if (m->pageWords == m->totalWords) {
                    m->hidden = 1;
                }
            } else {
                if (m->pageWords == m->prefixWords) {
                    m->hidden = 1;
                }
            }
        }
        m->shownWords = m->pageWords;
        m->drawnWords = m->pageWords;
        if (m->hasInput == 1) {
            _TOScanSelecterWH(m->id, m->pageStart, m->fontMode, 1);
        }
    }
    return 0;
}

void TOSetMessageText(int i, u8 *text)
{
    g_TOMsgWindows[i]->pageStart = text;
    g_TOMsgWindows[i]->text = TOGetPageEndAddress(text);
}

void TOSetMessageArea(int i, int x, int y, int w, int h)
{
    TOMsgWindow *m = g_TOMsgWindows[i];

    m->w = w;
    m->h = h;
    m->x = x;
    m->y = y;
    m->x1 = x + w;
    m->y1 = y + h;
}

void TOSetRectDirect(s16 *rect, int x, int y, int w, int h)
{
    rect[0] = x;
    rect[1] = y;
    rect[2] = x + w;
    rect[3] = y + h;
}

int TOGetTableKind2Byte7(int i)
{
    MessageInput *z = g_TOMsgSelects[i];

    if (z->state != 2) {
        return -1;
    }
    return z->choiceCount;
}

u8 *TOGetTableKind2Data(int i)
{
    MessageInput *z = g_TOMsgSelects[i];

    if (z->state != 2) {
        return 0;
    }
    return z->choices;
}

void TOGetPadStatus(void)
{
    int i;
    u16 mask;
    u16 *p_cur;
    u16 *p_trg;
    u16 *p_rep;
    u16 old12 = toPad.hold;
    u16 old22 = toPad.stickHold;

    toPad.hold = 0;
    toPad.trigger = 0;
    toPad.repeat = 0;
    toPad.stickHold = 0;
    toPad.stickTrigger = 0;
    toPad.stickRepeat = 0;
    if (toPad.scanRequest == 0 && toPad.b1 == 0) {
        return;
    }
    toPad.hold = TkGetControlerHist(0, 0, 0);
    toPad.trigger = toPad.hold & (old12 ^ toPad.hold);
    toPad.leftX = TkGetControlerAnalogHist(0, 0, 2, 0);
    toPad.leftY = TkGetControlerAnalogHist(0, 0, 3, 0);
    toPad.stickHold = toPad.hold & 0xFFF;
    if (toPad.leftY < 0x18) {
        toPad.stickHold |= 0x1000;
    }
    if (toPad.leftY > 0xE8) {
        toPad.stickHold |= 0x4000;
    }
    if (toPad.leftX < 0x18) {
        toPad.stickHold |= 0x8000;
    }
    if (toPad.leftX > 0xE8) {
        toPad.stickHold |= 0x2000;
    }
    toPad.stickTrigger = toPad.stickHold & (old22 ^ toPad.stickHold);
    if ((toPad.hold & 0xF000) == 0) {
        p_cur = &toPad.stickHold;
        p_trg = &toPad.stickTrigger;
        p_rep = &toPad.stickRepeat;
    } else {
        p_cur = &toPad.hold;
        p_trg = &toPad.trigger;
        p_rep = &toPad.repeat;
    }
    for (i = 0; i < 16; i++) {
        mask = 1 << i;
        if (mask == 0x800 || mask == 0x100) {
            continue;
        }
        if ((*p_trg & mask) && toPad.repeatTimer[i] == 0) {
            *p_rep |= mask;
        }
        if (!(*p_trg & mask)) {
            toPad.repeatTimer[i]++;
        }
        if (!(*p_cur & mask)) {
            toPad.repeatTimer[i] = 0;
        }
        if (toPad.repeatTimer[i] == 7) {
            *p_rep |= mask;
            toPad.repeatTimer[i] = 4;
        }
    }
    if ((toPad.hold & 0xF000) == 0) {
        toPad.hold = toPad.stickHold;
        toPad.trigger = toPad.stickTrigger;
        toPad.repeat = toPad.stickRepeat;
    } else {
        toPad.stickHold = toPad.hold;
        toPad.stickTrigger = toPad.trigger;
        toPad.stickRepeat = toPad.repeat;
    }
    toPad.scanRequest = 0;
}

void TOGetControlPadStatus(int i)
{
    TOMsgWindow *m = g_TOMsgWindows[i];

    if (m->state == 2) {
        m->handlePad(i);
    }
}

int TOGetMessageStatus(int i)
{
    return g_TOMsgWindows[i]->status;
}

void TOSetMessageStatus(s32 i, s16 v)
{
    g_TOMsgWindows[i]->status = v;
}

int TOGetTableKind(int i)
{
    return g_TOMsgSelects[i]->state;
}

void func_00205DD8(void) {
}

int TOGetMessageSizePackedStub(const char *text)
{
    return 0x640064;
}

int TOGetTextWidthInterMode(u8 *s)
{
    int total = 0;
    int w;

    while (*s) {
        s = TOGetFontWidthInterMode(s, 0, &w);
        total += w;
    }
    return total;
}

int TOGetMessageSizePackedFont(int font, u8 *text)
{
    s16 size[2];

    _TOGetMessageWH(font, text, &size[0], &size[1], 0, 0);
    return (size[1] << 16) | size[0];
}

int TOGetTextWidth(u8 *s, int d)
{
    int total = 0;
    int w;

    while (*s) {
        s = TOGetFontWidthForLang(s, 0, &w, d);
        total += w;
    }
    return total;
}

int TOGetMessageSizePacked(u8 *text)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    return (size[1] << 16) | size[0];
}

int TOGetMessageSizePackedFont2(int font, u8 *text)
{
    s16 size[2];

    _TOGetMessageWH(font, text, &size[0], &size[1], 0, 0);
    return (size[1] << 16) | size[0];
}

int TOGetEasyMesWHFontL(u8 *text, int *w, int *h)
{
    s16 size[2];

    _TOGetMessageWH(0, text, &size[0], &size[1], 0, 0);
    *w = size[0];
    *h = size[1];
    return 0;
}

s32 TOConvAlbhedWord(u8 *s, u8 *buf);
void TOSetMessageChoice(int a, int b, int c, int d, int e);

u8 *_TOGetMessageWH(int id, u8 *s, s16 *outW, s16 *outH, int fontMode, int scanMode)
{
    u8 buf[0x10];
    u8 numBuf[0x20];
    s16 subW;
    s16 subH;
    int charW;
    int maxW = 0;
    int maxH = 0;
    int curW = 0;
    int lineSp;
    int flagHi = scanMode & 0xFF00;
    int running = 1;
    int curH;
    int padFlag;

    scanMode &= 0xF; /* from here on where to stop, 0: at the end of the text, 1: of the page, 3: of the line */
    if (fontMode == 1 || fontMode == 3) {
        lineSp = 4;
    } else {
        lineSp = 2;
    }
    curH = lineSp + 18;
    padFlag = (fontMode == 3);
    do {
        switch (TOGetGroup(*s)) {
        case 4:
            if (id >= 0 && g_TOMsgWindows[id]->albhed == 0x4000) {
                TOConvAlbhedWord(s, buf);
                TOGetFontWidthInterMode(buf, fontMode, &charW);
            } else {
                TOGetFontWidthInterMode(s, fontMode, &charW);
            }
            curW += charW;
            break;
        case 1:
            if (padFlag == 1 && curW > 0) {
                curW += 5;
            }
            if (curW > maxW) {
                maxW = curW;
            }
            curW = 0;
            switch (*s) {
            case 0:
                if (curH > maxH) {
                    maxH = curH;
                }
                running = 0;
                break;
            case 1:
            case 2:
                if (curH > maxH) {
                    maxH = curH;
                }
                curH = lineSp + 18;
                if (scanMode != 0) {
                    running = 0;
                }
                break;
            case 3:
                curH += 18 + lineSp;
                if (scanMode == 3) {
                    if (curH > maxH) {
                        maxH = curH;
                        running = 0;
                    }
                }
                break;
            }
            break;
        case 2:
            if (*s == 7) {
                if (id >= 0 && s[1] == 0x38 && g_TOMsgWindows[id]->prefixWords == 0) {
                    g_TOMsgWindows[id]->centered = 1;
                }
                if ((s8)(s[1] - 0x40) >= 0) {
                    curW = (s[1] - 0x40) * 4;
                }
                if ((u8)(s[1] + 0x1F) < 0xF) {
                    curW += s[1] - 0xE0;
                }
            } else {
                if (*s == 0xE) {
                    if (s[1] == 0x40 && padFlag == 0) {
                        padFlag = 1;
                    }
                    if (s[1] == 0x41 && padFlag == 1 && curW > 0) {
                        curW += 5;
                        padFlag = 0;
                    }
                }
                if (*s == 0xB) {
                    curW += TOGetButtonIconWidth(s[1]);
                }
                if (*s == 0x10 && id >= 0) {
                    if (s[1] >= 0x50 && s[1] < 0x60) {
                        TOIntToMes(g_TOMsgSelects[id]->value, numBuf, s[1] - 0x4F, 1);
                        _TOGetMessageWH(id, numBuf, &subW, &subH, fontMode, 0);
                        g_TOMsgWindows[id]->hasInput = 1;
                        curW += subW;
                    }
                    if (!(flagHi & 0x100) && s[1] != 0xFF) {
                        g_TOMsgWindows[id]->hasInput = 1;
                    }
                }
            }
            break;
        case 3:
            curW += TOGetChangeMacroWidth(id, s, fontMode);
            break;
        }
        s = TOSkipCode(s);
    } while (running != 0);
    *outW = maxW;
    *outH = maxH - lineSp;
    return s;
}

void _TOScanSelecterWH(int id, u8 *s, int fontMode, int scanFlags)
{
    u8 numBuf[0x20];
    u8 buf[0x10];
    s16 subW;
    s16 subH;
    int charW;
    int mode = scanFlags & 0xF;
    int maxH = 0;
    int lineSp;
    MessageInputEntry *curEnt = 0;
    int curW = 0;
    int running = 1;
    int curH;
    int i;

    if (fontMode == 1 || fontMode == 3) {
        lineSp = 4;
    } else {
        lineSp = 2;
    }
    g_TOMsgSelects[id]->first = 0;
    g_TOMsgSelects[id]->limit = 0;
    curH = lineSp + 18;
    do {
        switch (TOGetGroup(*s)) {
        case 4:
            if (g_TOMsgWindows[id]->albhed == 0x4000) {
                TOConvAlbhedWord(s, buf);
                TOGetFontWidthInterMode(buf, fontMode, &charW);
            } else {
                TOGetFontWidthInterMode(s, fontMode, &charW);
            }
            curW += charW;
            break;
        case 1:
            if (curEnt != 0) {
                curEnt->width = curW - (u16)curEnt->x;
                curEnt = 0;
            }
            curW = 0;
            if (g_TOMsgWindows[id]->centered == 1) {
                _TOGetMessageWH(id, s + 1, &subW, &subH, fontMode, 3);
                curW = (g_TOMsgWindows[id]->box.x1 - g_TOMsgWindows[id]->box.x0 - subW) / 2;
            }
            switch (*s) {
            case 0:
                running = 0;
                break;
            case 1:
            case 2:
                curH = lineSp + 18;
                if (mode != 0) {
                    running = 0;
                }
                break;
            case 3:
                curH += 18 + lineSp;
                if (mode == 3) {
                    if (curH > maxH) {
                        maxH = curH;
                        running = 0;
                    }
                }
                break;
            }
            break;
        case 2:
            if (*s == 7) {
                _TOGetMessageWH(id, s + 2, &subW, &subH, fontMode, 3);
                if (s[1] == 0x38) {
                    curW = (g_TOMsgWindows[id]->box.x1 - g_TOMsgWindows[id]->box.x0 - subW) / 2;
                } else {
                    if (s[1] == 0x31) {
                        curW = (g_TOMsgWindows[id]->box.x1 - g_TOMsgWindows[id]->box.x0 - subW) / 2;
                    }
                    if ((s8)(s[1] - 0x40) >= 0) {
                        curW = (s[1] - 0x40) * 4;
                    }
                    if ((u8)(s[1] + 0x1F) < 0xF) {
                        curW += s[1] - 0xE0;
                    }
                }
            } else {
                if (*s == 0xB) {
                    curW += TOGetButtonIconWidth(s[1]);
                }
                if (*s == 0x10) {
                    if (s[1] >= 0x50 && s[1] < 0x60) {
                        TOIntToMes(g_TOMsgSelects[id]->value, numBuf, s[1] - 0x4F, 1);
                        _TOGetMessageWH(id, numBuf, &subW, &subH, fontMode, 0);
                        TOSetMessageChoice(id, s[1] - 0x4F, curW, curH, subW);
                        curW += subW;
                    } else {
                        if (curEnt != 0) {
                            curEnt->width = curW - (u16)curEnt->x;
                            curEnt = 0;
                        }
                        if (s[1] != 0xFF) {
                            g_TOMsgSelects[id]->limit++;
                            curEnt = &g_TOMsgSelects[id]->entries[s[1] - 0x30];
                            curEnt->flag = 1;
                            curEnt->width = 0;
                            curEnt->x = curW;
                            curEnt->y = curH;
                        }
                    }
                }
            }
            break;
        case 3:
            curW += TOGetChangeMacroWidth(id, s, fontMode);
            break;
        }
        s = TOSkipCode(s);
    } while (running != 0);
    g_TOMsgSelects[id]->maxWidth = 0;
    for (i = 0; i < g_TOMsgSelects[id]->limit; i++) {
        if (g_TOMsgSelects[id]->entries[i].width > g_TOMsgSelects[id]->maxWidth) {
            g_TOMsgSelects[id]->maxWidth = g_TOMsgSelects[id]->entries[i].width;
        }
    }
}

void TOSetMacroCommandBaseType(int r, int c, int v)
{
    g_TOMacroCmds[r][c]->baseType = v;
}

void TOSetMacroCommandNumber(int r, int c, MenuMacroValue v)
{
    g_TOMacroCmds[r][c]->value = v;
}

void TOBtlSetMacroCommandType(int r, int c, int v)
{
    g_TOMacroCmds[r][c]->baseType = v;
    g_TOMacroCmds[r][c]->type = v;
}

void TOBtlSetMacroCommandValue(int r, int c, MenuMacroValue v)
{
    g_TOMacroCmds[r][c]->value = v;
}

void TOMenuSetMacroCommandType(int r, int c, int v)
{
    g_TOMacroCmds[r][c]->type = v;
}

void TOMenuSetMacroCommandValue(int r, int c, MenuMacroValue v)
{
    g_TOMacroCmds[r][c]->value = v;
}

sptr TOGetMacroCommandValue(int r, int c)
{
    return g_TOMacroCmds[r][c]->value;
}

int MacroDic_Load(void)
{
    int i;

    g_TOMacroDicFile = (MacroDic *)TODVDFileReadAuto(0x12, 4);
    g_TOMacroDic[0] = g_TOMacroDicFile;
    for (i = 0; i < 16; i++) {
        if (g_TOMacroDicFile->sections[i] > 0) {
            g_TOMacroDic[0]->sections[i] = DISC_ADDR(g_TOMacroDicFile) + g_TOMacroDicFile->sections[i];
        } else {
            g_TOMacroDic[0]->sections[i] = 0;
        }
    }
    if (TOGetFFXLangSwapFlag() == 1) {
        MacroDic *p = (MacroDic *)TODVDFileReadAuto(4, 4);

        g_TOMacroDicFile = p;
        g_TOMacroDic[1] = p;
        for (i = 0; i < 16; i++) {
            if (g_TOMacroDicFile->sections[i] > 0) {
                *(g_TOMacroDic[1]->sections + i) = DISC_ADDR(g_TOMacroDicFile) + g_TOMacroDicFile->sections[i];
            } else {
                *(g_TOMacroDic[1]->sections + i) = 0;
            }
        }
    }
    NO_RESULT;
}

extern u8 g_TOMacroFallbackText[];
extern u8 g_TOMacroTextBuf[];
char *TOFuncMacroCmdValue(MenuMacroArg *arg);

u8 *TOGetChangeMacroAddress(int id, u8 *s)
{
    u8 macroCode[16];
    u8 *base;
    u8 *ret HOST_ONLY(= 0); /* not set in the original for commands 0x14, 0x15 and 0x18 */
    u8 *tbl;
    u16 off;
    u8 idx = s[1] - 0x30;

    switch (s[0]) {
    case 0x12:
        if (s[1] < 0x50) {
            if (g_TOMacroCmds[id][idx]->type == -1) {
                return g_TOMacroFallbackText;
            }
            if (g_TOMacroCmds[id][idx]->type == 0) {
                ret = (u8 *)g_TOMacroCmds[id][idx]->value;
            }
            if (g_TOMacroCmds[id][idx]->type == 1) {
                ret = (u8 *)TOFuncMacroCmdValue(g_TOMacroCmds[id][idx]);
            }
            if (g_TOMacroCmds[id][idx]->type == 2) {
                ret = (u8 *)TOFuncMacroCmdValue(g_TOMacroCmds[id][idx]);
            }
            if (g_TOMacroCmds[id][idx]->type == 0x33) {
                ret = TOStdGetItemName(g_TOMacroCmds[id][idx]->value);
                break;
            }
            if (g_TOMacroCmds[id][idx]->type == 0x34) {
                ret = TOStdGetWeaponName(g_TOMacroCmds[id][idx]->value);
                break;
            }
            if (g_TOMacroCmds[id][idx]->type == 0x35) {
                ret = TOGetComName(g_TOMacroCmds[id][idx]->value);
                break;
            }
            if (g_TOMacroCmds[id][idx]->type == 0x36) {
                ret = TOGetAbilityName(g_TOMacroCmds[id][idx]->value);
                break;
            }
            if (g_TOMacroCmds[id][idx]->type == 0x37) {
                BattleRewards *b;
                s16 total;

                MsFieldItemGetMes(g_TOMacroCmds[id][idx]->value);
                b = &btlgetdata_mes;
                total = 0;
                if (b->gil > 0) {
                    total++;
                }
                total += b->itemCount;
                total += b->hasKeyItem;
                total += b->equipmentCount;
                if (total != 1) {
                    return g_TOMacroFallbackText;
                }
                if (b->gil > 0) {
                    TOIntToMes(b->gil, g_TOMacroTextBuf, 0, 0);
                    ret = g_TOMacroTextBuf;
                    break;
                }
                if (b->itemCount > 0) {
                    ret = TOStdGetItemName(b->itemIds[0]);
                    break;
                }
                if (b->hasKeyItem > 0) {
                    ret = MsImportantName(b->keyItemId);
                    break;
                }
                if (b->equipmentCount > 0) {
                    ret = TOStdGetWeaponName(b->equipmentIds[0]);
                    break;
                }
            }
            if ((u8)g_TOMacroCmds[id][idx]->type >= 0x13 && (u8)g_TOMacroCmds[id][idx]->type <= 0x23) {
                g_TOMacroCmds[id][idx]->type += g_TOMacroCmds[id][idx]->value / 0xD0;
                g_TOMacroCmds[id][idx]->value %= 0xD0;
                macroCode[0] = g_TOMacroCmds[id][idx]->type;
                macroCode[1] = g_TOMacroCmds[id][idx]->value + 0x30;
                macroCode[2] = 0;
                ret = TOGetChangeMacroAddress(id, macroCode);
            }
            if ((u8)g_TOMacroCmds[id][idx]->type >= 0x2B && (u8)g_TOMacroCmds[id][idx]->type <= 0x32) {
                TOIntToMes(g_TOMacroCmds[id][idx]->value, g_TOMacroTextBuf, g_TOMacroCmds[id][idx]->type - 0x2A, 0);
                ret = g_TOMacroTextBuf;
            }
        } else {
            tbl = g_TOChangeMacroTablePtr;
            off = ((u16 (*)[2])tbl)[s[1] - 0x50][g_TOMsgWindows[id]->macroColumn];
            ret = tbl + off;
        }
        break;
    case 0x13:
        ret = TOGetSaveChrName(idx);
        break;
    case 0x14:
    case 0x15:
    case 0x18:
        break;
    case 0x16:
    case 0x17: {
        BattleItemData *item = MsGetRomItem(idx, &base);
        ret = (u8 *)(base + (u16)item->action.name.parts[0].offset);
        break;
    }
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        tbl = DISC_PTR(u8, (g_TOMacroDic[MsGetSaveConfigEnglish()]->sections - 19)[s[0]]);
        off = ((u16 (*)[2])tbl)[idx][g_TOMsgWindows[id]->macroColumn];
        ret = tbl + off;
        break;
    case 0x23:
        ret = MsImportantName(idx);
        break;
    case 0x10:
        if ((u8)(s[1] - 0x50) < 8) {
            g_TOMsgSelects[id]->value = TOIntToMes(g_TOMsgSelects[id]->value, g_TOMacroTextBuf, s[1] - 0x4F, 1);
            ret = g_TOMacroTextBuf;
        } else {
            ret = 0;
        }
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

u16 *MacroDic_Section(int a, int b)
{
    /* ids start at 19 */
    return DISC_PTR(u16, (g_TOMacroDic[b]->sections - 19)[a]);
}

u16 *MacroDic_SaveDicSection(int i)
{
    return DISC_PTR(u16, g_TOMacroDic[i]->sections[11]);
}

int TOGetChangeMacroWordCount(int a, u8 *b)
{
    int n = 0;
    u8 *s = TOGetChangeMacroAddress(a, b);

    if (s == 0) {
        return 0;
    }
    while (*s != 0) {
        if (TOGetGroup(*s) == 3) {
            n += TOGetChangeMacroWordCount(a, s);
        }
        if (*s >= 0x26) {
            n++;
        }
        s = TOSkipCode(s);
    }
    return n;
}

int TOGetChangeMacroWidth(int a, u8 *b, int flags)
{
    int w = 0;
    int n = 0;
    u8 *s = TOGetChangeMacroAddress(a, b);

    if (s == 0) {
        return 0;
    }
    while (*s != 0) {
        if (TOGetGroup(*s) == 3) {
            n += TOGetChangeMacroWidth(a, s, flags);
            s = TOSkipCode(s);
        } else if (*s == 7 && (u8)(s[1] - 0xE1) < 0xF) { /* 0xE1..0xEF */
            n += s[1] - 0xE0;
            s = TOSkipCode(s);
        } else {
            s = TOGetFontWidthInterMode(s, flags, &w);
            n += w;
        }
    }
    return n;
}

int TODrawChangeMacroLimit(int id, u8 *s, TextItem *item, int count, int limit)
{
    memset(g_TOGlyphInfo, 0, 0x20);
    s = TOGetChangeMacroAddress(id, s);
    if (s == 0) {
        return 0;
    }
    while (*s != 0 && count < limit) {
        if (*s == 7) {
            if (s[1] >= 0xE0 && s[1] < 0xF0) {
                item->box.x0 += s[1] - 0xE0;
            }
            s = TOSkipCode(s);
        } else if (TOGetGroup(*s) == 3) {
            count = TODrawChangeMacroLimit(id, s, item, count, limit);
            s = TOSkipCode(s);
        } else {
            TOGetFontInfo(s, g_TOGlyphInfo);
            count++;
            TOMakePktFont1612(item, g_TOGlyphInfo);
            s = TOSkipCode(s);
        }
    }
    return count;
}

void TODrawChangeMacro2(TOMsgWindow *m, u8 *s, TextItem *item)
{
    memset(g_TOGlyphInfo, 0, 0x20);
    s = TOGetChangeMacroAddress(m->id, s);
    if (s == 0) {
        return;
    }
    while (*s != 0 && m->wordIndex < m->shownWords) {
        if (*s == 7) {
            if (s[1] >= 0xE0 && s[1] < 0xF0) {
                item->box.x0 += s[1] - 0xE0;
            }
            s = TOSkipCode(s);
        } else if (TOGetGroup(*s) == 3) {
            TODrawChangeMacro2(m, s, item);
            s = TOSkipCode(s);
        } else {
            TOGetFontInfo(s, g_TOGlyphInfo);
            TOMakePktFont1612(item, g_TOGlyphInfo);
            s = TOSkipCode(s);
            m->wordIndex++;
            if (m->wait == 0 && m->speed == 0 && m->shownWords < m->pageWords) {
                m->shownWords++;
            }
        }
    }
}

void TODrawMovieChangeMacro2(TOMsgWindow *m, u8 *s, TextItem *item)
{
    memset(g_TOGlyphInfo, 0, 0x20);
    s = TOGetChangeMacroAddress(m->id, s);
    if (s == 0) {
        return;
    }
    while (*s != 0 && m->wordIndex < m->shownWords) {
        if (*s == 7) {
            if (s[1] >= 0xE0 && s[1] < 0xF0) {
                item->box.x0 += s[1] - 0xE0;
            }
            s = TOSkipCode(s);
        } else if (TOGetGroup(*s) == 3) {
            TODrawChangeMacro2(m, s, item);
            s = TOSkipCode(s);
        } else {
            TOGetFontInfo(s, g_TOGlyphInfo);
            TOMakePktMovieFont1612(item, g_TOGlyphInfo);
            s = TOSkipCode(s);
            m->wordIndex++;
            if (m->wait == 0 && m->speed == 0 && m->shownWords < m->pageWords) {
                m->shownWords++;
            }
        }
    }
}

char *TOFuncMacroCmdValue(MenuMacroArg *arg)
{
    char buf[0x20];
    char *s;
    char *d;
    int n;
    int i;

    sprintf(buf, g_TOMacroCmdValueFmt, (s32)arg->value);
    n = strlen(buf);
    s = buf;
    d = g_TONumberFmtBuf;
    for (i = 0; n > 0; i++, n--) {
        if (n % 3 == 0 && i > 0 && arg->type == 2) { /* type 2: with separators */
            *d++ = 0x46;
        }
        *d++ = *s++;
    }
    *d = 0;
    return g_TONumberFmtBuf;
}

int TOGetMessageInputCursor(int i)
{
    if (g_TOMsgWindows[i]->hasInput == 1) {
        MessageInput *z = g_TOMsgSelects[i];

        if (z->state > 0) {
            return z->cursor;
        }
    }
    return -1;
}
