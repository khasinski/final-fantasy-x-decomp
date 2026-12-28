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

/* Help menu work and GS VRAM block pointers; the other areas are in menu_work_addr.h */
#define TO_BUF_WORK_ADDR     0x800000
#define TO_BUF_WORK_SIZE     0x200000
#define TO_VRAM_TBP0         0x2ED0
#define TO_VRAM_TBP1         0x2ED4

void func_002207E8(void) {
}

uptr func_002207F0(void)
{
    return TO_BUF_MAIN_ADDR;
}

u32 func_002207F8(void)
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
    return TO_VRAM_TBP0;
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
    return TO_VRAM_TBP1;
}

void TOMenuOpenPktBuffTmp(void)
{
    TOSetPktBuffAdrs(TO_BUF_PKT_TMP_ADDR, TO_BUF_PKT_TMP_SIZE, 0x75300);
    TOOpenPktbuff();
}

void TOMenuDrawKickTmp(void)
{
    TOClosePktbuff();
    TODrawKick();
}

u8 *TOMenuGetMainMes(int id)
{
    return MsMenuGetText(9, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu1Mes(int id)
{
    return MsMenuGetText(1, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu2Mes(int id)
{
    return MsMenuGetText(2, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSaveMes(int id)
{
    return MsMenuGetText(3, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetBuildMes(int id)
{
    return MsMenuGetText(6, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetConfigMes(int id)
{
    return MsMenuGetText(7, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetItemMes(int id)
{
    return MsMenuGetText(8, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetNameMes(int id)
{
    return MsMenuGetText(10, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetStatusMes(int id)
{
    return MsMenuGetText(11, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSummonMes(int id)
{
    return MsMenuGetText(12, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetArmsMes(int id)
{
    return MsMenuGetText(5, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMainHelp(int id)
{
    return MsMenuGetHelp(9, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu1Help(int id)
{
    return MsMenuGetHelp(1, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetMenu2Help(int id)
{
    return MsMenuGetHelp(2, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSaveHelp(int id)
{
    return MsMenuGetHelp(3, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetBuildHelp(int id)
{
    return MsMenuGetHelp(6, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetConfigHelp(int id)
{
    return MsMenuGetHelp(7, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetItemHelp(int id)
{
    return MsMenuGetHelp(8, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetNameHelp(int id)
{
    return MsMenuGetHelp(10, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetStatusHelp(int id)
{
    return MsMenuGetHelp(11, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetSummonHelp(int id)
{
    return MsMenuGetHelp(12, id, MsGetSaveConfigHiragana());
}

u8 *TOMenuGetArmsHelp(int id)
{
    return MsMenuGetHelp(5, id, MsGetSaveConfigHiragana());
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
