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

void TkMenuCtrlHdd(Task *task)
{
    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (task->control.step) {
    case 0:
        MenuHdd_Close();
        task->control.step = 1;
        break;
    case 1:
        if (g_TkMenuHddCopyTaskActive != 0) {
            TkMenuMainSleepMenu(0x14);
            TkMenuMainActiveMenu(1, 0);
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

void MenuHdd_RegistNop(void) {
}

int func_00251080(void)
{
    return 1;
}

void MenuHdd_WindowReset(int *p)
{
    p[7] = 0;
}

void MenuHdd_SleepNop(void) {
}

void MenuHdd_RemoveNop(void) {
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
V5Proc g_TkMenuHddProcTable __attribute__((section(".data.tk_hdd"))) = {
    .update = (int (*)())TkMenuCtrlHdd,
    .draw = (int (*)())MenuHdd_DrawNop,
    .onRegister = (void (*)(V5Proc *, int))MenuHdd_RegistNop,
    .activate = (void (*)(V5Proc *, int))MenuHdd_WindowReset,
    .sleep = (void (*)(V5Proc *))MenuHdd_SleepNop,
    .remove = (void (*)(V5Proc *))MenuHdd_RemoveNop,
};
#endif
