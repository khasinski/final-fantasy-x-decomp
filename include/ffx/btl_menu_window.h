#ifndef FFX_BTL_MENU_WINDOW_H
#define FFX_BTL_MENU_WINDOW_H

/* Battle command windows: numbers, and the steps that the pad functions have in common: _TOBtlGetMainPad, _TOBtlGetStdPad,
 * _TOGetPadStatusPrepare (to_btl_menu.c), _TOBtlGetLeftPad and _TOBtlGetRightPad (to_btl_command.c).
 * How they were divided in the original is not known, only that the text is the same. */

#include "ffx/battle_menu_ext.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_popup.h"

/* Message selection for measuring command names and labels. */
#if defined(FFX_MSG_LEGACY) || defined(FFX_TARGET_JP_INTL)
enum { BTL_COMMAND_MESSAGE_ID = 0 };
#else
enum { BTL_COMMAND_MESSAGE_ID = -1 };
#endif

/* Kinds of battle windows: the list that TOGetSaveWindow gives, the functions of TOBtlSetCallback and the place of
 * TOBtlSetWindowLayout. A command that opens a submenu holds its kind. 1 to 4 and 14 are lists of commands. Two kinds
 * with the same functions have the same name here, what makes them different is not known. */
enum {
    BTL_WINDOW_MAIN = 0,
    BTL_WINDOW_SUMMON = 5,
    BTL_WINDOW_ITEM = 6, BTL_WINDOW_ITEM_2 = 17,
    BTL_WINDOW_EQUIPMENT = 7, BTL_WINDOW_EQUIPMENT_2 = 15,
    BTL_WINDOW_CHANGE = 10,
    BTL_WINDOW_LEFT = 12, BTL_WINDOW_RIGHT = 13,
    BTL_WINDOW_PREPARE = 20,
    BTL_WINDOW_ALLIES = 9, BTL_WINDOW_ENEMIES = 11, BTL_WINDOW_STATUS = 18, /* only lists: the targets and the rows of the status window */
    BTL_WINDOW_GIL = 21, BTL_WINDOW_GIL_2 = 22
};

/* Numbers for TOBtlSetNextAction that are no commands but open a window */
enum {
    BTL_OPEN_MAIN_WINDOW = 0xFE, BTL_OPEN_RIGHT_WINDOW = 0xFFFE, BTL_OPEN_LEFT_WINDOW = 0xFFFF
};

/* Parts of a row (window->fields), from left to right: the kind in the high byte, the number of digits in the low byte */
enum {
    BTL_FIELD_ICON = 1, BTL_FIELD_ITEM_COUNT = 2, BTL_FIELD_MP_COST = 4, BTL_FIELD_HP = 5, BTL_FIELD_MP = 6,
    BTL_FIELD_EQUIPMENT_ICON = 7, BTL_FIELD_NAME = 16, BTL_FIELD_LABEL = 17, BTL_FIELD_NUMBER = 18
};
#define BTL_FIELD(kind, digits) ((kind) << 8 | (digits))

/* Gives command to the character itself (triangle: it passes its turn) and closes the menu. */
static inline void btlSendSkipCommand(BattleMenuWindow *window, int command)
{
    g_TOBtlPendingCommand.id = window->owner;
    g_TOBtlPendingCommand.actionCount = 1;
    g_TOBtlPendingCommand.actions[0].commandIds[0] = command;
    g_TOBtlPendingCommand.actions[0].commandIds[1] = 0xFF;
    toTarget.selectedMask = 1 << window->owner;
    g_TOBtlPendingCommand.actions[0].targets = 1 << window->owner;
    MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
    TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
    TOBtlCloseHelpWin();
    TOSeqInitAllScene(2);
    g_TOBtlActiveChrIdx = 0xFF;
}

/* Takes back the last of several selections in one window. */
static inline void btlStepBackSelection(BattleMenuWindow *window)
{
    window->selectedItems[window->selectionIndex] = 0xFF;
    window->selectedRows[window->selectionIndex] = 0xFF;
    window->selectionIndex--;
    window->cursor = window->selectedRows[window->selectionIndex];
    window->selectedItem = window->selectedItems[window->selectionIndex];
}

/* The item under the cursor becomes the present selection. */
static inline void btlStoreSelection(BattleMenuWindow *window)
{
    window->selectedItems[window->selectionIndex] = window->items[window->cursor];
    window->selectedRows[window->selectionIndex] = window->cursor;
}

/* After a step up or down: back to the first or last row, or to the last item if the last row is shorter. */
static inline void btlWrapCursorRows(BattleMenuWindow *window)
{
    if (window->cursor < 0) {
        window->cursor += window->cols;
    }
    if (window->cursor >= window->itemCount) {
        if (window->cursor / window->cols > (window->itemCount - 1) / window->cols) {
            window->cursor -= window->cols;
        } else {
            window->cursor = window->itemCount - 1;
        }
    }
}

/* Keeps the first visible item between 0 and that of the last full page. */
static inline void btlClampTop(BattleMenuWindow *window)
{
    if (window->itemCount > window->rows * window->cols) {
        int maxTop = ((window->itemCount + window->cols - 1) / window->cols - window->rows) * window->cols;
        window->top = (window->top > maxTop) ? maxTop : (window->top < 0 ? 0 : window->top);
    } else {
        window->top = 0;
    }
}

#endif /* FFX_BTL_MENU_WINDOW_H */
