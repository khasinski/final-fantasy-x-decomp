/* tu_275 0x250f68-0x251178: medium; ~Tk (config/tu_map.tsv) */
/* Hard disk check screen of the menu: it starts a task that compares the installed files with the disc and returns to
 * the main menu when the task is done. The screen draws nothing itself, and the main menu never lists the option that
 * opens it. The file also holds the CRC-16 checksum that the save screen writes into a save file and tests when it
 * loads one. */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/particle_light.h"
#include "ffx/menu_screens.h"

enum HddStep {
    HDD_START_TASK,
    HDD_WAIT_FOR_TASK
};

void TkMenuExecHddCopyTask(void)
{
    Thunk_hdd_ReadModuleFiles();
    g_TkMenuHddCopyTaskActive = 1;
}

void MenuHdd_Close(void)
{
    SaTaskGroup *group;

    g_TkMenuHddCopyTaskActive = 0;
    group = MenuMain_GetTask();
    if (group != 0) {
        group->call.start(TkMenuExecHddCopyTask, 0, 0);
    }
}

void TkMenuCtrlHdd(V5Proc *menu)
{
    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (menu->state) {
    case HDD_START_TASK:
        MenuHdd_Close();
        menu->state = HDD_WAIT_FOR_TASK;
        break;
    case HDD_WAIT_FOR_TASK:
        if (g_TkMenuHddCopyTaskActive != 0) {
            TkMenuMainSleepMenu(TK_MENU_HDD);
            TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        }
        break;
    }
}

/* Callbacks of the HDD menu; most of them have nothing to do. */

void MenuHdd_DrawNop_Inner(void) {
}

void MenuHdd_DrawNop(void)
{
    MenuHdd_DrawNop_Inner();
}

void MenuHdd_RegistNop(V5Proc *menu, int mode) {
}

int func_00251080(void)
{
    return 1;
}

void MenuHdd_WindowReset(V5Proc *menu, int arg)
{
    menu->state = HDD_START_TASK;
}

void MenuHdd_SleepNop(V5Proc *menu) {
}

void MenuHdd_RemoveNop(V5Proc *menu) {
}

#ifndef FFX_TARGET_JP
/* Save checksum: CRC-16/CCITT (poly 0x1021, init 0xFFFF, inverted result) over SaveData with its checksum
 * field cleared. The table loop stops at 254, so tab[255] stays zero; real memory card saves verify with it. */
int TkCalcCrc16(int size, u8 *data)
{
    u16 table[256];
    int i;
    u32 j;
    u32 bit;
    u32 value;
    u32 crc;
    u16 *entries;

    for (i = 255; i >= 0; i--) {
        table[i] = 0;
    }
    crc = 0xFFFF;
    entries = table;
    for (j = 0; j < 255; j++) {
        value = j << 8;
        for (bit = 0; bit < 8; bit++) {
            if (value & 0x8000) {
                value = (value << 1) ^ 0x1021;
            } else {
                value <<= 1;
            }
            entries[j] = value;
        }
    }
    for (; size > 0; size--) {
        crc = (table[*data++ ^ (crc >> 8)] ^ (crc << 8)) & 0xFFFF;
    }
    return (u16)~crc;
}
#endif

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuHddProcTable PAL_DATA("tk_hdd") = {
    .update = (int (*)())TkMenuCtrlHdd,
    .draw = (int (*)())MenuHdd_DrawNop,
    .onRegister = MenuHdd_RegistNop,
    .activate = MenuHdd_WindowReset,
    .sleep = MenuHdd_SleepNop,
    .remove = MenuHdd_RemoveNop,
};
#endif
