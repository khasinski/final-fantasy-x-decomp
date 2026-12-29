/* tu_260 0x234a30-0x235c38: low; ~Tk (config/tu_map.tsv) */
/* Config screen of the main menu. Each row has a pair of functions that read and write one option in the save data:
 * sound mode, voice, subtitles, cursor memory, guide map, vibration, hard disk use, English text and others. Which
 * rows are shown depends on the language version and on the hard disk. If the English setting was changed, the screen
 * loads the data of the other language before it closes. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/op_pad.h"
#include "ffx/menu_queue.h"

/* Early releases always show nine rows, including the HDD option. */
#ifdef FFX_MSG_EARLY
#define CONFIG_ROWS 9
#define CONFIG_ITEMS g_TkMenuConfigRowListOtherLangHdd
#else
#define CONFIG_ROWS g_TkMenuConfigRows
#define CONFIG_ITEMS g_TkMenuConfigRowList
#endif

void MenuConfig_LoadLayout(void)
{
#ifdef FFX_MSG_EARLY
    TkMn2GetCommonPlate(&g_TkMenuConfigRowPlate, g_TkMenuConfigSeqRectCnameplt, g_TkMenuConfigSeqColCnameplt0, g_TkMenuConfigSeqColCnameplt1, 0xCC, 0xCD);
#else
    if (FFXGetHddEnable() == 1) {
        TkMn2GetCommonPlate(&g_TkMenuConfigRowPlate, g_TkMenuConfigSeqRectCnameplt, g_TkMenuConfigSeqColCnameplt0, g_TkMenuConfigSeqColCnameplt1, 0xCC, 0xCD);
        g_TkMenuConfigRowStepY = TkMn2SeqGetNum(g_TkMenuConfigSeqNumCnameplt);
    } else {
        TkMn2GetCommonPlate(&g_TkMenuConfigRowPlate, g_TkMenuConfigSeqRectCnamepltNonHdd, g_TkMenuConfigSeqColCnameplt0, g_TkMenuConfigSeqColCnameplt1, 0xCC, 0xCD);
        g_TkMenuConfigRowStepY = TkMn2SeqGetNum(g_TkMenuConfigSeqNumCnamepltNonHdd);
    }
#endif
    TkMn2SeqGetRect(g_TkMenuConfigSeqRectCchoplt, g_TkMenuConfigRowRect);
    TkMn2SeqGetRect(g_TkMenuConfigSeqRectCbline, g_TkMenuConfigCbLineRect);
    TkMn2SeqGetRect(g_TkMenuConfigSeqRectCscroll, g_TkMenuConfigScrollRect);
    TkMn2SeqGetPos(g_TkMenuConfigSeqPosCchoplt, g_TkMenuConfigRowPos);
    TkMn2SeqGetPos(g_TkMenuConfigSeqPosCname, g_TkMenuConfigOptionPos);
    TkMn2SeqGetPos(g_TkMenuConfigSeqPosCbline, g_TkMenuConfigCbLinePos);
    g_TkMenuConfigCbLineColor0 = TkMn2SeqGetColor(g_TkMenuConfigSeqColCbline0);
    g_TkMenuConfigCbLineColor1 = TkMn2SeqGetColor(g_TkMenuConfigSeqColCbline1);
#ifdef FFX_MSG_EARLY
    g_TkMenuConfigRowStepY = TkMn2SeqGetNum(g_TkMenuConfigSeqNumCnameplt);
#endif
    g_TkMenuConfigPlateColorA = TkMn2SeqGetColor(g_TkMenuConfigSeqColHelpplt0);
    g_TkMenuConfigPlateColorB = TkMn2SeqGetColor(g_TkMenuConfigSeqColHelpplt1);
}

void MenuConfig_GetSoundMode(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    item->enabled = 1;
    if (save->options.flags & (1 << SAVE_OPTION_STEREO)) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
    TkRefreshSoundMode();
}

void MenuConfig_SetSoundMode(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    switch (item->selection) {
    case 1:
        save->options.flags &= 0xFFFFFF7F;
        save->options.flags &= ~(1U << SAVE_OPTION_STEREO);
        break;
    case 0:
    default:
        save->options.flags &= 0xFFFFFF7F;
        save->options.flags |= 1 << SAVE_OPTION_STEREO;
        break;
    }
    TkRefreshSoundMode();
}

void MenuConfig_GetVoice(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    item->enabled = 1;
    if ((save->options.flags >> SAVE_OPTION_VOICE) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
}

void MenuConfig_SetVoice(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();
    MenuConfigItem *dependent = MenuConfig_GetRow(1);

    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_VOICE;
        dependent->enabled = 1;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_VOICE);
        dependent->enabled = 0;
    }
}

void MenuConfig_GetSubtitle(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_VOICE) & 1) {
        item->enabled = 1;
    } else {
        item->enabled = 0;
    }
    if ((save->options.flags >> SAVE_OPTION_SUBTITLE) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
}

void MenuConfig_SetSubtitle(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_VOICE) & 1) {
        item->enabled = 1;
    } else {
        item->enabled = 0;
    }
    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_SUBTITLE;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_SUBTITLE);
    }
}

void MenuConfig_GetCreditName(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_CREDIT_NAME) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
    item->enabled = 1;
    if (((save->options.flags >> SAVE_OPTION_VOICE) & 1) == 0) {
        item->enabled = 0;
    }
}

void MenuConfig_SetCreditName(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_CREDIT_NAME;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_CREDIT_NAME);
    }
}

void MenuConfig_GetCursorSave(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_CURSOR_SAVE) & 1) {
        item->selection = 1;
    } else {
        item->selection = 0;
    }
}

void MenuConfig_SetCursorSave(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if (item->selection == 0) {
        save->options.flags &= ~(1U << SAVE_OPTION_CURSOR_SAVE);
    } else {
        save->options.flags |= 1 << SAVE_OPTION_CURSOR_SAVE;
    }
}

void MenuConfig_GetBattleHelp(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_BATTLE_HELP) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
}

void MenuConfig_SetBattleHelp(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_BATTLE_HELP;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_BATTLE_HELP);
    }
}

void MenuConfig_GetFullMagicEffect(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_FULL_MAGIC_EFFECT) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
}

void MenuConfig_SetFullMagicEffect(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_FULL_MAGIC_EFFECT;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_FULL_MAGIC_EFFECT);
    }
}

void MenuConfig_GetGuideMap(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_GUIDE_MAP) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
}

void MenuConfig_SetGuideMap(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_GUIDE_MAP;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_GUIDE_MAP);
    }
}

void MenuConfig_GetVibration(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_VIBRATE) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
    TkSetControlerActuatorMode();
    if (TkGetControlerActuatorCount(0, 0) == 0) {
        item->enabled = 0;
    } else {
        item->enabled = 1;
    }
}

void MenuConfig_SetVibration(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if (item->selection == 0) {
        save->options.flags |= 1 << SAVE_OPTION_VIBRATE;
    } else {
        save->options.flags &= ~(1U << SAVE_OPTION_VIBRATE);
    }
    TkSetControlerActuatorMode();
}

#ifndef FFX_MSG_EARLY
void MenuConfig_GetEnglish(MenuConfigItem *item) {
    if (MsGetSaveConfigEnglish() == 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
}

void MenuConfig_SetEnglish(MenuConfigItem *item) {
    if (item->selection == 0) {
        MsSetSaveConfigEnglish(1);
    } else {
        MsSetSaveConfigEnglish(0);
    }
}
#endif

void MenuConfig_GetHdd(MenuConfigItem *item) {
    SaveMenu *save = MsGetSaveMenu();

    if ((save->options.flags >> SAVE_OPTION_HDD) & 1) {
        item->selection = 0;
    } else {
        item->selection = 1;
    }
    if (hdd_install_error_get() == 3) {
        item->enabled = 0;
    } else {
        int installed = get_hdd_inst_info();

        if (installed == 1) {
            item->enabled = installed;
        } else {
            item->enabled = 0;
        }
    }
}

void MenuConfig_SetHdd(MenuConfigItem *item)
{
    SaveMenu *save = MsGetSaveMenu();
    int enabled;

    TkGetFFXCofingAdrs();
    enabled = item->selection == 0;
    save->options.flags = (save->options.flags & ~(1U << SAVE_OPTION_HDD)) | (enabled << SAVE_OPTION_HDD);
    TkRefreshHDD();
}

MenuConfigItem *MenuConfig_GetRow(int row) {
    return CONFIG_ITEMS[row];
}

void MenuConfig_CursorPrev(void)
{
    do {
        g_TkMenuConfigCursor--;
        if ((s8)g_TkMenuConfigCursor < 0) {
            g_TkMenuConfigCursor = CONFIG_ROWS - 1;
        }
    } while (CONFIG_ITEMS[(s8)g_TkMenuConfigCursor]->enabled != 1);
}

void MenuConfig_CursorNext(void)
{
    s32 next;

    do
    {
        next = g_TkMenuConfigCursor + 1;
        g_TkMenuConfigCursor = (u8) next;
        if ((s8) next >= CONFIG_ROWS)
        {
            g_TkMenuConfigCursor = 0;
        }
    } while (CONFIG_ITEMS[(s8) g_TkMenuConfigCursor]->enabled != 1);
}

extern s32 g_TkMenuConfigVibrationItemEnabled;
void TOSwapInternationalEnvInit(int a);

void TkMenuCtrlConfig(Task *task)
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
        s32 *step = &task->control.step;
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
            if (rep & OP_PAD_UP) {
                SndSepPlaySimple(0x80000001);
                MenuConfig_CursorPrev();
            } else if (rep & OP_PAD_DOWN) {
                SndSepPlaySimple(0x80000001);
                MenuConfig_CursorNext();
            } else {
                if (trg & OP_PAD_LEFT) {
                    MenuConfigItem *item;
                    SndSepPlaySimple(0x80000001);
                    item = CONFIG_ITEMS[(s8)g_TkMenuConfigCursor];
                    if (--item->selection < 0) {
                        item->selection = item->count - 1;
                    }
                    item->apply(item);
                }
                if (trg & OP_PAD_RIGHT) {
                    MenuConfigItem *item;
                    SndSepPlaySimple(0x80000001);
                    item = CONFIG_ITEMS[(s8)g_TkMenuConfigCursor];
                    if (++item->selection >= item->count) {
                        item->selection = 0;
                    }
                    item->apply(item);
                }
                if (trg & OP_PAD_CROSS) {
#ifdef FFX_MSG_EARLY
                    SndSepPlaySimple(0x80000004);
#endif
                    *step = 4;
                }
            }
            break;
        case 4:
#ifdef FFX_MSG_EARLY
            *step = 5;
            break;
        case 5:
            *step = 6;
            break;
        case 6:
#else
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
            Task **window = &g_TkMenuConfigWindows;
            *window = MenuSubCmd_OpenC(TkMenuConfigMes(0x22), 0, 0);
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
            /* EE_PROTO: the original probably had no prototype here: the code keeps $v0 free for an int result. */
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *step = 11;
            break;
        case 11:
#endif
            TkMenuMainSleepMenu(10);
            TkMenuMainActiveMenu(1, 0);
            TOClearAllEntries();
            break;
        }
    }
}

void MenuConfig_DrawCursor(int x, int y, int blink) { TkMn2DrawHandCursor(x, y, blink); }

void MenuConfig_DrawOptionRow(int x, int y, int row)
{
    FlagRec plate;
    MenuConfigItem *item;
    int textX;
    int textY;
    int dim;
    int i;

    item = MenuConfig_GetRow(row);
    plate = g_TkMenuConfigRowPlate;
    plate.rect[1] += y;
    plate.rect[0] += x;
    plate.rect[1] += row * (g_TkMenuConfigRowStepY - 5);
    TkMn2DrawCommonPlateR(&plate);
    textX = plate.rect[0] + g_TkMenuConfigOptionPos[0];
    textY = plate.rect[1] + g_TkMenuConfigOptionPos[1];
    TkMn2DrawMesL(textX, textY, TkMenuConfigMes(item->title), 0);
    if (row == (s8)g_TkMenuConfigCursor) {
        MenuConfig_DrawCursor(textX, textY, 0);
    }
    plate.rect[0] += g_TkMenuConfigRowPos[0];
    plate.rect[1] += g_TkMenuConfigRowPos[1];
    plate.rect[2] = g_TkMenuConfigRowRect[2];
    plate.rect[3] = g_TkMenuConfigRowRect[3];
    plate.color0 = g_TkMenuConfigPlateColorA;
    plate.color1 = g_TkMenuConfigPlateColorB;
    plate.shapeLeft = 0xD8;
    plate.shapeRight = 0xD9;
    TkMn2DrawCommonWindow(&plate);
    dim = item->enabled == 0;
    for (i = 0; i < item->count; i++) {
        u16 message = item->options[i].msg;
        void *text;
        int width;

        textX = plate.rect[0] + (i + 1) * g_TkMenuConfigRowRect[2] / (item->count + 1);
        textY = plate.rect[1] + g_TkMenuConfigRowPos[1];
        text = TkMenuConfigMes(message);
        width = TkMn2StringWidth(text);
        textX -= width / 2;
        TkMn2DrawMesL(textX, textY, text, dim);
        if (i == item->selection && item->enabled != 0) {
            TkMn2DrawEntryBar(row, textX, textY, width);
        }
        if (row == (s8)g_TkMenuConfigCursor && i == item->selection) {
            TkMenuSetHelpMessage(TkMenuConfigHelp(message));
        }
    }
}

void MenuConfig_DrawRows(int unused)
{
    int i;

    for (i = 0; i < CONFIG_ROWS; i++) {
        MenuConfig_DrawOptionRow(0, 0, i);
        TkMn2DrawKickSyncPacket2();
    }
}

void MenuConfig_Draw(int unused) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    MenuConfig_DrawRows(unused);
    TkMn2DrawKickSyncPacket();
}

void MenuConfig_SelectRowList(void) {
#ifndef FFX_MSG_EARLY
#ifdef FFX_TARGET_OCT26
    if (FFXGetHddEnable() == 1) {
        if (FFXGetLang() == 0) {
            g_TkMenuConfigRows = 10;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListJpHdd;
        } else {
            g_TkMenuConfigRows = 9;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListOtherLangHdd;
        }
    } else {
        if (FFXGetLang() == 0) {
            g_TkMenuConfigRows = 9;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListJpNoHdd;
        } else {
            g_TkMenuConfigRows = 8;
            g_TkMenuConfigRowList = g_TkMenuConfigRowListOtherLangNoHdd;
        }
    }
#else
#if defined(FFX_TARGET_JP_INTL) || defined(FFX_TARGET_USA)
    if (g_TOLangSwapFlag == 1) {
#else
    if (TOGetFFXLang() == 0) {
#endif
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
#endif
#endif
    MenuConfig_LoadLayout();
}

void MenuConfig_Open(Task *task) {
    int row = 0;

#ifndef FFX_MSG_EARLY
    g_TkMenuConfigEnglish = MsGetSaveConfigEnglish();
#endif
    task->control.step = 0;
    g_TkMenuConfigCursor = 0;
    for (; row < CONFIG_ROWS; row++) {
        MenuConfigItem *item = CONFIG_ITEMS[row];
        item->initialize(item);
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

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuConfigProcs PAL_DATA("tk_config") = {
    .update = (int (*)())TkMenuCtrlConfig,
    .draw = (int (*)())MenuConfig_Draw,
    .onRegister = (void (*)(V5Proc *, int))MenuConfig_SelectRowList,
    .activate = (void (*)(V5Proc *, int))MenuConfig_Open,
    .sleep = (void (*)(V5Proc *))MenuConfig_StopScenes,
    .remove = (void (*)(V5Proc *))MenuConfig_RemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
/* MenuConfig_SelectRowList selects a subset of this storage.
 * The vibration row's enabled field is also referenced directly. */
MenuConfigItem g_TkMenuConfigItems[11] PAL_DATA("config_items") = {
    { 0, 2, 0, 1, MenuConfig_GetSoundMode, MenuConfig_SetSoundMode, 0, 3, {{2}, {1}}, {3, 0, 74} },
    { 0, 2, 0, 1, MenuConfig_GetVoice, MenuConfig_SetVoice, 7, 3, {{8}, {9}} },
    { 0, 2, 0, 1, MenuConfig_GetSubtitle, MenuConfig_SetSubtitle, 10, 3, {{11}, {12}} },
    { 0, 2, 0, 1, MenuConfig_GetCreditName, MenuConfig_SetCreditName, 13, 3, {{14}, {15}} },
    { 0, 2, 0, 1, MenuConfig_GetCursorSave, MenuConfig_SetCursorSave, 4, 3, {{6}, {5}} },
    { 0, 2, 0, 1, MenuConfig_GetBattleHelp, MenuConfig_SetBattleHelp, 16, 3, {{17}, {18}} },
    { 0, 2, 0, 1, MenuConfig_GetFullMagicEffect, MenuConfig_SetFullMagicEffect, 22, 3, {{23}, {24}} },
    { 0, 2, 0, 1, MenuConfig_GetGuideMap, MenuConfig_SetGuideMap, 19, 3, {{20}, {21}} },
    { 0, 2, 0, 1, MenuConfig_GetEnglish, MenuConfig_SetEnglish, 35, 3, {{36}, {37}} },
    { 0, 2, 0, 1, MenuConfig_GetVibration, MenuConfig_SetVibration, 25, 3, {{26}, {27}} },
    { 0, 2, 0, 1, MenuConfig_GetHdd, MenuConfig_SetHdd, 31, 3, {{32}, {33}} }
};

#define COMMON_ROWS &g_TkMenuConfigItems[0], &g_TkMenuConfigItems[2], &g_TkMenuConfigItems[3], \
                    &g_TkMenuConfigItems[4], &g_TkMenuConfigItems[5], &g_TkMenuConfigItems[6], \
                    &g_TkMenuConfigItems[7], &g_TkMenuConfigItems[9]
MenuConfigItem *g_TkMenuConfigRowListOtherLangHdd[9] PAL_DATA("config_hdd") = {
    COMMON_ROWS, &g_TkMenuConfigItems[10]
};
MenuConfigItem *g_TkMenuConfigRowListOtherLangNoHdd[8] PAL_DATA("config_no_hdd") = {
    COMMON_ROWS
};
MenuConfigItem *g_TkMenuConfigRowListJpHdd[10] PAL_DATA("config_jp_hdd") = {
    COMMON_ROWS, &g_TkMenuConfigItems[8], &g_TkMenuConfigItems[10]
};
MenuConfigItem *g_TkMenuConfigRowListJpNoHdd[9] PAL_DATA("config_jp_no_hdd") = {
    COMMON_ROWS, &g_TkMenuConfigItems[8]
};
#undef COMMON_ROWS
#endif
