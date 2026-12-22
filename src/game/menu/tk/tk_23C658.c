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
    SaveData *bak = D_0069A60C;
    char *name;
    int ofs;
    int i;

    for (i = 0; i < 18; i++) {
        name = MsGetSaveChrName(i);
        ofs = name - (char *)&D_003194D0;
        func_002F072C(name, (char *)D_0069A60C + ofs); /* DEBT(CAST): same offset inside the backup copy of D_003194D0 */
    }
    rec->alternatePortrait = bak->alternatePortrait;
}


typedef struct TutoEntry {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
} TutoEntry;

extern SaveFile *D_0069A608;
/* Both in-memory copies use doubleword transfers. */
typedef union AlignedSaveData {
    SaveData data;
    u64 alignment;
} AlignedSaveData;
extern AlignedSaveData D_00694150;
extern TutoEntry D_00326290[];
extern char D_00572BD0[];
extern char D_00572BE8[];
extern char D_00572C10[];
extern char D_00572C28[];
extern char D_00572C40[];
extern char D_00572C58[];
extern char D_00572C70[];

int TkCdReadSync(int a);
int func_001BD360(void);
void TkMenuRefreshPartyList(void);
void func_00242668(void);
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
        D_0069A608 = TOMenuGetAbilitymapWorkAdrs_thunk();
        D_0069A60C = &D_00694150.data;
        D_00694150 = *(AlignedSaveData *)&D_003194D0; /* DEBT(CAST): preserve aligned doubleword backup transfers. */
        MENU_READ_AND_SET_STATE(D_00326290[D_0069A610].w8, D_00326290[D_0069A610].wC, D_0069A608, st, 4);
        break;
    case 4:
        {
            int cfg = func_001BD360();
            if (TkCdReadSync(1) != 0) {
                break;
            }
            func_002EF240(D_00572BD0);
            __builtin_memcpy(&D_003194D0, &D_0069A608->body, sizeof(SaveData));
            MsSetSaveConfigEnglish(cfg);
            MenuTuto_RestoreNames();
            TkMenuRefreshPartyList();
            func_00242668();
            TkMsSetSaveParamAll();
            *st = 5;
        }
        break;
    case 5:
        TOMenuAtelReq(1, 0, D_00326290[D_0069A610].w4);
        func_002EF240(D_00572BE8, D_0069A610, D_00326290[D_0069A610].w4);
        TkMn2SetMainFrameRatioDiff(-16);
        ((void (*)(int, int))TkMenuMainActiveMenu)(D_00326290[D_0069A610].w0, 0);
        func_002EF240(D_00572C10, D_00326290[D_0069A610].w0);
        func_002EF240(D_00572C28, TkMenuGetPlayerListMax());
        func_002EF240(D_00572C40, TkMenuGetSummonListMax());
        *st = 6;
        break;
    case 6:
    case 7:
        if (((TkMenuMainGetMenuActiveMask() >> D_00326290[D_0069A610].w0) & 1) == 0) {
            *st = 8;
        }
        break;
    case 8:
        {
            int mask;
            SndSepLock(0);
            TkMn2SetMainFrameRatioDiff(16);
            mask = TkMenuMainGetMenuActiveMask();
            func_002EF240(D_00572C58);
            func_002EF240(D_00572C70, mask);
            *st = 9;
        }
        break;
    case 9:
        *st = 10;
    case 10:
        TkMenuSetDummyControlerFlag(0);
        *(AlignedSaveData *)&D_003194D0 = *(AlignedSaveData *)D_0069A60C; /* DEBT(CAST): preserve aligned doubleword restore transfers. */
        TkMenuRefreshPartyList();
        func_00242668();
        TkMsSetSaveParamAll();
        TkMenuMainRemoveMenu(0x16);
        break;
    }
}

void func_0023CB90(void) {
}

void func_0023CB98(Task *o) { o->control.step = 0; }

void MenuTuto_SetChoice(int a, int b) {
    D_00323954 = 1;
    D_0069A610 = b;
}

void func_0023CBB8(void) {
}

void MenuTuto_ClearChosen(void) {
    D_00323954 = 0;
}
