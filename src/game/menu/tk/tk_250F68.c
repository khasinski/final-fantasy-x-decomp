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
    func_001660B0();
    D_00326FFC = 1;
}

void func_00250F90(void)
{
    SysIf *sys;

    D_00326FFC = 0;
    sys = func_00241FC0();
    if (sys != 0) {
        sys->fn(TkMenuExecHddCopyTask, 0, 0);
    }
}

void TkMenuCtrlHdd(Task *t)
{
    func_00220318();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (t->control.step) {
    case 0:
        func_00250F90();
        t->control.step = 1;
        break;
    case 1:
        if (*(volatile s32 *)&D_00326FFC != 0) { /* volatile: async HDD copy task completion flag */
            TkMenuMainSleepMenu(0x14);
            TkMenuMainActiveMenu(1, 0);
        }
        break;
    }
}

/* DEBT(NAME): module guessed: event/command queue (func_00251360 posts a request, func_00251178 waits for the reply);
 * many tiny wrappers below only differ in the command id. No source file name found in the ELF strings. */

void func_00251068(void) {
}

void func_00251070(void)
{
    func_00251068();
}

void func_00251078(void) {
}

int func_00251080(void)
{
    return 1;
}

void func_00251088(int *p)
{
    p[7] = 0;
}

void func_00251090(void) {
}

void func_00251098(void) {
}

/* Save checksum: CRC-16/CCITT (poly 0x1021, init 0xFFFF, inverted result) over SaveData with its checksum
 * field cleared. The table loop stops at 254, so tab[255] stays zero; real memory card saves verify with it. */
int func_002510A0(int n, u8 *p)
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
