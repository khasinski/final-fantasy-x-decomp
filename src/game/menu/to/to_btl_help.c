/* tu_242 0x2180a0-0x218a78: low; ~TOBtlCtrlHelpWin (config/tu_map.tsv) */
/* The help line at the top of the battle menu. It shows the help text of the selected command, the name of the
 * selected target, or the name of the party member or aeon to bring in; the select button switches it on and off in
 * the options. The last functions open and close the window with the data of the targeted enemy, which to_btl_hud.c
 * draws: it opens for a scanned enemy, or when a party member has Sensor and the enemy does not block it. */
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/op_pad.h"
#include "ffx/text.h"
#include "ffx/menu_screens.h"

void TOBtlClearHelpText(void)
{
    g_TOBtlHelpWinOpenFlag = 0;
    memset(g_TOBtlHelpMesText, 0, 0x80);
}

void TOBtlOpenHelpWin(void);
void TOBtlCloseHelpWin(void);
void TOBtlSetCommandHelpMes(u16 id);
void TOBtlSetTargetHelpMes(int id);
void TOBtlSetChangeHelpMes(unsigned int id);
void TOBtlSetDirectHelpMes(char *text);

void TOBtlCtrlHelpWin(void)
{
    if (g_TOBtlActiveChrIdx == 0xFF) {
        TOBtlCloseHelpWin();
        return;
    }
    if (g_TOMenuPadTrigger & OP_PAD_SELECT) {
        if (((MsGetSaveMenu()->options.flags >> SAVE_OPTION_BATTLE_HELP) & 1) == 0) {
            MsGetSaveMenu()->options.flags = MsGetSaveMenu()->options.flags | (1 << SAVE_OPTION_BATTLE_HELP);
        } else {
            MsGetSaveMenu()->options.flags = MsGetSaveMenu()->options.flags & ~(1U << SAVE_OPTION_BATTLE_HELP);
        }
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 0) {
        switch (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId) {
        case 0x3002:
        case 0x3117:
        case 0x3118: {
            s16 id = (g_TOBtlMenuWindowStack + g_BtlActionDepth)->items[g_TOBtlMenuWindowStack[g_BtlActionDepth].cursor];
            if (id == 0xFF) {
                TOBtlCloseHelpWin();
                return;
            }
            TOBtlSetChangeHelpMes(id);
            break;
        }
        case 0x3024:
        case 0x302A:
        case 0x3123:
            TOBtlSetDirectHelpMes(MsGetRomBtlText(0x3014, 0));
            break;
        default: {
            if ((g_TOBtlMenuWindowStack + g_BtlActionDepth)->items[g_TOBtlMenuWindowStack[g_BtlActionDepth].cursor] == 0xFF) {
                TOBtlCloseHelpWin();
                return;
            }
            TOBtlSetCommandHelpMes((u16)(g_TOBtlMenuWindowStack + g_BtlActionDepth)->items[g_TOBtlMenuWindowStack[g_BtlActionDepth].cursor]);
            break;
        }
        }
        TOBtlOpenHelpWin();
        return;
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        if (g_TOBtlMenuWindowStack[g_BtlActionDepth].commandId == 0x3056) {
            if (toTarget.selectedMask & 0x38000) {
                u8 *base;
                BattleText *command = MsGetComData(0x30FF, &base);
                TOBtlSetDirectHelpMes((char *)base + command->name.parts[0].offset);
            } else {
                TOBtlSetTargetHelpMes((u16)toTarget.selectedId);
            }
            TOBtlOpenHelpWin();
            return;
        }
        if (toTarget.groupMode == 0 || toTarget.groupMode == 3) {
            TOBtlSetTargetHelpMes((u16)toTarget.selectedId);
            TOBtlOpenHelpWin();
            return;
        }
    }
    TOBtlCloseHelpWin();
}

void TOBtlDrawHelpWin(void)
{
    if ((MsGetSaveMenu()->options.flags >> SAVE_OPTION_BATTLE_HELP) & 1) {
        TOSeqStartSceneNoErase(2, g_TOBtlHelpWinSeqBhline);
    } else {
        TOSeqStopScene(2, g_TOBtlHelpWinSeqBhline);
    }
    if ((MsGetSaveMenu()->options.flags >> SAVE_OPTION_BATTLE_HELP) & 1) {
        if (g_TOBtlHelpWinOpenFlag == 1) {
            TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
            TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_HELP_WINDOW, MENU_SHAPE_HELP_WINDOW_BAR, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
            TODrawMenuPlateXYWC2_Rfix(MENU_SHAPE_HELP_PLATE, MENU_SHAPE_HELP_PLATE_BAR, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, 0x40000000, 0x40000000);
            TOMkpShapeXY(MENU_SHAPE_HELP_LABEL, g_TOHelpWinX + 0x50, g_TOHelpWinY);
            TOMkpBaseMesFontLClut(0, g_TOBtlHelpMesText, 0x28, 0xC, 0);
        }
    }
}

void TOBtlOpenHelpWin(void)
{
    g_TOBtlHelpWinOpenFlag = 1;
    if ((MsGetSaveMenu()->options.flags >> SAVE_OPTION_BATTLE_HELP) & 1) {
        TOSeqStartSceneNoErase(2, g_TOBtlHelpWinSeqBhline);
    }
}

void TOBtlCloseHelpWin(void)
{
    g_TOBtlHelpWinOpenFlag = 0;
    if ((MsGetSaveMenu()->options.flags >> SAVE_OPTION_BATTLE_HELP) & 1) {
        TOSeqStopScene(2, g_TOBtlHelpWinSeqBhline);
    }
}

void TOBtlSetCommandHelpMes(u16 id)
{
    u8 *base;
    char *text;

    BattleText *command = MsGetComData(id, &base);
    text = (char *)(base + command->help.parts[0].offset);
    _TOGetMessageWH(0, (u8 *)text, g_TOBtlHelpMesWH, &g_TOBtlHelpMesHeight, 0, 0);
    memset(g_TOBtlHelpMesText, 0, 0x80);
    strcpy(g_TOBtlHelpMesText, text);
    _TOGetMessageWH(0, (u8 *)g_TOBtlHelpMesText, g_TOBtlHelpMesWH, &g_TOBtlHelpMesHeight, 0, 0);
}

void TOBtlSetTargetHelpMes(int id)
{
#ifdef FFX_TARGET_JP
    char prefix[16] = {0x2C, 0x31, 0x2C, 0x3E, 0x2C, 0x42, 0x2C, 0x42};
    char numberText[8] = {0x4C, 0x31, 0x4E};
    char separator[2] = {0x4A};
#else
    char prefix[0x10];
    char numberText[0x10];
    char separator[0x10];
#endif
    char *name;

    if (id == 0xFF) {
        return;
    }
#ifndef FFX_TARGET_JP
    strcpy(prefix, (char *)MsMenuGetText(1, 0x1047, 0));
    strcpy(numberText, (char *)MsMenuGetText(1, 0x1048, 0));
    strcpy(separator, (char *)MsMenuGetText(1, 0x1049, 0));
#endif
    memset(g_TOBtlHelpMesText, 0, 0x80);
    name = (char *)MsGetRamChrName(id);
    if (id >= 0x14) {
        int kind = MsGetRamChrIconType(id);

        if (kind == 0x14) {
            int number = MsGetRamChrIconNumber(id);

            if (TO_USE_JAPANESE_FONT()) {
                g_TOBtlHelpMesText[0] = 0x2C;
                g_TOBtlHelpMesText[1] = number + 0x30;
#ifdef FFX_TARGET_JP
                g_TOBtlHelpMesText[2] = 0x4A;
                g_TOBtlHelpMesText[3] = 0;
#else
                g_TOBtlHelpMesText[2] = 0;
#endif
            } else {
                g_TOBtlHelpMesText[0] = number + 0x50;
                g_TOBtlHelpMesText[1] = 0;
            }
#ifndef FFX_TARGET_JP
            strcat(g_TOBtlHelpMesText, separator);
#endif
        }
        if (kind == 0x15) {
            strcpy(g_TOBtlHelpMesText, prefix);
            strcat(g_TOBtlHelpMesText, separator);
        }
        if (kind == 0x16) {
            numberText[1] += MsGetRamChrIconNumber(id);
            strcpy(g_TOBtlHelpMesText, prefix);
            strcat(g_TOBtlHelpMesText, numberText);
            strcat(g_TOBtlHelpMesText, separator);
        }
    }
    strcat(g_TOBtlHelpMesText, name);
    _TOGetMessageWH(0, (u8 *)g_TOBtlHelpMesText, g_TOBtlHelpMesWH, &g_TOBtlHelpMesHeight, 0, 0);
}

void TOBtlSetChangeHelpMes(unsigned int id)
{
    u8 *base;
    char *text;

    if (id < 18 || id == 0x30FF) {
        memset(g_TOBtlHelpMesText, 0, 0x80);
        if (id < 8) {
            text = MsGetMenuChrInfo(id, 0);
        }
        if (id - 8 < 10) {
            text = MsGetMenuChrInfo(id, 0);
        }
        if (id == 0x30FF) {
            BattleActionData *command = MsGetComData(0x30FF, &base);

            text = (char *)base + command->help.parts[0].offset;
        }
        strcpy((char *)g_TOBtlHelpMesText, text);
        _TOGetMessageWH(0, g_TOBtlHelpMesText, &g_TOBtlHelpMesWH[0], &g_TOBtlHelpMesHeight, 0, 0);
    }
}

void TOBtlSetDirectHelpMes(char *text)
{
    if (text != 0) {
        memset(g_TOBtlHelpMesText, 0, 0x80);
        strcpy(g_TOBtlHelpMesText, text);
        _TOGetMessageWH(0, (u8 *)g_TOBtlHelpMesText, g_TOBtlHelpMesWH, &g_TOBtlHelpMesHeight, 0, 0);
    }
}

void TOBtlInitInfoWin(void)
{
    g_TOBtlInfoWinOpen = 0;
    g_TOBtlInfoWinLastTarget = 0xFF;
}

void TOBtlCtrlInfoWin(void)
{
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget != 1) {
        g_TOBtlInfoWinOpen = 0;
        return;
    }
    if (MsMenuCheckLook() == -1 && ((u16)toTarget.selectedId >= 0x14 && (u16)toTarget.selectedId < 0x1C)
        && MsMenuCheckChrLook((u16)toTarget.selectedId) == 1) {
        if ((u16)g_TOBtlInfoWinLastTarget != (u16)toTarget.selectedId) {
            TOBtlSetInfoWinParam((u16)toTarget.selectedId);
            g_TOBtlInfoWinLastTarget = toTarget.selectedId;
        }
        g_TOBtlInfoWinOpen = 1;
    } else {
        g_TOBtlInfoWinOpen = 0;
    }
    if (MsMenuCheckChrLive((u16)toTarget.selectedId) == 1) {
        if ((u16)toTarget.selectedId >= 0x14 && (u16)toTarget.selectedId < 0x1C) {
            if ((u16)g_TOBtlInfoWinLastTarget != (u16)toTarget.selectedId) {
                TOBtlSetInfoWinParam((u16)toTarget.selectedId);
                g_TOBtlInfoWinLastTarget = toTarget.selectedId;
            }
            g_TOBtlInfoWinOpen = 1;
        }
    }
}
