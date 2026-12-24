/* tu_274 0x250d00-0x250f68: low; ~Tk (config/tu_map.tsv) */
/* Callbacks of the Help screen, menu number 11 in the process table of the menu (tk_242040.c). It waits until the
 * menu data is loaded, starts the help pages with the wanted page set and then runs and draws them every frame
 * through function pointers; the pages themselves are in to_1691C8.c. When the player leaves, the main menu comes
 * back if Help was opened from there. */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

extern void (*g_MenuHelpStartFunc)(int);
extern void (*g_MenuHelpStepFunc)(void);

void TkMenuCtrlHelp(Task *task)
{
    s32 *state = &task->control.step;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (task->control.step) {
    case 0:
        *state = 1;
    case 1:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            if (g_TkMenuHelpParam == 0) {
                g_MenuHelpStartFunc(1);
                g_TkMenuHelpAppliedParam = 0;
            } else {
                g_MenuHelpStartFunc(g_TkMenuHelpParam);
                g_TkMenuHelpAppliedParam = g_TkMenuHelpParam;
            }
            *state = 2;
        }
        break;
    case 2:
        *state = 3;
    case 3:
        g_MenuHelpStepFunc();
        break;
    }
}

void TkMenuHelpDrawExt(void) {
    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    TODrawBoxXYWHC2(0, 0, 0x200, 0x1A0, 0x80000000, 0x80000000);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
    g_MenuHelpDrawFunc();
    TkVU1SyncPath();
    TODapsDraw();
}

void HddMenuEnter(void)
{
    g_TkMenuHelpAppliedParam = 0;
    g_TkMenuHelpParamLow = 0;
    g_HddMenuEnterFunc();
}

void TkMenuHelpSetParam(Task *task, int param) {
    g_TkMenuHelpParam = param & 0xFFFF;
    g_TkMenuHelpParamLow = param & 0xFFF;
    task->control.step = 0;
}

void HddMenuFunc(void)
{
    g_HddMenuFunc();
}

void TOMenuTermHelp(void)
{
    if (g_TkMenuHelpParamLow == 3) {
        SndSepPlaySimple(0x8000006C);
    } else {
        SndSepPlaySimple(0x80000004);
    }
    TkMenuMainSleepMenu(11);
    if (g_TkMenuHelpAppliedParam == 0) {
        TkMenuMainActiveMenu(1, 0);
    }
    g_TkMenuHelpParamLow = 0;
}
