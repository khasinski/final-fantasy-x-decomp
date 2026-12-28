/* tu_259 0x234910-0x234a30: low; unk_234910 (config/tu_map.tsv) */
/* Entry points of the name entry screen, menu number 14 in the process table of the menu (tk_242040.c). Opening
 * starts the two layout scenes and the input window, which is in tk_232C88.c; closing stops the scenes. For character
 * 11 (an aeon) the saved name is first set back to the default name of the game language. The draw callback only
 * sends an empty packet. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void MenuNameEntry_DrawEmptyPacket(void) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawKickSyncPacket();
}

void MenuNameEntry_RegistNop(void) {
}

void TkMenuOpenNameEntry(int unused, int chr)
{
    char *name;

    if (chr == 11) {
        name = MsGetSaveChrName(11);
#ifdef FFX_TARGET_JP
        strcpy(name, (char *)TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[11].id));
#else
#ifdef FFX_MSG_EARLY
        if (FFXGetLang() == 0) {
            strcpy(name, (char *)TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[11].id));
#else
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            Atel_NameToLang1(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[11].id), name);
#endif
        } else {
            strcpy(name, (char *)TOMenuGetNameMes(g_TkMenuNameEntryCharInfoIntl[11].id));
        }
#endif
    }
    TkMenuOpenNameEntryWindow(0, chr);
    TkMn2SeqStartScene(g_TkMenuNameEntrySeqScene0);
    TkMn2SeqStartScene(g_TkMenuNameEntrySeqScene22);
}

void MenuNameEntry_StopScenes(void) {
    TkMn2SeqStopScene(&g_TkMenuNameEntrySeqScene0);
    TkMn2SeqStopScene(&g_TkMenuNameEntrySeqScene22);
}

void MenuNameEntry_RemoveNop(void) {
}

#ifndef FFX_PARTIAL_EE
void MenuNameEntry_SleepWhenDone(void);

V5Proc g_TkMenuNameEntryProcs __attribute__((section(".data.tk_name_entry"))) = {
    .update = (int (*)())MenuNameEntry_SleepWhenDone,
    .draw = (int (*)())MenuNameEntry_DrawEmptyPacket,
    .onRegister = (void (*)(V5Proc *, int))MenuNameEntry_RegistNop,
    .activate = (void (*)(V5Proc *, int))TkMenuOpenNameEntry,
    .sleep = (void (*)(V5Proc *))MenuNameEntry_StopScenes,
    .remove = (void (*)(V5Proc *))MenuNameEntry_RemoveNop,
};
#endif
