/* tu_261 0x235c38-0x2362b8: low; unk_235C38 (config/tu_map.tsv) */
/* Control of the question windows of the menu: a message with two answers. Up and down switch the answer, confirm
 * takes it, cancel refuses, and it starts on the second answer; without answers it only waits for a button or is done
 * at once. The file has two versions: a complete window (open, control, draw, close) that no other source file opens,
 * and the control function of the yes/no window of to_2362B8.c, used by shops and other screens. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/op_pad.h"
#include "ffx/menu_sound.h"

/* Task.state of the two yes/no windows */
enum {
    YES_NO_OPEN = 0,
    YES_NO_CHOOSE = 1,
    YES_NO_WAIT_BUTTON = 2, /* a message without a question */
    YES_NO_NO_WAIT = 3, /* the same, nobody has to press a button */
    YES_NO_ANSWER = 4,
    YES_NO_ANSWERED = 5,
    YES_NO_CANCEL = 6, /* counts as no */
    YES_NO_CANCELLED = 7
};

/* Task.selection of the yes/no windows */
enum { ANSWER_YES = 0, ANSWER_NO = 1 };

/* One step of the window. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuAskYesNo_Step(Task *window, int step, int trig, int held)
{
    s32 *state = &window->state;

    switch (step) {
    case YES_NO_OPEN:
        window->selection = ANSWER_NO;
        window->selectionStep = 0;
        if (window->data.prompt.first != 0) {
            *state = YES_NO_CHOOSE;
        } else if (window->data.prompt.waitForInput == 1) {
            *state = YES_NO_WAIT_BUTTON;
        } else {
            *state = YES_NO_NO_WAIT;
        }
        return;
    case YES_NO_CHOOSE:
        if (trig & OP_PAD_CIRCLE) {
            PLAY_SE(MENU_SE_CURSOR);
            MenuAskYesNo_Step(window, YES_NO_ANSWER, trig, held);
            return;
        }
        if (trig & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            MenuAskYesNo_Step(window, YES_NO_CANCEL, trig, held);
            return;
        }
        if (held & (OP_PAD_UP | OP_PAD_DOWN)) {
            PLAY_SE(MENU_SE_CURSOR);
            window->selection = window->selection == 0;
        }
        return;
    case YES_NO_WAIT_BUTTON:
        if (trig == 0) {
            return;
        }
        if (window->playSound != 0) {
            PLAY_SE(MENU_SE_CURSOR);
        }
    case YES_NO_NO_WAIT:
        *state = YES_NO_ANSWER;
        return;
    case YES_NO_ANSWER:
        window->selectionStep = 1;
        window->results[0] = window->selection;
        *state = YES_NO_ANSWERED;
        MenuAskYesNo_Step(window, YES_NO_ANSWERED, trig, held);
        return;
    case YES_NO_CANCEL:
        window->results[0] = (window->selectionStep = 1);
        window->selection = ANSWER_NO;
        *state = YES_NO_CANCELLED;
        MenuAskYesNo_Step(window, YES_NO_CANCELLED, trig, held);
        return;
    case YES_NO_ANSWERED:
    case YES_NO_CANCELLED:
    default:
        return;
    }
}

void TkMenuCtrlAskYesNoWindow(Task *window)
{
    u16 trig;
    u16 held;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    MenuAskYesNo_Step(window, window->state, trig, held);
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
            if (window->selection == ANSWER_YES) {
                TkMenuDrawSp30(choiceX, choiceY, choiceWidth);
            }
            choiceY = textBottom + 0x17;
            TkMenuDrawEasyMes1612(window->data.prompt.second, choiceX, choiceY);
            if (window->selection != ANSWER_YES) {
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

/* One step of the window. A step that goes on at once calls the function again; the compiler makes a jump of it. */
static inline void MenuYesNo_Step(Task *window, int step, int trig, int held)
{
    s32 *state = &window->state;

    switch (step) {
    case YES_NO_OPEN:
        window->selection = ANSWER_NO;
        window->selectionStep = 0;
        if (window->data.prompt.first != 0) {
            *state = YES_NO_CHOOSE;
        } else if (window->data.prompt.waitForInput == 1) {
            *state = YES_NO_WAIT_BUTTON;
        } else {
            *state = YES_NO_NO_WAIT;
        }
        return;
    case YES_NO_CHOOSE:
        if (trig & OP_PAD_CIRCLE) {
            if (window->playSound != 0) {
                PLAY_SE(MENU_SE_CURSOR);
            }
            MenuYesNo_Step(window, YES_NO_ANSWER, trig, held);
            return;
        }
        if (trig & OP_PAD_CROSS) {
            PLAY_SE(MENU_SE_CANCEL);
            MenuYesNo_Step(window, YES_NO_CANCEL, trig, held);
            return;
        }
        if (held & (OP_PAD_UP | OP_PAD_DOWN)) {
            PLAY_SE(MENU_SE_CURSOR);
            window->selection = window->selection == 0;
        }
        return;
    case YES_NO_WAIT_BUTTON:
        if (trig == 0) {
            return;
        }
        PLAY_SE(MENU_SE_CURSOR);
        *state = YES_NO_ANSWER;
        return;
    case YES_NO_NO_WAIT:
        *state = YES_NO_ANSWER;
        return;
    case YES_NO_ANSWER:
        window->selectionStep = 1;
        window->results[0] = window->selection;
        *state = YES_NO_ANSWERED;
        MenuYesNo_Step(window, YES_NO_ANSWERED, trig, held);
        return;
    case YES_NO_CANCEL:
        window->results[0] = ANSWER_NO;
        window->selectionStep = -1;
        *state = YES_NO_CANCELLED;
        MenuYesNo_Step(window, YES_NO_CANCELLED, trig, held);
        return;
    case YES_NO_ANSWERED:
    case YES_NO_CANCELLED:
    default:
        return;
    }
}

void TOMenuCtrlYesNoWindow(Task *window)
{
    u16 trig;
    u16 held;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    MenuYesNo_Step(window, window->state, trig, held);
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
