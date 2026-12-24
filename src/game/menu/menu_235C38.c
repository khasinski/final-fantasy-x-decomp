/* tu_261 0x235c38-0x2362b8: low; unk_235C38 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void TkMenuCtrlAskYesNoWindow(Task *window)
{
    s32 *state = &window->state;
    u16 trig;
    u16 held;
    int st;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    st = window->state;
again:
    {
        switch (st) {
        case 0:
            window->selection = 1;
            window->selectionStep = 0;
            if (window->data.prompt.first != 0) {
                *state = 1;
            } else if (window->data.prompt.waitForInput == 1) {
                *state = 2;
            } else {
                *state = 3;
            }
            return;
        case 1:
            if (trig & 0x20) {
                PLAY_SE(0x80000001);
                st = 4;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (trig & 0x40) {
                PLAY_SE(0x80000004);
                st = 6;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (held & 0x5000) {
                PLAY_SE(0x80000001);
                window->selection = window->selection == 0;
            }
            return;
        case 2:
            if (trig == 0) {
                return;
            }
            if (window->playSound != 0) {
                PLAY_SE(0x80000001);
            }
        case 3:
            *state = 4;
            return;
        case 4:
            window->selectionStep = 1;
            window->results[0] = window->selection;
            *state = 5;
            st = 5;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        case 6:
            window->results[0] = (window->selectionStep = 1);
            window->selection = 1;
            *state = 7;
            st = 7;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        case 5:
        case 7:
        default:
            return;
        }
    }
}

void TkMenuDrawEasyMes1612(u8 *text, int x, int y);
void TkMenuDrawEasyMes1612WithMacro(u8 *text, int key, int x, int y);

void TkMenuDrawAskYesNoWindow(Task *window)
{
    s32 width;
    s32 boxHeight;
    s32 textHeight;
    s32 choiceWidth;
    s32 x;
    s32 y;

    choiceWidth = 0;
    width = TkMenuDraw1612WidthHeight(window->message, 0);
    boxHeight = (u32)width >> 16;
    width &= 0xFFFF;
    textHeight = boxHeight;
    if (window->data.prompt.first != 0) {
        s32 firstWidth;
        s32 secondWidth;
        boxHeight = textHeight + 0x26;
        firstWidth = TkMenuDraw1612WidthHeight(window->data.prompt.first, 0) & 0xFFFF;
        secondWidth = TkMenuDraw1612WidthHeight(window->data.prompt.second, 0) & 0xFFFF;
        choiceWidth = secondWidth;
        if (secondWidth < firstWidth) {
            choiceWidth = firstWidth;
        }
    }
    x = (0x1DC - width) / 2;
    y = (0xC6 - boxHeight) / 2 + window->data.prompt.offsetY;
    if (TkMenuDrawWindow1612(x, y, width + 0x24, boxHeight + 0xA) != 0) {
        y += 5;
        TkMenuDrawEasyMes1612WithMacro(window->message, 0, x + 0x12, y);
        if (window->data.prompt.first != 0) {
            s32 choiceX = (0x1DC - choiceWidth) / 2;
            s32 textBottom = y + textHeight;
            s32 choiceY = textBottom + 8;

            TkMenuDrawEasyMes1612(window->data.prompt.first, choiceX, choiceY);
            if (window->selection == 0) {
                TkMenuDrawSp30(choiceX, choiceY, choiceWidth);
            }
            choiceY = textBottom + 0x17;
            TkMenuDrawEasyMes1612(window->data.prompt.second, choiceX, choiceY);
            if (window->selection != 0) {
                TkMenuDrawSp30(choiceX, choiceY, choiceWidth);
            }
        }
    }
    TkMenuDrawScissorClear();
}

int TkMenuAskYesNoWindowCanClose(Task *window) { return 1; }

Task *TkMenuOpenAskYesNoWindowMain(u8 *message, u8 *yes, u8 *no, s32 offsetY) {
    Task *window;

    window = TkMenuMainAllocWindow();
    g_TkMenuAskYesNoWindow = window;
    window->update = TkMenuCtrlAskYesNoWindow;
    window->draw = TkMenuDrawAskYesNoWindow;
    window->canClose = TkMenuAskYesNoWindowCanClose;
    window->onRegister = 0;
    window->control.step = 0;
    window->itemCount = 2;
    window->requiredSelections = window->selection = 1;
    window->extent = 2;
    if (yes != 0) {
        window->layer = 2;
    } else {
        window->layer = 3;
    }
    window->message = message;
    window->data.prompt.first = yes;
    window->data.prompt.second = no;
    window->data.prompt.offsetY = offsetY;
    TkMenuMainRegistWindow(window);
    return window;
}

void TkMenuCloseAskYesNoWindow(void)
{
    if (g_TkMenuAskYesNoWindow) {
        g_TkMenuAskYesNoWindow->closeRequested = 1;
        g_TkMenuAskYesNoWindow = 0;
    }
}

Task *TkMenuOpenAskYesNoWindow(u8 *message, u8 *yes, u8 *no) { return TkMenuOpenAskYesNoWindowMain(message, yes, no, 0); }

Task *TkMenuOpenAskYesNoWindow2(u8 *message, u8 *yes, u8 *no, int offsetY) { return TkMenuOpenAskYesNoWindowMain(message, yes, no, offsetY); }

Task *TkMenuGetAskYesNoWindow(void) {
    return g_TkMenuAskYesNoWindow;
}

void TOMenuCtrlYesNoWindow(Task *window)
{
    s32 *state = &window->state;
    u16 trig;
    u16 held;
    int st;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    st = window->state;
again:
    {
        switch (st) {
        case 0:
            window->selection = 1;
            window->selectionStep = 0;
            if (window->data.prompt.first != 0) {
                *state = 1;
            } else if (window->data.prompt.waitForInput == 1) {
                *state = 2;
            } else {
                *state = 3;
            }
            return;
        case 1:
            if (trig & 0x20) {
                if (window->playSound != 0) {
                    PLAY_SE(0x80000001);
                }
                st = 4;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (trig & 0x40) {
                PLAY_SE(0x80000004);
                st = 6;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            }
            if (held & 0x5000) {
                PLAY_SE(0x80000001);
                window->selection = window->selection == 0;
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
            window->selectionStep = 1;
            window->results[0] = window->selection;
            *state = 5;
            st = 5;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        case 6:
            window->results[0] = 1;
            window->selectionStep = -1;
            *state = 7;
            st = 7;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        case 5:
        case 7:
        default:
            return;
        }
    }
}

int TkMenuGetYesNoWindowHeight(Task *window)
{
    union { s16 low; s32 word; } width, height;

    _TOGetMessageWH(0, window->message, &width.low, &height.low, 0, 0);
    if (window->data.prompt.first != 0) {
        height.word += 0x30;
    }
    height.word += 0x10;
    if (window->data.prompt.style != 0) {
        height.word += 0xA;
        if (height.word < 30) {
            height.word = 30;
        }
    }
    return height.word;
}
