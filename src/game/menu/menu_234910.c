/* tu_259 0x234910-0x234a30: low; unk_234910 (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"

void func_00234910(void) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    func_00225B00();
}

void func_00234948(void) {
}

void TkMenuOpenNameEntry(int a, int b)
{
    char *name;

    if (b == 11) {
        name = MsGetSaveChrName(11);
        if (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0) {
            Atel_NameToLang1(TOMenuGetNameMes(g_TkMenuNameEntryCharInfoJp[11].id), name);
        } else {
            func_002F072C(name, (char *)TOMenuGetNameMes(g_TkMenuNameEntryCharInfoIntl[11].id));
        }
    }
    TkMenuOpenNameEntryWindow(0, b);
    TkMn2SeqStartScene(g_TkMenuNameEntrySeqScene0);
    TkMn2SeqStartScene(g_TkMenuNameEntrySeqScene22);
}

void func_00234A00(void) {
    TkMn2SeqStopScene(&g_TkMenuNameEntrySeqScene0);
    TkMn2SeqStopScene(&g_TkMenuNameEntrySeqScene22);
}

void func_00234A28(void) {
}
