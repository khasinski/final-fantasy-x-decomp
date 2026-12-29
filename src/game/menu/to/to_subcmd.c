/* tu_262 0x2362b8-0x237888: low; ~TOMenuDrawYesNoWindow (config/tu_map.tsv) */
/* Two shared windows of the menu. The first is a centered message box, with two answers to choose from or only a
 * text; its input is handled in tk_yesno.c. The second is the row of commands at the top of a menu screen: left
 * and right move the cursor, L1 and R1 change the character or aeon, and a second row can slide out beside the chosen
 * command. Item, aeon, Overdrive and shop screens use it. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_popup.h"
#include "ffx/op_pad.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_sound.h"

enum { PROMPT_ICON = 1, PROMPT_ANIMATED = 2 };

void TOMkpBaseMesFontL(int id, void *text, int x, int y);

void TOMenuDrawYesNoWindow(Task *window)
{
    s16 w;
    s16 h;
    int textH;
    int icon_dx = 0;
    int icon_dy = 0;
    int choiceW = 0;
    int text_dx;
    int text_dy;
    int wx;
    int wy;
    int x;
    int y;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    _TOGetMessageWH(0, window->message, &w, &h, 0, 0);
    textH = h;
    if (window->data.prompt.first != 0) {
        u16 firstW;
        s16 secondW;
        h += 0x30;
        firstW = TkMenuDraw1612WidthHeight(window->data.prompt.first, 0);
        secondW = TkMenuDraw1612WidthHeight(window->data.prompt.second, 0);
        choiceW = secondW;
        if (secondW < firstW) {
            choiceW = (s16)firstW;
        }
    }
    text_dx = 8;
    text_dy = 8;
    w += 0x10;
    h += 0x10;
    if (window->data.prompt.style != 0) {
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
    wx = (MENU_SCREEN_W - w) / 2;
    wy = (MENU_SCREEN_H - h) / 2 + window->data.prompt.offsetY;
    TOMkpWindowPlain(wx, wy, w, h);
    x = wx + icon_dx;
    y = wy + icon_dy;
    if (window->data.prompt.style == PROMPT_ICON) {
        TOMkpShapeXY(MENU_SHAPE_A2(MENU_SHAPE_PROMPT_ICON), x, y);
    }
    if (window->data.prompt.style == PROMPT_ANIMATED) {
        TOSeqStartScene(TO_SEQ_MENU, g_TOMenuYesNoSeqScene7);
        TOSeqSetScenePosByName(TO_SEQ_MENU, g_TOMenuYesNoSeqScene7, wx, wy);
    }
    x = wx + text_dx;
    y = wy + text_dy;
    TOMkpBaseMesFontL(0, window->message, x, y);
    if (window->data.prompt.first != 0) {
        x = (MENU_SCREEN_W - choiceW) / 2;
        wy = y + textH;
        y = wy + 8;
        TOMkpBaseMesFontPlain(window->data.prompt.first, x, y);
        if (window->selection == 0) {
            TOMakePktShapeCursor(TO_CURSOR_HAND, x, y);
        }
        y = wy + 0x1A;
        TOMkpBaseMesFontPlain(window->data.prompt.second, x, y);
        if (window->selection != 0) {
            TOMakePktShapeCursor(TO_CURSOR_HAND, x, y);
        }
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

int TOMenuYesNoWindowCanClose(Task *window) { return 1; }

/* A missing first label selects the message-only layer. The second choice
 * is highlighted initially when both labels are present. */
static inline Task *preparePrompt(u8 *text, u8 *first, u8 *second, int offsetY, int playSound)
{
    Task *window = TkMenuMainAllocWindow();

    g_TOMenuYesNoWindow = window;
    window->onRegister = 0;
    window->control.step = 0;
    window->update = TOMenuCtrlYesNoWindow;
    window->draw = TOMenuDrawYesNoWindow;
    window->canClose = TOMenuYesNoWindowCanClose;
    window->itemCount = 2;
    window->selection = 1;
    window->requiredSelections = 1;
    window->extent = 2;
    if (playSound) {
        window->playSound = 1;
    }
    if (first != 0) {
        window->layer = 2;
    } else {
        window->layer = 3;
    }
    window->message = text;
    window->data.prompt.first = first;
    window->data.prompt.second = second;
    window->data.prompt.offsetY = offsetY;
    return window;
}

Task *MenuSubCmd_OpenMain(u8 *text, u8 *first, u8 *second, int offsetY)
{
    Task *window = preparePrompt(text, first, second, offsetY, 1);
    window->data.prompt.waitForInput = 1;
    window->data.prompt.style = PROMPT_ICON;
    TkMenuMainRegistWindow(window);
    return window;
}

Task *MenuSubCmd_OpenMainA(u8 *text, u8 *first, u8 *second, int offsetY)
{
    Task *window = preparePrompt(text, first, second, offsetY, 0);
    window->data.prompt.waitForInput = 0;
    window->data.prompt.style = PROMPT_ICON;
    TkMenuMainRegistWindow(window);
    return window;
}

Task *MenuSubCmd_OpenMainB(u8 *text, u8 *first, u8 *second, int offsetY)
{
    Task *window = preparePrompt(text, first, second, offsetY, 1);
    window->data.prompt.waitForInput = 1;
    window->data.prompt.style = PROMPT_ANIMATED;
    TkMenuMainRegistWindow(window);
    return window;
}

Task *MenuSubCmd_OpenMainC(u8 *text, u8 *first, u8 *second, int offsetY)
{
    Task *window = preparePrompt(text, first, second, offsetY, 1);
    window->data.prompt.waitForInput = 0;
    window->data.prompt.style = PROMPT_ANIMATED;
    TkMenuMainRegistWindow(window);
    return window;
}

void TOMenuCloseYesNoWindow(void)
{
    if (g_TOMenuYesNoWindow != 0) {
        if (g_TOMenuYesNoWindow->data.prompt.style == PROMPT_ANIMATED) {
            TOSeqStopScene(TO_SEQ_MENU, g_TOMenuYesNoSeqScene7);
        }
        g_TOMenuYesNoWindow->closeRequested = 1;
        g_TOMenuYesNoWindow = 0;
    }
}

Task *TkMenuOpenSubCmdWindow(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMain(text, first, second, 0); }

Task *MenuSubCmd_OpenA(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMainA(text, first, second, 0); }

Task *MenuSubCmd_OpenB(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMainB(text, first, second, 0); }

Task *MenuSubCmd_OpenC(u8 *text, u8 *first, u8 *second) { return MenuSubCmd_OpenMainC(text, first, second, 0); }

Task *TkMenuOpenSubCmdWindow2(u8 *text, u8 *first, u8 *second, int offsetY) { return MenuSubCmd_OpenMain(text, first, second, offsetY); }

Task *TOMenuGetYesNoWindow(void) {
    return g_TOMenuYesNoWindow;
}

/* Index the non-leading fields in words so EE GCC adds the field offset
 * before scaling the index, as in the original list renderer. */
#define CHOICE_HELP(window, index) ((window)->data.list.choices.words[(index) * MENU_CHOICE_STRIDE + MENU_CHOICE_HELP].text)
#define CHOICE_WIDTH(window, index) ((window)->data.list.choices.words[(index) * MENU_CHOICE_STRIDE + MENU_CHOICE_WIDTH].width)

int TkMenuRefreshSubCmdHelp(void)
{
    Task *window = g_TkMenuSubCmdWindow0;

    if (window != 0) {
        TkMenuSetHelpMessage(CHOICE_HELP(window, window->selection));
    }
    NO_RESULT;
}

enum {
    ROW_INIT, ROW_RESTART, ROW_WAIT, ROW_ARM, ROW_REARM, ROW_INPUT,
    ROW_ACCEPT, ROW_ACCEPTED, ROW_CANCEL, ROW_DISPATCH_CANCEL,
    ROW_FINISH_CANCEL, ROW_CANCELLED,
    ROW_RESUME = 14, ROW_RESUME_WAIT, ROW_RESUME_END
};

enum {
    ROW_OPEN = 0x1000,
    ROW_MARGIN = 48,
    ROW_INSET = 12,
    ROW_MIN_GAP = 32,
    ROW_MAX_GAP = 128,
    ROW_CURSOR_ENTRY = 15 /* the secondary row uses entry 14 */
};

/* Confirmation records the result on the next update. Cancellation runs
 * the last two steps in the same update once it reaches ROW_CANCEL. */
void MenuSubCmd_FlipWindowCtrl(Task *window)
{
    s32 *statePtr;
    u16 hold;
    u16 repeat;
    u16 trigger;
    int state;
    int accepted;

    hold = TOMenuGetControlPad();
    repeat = TOMenuGetControlPadRep();
    trigger = TOMenuGetControlPadTrg();
    window->transition += window->transitionStep;
    if (window->transition > ROW_OPEN) {
        window->transition = ROW_OPEN;
    }
    if (window->transition < 0) {
        window->transition = 0;
    }
    state = window->state;
    statePtr = &window->state;
again:
    {
        switch (state) {
        case ROW_INIT:
            TkMenuSetHelpMessage(CHOICE_HELP(window, window->selection));
            *statePtr = ROW_WAIT;
            break;
        case ROW_RESTART:
            TkMenuSetHelpMessage(CHOICE_HELP(window, window->selection));
            *statePtr = ROW_WAIT;
            break;
        case ROW_WAIT:
            *statePtr = ROW_ARM;
            break;
        case ROW_ARM:
            *statePtr = ROW_INPUT;
            break;
        case ROW_REARM:
            *statePtr = ROW_INPUT;
            break;
        case ROW_INPUT:
            if (window->transition != ROW_OPEN) {
                return;
            }
            if (trigger & OP_PAD_CIRCLE) {
                if (window->control.check != 0) {
                    accepted = window->control.check(window, window->selection, window->selectionStep);
                } else {
                    accepted = 1;
                }
                if (accepted != 0) {
                    PLAY_SE(MENU_SE_CURSOR);
                    *statePtr = ROW_ACCEPT;
                    break;
                }
                SndSepPlaySimple(MENU_SE_ERROR);
                return;
            } else if (trigger & OP_PAD_CROSS) {
                PLAY_SE(MENU_SE_CANCEL);
                *statePtr = ROW_CANCEL;
                break;
            } else if ((u16)window->itemCount >= 2) {
                if (repeat & OP_PAD_LEFT) {
                    PLAY_SE(MENU_SE_CURSOR);
                    window->selection -= 1;
                    if (window->selection < 0) {
                        window->selection = (u16)window->itemCount - 1;
                    }
                    TkMenuSetHelpMessage(CHOICE_HELP(window, window->selection));
                    return;
                } else if (repeat & OP_PAD_RIGHT) {
                    PLAY_SE(MENU_SE_CURSOR);
                    window->selection += 1;
                    if (window->selection >= (u16)window->itemCount) {
                        window->selection = 0;
                    }
                    TkMenuSetHelpMessage(CHOICE_HELP(window, window->selection));
                    return;
                }
            }
            if (window->switchMode == TK_SWITCH_PLAYER) {
                if (TkMenuGetPlayerListMax() < 2) {
                    return;
                }
                if (TkMenuGetPlayerSwitchEnabled() == 0) {
                    break;
                }
                if ((repeat & OP_PAD_L1) && hold == OP_PAD_L1) {
                    PLAY_SE(MENU_SE_CANCEL);
                    TkMenuSetPrevPlayer();
                    return;
                } else if ((repeat & OP_PAD_R1) && hold == OP_PAD_R1) {
                    PLAY_SE(MENU_SE_CANCEL);
                    TkMenuSetNextPlayer();
                    return;
                }
            } else if (window->switchMode == TK_SWITCH_SUMMON) {
                if (TkMenuGetSummonListMax() < 2) {
                    return;
                }
                if (TkMenuGetPlayerSwitchEnabled() == 0) {
                    break;
                }
                if ((repeat & OP_PAD_L1) && hold == OP_PAD_L1) {
                    PLAY_SE(MENU_SE_CANCEL);
                    TkMenuSetPrevSummon();
                    return;
                } else if ((repeat & OP_PAD_R1) && hold == OP_PAD_R1) {
                    PLAY_SE(MENU_SE_CANCEL);
                    TkMenuSetNextSummon();
                    return;
                }
            }
            break;
        case ROW_ACCEPT:
            window->selectionStep = 1;
            window->results[0] = window->selection;
            *statePtr = ROW_ACCEPTED;
            break;
        case ROW_CANCEL:
            window->selectionStep = -1;
            *statePtr = ROW_DISPATCH_CANCEL;
        case ROW_DISPATCH_CANCEL:
            state = ROW_FINISH_CANCEL;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        case ROW_FINISH_CANCEL:
            *statePtr = ROW_CANCELLED;
            break;
        case ROW_RESUME:
            *statePtr = ROW_RESUME_WAIT;
            break;
        case ROW_RESUME_WAIT:
            *statePtr = ROW_RESUME_END;
            break;
        case ROW_RESUME_END:
            *statePtr = ROW_REARM;
            break;
        case ROW_ACCEPTED:
        case ROW_CANCELLED:
        case 12:
        case 13:
        default:
            break;
        }
    }
}

void MenuSubCmd_DrawRow(Task *window)
{
    int spacing;
    int last;
    int windowX;
    int windowY;
    int open;
    int startX;
    int x;
    int barW;
    int clipX;
    int clipW;
    int y;
    int skipped;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    windowX = window->x;
    windowY = window->y;
    spacing = window->choiceSpacing;
    open = window->transition;
    skipped = 0;
    /* The parent collapses to the selected label while the child slides in. */
    barW = (window->width * open + (CHOICE_WIDTH(window, window->selection) + 2 * ROW_INSET) * (ROW_OPEN - open)) / ROW_OPEN;
    last = (u16)window->itemCount - 1;
    for (i = 0; i < window->selection; i++) {
        skipped += CHOICE_WIDTH(window, i) + spacing;
    }
    clipW = barW - 2 * ROW_INSET;
    clipX = windowX + ROW_INSET;
    y = windowY + 2;
    startX = (windowX * open + (windowX - skipped - (ROW_MARGIN - ROW_INSET)) * (ROW_OPEN - open)) / ROW_OPEN;
#if !defined(FFX_MSG_LEGACY) && !defined(FFX_TARGET_JP_INTL)
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
#endif
    if (window->data.list.hidePlate != 1) {
        TOMkpShapePair(MENU_SHAPE_PLACE_PLATE_A2, MENU_SHAPE_PLACE_PLATE_BAR_A2, windowX, windowY, window->width, 0x80101010, 0x80101010);
    }
    TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
    x = startX + ROW_MARGIN;
    for (i = 0; i <= last; i++) {
        int w;
        u8 *label;
        int enabled;
        int clut;

        w = CHOICE_WIDTH(window, i);
        label = window->data.list.choices.records[i].label;
        if (window->control.check != 0) {
            enabled = window->control.check(window, i, 0);
        } else {
            enabled = 1;
        }
        clut = (enabled == 0);
        TODrawScissorXYWH(clipX, 0, clipW, MENU_SCREEN_H - 1);
        TOMkpBaseMesFont(label, x, y, clut);
        /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
        EE_PROTO(int (*)(int, int, int, int), TODrawScissorXYWH)(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        if (i == window->selection) {
            if (window->selectionStep <= 0) {
                TOMakePktShapeCursor(TO_CURSOR_HAND, x, y);
                TOClearEntry(window->data.list.cursorOffset + ROW_CURSOR_ENTRY);
            } else {
                int labelW = TkMn2StringWidth(label);
                TOMoveEntry(window->data.list.cursorOffset + ROW_CURSOR_ENTRY, x, y, labelW);
                TOMenuSet(window->data.list.cursorOffset + ROW_CURSOR_ENTRY, 1);
                TOMkpWindowEntryBar(window->data.list.cursorOffset + ROW_CURSOR_ENTRY);
            }
        }
        x += w + spacing;
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void MenuSubCmd_DrawItems(Task *window)
{
    Task *parent;
    int last;
    int spacing;
    int x;
    int y;
    int i;

    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    parent = g_TkMenuSubCmdWindow0;
    last = (u16)window->itemCount - 1;
    spacing = window->choiceSpacing;
    y = parent->y + 2;
    x = parent->x + (parent->width * parent->transition +
        (CHOICE_WIDTH(parent, parent->selection) + 2 * ROW_INSET) * (ROW_OPEN - parent->transition)) / ROW_OPEN + ROW_MARGIN;
    for (i = 0; i <= last; i++) {
        int w;
        u8 *label;
        int enabled;

        TODrawScissorXYWH(window->x, 0, window->width, MENU_SCREEN_H - 1);
        w = CHOICE_WIDTH(window, i);
        label = window->data.list.choices.records[i].label;
        if (window->control.check != 0) {
            enabled = window->control.check(window, i, 0);
        } else {
            enabled = 1;
        }
        TOMkpBaseMesFont(label, x, y, enabled == 0);
        EE_PROTO(int (*)(int, int, int, int), TODrawScissorXYWH)(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        if (i == window->selection) {
            if (window->selectionStep <= 0) {
                if (window->transition == ROW_OPEN) {
                    TOMakePktShapeCursor(TO_CURSOR_HAND, x, y);
                    TOClearEntry(window->data.list.cursorOffset + ROW_CURSOR_ENTRY);
                }
            } else {
                int labelW = TkMn2StringWidth(label);
                TOMoveEntry(window->data.list.cursorOffset + ROW_CURSOR_ENTRY, x, y, labelW);
                TOMenuSet(window->data.list.cursorOffset + ROW_CURSOR_ENTRY, 1);
                TOMkpWindowEntryBar(window->data.list.cursorOffset + ROW_CURSOR_ENTRY);
            }
        }
        x += w + spacing;
    }
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
}

void MenuSubCmd_WindowInitNop(Task *window) {
}

int MenuSubCmd_SetBrush(Task *window) {
    TOMenuSet(window->data.list.cursorOffset + ROW_CURSOR_ENTRY, 0);
    return 1;
}

int MenuSubCmd_CursorAtTop(Task *window) { return window->transition < 1; }

Task *TkMenuOpenSubCmdWindowMain(MenuSelectionCheck check, u8 **labels, u8 **help, s32 count, s32 width, s32 mode)
{
    Task *window;
    s32 i;
    s32 total;
#if !defined(FFX_MSG_LEGACY) && !defined(FFX_TARGET_JP_INTL)
    s32 gaps;
#endif

    total = 0;
    window = TkMenuMainAllocWindow();
    window->onRegister = MenuSubCmd_WindowInitNop;
    window->update = MenuSubCmd_FlipWindowCtrl;
    window->draw = MenuSubCmd_DrawRow;
    window->canClose = MenuSubCmd_SetBrush;
    window->control.check = check;
    window->width = width;
    window->transition = ROW_OPEN;
    window->layer = 2;
    window->group = TK_GROUP_SUBMENU;
    window->switchMode = mode;
    window->itemCount = count;
    window->selection = 0;
    window->requiredSelections = 1;
    window->playSound = 1;
    window->transitionStep = 0;

    for (i = 0; i < count; i++) {
        u8 *label = *labels++;
        u8 *helpText = *help++;
        s32 labelW = TkMn2StringWidth(label);
        total += labelW;
        window->data.list.choices.records[i].label = label;
        CHOICE_HELP(window, i) = helpText;
        CHOICE_WIDTH(window, i) = labelW;
    }

    window->data.list.cursorOffset = 0;
    window->extent = total;
#if !defined(FFX_MSG_LEGACY) && !defined(FFX_TARGET_JP_INTL)
    gaps = (count - 1) * ROW_MIN_GAP + 2 * ROW_MARGIN;
    if (window->width < total + gaps) {
        window->width = total + gaps;
        if (window->width > 0x1F0) {
            window->width = 0x1F0;
        }
    }
#endif

    if (count >= 2) {
        int used = total + 2 * ROW_MARGIN;

        window->choiceSpacing = (window->width - used) / (count - 1);
        window->choiceSpacing = window->choiceSpacing < ROW_MIN_GAP ? ROW_MIN_GAP :
                                window->choiceSpacing > ROW_MAX_GAP ? ROW_MAX_GAP : window->choiceSpacing;
    } else {
        window->choiceSpacing = 0;
    }
    TkMenuMainRegistWindow(window);
    return window;
}

void TkMenuOpenSubCmdWindowStdWidth(MenuSelectionCheck check, u8 **labels, u8 **help, int count, int mode)
{
    g_TkMenuSubCmdWindow0 = TkMenuOpenSubCmdWindowMain(check, labels, help, count, 0x17D, mode);
    g_TkMenuSubCmdWindow0->x = 0x11;
    g_TkMenuSubCmdWindow0->y = 0x25;
}

Task *TkMenuOpenSubCmdWindowRect(MenuSelectionCheck check, u8 **labels, u8 **help, int count, int mode, int width)
{
    g_TkMenuSubCmdWindow0 = TkMenuOpenSubCmdWindowMain(check, labels, help, count, width, mode);
    g_TkMenuSubCmdWindow0->x = 0x11;
    g_TkMenuSubCmdWindow0->y = 0x25;
    return g_TkMenuSubCmdWindow0;
}

void MenuSubCmd_CenterX(Task *window) { window->x = (MENU_SCREEN_W - window->width) / 2; }

void MenuSubCmd_CenterOpen(void) {
    if (g_TkMenuSubCmdWindow0) {
        MenuSubCmd_CenterX(g_TkMenuSubCmdWindow0);
    }
}

Task *TkMenuOpenSubCmdWindowBeside(MenuSelectionCheck check, u8 **labels, u8 **help, int count, int mode)
{
    int width = 0x165;
    int x;

    if (g_TkMenuSubCmdWindow0 != 0) {
        width = g_TkMenuSubCmdWindow0->width;
        width -= 2 * ROW_INSET;
        width -= CHOICE_WIDTH(g_TkMenuSubCmdWindow0, g_TkMenuSubCmdWindow0->selection);
    }
    g_TkMenuSubCmdWindow1 = TkMenuOpenSubCmdWindowMain(check, labels, help, count, width, mode);
    g_TkMenuSubCmdWindow1->transition = 0;
    g_TkMenuSubCmdWindow1->layer = 3;
    g_TkMenuSubCmdWindow1->owner = 0;
    g_TkMenuSubCmdWindow1->canClose = MenuSubCmd_CursorAtTop;
    g_TkMenuSubCmdWindow1->draw = MenuSubCmd_DrawItems;
    if (g_TkMenuSubCmdWindow0 != 0) {
        x = g_TkMenuSubCmdWindow0->x + g_TkMenuSubCmdWindow0->width - g_TkMenuSubCmdWindow1->width;
    } else {
        x = ROW_MARGIN;
    }
    g_TkMenuSubCmdWindow1->data.list.hidePlate = 1;
    g_TkMenuSubCmdWindow1->x = x;
    g_TkMenuSubCmdWindow1->y = 0x25;
    g_TkMenuSubCmdWindow1->data.list.cursorOffset = -1;
    return g_TkMenuSubCmdWindow1;
}

void TkMenuSetSubCmdWindowCursor(int index) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->selectionStep = 1;
        g_TkMenuSubCmdWindow0->results[0] = index;
        g_TkMenuSubCmdWindow0->selection = index;
        g_TkMenuSubCmdWindow0->state = ROW_ACCEPT;
    }
}

void TkMenuRestartSubCmdWindow2(void) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->selectionStep = 0;
        g_TkMenuSubCmdWindow0->state = ROW_RESTART;
    }
}

void TkMenuRestartSubCmdWindow1(void) {
    if (g_TkMenuSubCmdWindow1) {
        g_TkMenuSubCmdWindow1->selectionStep = 0;
        g_TkMenuSubCmdWindow1->state = ROW_RESTART;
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

int MenuSubCmd_SetValue(int step) {
    if (g_TkMenuSubCmdWindow0) {
        g_TkMenuSubCmdWindow0->transitionStep = step;
    }
    NO_RESULT;
}

int MenuSubCmd_SetValue2(int step) {
    if (g_TkMenuSubCmdWindow1) {
        g_TkMenuSubCmdWindow1->transitionStep = step;
    }
    NO_RESULT;
}
