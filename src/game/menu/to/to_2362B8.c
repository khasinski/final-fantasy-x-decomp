/* tu_262 0x2362b8-0x237888: low; ~TOMenuDrawYesNoWindow (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

extern void TOMkpWindowPlain(int x, int y, int w, int h);
extern void TOMkpBaseMesFontL(int a, void *b, int c, int d);
/* DEBT(TYPE): this caller reserves v0 after drawing text. */
extern int _TOMkpBaseMesFontPlain(void *a, int b, int c) __asm__("TOMkpBaseMesFontPlain");
extern void TOMakePktShapeCursor(int a, int b, int c);
extern void TOSeqSetScenePosByName(int a, char *b, int c, int d);

void TOMenuDrawYesNoWindow(Task *t)
{
    s16 w;
    s16 h;
    int h0;
    register int icon_dx __asm__("$17") = 0; /* DEBT(REG): pin icon_dx to $s1 */
    int icon_dy = 0;
    int max_w = 0;
    int text_dx;
    int text_dy;
    int wx;
    int wy;
    int ty;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(0, t->message, &w, &h, 0, 0);
    h0 = h;
    if (t->data.prompt.first != 0) {
        u16 w0;
        s16 w1;
        h += 0x30;
        w0 = TkMenuDraw1612WidthHeight(t->data.prompt.first, 0);
        w1 = TkMenuDraw1612WidthHeight(t->data.prompt.second, 0);
        max_w = w1;
        if (w1 < w0) {
            max_w = (s16)w0;
        }
    }
    text_dx = 8;
    text_dy = 8;
    w += 0x10;
    h += 0x10;
    if (t->data.prompt.style != 0) {
        w += 0x24;
        icon_dx = 8;
        icon_dy = 8;
        text_dx = 0x2C;
        text_dy = 0xD;
        h += 0xA;
        if (h < 0x1E) {
            h = 0x1E;
        }
    }
    wx = (0x200 - w) / 2;
    wy = (0x1A0 - h) / 2 + t->data.prompt.offsetY;
    TOMkpWindowPlain(wx, wy, w, h);
    icon_dx = wx + icon_dx;
    ty = wy + icon_dy;
    if (t->data.prompt.style == 1) {
        TOMkpShapeXY(0xF3, icon_dx, ty);
    }
    if (t->data.prompt.style == 2) {
        TOSeqStartScene(1, g_TOMenuYesNoSeqScene7);
        TOSeqSetScenePosByName(1, g_TOMenuYesNoSeqScene7, wx, wy);
    }
    ty = wy + text_dy;
    TOMkpBaseMesFontL(0, t->message, wx + text_dx, ty);
    if (t->data.prompt.first != 0) {
        int ox = (0x200 - max_w) / 2;
        wy = ty + h0;
        ty = wy + 8;
        _TOMkpBaseMesFontPlain(t->data.prompt.first, ox, ty);
        if (t->selection == 0) {
            TOMakePktShapeCursor(0, ox, ty);
        }
        ty = wy + 0x1A;
        _TOMkpBaseMesFontPlain(t->data.prompt.second, ox, ty);
        if (t->selection != 0) {
            TOMakePktShapeCursor(0, ox, ty);
        }
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

int TOMenuYesNoWindowCanClose(Task *window) { return 1; }

Task *MenuSubCmd_OpenMain(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = TkMenuMainAllocWindow();

    g_TOMenuYesNoWindow = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = TOMenuCtrlYesNoWindow;
    t->draw = TOMenuDrawYesNoWindow;
    t->canClose = TOMenuYesNoWindowCanClose;
    t->itemCount = 2;
    t->selection = 1;
    t->requiredSelections = 1;
    t->extent = 2;
    t->playSound = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 1;
    t->data.prompt.style = 1;
    TkMenuMainRegistWindow(t);
    return t;
}

Task *MenuSubCmd_OpenMainA(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = TkMenuMainAllocWindow();

    g_TOMenuYesNoWindow = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = TOMenuCtrlYesNoWindow;
    t->draw = TOMenuDrawYesNoWindow;
    t->canClose = TOMenuYesNoWindowCanClose;
    t->itemCount = 2;
    t->selection = 1;
    t->extent = 2;
    t->requiredSelections = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 0;
    t->data.prompt.style = 1;
    TkMenuMainRegistWindow(t);
    return t;
}

Task *MenuSubCmd_OpenMainB(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = TkMenuMainAllocWindow();

    g_TOMenuYesNoWindow = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = TOMenuCtrlYesNoWindow;
    t->draw = TOMenuDrawYesNoWindow;
    t->canClose = TOMenuYesNoWindowCanClose;
    t->itemCount = 2;
    t->selection = 1;
    t->requiredSelections = 1;
    t->extent = 2;
    t->playSound = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 1;
    t->data.prompt.style = 2;
    TkMenuMainRegistWindow(t);
    return t;
}

Task *MenuSubCmd_OpenMainC(u8 *text, u8 *a, u8 *b, int c)
{
    Task *t = TkMenuMainAllocWindow();

    g_TOMenuYesNoWindow = t;
    t->onRegister = 0;
    t->control.step = 0;
    t->update = TOMenuCtrlYesNoWindow;
    t->draw = TOMenuDrawYesNoWindow;
    t->canClose = TOMenuYesNoWindowCanClose;
    t->itemCount = 2;
    t->selection = 1;
    t->requiredSelections = 1;
    t->extent = 2;
    t->playSound = 1;
    if (a != 0) {
        t->layer = 2;
    } else {
        t->layer = 3;
    }
    t->message = text;
    t->data.prompt.first = a;
    t->data.prompt.second = b;
    t->data.prompt.offsetY = c;
    t->data.prompt.waitForInput = 0;
    t->data.prompt.style = 2;
    TkMenuMainRegistWindow(t);
    return t;
}

void TOMenuCloseYesNoWindow(void)
{
    if (g_TOMenuYesNoWindow != 0) {
        if (g_TOMenuYesNoWindow->data.prompt.style == 2) {
            TOSeqStopScene(1, g_TOMenuYesNoSeqScene7);
        }
        g_TOMenuYesNoWindow->closeRequested = 1;
        g_TOMenuYesNoWindow = 0;
    }
}

Task *TkMenuOpenSubCmdWindow(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMain(text, first, second, 0); }

Task *MenuSubCmd_OpenA(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMainA(text, first, second, 0); }

Task *MenuSubCmd_OpenB(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMainB(text, first, second, 0); }

Task *MenuSubCmd_OpenC(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMainC(text, first, second, 0); }

Task *TkMenuOpenSubCmdWindow2(u8 *text, u8 *a, u8 *b, int c) { return MenuSubCmd_OpenMain(text, a, b, c); }

Task *TOMenuGetYesNoWindow(void) {
    return g_TOMenuYesNoWindow;
}

/* Index the non-leading fields in words so EE GCC adds the field offset
 * before scaling the index, as in the original list renderer. */
#define CHOICE_HELP(window, index) ((window)->data.list.choices.words[(index) * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP].text)
#define CHOICE_WIDTH(window, index) ((window)->data.list.choices.words[(index) * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH].width)

void TkMenuRefreshSubCmdHelp(void)
{
    Task *t = g_TkMenuSubCmdWindow0;

    if (t != 0) {
        TkMenuSetHelpMessage(CHOICE_HELP(t, t->selection));
    }
}

void MenuSubCmd_FlipWindowCtrl(Task *o)
{
    s32 *state;
    u16 a;
    u16 b;
    u16 c;
    int st;
    int r;

    a = TOMenuGetControlPad();
    b = TOMenuGetControlPadRep();
    c = TOMenuGetControlPadTrg();
    o->transition += o->transitionStep;
    if (o->transition > 0x1000) {
        o->transition = 0x1000;
    }
    if (o->transition < 0) {
        o->transition = 0;
    }
    st = o->state;
    state = &o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    {
        switch (st) {
        case 0:
            TkMenuSetHelpMessage(CHOICE_HELP(o, o->selection));
            *state = 2;
            break;
        case 1:
            TkMenuSetHelpMessage(CHOICE_HELP(o, o->selection));
            *state = 2;
            break;
        case 2:
            *state = 3;
            break;
        case 3:
            *state = 5;
            break;
        case 4:
            *state = 5;
            break;
        case 5:
            if (o->transition != 0x1000) {
                return;
            }
            if (c & 0x20) {
                if (o->control.check != 0) {
                    r = o->control.check(o, o->selection, o->selectionStep);
                } else {
                    r = 1;
                }
                if (r != 0) {
                    PLAY_SE(0x80000001);
                    *state = 6;
                    break;
                }
                SndSepPlaySimple(0x80000003);
                return;
            } else if (c & 0x40) {
                PLAY_SE(0x80000004);
                *state = 8;
                break;
            } else if ((u16)o->itemCount >= 2) {
                if (b & 0x8000) {
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    if (o->selection < 0) {
                        o->selection = (u16)o->itemCount - 1;
                    }
                    TkMenuSetHelpMessage(CHOICE_HELP(o, o->selection));
                    return;
                } else if (b & 0x2000) {
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                    if (o->selection >= (u16)o->itemCount) {
                        o->selection = 0;
                    }
                    TkMenuSetHelpMessage(CHOICE_HELP(o, o->selection));
                    return;
                }
            }
            if (o->b44 == 0) {
                if (TkMenuGetPlayerListMax() < 2) {
                    return;
                }
                if (TkMenuGetPlayerSwitchEnabled() == 0) {
                    break;
                }
                if ((b & 4) && a == 4) {
                    PLAY_SE(0x80000004);
                    TkMenuSetPrevPlayer();
                    return;
                } else if ((b & 8) && a == 8) {
                    PLAY_SE(0x80000004);
                    TkMenuSetNextPlayer();
                    return;
                }
            } else if (o->b44 == 1) {
                if (TkMenuGetSummonListMax() < 2) {
                    return;
                }
                if (TkMenuGetPlayerSwitchEnabled() == 0) {
                    break;
                }
                if ((b & 4) && a == 4) {
                    PLAY_SE(0x80000004);
                    TkMenuSetPrevSummon();
                    return;
                } else if ((b & 8) && a == 8) {
                    PLAY_SE(0x80000004);
                    TkMenuSetNextSummon();
                    return;
                }
            }
            break;
        case 6:
            o->selectionStep = 1;
            o->results[0] = o->selection;
            *state = 7;
            break;
        case 8:
            o->selectionStep = -1;
            *state = 9;
        case 9:
            st = 10;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 10:
            *state = 11;
            break;
        case 14:
            *state = 15;
            break;
        case 15:
            *state = 16;
            break;
        case 16:
            *state = 4;
            break;
        case 7:
        case 11:
        case 12:
        case 13:
        default:
            break;
        }
    }
}

void MenuSubCmd_DrawRow(Task *o)
{
    int spc;
    int cnt;
    int x0;
    int y0;
    int ratio;
    int base_x;
    int curx;
    int sc_w;
    int sc_x;
    int sc_w2;
    int ty;
    int sum;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    x0 = o->x;
    y0 = o->y;
    spc = o->choiceSpacing;
    ratio = o->transition;
    sum = 0;
    sc_w = (o->width * ratio + (CHOICE_WIDTH(o, o->selection) + 0x18) * (0x1000 - ratio)) / 0x1000;
    cnt = (u16)o->itemCount - 1;
    for (i = 0; i < o->selection; i++) {
        sum += CHOICE_WIDTH(o, i) + spc;
    }
    sc_w2 = sc_w - 0x18;
    sc_x = x0 + 0xC;
    ty = y0 + 2;
    base_x = (x0 * ratio + (x0 - sum - 0x24) * (0x1000 - ratio)) / 0x1000;
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    if (o->data.list.hidePlate != 1) {
        TOMkpShapePair(0xD8, 0xD9, x0, y0, o->width, 0x80101010, 0x80101010);
    }
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    curx = base_x + 0x30;
    for (i = 0; i <= cnt; i++) {
        int w;
        u8 *txt;
        int ok;
        int col;

        w = CHOICE_WIDTH(o, i);
        txt = o->data.list.choices.records[i].label;
        if (o->control.check != 0) {
            ok = o->control.check(o, i, 0);
        } else {
            ok = 1;
        }
        col = (ok == 0);
        TODrawScissorXYWH(sc_x, 0, sc_w2, 0x19F);
        TOMkpBaseMesFont(txt, curx, ty, col);
        ((int (*)(int, int, int, int))TODrawScissorXYWH)(0, 0, 0x1FF, 0x19F);
        if (i == o->selection) {
            if (o->selectionStep <= 0) {
                TOMakePktShapeCursor(0, curx, ty);
                TOClearEntry(o->data.list.cursorOffset + 0xF);
            } else {
                int tw = TkMn2StringWidth(txt);
                TOMoveEntry(o->data.list.cursorOffset + 0xF, curx, ty, tw);
                TOMenuSet(o->data.list.cursorOffset + 0xF, 1);
                TOMkpWindowEntryBar(o->data.list.cursorOffset + 0xF);
            }
        }
        curx += w + spc;
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void MenuSubCmd_DrawItems(Task *o)
{
    Task *p;
    int cnt;
    int spc;
    int curx;
    int ty;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    p = g_TkMenuSubCmdWindow0;
    cnt = (u16)o->itemCount - 1;
    spc = o->choiceSpacing;
    ty = p->y + 2;
    curx = p->x + (p->width * p->transition + (CHOICE_WIDTH(p, p->selection) + 0x18) * (0x1000 - p->transition)) / 0x1000 + 0x30;
    for (i = 0; i <= cnt; i++) {
        int w;
        u8 *txt;
        int ok;

        TODrawScissorXYWH(o->x, 0, o->width, 0x19F);
        w = CHOICE_WIDTH(o, i);
        txt = o->data.list.choices.records[i].label;
        if (o->control.check != 0) {
            ok = o->control.check(o, i, 0);
        } else {
            ok = 1;
        }
        TOMkpBaseMesFont(txt, curx, ty, ok == 0);
        ((int (*)(int, int, int, int))TODrawScissorXYWH)(0, 0, 0x1FF, 0x19F);
        if (i == o->selection) {
            if (o->selectionStep <= 0) {
                if (o->transition == 0x1000) {
                    TOMakePktShapeCursor(0, curx, ty);
                    TOClearEntry(o->data.list.cursorOffset + 0xF);
                }
            } else {
                int tw = TkMn2StringWidth(txt);
                TOMoveEntry(o->data.list.cursorOffset + 0xF, curx, ty, tw);
                TOMenuSet(o->data.list.cursorOffset + 0xF, 1);
                TOMkpWindowEntryBar(o->data.list.cursorOffset + 0xF);
            }
        }
        curx += w + spc;
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void MenuSubCmd_WindowInitNop(Task *window) {
}

int MenuSubCmd_SetBrush(Task *o) {
    TOMenuSet(o->data.list.cursorOffset + 0xF, 0);
    return 1;
}

int MenuSubCmd_CursorAtTop(Task *o) { return o->transition < 1; }

Task *TkMenuOpenSubCmdWindowMain(MenuSelectionCheck cb, u8 **labels, u8 **help, s32 cnt, s32 width, s32 mode)
{
    Task *o;
    s32 i;
    s32 total;
    s32 w;

    total = 0;
    o = TkMenuMainAllocWindow();
    o->onRegister = MenuSubCmd_WindowInitNop;
    o->update = MenuSubCmd_FlipWindowCtrl;
    o->draw = MenuSubCmd_DrawRow;
    o->canClose = MenuSubCmd_SetBrush;
    o->control.check = cb;
    o->width = width;
    o->transition = 0x1000;
    o->layer = 2;
    o->group = 3;
    o->b44 = mode;
    o->itemCount = cnt;
    o->selection = 0;
    o->requiredSelections = 1;
    o->playSound = 1;
    o->transitionStep = 0;

    for (i = 0; i < cnt; i++) {
        u8 *a = *labels++;
        u8 *b = *help++;
        s32 tw = TkMn2StringWidth(a);
        total += tw;
        o->data.list.choices.records[i].label = a;
        CHOICE_HELP(o, i) = b;
        CHOICE_WIDTH(o, i) = tw;
    }

    o->data.list.cursorOffset = 0;
    o->extent = total;
    w = (cnt - 1) * 0x20 + 0x60;
    if (o->width < total + w) {
        o->width = total + w;
        if (o->width > 0x1F0) {
            o->width = 0x1F0;
        }
    }

    if (cnt >= 2) {
        register s32 available __asm__("$2") = o->width; /* DEBT(REG): hold the available width in v0 for the division. */
        s32 s = total + 0x60;
        register s32 g __asm__("$3"); /* DEBT(REG): retain the spacing quotient in v1 through clamping. */
        available -= s;
        g = available / (cnt - 1);
        o->choiceSpacing = g;
        if ((u16)g >= 0x20) {
            if ((u16)g > 0x80) {
                goto set80; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            __asm__("" :: "r"(g)); /* DEBT(ORDER): keep the in-range quotient live through the upper bound check. */
            goto reg; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        g = 0x20;
        goto store; /* DEBT(GOTO): preserve ee-gcc CFG */
    set80:
        g = 0x80;
    store:
        o->choiceSpacing = g;
    } else {
        o->choiceSpacing = 0;
    }
reg:
    TkMenuMainRegistWindow(o);
    return o;
}

void TkMenuOpenSubCmdWindowStdWidth(MenuSelectionCheck a, u8 **b, u8 **c, int d, int e)
{
    g_TkMenuSubCmdWindow0 = TkMenuOpenSubCmdWindowMain(a, b, c, d, 0x17D, e);
    g_TkMenuSubCmdWindow0->x = 0x11;
    g_TkMenuSubCmdWindow0->y = 0x25;
}

Task *TkMenuOpenSubCmdWindowRect(MenuSelectionCheck a, u8 **b, u8 **c, int d, int e, int f)
{
    g_TkMenuSubCmdWindow0 = TkMenuOpenSubCmdWindowMain(a, b, c, d, f, e);
    g_TkMenuSubCmdWindow0->x = 0x11;
    g_TkMenuSubCmdWindow0->y = 0x25;
    return g_TkMenuSubCmdWindow0;
}

void MenuSubCmd_CenterX(Task *o) { o->x = (0x200 - o->width) / 2; }

void MenuSubCmd_CenterOpen(void) {
    if (g_TkMenuSubCmdWindow0) {
        MenuSubCmd_CenterX(g_TkMenuSubCmdWindow0);
    }
}

Task *TkMenuOpenSubCmdWindowBeside(MenuSelectionCheck a, u8 **b, u8 **c, int d, int e)
{
    int y = 0x165;
    int x;

    if (g_TkMenuSubCmdWindow0 != 0) {
        y = g_TkMenuSubCmdWindow0->width;
        y = y - 0x18; /* DEBT(ORDER): split found by the permuter */
        y -= CHOICE_WIDTH(g_TkMenuSubCmdWindow0, g_TkMenuSubCmdWindow0->selection);
    }
    g_TkMenuSubCmdWindow1 = TkMenuOpenSubCmdWindowMain(a, b, c, d, y, e);
    g_TkMenuSubCmdWindow1->transition = 0;
    g_TkMenuSubCmdWindow1->layer = 3;
    g_TkMenuSubCmdWindow1->owner = 0;
    g_TkMenuSubCmdWindow1->canClose = MenuSubCmd_CursorAtTop;
    g_TkMenuSubCmdWindow1->draw = MenuSubCmd_DrawItems;
    if (g_TkMenuSubCmdWindow0 != 0) {
        x = g_TkMenuSubCmdWindow0->x + g_TkMenuSubCmdWindow0->width - g_TkMenuSubCmdWindow1->width;
    } else {
        x = 0x30;
    }
    g_TkMenuSubCmdWindow1->data.list.hidePlate = 1;
    g_TkMenuSubCmdWindow1->x = x;
    g_TkMenuSubCmdWindow1->y = 0x25;
    g_TkMenuSubCmdWindow1->data.list.cursorOffset = -1;
    return g_TkMenuSubCmdWindow1;
}

void TkMenuSetSubCmdWindowCursor(int v) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->selectionStep = 1;
        g_TkMenuSubCmdWindow0->results[0] = v;
        g_TkMenuSubCmdWindow0->selection = v;
        g_TkMenuSubCmdWindow0->state = 6;
    }
}

void TkMenuRestartSubCmdWindow2(void) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->selectionStep = 0;
        g_TkMenuSubCmdWindow0->state = 1;
    }
}

void TkMenuRestartSubCmdWindow1(void) {
    if (g_TkMenuSubCmdWindow1) {
        g_TkMenuSubCmdWindow1->selectionStep = 0;
        g_TkMenuSubCmdWindow1->state = 1;
    }
}

void TkMenuCloseSubCmdWindow(void) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->closeRequested = 1;
        g_TkMenuSubCmdWindow0 = 0;
    }
}

void TkMenuCloseSubCmdWindow1(void) {
    if (g_TkMenuSubCmdWindow1) {
        g_TkMenuSubCmdWindow1->closeRequested = 1;
        g_TkMenuSubCmdWindow1 = 0;
    }
}

void MenuSubCmd_SetValue(int v) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->transitionStep = v;
    }
}

void MenuSubCmd_SetValue2(int v) {
    if (g_TkMenuSubCmdWindow1) {
        g_TkMenuSubCmdWindow1->transitionStep = v;
    }
}
