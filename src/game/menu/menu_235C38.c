/* tu_261 0x235c38-0x2362b8: low; unk_235C38 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void TkMenuCtrlAskYesNoWindow(Task *o)
{
    s32 *state = &o->state;
    u16 trig;
    u16 held;
    int st;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    st = o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    {
        switch (st) {
        case 0:
            o->selection = 1;
            o->selectionStep = 0;
            if (o->data.prompt.first != 0) {
                *state = 1;
            } else if (o->data.prompt.waitForInput == 1) {
                *state = 2;
            } else {
                *state = 3;
            }
            return;
        case 1:
            if (trig & 0x20) {
                PLAY_SE(0x80000001);
                st = 4;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (trig & 0x40) {
                PLAY_SE(0x80000004);
                st = 6;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (held & 0x5000) {
                PLAY_SE(0x80000001);
                o->selection = o->selection == 0;
            }
            return;
        case 2:
            if (trig == 0) {
                return;
            }
            if (o->playSound != 0) {
                PLAY_SE(0x80000001);
            }
        case 3:
            *state = 4;
            return;
        case 4:
            o->selectionStep = 1;
            o->results[0] = o->selection;
            *state = 5;
            st = 5;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 6:
            o->results[0] = (o->selectionStep = 1);
            o->selection = 1;
            *state = 7;
            st = 7;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 5:
        case 7:
        default:
            return;
        }
    }
}

void TkMenuDrawEasyMes1612(u8 *text, int x, int y);
void TkMenuDrawEasyMes1612WithMacro(u8 *text, int macro, int x, int y);

void TkMenuDrawAskYesNoWindow(Task *o)
{
    s32 w;
    s32 h2;
    s32 h;
    s32 w2;
    s32 x;
    s32 y;
    s32 tmp;

    w2 = 0;
    w = TkMenuDraw1612WidthHeight(o->message, 0);
    h2 = (u32)w >> 16;
    w &= 0xFFFF;
    h = h2;
    w &= 0xFFFF;
    if (o->data.prompt.first != 0) {
        s32 a;
        s32 b;
        h2 = h + 0x26;
        a = TkMenuDraw1612WidthHeight(o->data.prompt.first, 0) & 0xFFFF;
        b = TkMenuDraw1612WidthHeight(o->data.prompt.second, 0) & 0xFFFF;
        w2 = b;
        if (b < a) {
            w2 = a;
        }
    }
    tmp = (0xC6 - h2) / 2;
    x = (0x1DC - w) / 2;
    y = tmp + o->data.prompt.offsetY;
    if (TkMenuDrawWindow1612(x, y, w + 0x24, h2 + 0xA) != 0) {
        y += 5;
        TkMenuDrawEasyMes1612WithMacro(o->message, 0, x + 0x12, y);
        if (o->data.prompt.first != 0) {
            s32 x2 = (0x1DC - w2) / 2;
            s32 y0 = y + h;
            s32 y2 = y0 + 8;

            TkMenuDrawEasyMes1612(o->data.prompt.first, x2, y2);
            if (o->selection == 0) {
                TkMenuDrawSp30(x2, y2, w2);
            }
            y2 = y0 + 0x17;
            TkMenuDrawEasyMes1612(o->data.prompt.second, x2, y2);
            if (o->selection != 0) {
                TkMenuDrawSp30(x2, y2, w2);
            }
        }
    }
    TkMenuDrawScissorClear();
}

int TkMenuAskYesNoWindowCanClose(Task *window) { return 1; }

void TkMenuDrawAskYesNoWindow();
Task *TkMenuOpenAskYesNoWindowMain(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    Task *temp_2;

    temp_2 = TkMenuMainAllocWindow();
    g_TkMenuAskYesNoWindow = temp_2;
    temp_2->update = TkMenuCtrlAskYesNoWindow;
    temp_2->draw = TkMenuDrawAskYesNoWindow;
    temp_2->canClose = TkMenuAskYesNoWindowCanClose;
    temp_2->onRegister = 0;
    temp_2->control.step = 0;
    temp_2->itemCount = 2;
    temp_2->requiredSelections = temp_2->selection = 1;
    temp_2->extent = 2;
    if (arg1 != 0) {
        temp_2->layer = 2;
    } else {
        temp_2->layer = 3;
    }
    temp_2->message = arg0;
    temp_2->data.prompt.first = arg1;
    temp_2->data.prompt.second = arg2;
    temp_2->data.prompt.offsetY = arg3;
    TkMenuMainRegistWindow(temp_2);
    return temp_2;
}

void TkMenuCloseAskYesNoWindow(void)
{
    if (g_TkMenuAskYesNoWindow) {
        g_TkMenuAskYesNoWindow->closeRequested = 1;
        g_TkMenuAskYesNoWindow = 0;
    }
}

Task *TkMenuOpenAskYesNoWindow(u8 *a0, u8 *a1, u8 *a2) { return TkMenuOpenAskYesNoWindowMain(a0, a1, a2, 0); }

Task *TkMenuOpenAskYesNoWindow2(u8 *a0, u8 *a1, u8 *a2, int a3) { return TkMenuOpenAskYesNoWindowMain(a0, a1, a2, a3); }

Task *TkMenuGetAskYesNoWindow(void) {
    return g_TkMenuAskYesNoWindow;
}

void TOMenuCtrlYesNoWindow(Task *o)
{
    s32 *state = &o->state;
    u16 trig;
    u16 held;
    int st;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    st = o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
again:
    {
        switch (st) {
        case 0:
            o->selection = 1;
            o->selectionStep = 0;
            if (o->data.prompt.first != 0) {
                *state = 1;
            } else if (o->data.prompt.waitForInput == 1) {
                *state = 2;
            } else {
                *state = 3;
            }
            return;
        case 1:
            if (trig & 0x20) {
                if (o->playSound != 0) {
                    PLAY_SE(0x80000001);
                }
                st = 4;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (trig & 0x40) {
                PLAY_SE(0x80000004);
                st = 6;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            if (held & 0x5000) {
                PLAY_SE(0x80000001);
                o->selection = o->selection == 0;
            }
            return;
        case 2:
            if (trig == 0) {
                return;
            }
            PLAY_SE(0x80000001);
            st = 4;
            *state = st;
            return;
        case 3:
            *state = 4;
            return;
        case 4:
            o->selectionStep = 1;
            o->results[0] = o->selection;
            *state = 5;
            st = 5;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 6:
            o->results[0] = 1;
            o->selectionStep = -1;
            *state = 7;
            st = 7;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        case 5:
        case 7:
        default:
            return;
        }
    }
}

int TkMenuGetYesNoWindowHeight(Task *t)
{
    int w;
    int h;

    _TOGetMessageWH(0, t->message, (s16 *)&w, (s16 *)&h, 0, 0); /* DEBT(CAST): dimensions are held in word-sized slots */
    if (t->data.prompt.first != 0) {
        h += 0x30;
    }
    h += 0x10;
    if (t->data.prompt.style != 0) {
        h += 0xA;
        if (h < 30) {
            h = 30;
        }
    }
    return h;
}
