/* tu_265 0x23c658-0x23cbd0: medium; ~TOClearMessageWindowForMenu (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void TkMenuSetDummyControlerFlag(int a);

void MenuTuto_RestoreNames(void)
{
    SaveData *rec = TkGetSaveEventAddress();
    SaveData *bak = g_MenuTutoSaveBackupPtr;
    char *name;
    int ofs;
    int i;

    for (i = 0; i < 18; i++) {
        name = MsGetSaveChrName(i);
        ofs = name - (char *)&g_SaveData;
        func_002F072C(name, (char *)g_MenuTutoSaveBackupPtr + ofs); /* DEBT(CAST): same offset inside the backup copy of g_SaveData */
    }
    rec->alternatePortrait = bak->alternatePortrait;
}


typedef struct TutoEntry {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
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

int TkCdReadSync(int a);
int MsGetSaveConfigEnglish(void);
void TkMenuRefreshPartyList(void);
void TkMenuUpdateAllPara(void);
void TkMsSetSaveParamAll(void);
void TOMenuAtelReq(int a, int b, int c);
int TkMn2SetMainFrameRatioDiff(int a);
int TkMenuGetPlayerListMax(void);
int TkMenuGetSummonListMax(void);
int TkMenuMainGetMenuActiveMask(void);
void SndSepLock(int a);

void TkMenuCtrlTuto(Task *o)
{
    int i;
    s32 *st;

    i = TkGetLastSyncVCounter() - 1;
    for (i = -i; i <= 0; i++) {
        TkGetControlerTrigHist(0, 0, i);
    }
    st = &o->control.step;
    switch (o->control.step) {
    case 0:
        TkMenuSetDummyControlerFlag(1);
        *st = 1;
        break;
    case 1:
        *st = 2;
        break;
    case 2:
        if (TOMenuGetFirstReadEndFlag() != 0) {
            *st = 3;
        }
        break;
    case 3:
        g_TkMenuTutoBuffer = TOMenuGetAbilitymapWorkAdrs_thunk();
        g_MenuTutoSaveBackupPtr = &g_TkMenuTutoSaveDataBackup.data;
        g_TkMenuTutoSaveDataBackup = *(AlignedSaveData *)&g_SaveData; /* DEBT(CAST): preserve aligned doubleword backup transfers. */
        MENU_READ_AND_SET_STATE(g_TkMenuTutoTable[g_TkMenuTutoIndex].w8, g_TkMenuTutoTable[g_TkMenuTutoIndex].wC, g_TkMenuTutoBuffer, st, 4);
        break;
    case 4:
        {
            int cfg = MsGetSaveConfigEnglish();
            if (TkCdReadSync(1) != 0) {
                break;
            }
            func_002EF240(g_TkMenuTutoSaveReadDoneMsg);
            __builtin_memcpy(&g_SaveData, &g_TkMenuTutoBuffer->body, sizeof(SaveData));
            MsSetSaveConfigEnglish(cfg);
            MenuTuto_RestoreNames();
            TkMenuRefreshPartyList();
            TkMenuUpdateAllPara();
            TkMsSetSaveParamAll();
            *st = 5;
        }
        break;
    case 5:
        TOMenuAtelReq(1, 0, g_TkMenuTutoTable[g_TkMenuTutoIndex].w4);
        func_002EF240(g_TkMenuTutoRequestFmt, g_TkMenuTutoIndex, g_TkMenuTutoTable[g_TkMenuTutoIndex].w4);
        TkMn2SetMainFrameRatioDiff(-16);
        ((void (*)(int, int))TkMenuMainActiveMenu)(g_TkMenuTutoTable[g_TkMenuTutoIndex].w0, 0);
        func_002EF240(g_TkMenuTutoOpenMenuFmt, g_TkMenuTutoTable[g_TkMenuTutoIndex].w0);
        func_002EF240(g_TkMenuTutoPlayerCountFmt, TkMenuGetPlayerListMax());
        func_002EF240(g_TkMenuTutoSummonCountFmt, TkMenuGetSummonListMax());
        *st = 6;
        break;
    case 6:
    case 7:
        if (((TkMenuMainGetMenuActiveMask() >> g_TkMenuTutoTable[g_TkMenuTutoIndex].w0) & 1) == 0) {
            *st = 8;
        }
        break;
    case 8:
        {
            int mask;
            SndSepLock(0);
            TkMn2SetMainFrameRatioDiff(16);
            mask = TkMenuMainGetMenuActiveMask();
            func_002EF240(g_TkMenuTutoTermMsg);
            func_002EF240(g_TkMenuTutoMaskFmt, mask);
            *st = 9;
        }
        break;
    case 9:
        *st = 10;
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

void MenuTuto_ResetStep(Task *o) { o->control.step = 0; }

void MenuTuto_SetChoice(int a, int b) {
    D_00323954 = 1;
    g_TkMenuTutoIndex = b;
}

void MenuTuto_SleepNop(void) {
}

void MenuTuto_ClearChosen(void) {
    D_00323954 = 0;
}
