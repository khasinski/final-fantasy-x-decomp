/* tu_265 0x23c658-0x23cbd0: medium; ~TOClearMessageWindowForMenu (config/tu_map.tsv) */
/* Controls the menu tutorials (menu mode 0x800000). It backs up the save data, reads a prepared save from the disc
 * over it but keeps the current character names, then asks the event script for the tutorial and opens the menu it is
 * about. Meanwhile the menu takes its input from the dummy controller. When that menu closes, the real save data is
 * put back. */
#include "common.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void TkMenuSetDummyControlerFlag(int flag);

void MenuTuto_RestoreNames(void)
{
    SaveData *save = TkGetSaveEventAddress();
    SaveData *backup = g_MenuTutoSaveBackupPtr;
    char *name;
    int offset;
    int chr;

    for (chr = 0; chr < 18; chr++) {
#ifdef FFX_MSG_US
        name = (char *)TOGetSaveChrName(chr);
#else
        name = MsGetSaveChrName(chr);
#endif
        offset = name - (char *)&g_SaveData;
        strcpy(name, (char *)g_MenuTutoSaveBackupPtr + offset); /* DEBT(CAST): the same bytes in the backup copy of g_SaveData */
    }
    save->alternatePortrait = backup->alternatePortrait;
}


typedef struct TutoEntry {
    s32 menu;
    s32 request; /* sent to the script when the menu opens */
    s32 readGroup; /* save data of the tutorial */
    s32 readIndex;
} TutoEntry;

extern SaveFile *g_TkMenuTutoBuffer;
/* Both in-memory copies use doubleword transfers. */
typedef union AlignedSaveData {
    SaveData data;
    u64 alignment;
} AlignedSaveData;
extern AlignedSaveData g_TkMenuTutoSaveDataBackup;
extern TutoEntry g_TkMenuTutoTable[];
extern char g_TkMenuTutoSaveReadDoneMsg[];
extern char g_TkMenuTutoRequestFmt[];
extern char g_TkMenuTutoOpenMenuFmt[];
extern char g_TkMenuTutoPlayerCountFmt[];
extern char g_TkMenuTutoSummonCountFmt[];
extern char g_TkMenuTutoTermMsg[];
extern char g_TkMenuTutoMaskFmt[];


void TkMenuCtrlTuto(Task *task)
{
    int i;
    s32 *state;

    i = TkGetLastSyncVCounter() - 1;
    for (i = -i; i <= 0; i++) {
        TkGetControlerTrigHist(0, 0, i);
    }
    state = &task->control.step;
    switch (task->control.step) {
    case 0:
        TkMenuSetDummyControlerFlag(1);
        *state = 1;
        break;
    case 1:
        *state = 2;
        break;
    case 2:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            *state = 3;
        }
        break;
    case 3:
        g_TkMenuTutoBuffer = TOMenuGetAbilitymapWorkAdrs_thunk();
        g_MenuTutoSaveBackupPtr = &g_TkMenuTutoSaveDataBackup.data;
        g_TkMenuTutoSaveDataBackup = *(AlignedSaveData *)&g_SaveData; /* DEBT(CAST): preserve aligned doubleword backup transfers. */
        MENU_READ_AND_SET_STATE(g_TkMenuTutoTable[g_TkMenuTutoIndex].readGroup, g_TkMenuTutoTable[g_TkMenuTutoIndex].readIndex, g_TkMenuTutoBuffer, state, 4);
        break;
    case 4:
        {
#ifndef FFX_MSG_LEGACY
            int english = MsGetSaveConfigEnglish();
#endif
            if (TkCdReadSync(1) != 0) {
                break;
            }
            printf(g_TkMenuTutoSaveReadDoneMsg);
            __builtin_memcpy(&g_SaveData, &g_TkMenuTutoBuffer->body, sizeof(SaveData));
#ifndef FFX_MSG_LEGACY
            MsSetSaveConfigEnglish(english);
#endif
            MenuTuto_RestoreNames();
            TkMenuRefreshPartyList();
            TkMenuUpdateAllPara();
            TkMsSetSaveParamAll();
            *state = 5;
        }
        break;
    case 5:
        TOMenuAtelReq(1, 0, g_TkMenuTutoTable[g_TkMenuTutoIndex].request);
        printf(g_TkMenuTutoRequestFmt, g_TkMenuTutoIndex, g_TkMenuTutoTable[g_TkMenuTutoIndex].request);
        TkMn2SetMainFrameRatioDiff(-16);
        TkMenuMainActiveMenu(g_TkMenuTutoTable[g_TkMenuTutoIndex].menu, 0);
        printf(g_TkMenuTutoOpenMenuFmt, g_TkMenuTutoTable[g_TkMenuTutoIndex].menu);
        printf(g_TkMenuTutoPlayerCountFmt, TkMenuGetPlayerListMax());
        printf(g_TkMenuTutoSummonCountFmt, TkMenuGetSummonListMax());
        *state = 6;
        break;
    case 6:
    case 7:
        if (((TkMenuMainGetMenuActiveMask() >> g_TkMenuTutoTable[g_TkMenuTutoIndex].menu) & 1) == 0) {
            *state = 8;
        }
        break;
    case 8:
        {
            int mask;
            SndSepLock(0);
            TkMn2SetMainFrameRatioDiff(16);
            mask = TkMenuMainGetMenuActiveMask();
            printf(g_TkMenuTutoTermMsg);
            printf(g_TkMenuTutoMaskFmt, mask);
            *state = 9;
        }
        break;
    case 9:
        *state = 10;
    case 10:
        TkMenuSetDummyControlerFlag(0);
        *(AlignedSaveData *)&g_SaveData = *(AlignedSaveData *)g_MenuTutoSaveBackupPtr; /* DEBT(CAST): preserve aligned doubleword restore transfers. */
        TkMenuRefreshPartyList();
        TkMenuUpdateAllPara();
        TkMsSetSaveParamAll();
        TkMenuMainRemoveMenu(0x16);
        break;
    }
}

void MenuTuto_DrawNop(void) {
}

void MenuTuto_ResetStep(Task *task) { task->control.step = 0; }

void MenuTuto_SetChoice(int unused, int index) {
#ifndef FFX_MSG_LEGACY
    g_TkMenuTutoActive = 1;
#endif
    g_TkMenuTutoIndex = index;
}

void MenuTuto_SleepNop(void) {
}

void MenuTuto_ClearChosen(void) {
#ifndef FFX_MSG_LEGACY
    g_TkMenuTutoActive = 0;
#endif
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuTutoProcs PAL_DATA("tk_tuto") = {
    .update = (int (*)())TkMenuCtrlTuto,
    .draw = (int (*)())MenuTuto_DrawNop,
    .onRegister = (void (*)(V5Proc *, int))MenuTuto_ResetStep,
    .activate = (void (*)(V5Proc *, int))MenuTuto_SetChoice,
    .sleep = (void (*)(V5Proc *))MenuTuto_SleepNop,
    .remove = (void (*)(V5Proc *))MenuTuto_ClearChosen,
};
#endif

#ifndef FFX_PARTIAL_EE
#include "ffx/menu_screens.h"

/* TkMenuCtrlTuto loads a prepared save, sends the request to ATEL and
 * opens the corresponding screen. Group 42 contains the tutorial saves. */
TutoEntry g_TkMenuTutoTable[] PAL_DATA("tutorials") = {
    { TK_MENU_SUMMON,      5, 42,  4 },
    { TK_MENU_ABILITY_MAP, 2, 42,  5 },
    { TK_MENU_ABILITY_MAP, 3, 42,  6 },
    { TK_MENU_KAIZOU,      4, 42,  7 },
    { TK_MENU_SUMMON,      5, 42,  8 },
    { TK_MENU_SUMMON,      6, 42,  9 },
    { TK_MENU_LIMIT,       7, 42, 10 }
};
#endif
