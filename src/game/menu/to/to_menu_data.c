/* tu_247 0x2207e8-0x220f30: medium; ~TOMenuOpenPktBuffTmp (config/tu_map.tsv) */
/* Small access functions for the menu code. One group returns the fixed addresses and sizes of the menu work, packet
 * and face texture buffers and opens the temporary packet buffer for drawing. The other returns names and help texts
 * from the text files of the single menu screens, such as items, equipment, status, aeons, config and name entry, and
 * of key items and commands, in the kana or the kanji version set in the config. */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_to_ext.h"
#include "ffx/menu_popup.h"
#include "ffx/menu_layout.h"

#include "ffx/menu_work_addr.h"

/* Help menu GS VRAM block pointers. */
#define TO_PLAYER_FACE_CBP   0x2ED0
#define TO_SUMMON_FACE_CBP   0x2ED4

void func_002207E8(void) {
}

uptr TOMenuGetMainWorkAdrs(void)
{
    return TO_BUF_MAIN_ADDR;
}

u32 TOMenuGetMainWorkSize(void)
{
    return TO_BUF_MAIN_SIZE;
}

uptr TOMenuGetHelpWorkAdrs(void)
{
    return TO_BUF_WORK_ADDR;
}

u32 TOMenuGetHelpWorkSize(void)
{
    return TO_BUF_WORK_SIZE;
}

uptr TOMenuGetPacketBuffTmpAdrs(void)
{
    return TO_BUF_PKT_TMP_ADDR;
}

u32 TOMenuGetPacketBuffTmpSize(void)
{
    return TO_BUF_PKT_TMP_SIZE;
}

uptr TOMenuGetAbilitymapWorkAdrs(void)
{
    return TO_BUF_TK_MENU_ADDR;
}

u32 TOMenuGetAbilitymapWorkSize(void)
{
    return TO_BUF_TK_MENU_SIZE;
}

uptr TOMenuGetPacketBuffAdrs(void)
{
    return TO_BUF_CMD_REC_ADDR;
}

u32 TOMenuGetPacketBuffSize(void)
{
    return TO_BUF_CMD_REC_SIZE;
}

u32 TOMenuGetFacePlyTexAdrs(void)
{
    return TO_BUF_SUB0_ADDR;
}

u32 TOMenuGetFacePlyTexSize(void)
{
    return TO_BUF_SUB0_SIZE;
}

u32 TOMenuGetFacePlyTexCbp(void)
{
    return TO_PLAYER_FACE_CBP;
}

u32 TOMenuGetFaceSmnTexAdrs(void)
{
    return TO_BUF_SUB1_ADDR;
}

u32 TOMenuGetFaceSmnTexSize(void)
{
    return TO_BUF_SUB1_SIZE;
}

u32 TOMenuGetFaceSmnTexCbp(void)
{
    return TO_SUMMON_FACE_CBP;
}

void TOMenuOpenPktBuffTmp(void)
{
    TOSetPktBuffAdrs(TO_BUF_PKT_TMP_ADDR, TO_BUF_PKT_TMP_SIZE, TO_BUF_PKT_TMP_KICK);
    TOOpenPktbuff();
}

void TOMenuDrawKickTmp(void)
{
    TOClosePktbuff();
    TODrawKick();
}

u8 *TOMenuGetMainMes(int id)
{
    return MsMenuGetText(MENU_TEXT_MAIN, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu1Mes(int id)
{
    return MsMenuGetText(MENU_TEXT_MENU1, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu2Mes(int id)
{
    return MsMenuGetText(MENU_TEXT_MENU2, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSaveMes(int id)
{
    return MsMenuGetText(MENU_TEXT_SAVE, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetBuildMes(int id)
{
    return MsMenuGetText(MENU_TEXT_BUILD, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetConfigMes(int id)
{
    return MsMenuGetText(MENU_TEXT_CONFIG, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetItemMes(int id)
{
    return MsMenuGetText(MENU_TEXT_ITEM, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetNameMes(int id)
{
    return MsMenuGetText(MENU_TEXT_NAME, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetStatusMes(int id)
{
    return MsMenuGetText(MENU_TEXT_STATUS, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSummonMes(int id)
{
    return MsMenuGetText(MENU_TEXT_SUMMON, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetArmsMes(int id)
{
    return MsMenuGetText(MENU_TEXT_ARMS, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMainHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_MAIN, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu1Help(int id)
{
    return MsMenuGetHelp(MENU_TEXT_MENU1, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu2Help(int id)
{
    return MsMenuGetHelp(MENU_TEXT_MENU2, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSaveHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_SAVE, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetBuildHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_BUILD, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetConfigHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_CONFIG, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetItemHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_ITEM, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetNameHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_NAME, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetStatusHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_STATUS, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSummonHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_SUMMON, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetArmsHelp(int id)
{
    return MsMenuGetHelp(MENU_TEXT_ARMS, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetGetImportantHelp(int id)
{
    u8 *text;
    int isKana = AtelGetSaveConfigHiragana() != 0;
    KeyItemData *item = MsImportantPtr(id, &text);

    text += item->help.parts[isKana].offset;
    return text;
}

u8 *TOMenuGetGetImportantName(int id)
{
    u8 *text;
    int isKana = AtelGetSaveConfigHiragana() != 0;
    KeyItemData *item = MsImportantPtr(id, &text);

    text += item->name.parts[isKana].offset;
    return text;
}

u8 *TOMenuGetGetCommandName(int id)
{
    u8 *text;
    int isKana = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &text);

    text += command->action.name.parts[isKana].offset;
    return text;
}

u8 *TOMenuGetGetCommandHelp(int id)
{
    u8 *text;
    int isKana = AtelGetSaveConfigHiragana() != 0;
    PlayerCommandData *command = MsGetRomPlyCommand(id, &text);

    text += command->action.help.parts[isKana].offset;
    return text;
}

void TOMenuHelpSetExtMode(s32 mode, s32 arg)
{
    g_TOMenuHelpExtMode = mode;
    g_TOMenuHelpExtArg = arg;
}

s32 TOMenuHelpGetExtMode(void)
{
    return g_TOMenuHelpExtMode;
}

s32 TOMenuHelpGetExtArg(void)
{
    return g_TOMenuHelpExtArg;
}

#ifndef FFX_PARTIAL_EE
/* TOMenuHelpSetExtMode supplies the argument for the next help request. */
s32 g_TOMenuHelpExtArg PAL_DATA("help_ext_arg") = -1;
#endif
