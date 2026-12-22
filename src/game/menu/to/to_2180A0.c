/* tu_242 0x2180a0-0x218a78: low; ~TOBtlCtrlHelpWin (config/tu_map.tsv) */
#define TOBtlDrawHelpWin _hdr_TOBtlDrawHelpWin
#define MsMenuCheckChrLive _hdr_MsMenuCheckChrLive
#include "common.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_caption.h"
#include "ffx/menu_popup.h"
#include "ffx/battle_menu_ext.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_tk_ui_ext.h"
#undef TOBtlDrawHelpWin
#undef MsMenuCheckChrLive

void *MsGetMenuChrInfo(int id, int kind);

int MsMenuCheckLook(void);
int MsMenuCheckChrLive(int id);
void TOBtlSetInfoWinParam(int id);

void TOBtlClearHelpText(void)
{
    g_TOBtlHelpWinOpenFlag = 0;
    func_002EF0D0(g_TOBtlHelpMesText, 0, 0x80);
}

void TOBtlOpenHelpWin(void);
void TOBtlCloseHelpWin(void);
void TOBtlSetCommandHelpMes(u16 id);
void TOBtlSetTargetHelpMes(int id);
void TOBtlSetChangeHelpMes(unsigned int id);
void TOBtlSetDirectHelpMes(char *s);

void TOBtlCtrlHelpWin(void)
{
    if (g_TOBtlActiveChrIdx == 0xFF) {
        TOBtlCloseHelpWin();
        return;
    }
    if (g_TOMenuPadTrigger & 0x100) {
        if (((MsGetSaveMenu()->options.flags >> 10) & 1) == 0) {
            MsGetSaveMenu()->options.flags = MsGetSaveMenu()->options.flags | 0x400;
        } else {
            MsGetSaveMenu()->options.flags = MsGetSaveMenu()->options.flags & 0xFFFFFBFF;
        }
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 0) {
        switch ((g_TOBtlMenuWindowStack + g_BtlActionDepth)->commandId) {
        case 0x3002:
        case 0x3117:
        case 0x3118: {
            s16 id = (g_TOBtlMenuWindowStack + g_BtlActionDepth)->items[(g_TOBtlMenuWindowStack + g_BtlActionDepth)->cursor];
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
            if ((g_TOBtlMenuWindowStack + g_BtlActionDepth)->items[(g_TOBtlMenuWindowStack + g_BtlActionDepth)->cursor] == 0xFF) {
                TOBtlCloseHelpWin();
                return;
            }
            TOBtlSetCommandHelpMes((u16)(g_TOBtlMenuWindowStack + g_BtlActionDepth)->items[(g_TOBtlMenuWindowStack + g_BtlActionDepth)->cursor]);
            break;
        }
        }
        TOBtlOpenHelpWin();
        return;
    }
    if (g_TOBtlMenuWindowStack[g_BtlActionDepth].isTarget == 1) {
        if ((g_TOBtlMenuWindowStack + g_BtlActionDepth)->commandId == 0x3056) {
            if (toTarget.selectedMask & 0x38000) {
                u8 *base;
                BattleText *com = MsGetComData(0x30FF, &base);
                TOBtlSetDirectHelpMes((char *)base + com->name.parts[0].offset);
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

void TOMkpBaseMesFontLClut(int a, void *text, int x, int y, int e);

void TOBtlDrawHelpWin(void)
{
    if ((MsGetSaveMenu()->options.flags >> 10) & 1) {
        TOSeqStartSceneNoErase(2, g_TOBtlHelpWinSeqBhline);
    } else {
        TOSeqStopScene(2, g_TOBtlHelpWinSeqBhline);
    }
    if ((MsGetSaveMenu()->options.flags >> 10) & 1) {
        if (g_TOBtlHelpWinOpenFlag == 1) {
            TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
            TODrawMenuPlateXYWC2_Rfix(0x45, 0x46, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
            TODrawMenuPlateXYWC2_Rfix(6, 7, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, 0x40000000, 0x40000000);
            TOMkpShapeXY(0x3E, g_TOHelpWinX + 0x50, g_TOHelpWinY);
            TOMkpBaseMesFontLClut(0, g_TOBtlHelpMesText, 0x28, 0xC, 0);
        }
    }
}

void TOBtlOpenHelpWin(void)
{
    g_TOBtlHelpWinOpenFlag = 1;
    if ((MsGetSaveMenu()->options.flags >> 10) & 1) {
        TOSeqStartSceneNoErase(2, g_TOBtlHelpWinSeqBhline);
    }
}

void TOBtlCloseHelpWin(void)
{
    g_TOBtlHelpWinOpenFlag = 0;
    if ((MsGetSaveMenu()->options.flags >> 10) & 1) {
        TOSeqStopScene(2, g_TOBtlHelpWinSeqBhline);
    }
}

void TOBtlSetCommandHelpMes(u16 id)
{
    u8 *base;
    char *s;

    BattleText *text = MsGetComData(id, &base);
    s = (char *)(base + text->help.parts[0].offset);
    _TOGetMessageWH(0, (u8 *)s, g_TOBtlHelpMesWH, &D_0069247A, 0, 0);
    func_002EF0D0(g_TOBtlHelpMesText, 0, 0x80);
    func_002F072C(g_TOBtlHelpMesText, s);
    _TOGetMessageWH(0, (u8 *)g_TOBtlHelpMesText, g_TOBtlHelpMesWH, &D_0069247A, 0, 0);
}

void TOBtlSetTargetHelpMes(int id)
{
    char b0[0x10];
    char b1[0x10];
    char b2[0x10];
    char *name;

    if (id == 0xFF) {
        return;
    }
    func_002F072C(b0, (char *)MsMenuGetText(1, 0x1047, 0));
    func_002F072C(b1, (char *)MsMenuGetText(1, 0x1048, 0));
    func_002F072C(b2, (char *)MsMenuGetText(1, 0x1049, 0));
    func_002EF0D0(g_TOBtlHelpMesText, 0, 0x80);
    name = (char *)MsGetRamChrName(id);
    if (id >= 0x14) {
        int kind = MsGetRamChrIconType(id);

        if (kind == 0x14) {
            int sub = MsGetRamChrIconNumber(id);

            if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
                g_TOBtlHelpMesText[0] = 0x2C;
                g_TOBtlHelpMesText[1] = sub + 0x30;
                g_TOBtlHelpMesText[2] = 0;
            } else {
                g_TOBtlHelpMesText[0] = sub + 0x50;
                g_TOBtlHelpMesText[1] = 0;
            }
            func_002F032C(g_TOBtlHelpMesText, b2);
        }
        if (kind == 0x15) {
            func_002F072C(g_TOBtlHelpMesText, b0);
            func_002F032C(g_TOBtlHelpMesText, b2);
        }
        if (kind == 0x16) {
            b1[1] += MsGetRamChrIconNumber(id);
            func_002F072C(g_TOBtlHelpMesText, b0);
            func_002F032C(g_TOBtlHelpMesText, b1);
            func_002F032C(g_TOBtlHelpMesText, b2);
        }
    }
    func_002F032C(g_TOBtlHelpMesText, name);
    _TOGetMessageWH(0, (u8 *)g_TOBtlHelpMesText, g_TOBtlHelpMesWH, &D_0069247A, 0, 0);
}

void TOBtlSetChangeHelpMes(unsigned int id)
{
    u8 *base;
    char *text;

    if (id < 18 || id == 0x30FF) {
        func_002EF0D0(g_TOBtlHelpMesText, 0, 0x80);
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
        func_002F072C((char *)g_TOBtlHelpMesText, text);
        _TOGetMessageWH(0, g_TOBtlHelpMesText, &g_TOBtlHelpMesWH[0], &D_0069247A, 0, 0);
    }
}

void TOBtlSetDirectHelpMes(char *s)
{
    if (s != 0) {
        func_002EF0D0(g_TOBtlHelpMesText, 0, 0x80);
        func_002F072C(g_TOBtlHelpMesText, s);
        _TOGetMessageWH(0, (u8 *)g_TOBtlHelpMesText, g_TOBtlHelpMesWH, &D_0069247A, 0, 0);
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
    if (MsMenuCheckLook() == -1) {
        if ((u16)toTarget.selectedId >= 0x14 && (u16)toTarget.selectedId < 0x1C && MsMenuCheckChrLook((u16)toTarget.selectedId) == 1) {
            if ((u16)g_TOBtlInfoWinLastTarget != (u16)toTarget.selectedId) {
                TOBtlSetInfoWinParam((u16)toTarget.selectedId);
                g_TOBtlInfoWinLastTarget = toTarget.selectedId;
            }
            g_TOBtlInfoWinOpen = 1;
            goto check_live; /* DEBT(GOTO): matches single g_TOBtlInfoWinOpen = 0 fallthrough */
        }
    }
    g_TOBtlInfoWinOpen = 0;
check_live:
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
