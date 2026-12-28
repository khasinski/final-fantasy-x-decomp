/* tu_271 0x249328-0x249928: low; ~Tk (config/tu_map.tsv) */
/* Text access for the menu screens. Each text table (main, item, save, equipment, config, status, aeon and others)
 * has one small function for its labels and one for its help lines, through MsMenuGetText and MsMenuGetHelp. The
 * hiragana setting of the save data selects the text variant. The last three functions return the help and name of a
 * key item and the name of a player command. */
#include "common.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_aeon.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/status_history.h"

u8 *TkMenuMainMes(int id) { return MsMenuGetText(9, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu1Mes(int id) { return MsMenuGetText(1, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu2Mes(int id) { return MsMenuGetText(2, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuSaveMes(int id) { return MsMenuGetText(3, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuBuildMes(int id) { return MsMenuGetText(6, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuConfigMes(int id) { return MsMenuGetText(7, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuItemMes(int id) { return MsMenuGetText(8, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuNameMes(int id) { return MsMenuGetText(10, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuStatusMes(int id) { return MsMenuGetText(11, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuSummonMes(int id) { return MsMenuGetText(12, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuArmsMes(int id) { return MsMenuGetText(5, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuMainHelp(int id) { return MsMenuGetHelp(9, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu1Help(int id) { return MsMenuGetHelp(1, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuMenu2Help(int id) { return MsMenuGetHelp(2, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuSaveHelp(int id) { return MsMenuGetHelp(3, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuBuildHelp(int id) { return MsMenuGetHelp(6, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuConfigHelp(int id) {
#ifdef FFX_MSG_EARLY
    return MsMenuGetHelp(7, id, MsGetSaveConfigHiragana());
#else
    int hiragana = MsGetSaveConfigHiragana();

    if (MsGetSaveConfigEnglish() == 0) {
        return MsMenuGetHelp(7, id, hiragana);
    }
    return MsMenuGetHelp(0xE, id, hiragana);
#endif
}

u8 *TkMenuItemHelp(int id) { return MsMenuGetHelp(8, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuNameHelp(int id) { return MsMenuGetHelp(10, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuStatusHelp(int id) { return MsMenuGetHelp(11, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuSummonHelp(int id) { return MsMenuGetHelp(12, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuArmsHelp(int id) { return MsMenuGetHelp(5, id, MsGetSaveConfigHiragana()); }

u8 *TkMenuGetImportantHelp(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    KeyItemData *item = MsImportantPtr(id, &pos);

    pos += item->help.parts[hiragana].offset;
    return pos;
}

u8 *TkMenuGetImportantName(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    KeyItemData *item = MsImportantPtr(id, &pos);

    pos += item->name.parts[hiragana].offset;
    return pos;
}

u8 *TkMenuGetCommandName(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &pos);

    pos += command->action.name.parts[hiragana].offset;
    return pos;
}
