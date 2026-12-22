/* tu_271 0x249328-0x249928: low; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_aeon.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/status_history.h"

u8 *TkMenuMainMes(int a0) { return MsMenuGetText(9, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu1Mes(int a0) { return MsMenuGetText(1, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu2Mes(int a0) { return MsMenuGetText(2, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuSaveMes(int a0) { return MsMenuGetText(3, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuBuildMes(int a0) { return MsMenuGetText(6, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuConfigMes(int a0) { return MsMenuGetText(7, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuItemMes(int a0) { return MsMenuGetText(8, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuNameMes(int a0) { return MsMenuGetText(10, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuStatusMes(int a0) { return MsMenuGetText(11, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuSummonMes(int a0) { return MsMenuGetText(12, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuArmsMes(int a0) { return MsMenuGetText(5, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuMainHelp(int a0) { return MsMenuGetHelp(9, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu1Help(int a0) { return MsMenuGetHelp(1, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu2Help(int a0) { return MsMenuGetHelp(2, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuSaveHelp(int a0) { return MsMenuGetHelp(3, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuBuildHelp(int a0) { return MsMenuGetHelp(6, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuConfigHelp(int a0) {
    int v = MsGetSaveConfigHiragana();

    if (MsGetSaveConfigEnglish() == 0) {
        return MsMenuGetHelp(7, a0, v);
    }
    return MsMenuGetHelp(0xE, a0, v);
}

u8 *TkMenuItemHelp(int a0) { return MsMenuGetHelp(8, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuNameHelp(int a0) { return MsMenuGetHelp(10, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuStatusHelp(int a0) { return MsMenuGetHelp(11, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuSummonHelp(int a0) { return MsMenuGetHelp(12, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuArmsHelp(int a0) { return MsMenuGetHelp(5, a0, MsGetSaveConfigHiragana()); }

u8 *TkMenuGetImportantHelp(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    KeyItemData *t = MsImportantPtr(id, &pos);

    pos += t->help.parts[sel].offset;
    return pos;
}

u8 *TkMenuGetImportantName(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    KeyItemData *t = MsImportantPtr(id, &pos);

    pos += t->name.parts[sel].offset;
    return pos;
}

u8 *TkMenuGetCommandName(int id) {
    u8 *pos;
    int sel = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *t = MsGetRomPlyCommand(id, &pos);

    pos += t->action.name.parts[sel].offset;
    return pos;
}
