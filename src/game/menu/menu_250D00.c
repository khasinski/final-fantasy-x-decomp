/* tu_274 0x250d00-0x250f68: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/particle_vector.h"
#include "ffx/particle_abm_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

extern void (*D_0030E080)(int);
extern void (*D_0030E074)(void);

void TkMenuCtrlHelp(Task *o)
{
    s32 *state = &o->control.step;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (o->control.step) {
    case 0:
        *state = 1;
    case 1:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            if (D_0069BEF8 == 0) {
                D_0030E080(1);
                D_0069BEF0 = 0;
            } else {
                D_0030E080(D_0069BEF8);
                D_0069BEF0 = D_0069BEF8;
            }
            *state = 2;
        }
        break;
    case 2:
        *state = 3;
    case 3:
        D_0030E074();
        break;
    }
}

void TkMenuHelpDrawExt(void) {
    TkVU1SyncPath();
    TOMenuOpenPktBuffTmp();
    TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
    func_001F0328(0, 0, 0x200, 0x1A0, 0x80000000, 0x80000000);
    TOMenuDrawKickTmp();
    TkVU1SyncPath();
    D_0030E078();
    TkVU1SyncPath();
    TODapsDraw();
}

void HddMenuEnter(void)
{
    D_0069BEF0 = 0;
    D_0069BEF4 = 0;
    D_0030E070();
}

void TkMenuHelpSetParam(Task *t, int v) {
    D_0069BEF8 = v & 0xFFFF;
    D_0069BEF4 = v & 0xFFF;
    t->control.step = 0;
}

void HddMenuFunc(void)
{
    D_0030E07C();
}

void TOMenuTermHelp(void)
{
    if (D_0069BEF4 == 3) {
        SndSepPlaySimple(0x8000006C);
    } else {
        SndSepPlaySimple(0x80000004);
    }
    TkMenuMainSleepMenu(11);
    if (D_0069BEF0 == 0) {
        TkMenuMainActiveMenu(1, 0);
    }
    D_0069BEF4 = 0;
}
