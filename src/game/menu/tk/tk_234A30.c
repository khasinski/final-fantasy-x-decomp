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
        TkMn2GetCommonPlate(&g_TkMenuConfigRowPlate, g_TkMenuConfigSeqRectCnameplt, g_TkMenuConfigSeqColCnameplt0, g_TkMenuConfigSeqColCnameplt1, 0xCC, 0xCD);
        g_TkMenuConfigRowStepY = V5_TkMn2SeqGetNum_int(g_TkMenuConfigSeqNumCnameplt);
    } else {
        TkMn2GetCommonPlate(&g_TkMenuConfigRowPlate, g_TkMenuConfigSeqRectCnamepltNonHdd, g_TkMenuConfigSeqColCnameplt0, g_TkMenuConfigSeqColCnameplt1, 0xCC, 0xCD);
        g_TkMenuConfigRowStepY = V5_TkMn2SeqGetNum_int(g_TkMenuConfigSeqNumCnamepltNonHdd);
    }
    TkMn2SeqGetRect(g_TkMenuConfigSeqRectCchoplt, g_TkMenuConfigRowRect);
    TkMn2SeqGetRect(g_TkMenuConfigSeqRectCbline, g_TkMenuConfigCbLineRect);
    TkMn2SeqGetRect(g_TkMenuConfigSeqRectCscroll, g_TkMenuConfigScrollRect);
    TkMn2SeqGetPos(g_TkMenuConfigSeqPosCchoplt, g_TkMenuConfigRowPos);
    TkMn2SeqGetPos(g_TkMenuConfigSeqPosCname, g_TkMenuConfigOptionPos);
    TkMn2SeqGetPos(g_TkMenuConfigSeqPosCbline, g_TkMenuConfigCbLinePos);
    g_TkMenuConfigCbLineColor0 = TkMn2SeqGetColor(g_TkMenuConfigSeqColCbline0);
    g_TkMenuConfigCbLineColor1 = TkMn2SeqGetColor(g_TkMenuConfigSeqColCbline1);
    g_TkMenuConfigPlateColorA = TkMn2SeqGetColor(g_TkMenuConfigSeqColHelpplt0);
    g_TkMenuConfigPlateColorB = TkMn2SeqGetColor(g_TkMenuConfigSeqColHelpplt1);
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
    if (TkGetControlerActuatorCount(0, 0) == 0) {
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
    if (MsGetSaveConfigEnglish() == 1) {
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
    if (hdd_install_error_get() == 3) {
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
    return g_TkMenuConfigRowList[i];
}

void MenuConfig_CursorPrev(void)
{
    do {
        g_TkMenuConfigCursor--;
        if ((s8)g_TkMenuConfigCursor < 0) {
            /* DEBT(CAST): this routine reads only the low byte of the word count. */
            g_TkMenuConfigCursor = *(u8 *)&g_TkMenuConfigRows - 1;
        }
    } while (g_TkMenuConfigRowList[(s8)g_TkMenuConfigCursor]->enabled != 1);
}

void MenuConfig_CursorNext(void)
{
    s32 next;

    do
    {
        next = g_TkMenuConfigCursor + 1;
        g_TkMenuConfigCursor = (u8) next;
        if ((s8) next >= g_TkMenuConfigRows)
        {
            g_TkMenuConfigCursor = 0;
        }
    } while (g_TkMenuConfigRowList[(s8) g_TkMenuConfigCursor]->enabled != 1);
}

extern s32 g_TkMenuConfigVibrationItemEnabled;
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
    if (TkGetControlerActuatorCount(0, 0) == 0) {
        g_TkMenuConfigVibrationItemEnabled = 0;
        MenuConfig_CursorNext();
        MenuConfig_CursorPrev();
    } else {
        g_TkMenuConfigVibrationItemEnabled = 1;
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
                MenuConfig_CursorPrev();
            } else if (rep & 0x4000) {
                SndSepPlaySimple(0x80000001);
                MenuConfig_CursorNext();
            } else {
                if (trg & 0x8000) {
                    MenuConfigItem *r;
                    SndSepPlaySimple(0x80000001);
                    r = g_TkMenuConfigRowList[(s8)g_TkMenuConfigCursor];
                    if (--r->selection < 0) {
                        r->selection = r->count - 1;
                    }
                    r->apply(r);
                }
                if (trg & 0x2000) {
                    MenuConfigItem *r;
                    SndSepPlaySimple(0x80000001);
                    r = g_TkMenuConfigRowList[(s8)g_TkMenuConfigCursor];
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
            if (g_TkMenuConfigEnglish != MsGetSaveConfigEnglish()) {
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
            Task **p = &g_TkMenuConfigWindows;
            *p = MenuSubCmd_OpenC(TkMenuConfigMes(0x22), 0, 0);
            TOSwapInternationalEnvInit(MsGetSaveConfigEnglish());
            *step = 7;
            break;
        }
        case 7:
            if (TOSwapInternationalEnvExecNonBlock() == 1) {
                *step = 8;
            }
            break;
        case 8:
            TOSwapInternationalEnvInitMenu(MsGetSaveConfigEnglish());
            *step = 9;
            break;
        case 9:
            if (TOSwapInternationalEnvExecMenu() == 1) {
                *step = 10;
            }
            break;
        case 10:
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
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

void MenuConfig_DrawCursor(int a, int b, int c) { TkMn2DrawHandCursor(a, b, c); }

void MenuConfig_DrawOptionRow(int x, int y, int idx)
{
    FlagRec box;
    MenuConfigItem *cfg;
    int sx;
    int sy;
    int dim;
    int i;

    cfg = MenuConfig_GetRow(idx);
    box = g_TkMenuConfigRowPlate;
    box.rect[1] += y;
    box.rect[0] += x;
    box.rect[1] += idx * (g_TkMenuConfigRowStepY - 5);
    TkMn2DrawCommonPlateR(&box);
    sx = box.rect[0] + g_TkMenuConfigOptionPos[0];
    sy = box.rect[1] + g_TkMenuConfigOptionPos[1];
    TkMn2DrawMesL(sx, sy, TkMenuConfigMes(cfg->title), 0);
    if (idx == (s8)g_TkMenuConfigCursor) {
        MenuConfig_DrawCursor(sx, sy, 0);
    }
    box.rect[0] += g_TkMenuConfigRowPos[0];
    box.rect[1] += g_TkMenuConfigRowPos[1];
    box.rect[2] = g_TkMenuConfigRowRect[2];
    box.rect[3] = g_TkMenuConfigRowRect[3];
    box.x08 = g_TkMenuConfigPlateColorA;
    box.x0C = g_TkMenuConfigPlateColorB;
    box.x10 = 0xD8;
    box.x14 = 0xD9;
    TkMn2DrawCommonWindow(&box);
    dim = cfg->enabled == 0;
    for (i = 0; i < cfg->count; i++) {
        u16 msg = cfg->options[i].msg;
        void *str;
        int w;

        sx = box.rect[0] + (i + 1) * g_TkMenuConfigRowRect[2] / (cfg->count + 1);
        sy = box.rect[1] + g_TkMenuConfigRowPos[1];
        str = TkMenuConfigMes(msg);
        w = TkMn2StringWidth(str);
        sx -= w / 2;
        TkMn2DrawMesL(sx, sy, str, dim);
        if (i == cfg->selection && cfg->enabled != 0) {
            TkMn2DrawEntryBar(idx, sx, sy, w);
        }
        if (idx == (s8)g_TkMenuConfigCursor && i == cfg->selection) {
            TkMenuSetHelpMessage(TkMenuConfigHelp(msg));
        }
    }
}

void MenuConfig_DrawRows(int unused)
{
    int i;

    for (i = 0; i < g_TkMenuConfigRows; i++) {
        MenuConfig_DrawOptionRow(0, 0, i);
        EE_PROTO(int (*)(void), TkMn2DrawKickSyncPacket2)(); /* DEBT(CAST): the original call site sees an int-returning declaration */
    }
}

void MenuConfig_Draw(int a0) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    MenuConfig_DrawRows(a0);
    TkMn2DrawKickSyncPacket();
}

void MenuConfig_SelectRowList(void) {
    if (TOGetFFXLang() == 0) {
        if (FFXGetHddEnable() == 1) {
            g_TkMenuConfigRows = 10;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListJpHdd;
        } else {
            g_TkMenuConfigRows = 9;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListJpNoHdd;
        }
    } else {
        if (FFXGetHddEnable() == 1) {
            g_TkMenuConfigRows = 9;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListOtherLangHdd;
        } else {
            g_TkMenuConfigRows = 8;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListOtherLangNoHdd;
        }
    }
    MenuConfig_LoadLayout();
}

void MenuConfig_Open(Task *task) {
    int i = 0;

    g_TkMenuConfigEnglish = MsGetSaveConfigEnglish();
    task->control.step = 0;
    g_TkMenuConfigCursor = 0;
    for (; i < g_TkMenuConfigRows; i++) {
        MenuConfigItem *record = g_TkMenuConfigRowList[i];
        record->initialize(record);
    }
    TkMn2SeqStartScene("scene4");
    TkMn2SeqStartScene("scene17");
}


void MenuConfig_StopScenes(void) {
    TkMn2SeqStopScene(&g_TkMenuConfigSeqScene4);
    TkMn2SeqStopScene(&g_TkMenuConfigSeqScene17);
}

void MenuConfig_RemoveNop(void) {
}
