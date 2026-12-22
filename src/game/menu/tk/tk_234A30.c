/* tu_260 0x234a30-0x235c38: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void MenuConfig_LoadLayout(void)
{
    if (FFXGetHddEnable() == 1) {
        TkMn2GetCommonPlate(&D_00693F78, D_00572230, D_00572240, D_00572250, 0xCC, 0xCD);
        D_00693FBC = V5_TkMn2SeqGetNum_int(D_00572260);
    } else {
        TkMn2GetCommonPlate(&D_00693F78, D_00572270, D_00572240, D_00572250, 0xCC, 0xCD);
        D_00693FBC = V5_TkMn2SeqGetNum_int(D_00572288);
    }
    TkMn2SeqGetRect(D_005722A0, D_00693F90);
    TkMn2SeqGetRect(D_005722B0, D_00693FA0);
    TkMn2SeqGetRect(D_005722C0, D_00693FC0);
    TkMn2SeqGetPos(D_005722D0, D_00693F98);
    TkMn2SeqGetPos(D_005722E0, D_00693FB0);
    TkMn2SeqGetPos(D_005722F0, D_00693FA8);
    D_00693FB4 = TkMn2SeqGetColor(D_00572300);
    D_00693FB8 = TkMn2SeqGetColor(D_00572310);
    D_00693FC8 = TkMn2SeqGetColor(D_00572320);
    D_00693FCC = TkMn2SeqGetColor(D_00572330);
}

void MenuConfig_GetSoundMode(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    o->enabled = 1;
    if (p->options.flags & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
    TkRefreshSoundMode();
}

void MenuConfig_SetSoundMode(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    switch (o->selection) {
    case 1:
        p->options.flags &= 0xFFFFFF7F;
        p->options.flags &= 0xFFFFFFFE;
        break;
    case 0:
    default:
        p->options.flags &= 0xFFFFFF7F;
        p->options.flags |= 1;
        break;
    }
    TkRefreshSoundMode();
}

void MenuConfig_GetBit8(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    o->enabled = 1;
    if ((p->options.flags >> 8) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
}

void MenuConfig_SetOption1(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();
    MenuConfigItem *q = MenuConfig_GetRow(1);

    if (o->selection == 0) {
        p->options.flags |= 0x100;
        q->enabled = 1;
    } else {
        p->options.flags &= 0xFFFFFEFF;
        q->enabled = 0;
    }
}

void MenuConfig_GetBit9(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 8) & 1) {
        o->enabled = 1;
    } else {
        o->enabled = 0;
    }
    if ((p->options.flags >> 9) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
}

void MenuConfig_SetBit9(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 8) & 1) {
        o->enabled = 1;
    } else {
        o->enabled = 0;
    }
    if (o->selection == 0) {
        p->options.flags |= 0x200;
    } else {
        p->options.flags &= 0xFFFFFDFF;
    }
}

void MenuConfig_GetBit5(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 5) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
    o->enabled = 1;
    if (((p->options.flags >> 8) & 1) == 0) {
        o->enabled = 0;
    }
}

void MenuConfig_SetBit5(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if (o->selection == 0) {
        p->options.flags |= 0x20;
    } else {
        p->options.flags &= 0xFFFFFFDF;
    }
}

void MenuConfig_GetBit1(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 1) & 1) {
        o->selection = 1;
    } else {
        o->selection = 0;
    }
}

void MenuConfig_SetBit1(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if (o->selection == 0) {
        p->options.flags &= 0xFFFFFFFD;
    } else {
        p->options.flags |= 2;
    }
}

void MenuConfig_GetBit10(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 10) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
}

void MenuConfig_SetBit10(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if (o->selection == 0) {
        p->options.flags |= 0x400;
    } else {
        p->options.flags &= 0xFFFFFBFF;
    }
}

void MenuConfig_GetBit11(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 11) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
}

void MenuConfig_SetBit11(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if (o->selection == 0) {
        p->options.flags |= 0x800;
    } else {
        p->options.flags &= 0xFFFFF7FF;
    }
}

void MenuConfig_GetBit6(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 6) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
}

void MenuConfig_SetBit6(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if (o->selection == 0) {
        p->options.flags |= 0x40;
    } else {
        p->options.flags &= 0xFFFFFFBF;
    }
}

void MenuConfig_GetVibration(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 4) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
    TkSetControlerActuatorMode();
    if (func_002D27B8(0, 0) == 0) {
        o->enabled = 0;
    } else {
        o->enabled = 1;
    }
}

void MenuConfig_SetVibration(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if (o->selection == 0) {
        p->options.flags |= 0x10;
    } else {
        p->options.flags &= 0xFFFFFFEF;
    }
    TkSetControlerActuatorMode();
}

void MenuConfig_GetEnglish(MenuConfigItem *o) {
    if (func_001BD360() == 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
}

void MenuConfig_SetEnglish(MenuConfigItem *o) {
    if (o->selection == 0) {
        MsSetSaveConfigEnglish(1);
    } else {
        MsSetSaveConfigEnglish(0);
    }
}

void MenuConfig_GetHdd(MenuConfigItem *o) {
    SaveMenu *p = MsGetSaveMenu();

    if ((p->options.flags >> 13) & 1) {
        o->selection = 0;
    } else {
        o->selection = 1;
    }
    if (func_00167D50() == 3) {
        o->enabled = 0;
    } else {
        int r = get_hdd_inst_info();

        if (r == 1) {
            o->enabled = r;
        } else {
            o->enabled = 0;
        }
    }
}

void MenuConfig_SetHdd(MenuConfigItem *o)
{
    SaveMenu *p = MsGetSaveMenu();
    int f;

    TkGetFFXCofingAdrs();
    f = o->selection == 0;
    p->options.flags = (p->options.flags & 0xFFFFDFFF) | (f << 13);
    TkRefreshHDD();
}

MenuConfigItem *MenuConfig_GetRow(int i) {
    return D_00693F70[i];
}

void MenuParty_CursorPrev(void)
{
    do {
        D_00693F68--;
        if ((s8)D_00693F68 < 0) {
            /* DEBT(CAST): this routine reads only the low byte of the word count. */
            D_00693F68 = *(u8 *)&D_00693F6C - 1;
        }
    } while (D_00693F70[(s8)D_00693F68]->enabled != 1);
}

void MenuParty_CursorNext(void)
{
    s32 next;

    do
    {
        next = D_00693F68 + 1;
        D_00693F68 = (u8) next;
        if ((s8) next >= D_00693F6C)
        {
            D_00693F68 = 0;
        }
    } while (D_00693F70[(s8) D_00693F68]->enabled != 1);
}

extern s32 D_00325F1C;
void TOSwapInternationalEnvInit(int a);
int TOSwapInternationalEnvExecNonBlock(void);
void TOSwapInternationalEnvInitMenu(int a);
int TOSwapInternationalEnvExecMenu(void);
void TkMenuMainSleepMenu(int a);
void TOClearAllEntries(void);

void TkMenuCtrlConfig(Task *t)
{
    u32 rep;
    u32 trg;

    TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (func_002D27B8(0, 0) == 0) {
        D_00325F1C = 0;
        MenuParty_CursorNext();
        MenuParty_CursorPrev();
    } else {
        D_00325F1C = 1;
    }
    {
        s32 *step = &t->control.step;
        switch (*step) {
        case 0:
            *step = 1;
            break;
        case 1:
            *step = 2;
            break;
        case 2:
            *step = 3;
            break;
        case 3:
            if (rep & 0x1000) {
                SndSepPlaySimple(0x80000001);
                MenuParty_CursorPrev();
            } else if (rep & 0x4000) {
                SndSepPlaySimple(0x80000001);
                MenuParty_CursorNext();
            } else {
                if (trg & 0x8000) {
                    MenuConfigItem *r;
                    SndSepPlaySimple(0x80000001);
                    r = D_00693F70[(s8)D_00693F68];
                    if (--r->selection < 0) {
                        r->selection = r->count - 1;
                    }
                    r->apply(r);
                }
                if (trg & 0x2000) {
                    MenuConfigItem *r;
                    SndSepPlaySimple(0x80000001);
                    r = D_00693F70[(s8)D_00693F68];
                    if (++r->selection >= r->count) {
                        r->selection = 0;
                    }
                    r->apply(r);
                }
                if (trg & 0x40) {
                    *step = 4;
                }
            }
            break;
        case 4:
            if (D_00693F60 != func_001BD360()) {
                *step = 6;
            } else {
                SndSepPlaySimple(0x80000004);
                *step = 5;
            }
            break;
        case 5:
            *step = 11;
            break;
        case 6: {
            Task **p = &D_00693F64;
            *p = MenuSubCmd_OpenC(TkMenuConfigMes(0x22), 0, 0);
            TOSwapInternationalEnvInit(func_001BD360());
            *step = 7;
            break;
        }
        case 7:
            if (TOSwapInternationalEnvExecNonBlock() == 1) {
                *step = 8;
            }
            break;
        case 8:
            TOSwapInternationalEnvInitMenu(func_001BD360());
            *step = 9;
            break;
        case 9:
            if (TOSwapInternationalEnvExecMenu() == 1) {
                *step = 10;
            }
            break;
        case 10:
            ((int (*)(void))TOMenuCloseYesNoWindow)();
            *step = 11;
            break;
        case 11:
            TkMenuMainSleepMenu(10);
            TkMenuMainActiveMenu(1, 0);
            TOClearAllEntries();
            break;
        }
    }
}

void func_00235710(int a, int b, int c) { func_002270F8(a, b, c); }

void MenuConfig_DrawOptionRow(int x, int y, int idx)
{
    FlagRec box;
    MenuConfigItem *cfg;
    int sx;
    int sy;
    int dim;
    int i;

    cfg = MenuConfig_GetRow(idx);
    box = D_00693F78;
    box.rect[1] += y;
    box.rect[0] += x;
    box.rect[1] += idx * (D_00693FBC - 5);
    TkMn2DrawCommonPlateR(&box);
    sx = box.rect[0] + D_00693FB0[0];
    sy = box.rect[1] + D_00693FB0[1];
    TkMn2DrawMesL(sx, sy, TkMenuConfigMes(cfg->title), 0);
    if (idx == (s8)D_00693F68) {
        func_00235710(sx, sy, 0);
    }
    box.rect[0] += D_00693F98[0];
    box.rect[1] += D_00693F98[1];
    box.rect[2] = D_00693F90[2];
    box.rect[3] = D_00693F90[3];
    box.x08 = D_00693FC8;
    box.x0C = D_00693FCC;
    box.x10 = 0xD8;
    box.x14 = 0xD9;
    TkMn2DrawCommonWindow(&box);
    dim = cfg->enabled == 0;
    for (i = 0; i < cfg->count; i++) {
        u16 msg = cfg->options[i].msg;
        void *str;
        int w;

        sx = box.rect[0] + (i + 1) * D_00693F90[2] / (cfg->count + 1);
        sy = box.rect[1] + D_00693F98[1];
        str = TkMenuConfigMes(msg);
        w = TkMn2StringWidth(str);
        sx -= w / 2;
        TkMn2DrawMesL(sx, sy, str, dim);
        if (i == cfg->selection && cfg->enabled != 0) {
            func_00225BE8(idx, sx, sy, w);
        }
        if (idx == (s8)D_00693F68 && i == cfg->selection) {
            TkMenuSetHelpMessage(TkMenuConfigHelp(msg));
        }
    }
}

void MenuConfig_DrawRows(int unused)
{
    int i;

    for (i = 0; i < D_00693F6C; i++) {
        MenuConfig_DrawOptionRow(0, 0, i);
        ((int (*)(void))TkMn2DrawKickSyncPacket2)(); /* DEBT(CAST): the original call site sees an int-returning declaration */
    }
}

void MenuConfig_Draw(int a0) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    MenuConfig_DrawRows(a0);
    func_00225B00();
}

void MenuConfig_SelectRowList(void) {
    if (TOGetFFXLang() == 0) {
        if (FFXGetHddEnable() == 1) {
            D_00693F6C = 10;
            D_00693F70 = D_00325FB8;
        } else {
            D_00693F6C = 9;
            D_00693F70 = D_00325FE0;
        }
    } else {
        if (FFXGetHddEnable() == 1) {
            D_00693F6C = 9;
            D_00693F70 = D_00325F70;
        } else {
            D_00693F6C = 8;
            D_00693F70 = D_00325F98;
        }
    }
    MenuConfig_LoadLayout();
}

void MenuConfig_Open(Task *task) {
    int i = 0;

    D_00693F60 = func_001BD360();
    task->control.step = 0;
    D_00693F68 = 0;
    for (; i < D_00693F6C; i++) {
        MenuConfigItem *record = D_00693F70[i];
        record->initialize(record);
    }
    TkMn2SeqStartScene("scene4");
    TkMn2SeqStartScene("scene17");
}


void func_00235C08(void) {
    TkMn2SeqStopScene(&D_00572370);
    TkMn2SeqStopScene(&D_00572378);
}

void func_00235C30(void) {
}
