#ifndef FFX_BTL_MENU_WINDOW_H
#define FFX_BTL_MENU_WINDOW_H

/* Battle command windows: numbers, and the steps that the pad functions have in common: _TOBtlGetMainPad, _TOBtlGetStdPad,
 * _TOGetPadStatusPrepare (to_btl_menu.c), _TOBtlGetLeftPad and _TOBtlGetRightPad (to_btl_command.c).
 * How they were divided in the original is not known, only that the text is the same. */

#include "ffx/battle_menu_ext.h"
#include "ffx/battle_ids.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_popup.h"

/* Message selection for measuring command names and labels. */
#if defined(FFX_MSG_LEGACY) || defined(FFX_TARGET_JP_INTL)
enum { BTL_COMMAND_MESSAGE_ID = 0 };
#else
enum { BTL_COMMAND_MESSAGE_ID = -1 };
#endif

/* The submenu byte on a command selects a list, callbacks and layout.
 * PAL command rows 0x3113..0x3116 and 0x3119..0x311d identify the five
 * command lists. MsGetSaveWindow supplies the other lists. */
enum {
    BTL_WINDOW_MAIN = 0,
    BTL_WINDOW_BLACK_MAGIC = 1, BTL_WINDOW_WHITE_MAGIC = 2,
    BTL_WINDOW_SKILL = 3, BTL_WINDOW_OVERDRIVE = 4,
    BTL_WINDOW_SUMMON = 5,
    BTL_WINDOW_ITEM = 6, BTL_WINDOW_ITEM_2 = 17, /* Item and Use */
    BTL_WINDOW_EQUIPMENT = 7, BTL_WINDOW_EQUIPMENT_2 = 15, /* weapon and armor */
    BTL_WINDOW_CHANGE = 10,
    BTL_WINDOW_LEFT = 12, BTL_WINDOW_RIGHT = 13,
    BTL_WINDOW_SPECIAL = 14,
    BTL_WINDOW_PREPARE = 20,
    BTL_WINDOW_ALLIES = 9, BTL_WINDOW_ENEMIES = 11, BTL_WINDOW_STATUS = 18, /* only lists: the targets and the rows of the status window */
    BTL_WINDOW_GIL = 21, BTL_WINDOW_GIL_2 = 22 /* Spare Change or Bribe, and Pay */
};

/* MsCheckLeftWindow can offer both an event command and an overdrive. */
enum { BTL_LEFT_EVENT = 1, BTL_LEFT_OVERDRIVE = 2 };

/* A command's targeting bits 2..3 select how to combine the participants. */
enum {
    BTL_TARGET_SINGLE = 0, BTL_TARGET_GROUP = 1,
    BTL_TARGET_SIDE = 2, BTL_TARGET_SELF = 3
};
enum { BTL_SIDE_ALLY = 0, BTL_SIDE_ENEMY = 1 };
enum { BTL_TARGET_COUNT = BTL_MON_TOP + BTL_MON_COUNT };

/* Allied and enemy Overdrive gauges grow in pixels per frame. */
enum { BTL_GAUGE_FILL_STEP = 6 };

/* Menu text follows the same order as the two status bitfields and the
 * intervening turn counters. Libra uses the same IDs for immunities. */
enum {
    BTL_STATUS_TEXT_FIRST = 0x1006,
    BTL_STATUS_TEXT_TIMED = 0x1012,
    BTL_STATUS_TEXT_SECOND = 0x1020
};

/* Cursor memory is per player, with ten saved steps and up to four choices
 * per step. The live window stack only holds eight steps. */
enum {
    BTL_CURSOR_SAVE_DEPTH = 10, BTL_WINDOW_STACK_DEPTH = 8,
    BTL_WINDOW_SELECTIONS = 4
};

/* TOControlBtlWindow advances the stack one state per frame. A callback
 * can finish immediately by skipping the delay before close. */
enum BattleWindowState {
    BTL_WIN_INACTIVE = 0,
    BTL_WIN_WAIT_INIT = 1,
    BTL_WIN_INIT = 2,
    BTL_WIN_OPEN = 3,
    BTL_WIN_UPDATE = 4,
    BTL_WIN_WAIT_CLOSE = 5,
    BTL_WIN_CLOSE = 6
};

/* TOCheckBtlCommandUse also returns submenu IDs when a selection opens a list. */
enum {
    BTL_CHOICE_HIDDEN = -4,
    BTL_CHOICE_EMPTY = -3,
    BTL_CHOICE_UNAVAILABLE = -2,
    BTL_CHOICE_DISABLED = -1,
    BTL_CHOICE_TARGET = 0xfe,
    BTL_CHOICE_FINISH = 0xff
};

enum {
    BTL_MENU_ROW_PITCH = 20,
    BTL_MENU_COLUMN_GAP = 16,
    BTL_MENU_ICON_WIDTH = 20,
    BTL_MENU_DIGIT_WIDTH = 12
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
    g_TOBtlPendingCommand.actions[0].commandIds[1] = BTL_EMPTY_SLOT;
    toTarget.selectedMask = 1 << window->owner;
    g_TOBtlPendingCommand.actions[0].targets = 1 << window->owner;
    MsSetBtlCommand(&g_TOBtlPendingCommand, 0, 0);
    TOClearBtlActiveChr(g_TOBtlActiveChrIdx);
    TOBtlCloseHelpWin();
    TOSeqInitAllScene(TO_SEQ_BATTLE);
    g_TOBtlActiveChrIdx = BTL_NO_ACTOR;
}

/* Takes back the last of several selections in one window. */
static inline void btlStepBackSelection(BattleMenuWindow *window)
{
    window->selectedItems[window->selectionIndex] = BTL_EMPTY_SLOT;
    window->selectedRows[window->selectionIndex] = BTL_EMPTY_SLOT;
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
