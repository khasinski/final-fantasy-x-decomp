/* tu_275 0x250f68-0x251178: medium; ~Tk (config/tu_map.tsv) */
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

void TkMenuCtrlHdd(Task *t)
{
    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (t->control.step) {
    case 0:
        MenuHdd_Close();
        t->control.step = 1;
        break;
    case 1:
        if (*(volatile s32 *)&g_TkMenuHddCopyTaskActive != 0) { /* volatile: async HDD copy task completion flag */
            TkMenuMainSleepMenu(0x14);
            TkMenuMainActiveMenu(1, 0);
        }
        break;
    }
}

/* DEBT(NAME): module guessed: event/command queue (SqsIopCommandAppend posts a request, Sqs_CallRpc waits for the reply);
 * many tiny wrappers below only differ in the command id. No source file name found in the ELF strings. */

void func_00251068(void) {
}

void MenuHdd_DrawNop(void)
{
    func_00251068();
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

/* Save checksum: CRC-16/CCITT (poly 0x1021, init 0xFFFF, inverted result) over SaveData with its checksum
 * field cleared. The table loop stops at 254, so tab[255] stays zero; real memory card saves verify with it. */
int TkCalcCrc16(int n, u8 *p)
{
    u16 tab[256];
    int i;
    u32 j;
    u32 k;
    u32 c;
    u32 crc;
    u16 *t;

    for (i = 255; i >= 0; i--) {
        tab[i] = 0;
    }
    crc = 0xFFFF;
    t = tab;
    for (j = 0; j < 255; j++) {
        c = j << 8;
        for (k = 0; k < 8; k++) {
            if (c & 0x8000) {
                c = (c << 1) ^ 0x1021;
            } else {
                c <<= 1;
            }
            t[j] = c;
        }
    }
    for (; n > 0; n--) {
        crc = (tab[*p++ ^ (crc >> 8)] ^ (crc << 8)) & 0xFFFF;
    }
    return (u16)~crc;
}
