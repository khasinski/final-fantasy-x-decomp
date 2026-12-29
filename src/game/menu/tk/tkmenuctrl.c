/* tu_269 0x242040-0x2454c0: low; ~Tk (config/tu_map.tsv) */
/* Core of the main menu system. TkMenuStart runs its own frame loop until no menu is active: it opens the menus that
 * belong to the mode, then updates and draws the 25 menu slots and their windows in layers each frame. Except for the
 * battle result, it saves the VRAM first and restores the picture at the end. The file also holds the pause screen,
 * the first read of the menu files, the help bar, the player and aeon lists and access to the save data. */
#include "common.h"
#include "ffx/gs_psm.h"
#include "ffx/gs_image.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_aeon.h"
#include "ffx/op_pad.h"
#include "ffx/menu_screens.h"
#include "ffx/menu_layout.h"
#include "ffx/menu_queue.h"
#include "ffx/menu_work_addr.h"
#include "ffx/battle_ids.h"

/* A block of the picture memory that is saved for the time of the menu: 32 lines of 512 pixels */
enum {
    BLOCK_LINES = 32,
    BLOCK_WORDS = BLOCK_LINES * MENU_SCREEN_W, /* distance in GS memory, in 32-bit words */
    BLOCK_BYTES = 4 * BLOCK_WORDS,             /* PSMCT32 */
    FRAME_BLOCK_BYTES = 3 * BLOCK_WORDS,       /* PSMCT24 */
    SCREEN_BLOCKS = MENU_SCREEN_H / BLOCK_LINES,
    PAUSE_BLOCKS = 7,
    MENU_VRAM_WORD = 0xBC000,
    PAUSE_VRAM_WORD = 0x68000 /* also the upload area for a single strip */
};

extern GsStoreImage g_TkMenuStoreImage;
extern GsLoadImage g_TkMenuLoadImage;

int TkMenuGetFrameCount(void) {
    return g_TkMenuFrameCount;
}

void TkInitMenuIconNop(void) {
}

void func_00242058(void) {
}

void MenuMain_StoreVramBlock(void *buffer, int vramWord, int size)
{
    sceGsSetDefStoreImage(&g_TkMenuStoreImage, vramWord / 64, MENU_SCREEN_W / 64, SCE_GS_PSMCT32,
                          0, 0, MENU_SCREEN_W, size / (4 * MENU_SCREEN_W));
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecStoreImage(&g_TkMenuStoreImage, buffer);
    sceGsSyncPath(0, 0);
}

void MenuMain_LoadVramBlock(void *buffer, int vramWord, int size)
{
    sceGsSetDefLoadImage(&g_TkMenuLoadImage, vramWord / 64, MENU_SCREEN_W / 64, SCE_GS_PSMCT32,
                         0, 0, MENU_SCREEN_W, size / (4 * MENU_SCREEN_W));
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&g_TkMenuLoadImage, buffer);
    sceGsSyncPath(0, 0);
}

void MenuMain_StoreFrameBlock(void *buffer, int vramWord, int size)
{
    sceGsSetDefStoreImage(&g_TkMenuStoreImage, vramWord / 64, MENU_SCREEN_W / 64, SCE_GS_PSMCT24,
                          0, 0, MENU_SCREEN_W, size / (3 * MENU_SCREEN_W));
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecStoreImage(&g_TkMenuStoreImage, buffer);
    sceGsSyncPath(0, 0);
}

void MenuMain_LoadFrameBlock(void *buffer, int vramWord, int size)
{
    sceGsSetDefLoadImage(&g_TkMenuLoadImage, vramWord / 64, MENU_SCREEN_W / 64, SCE_GS_PSMCT24,
                         0, 0, MENU_SCREEN_W, size / (3 * MENU_SCREEN_W));
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&g_TkMenuLoadImage, buffer);
    sceGsSyncPath(0, 0);
}

void MenuMain_LoadPsmt8Image256(void *buffer, int vramWord)
{
    sceGsSetDefLoadImage(&g_TkMenuLoadImage, vramWord / 64, 4, SCE_GS_PSMT8, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsExecLoadImage(&g_TkMenuLoadImage, buffer);
    sceGsSyncPath(0, 0);
}

int TkMenuGetPlayerListMask(void) {
    return g_TkMenuPlayerListMask;
}

int TkMenuSummonEnableMask(void) {
    return g_TkMenuSummonEnableMask;
}

u32 TkMenuGetTime(void) { return TkGetSaveEventAddress()->playSeconds; }

int TkMenuGetWeapon(int idx) { return MsGetSavePlayerPtr(idx)->weapon; }

u8 *TOGetSaveGilAddress(void) { return (u8 *)&TkGetSaveEventAddress()->party.gil; }

int TOBit16(u16 *bits, int index) { return (bits[index / 16] >> (index % 16)) & 1; }

int TkMenuGetArmor(int idx) { return MsGetSavePlayerPtr(idx)->armor; }

int TkMenuGetSP(int id) { return MsGetSaveSP(id); }

int TkMenuGetNextAP(int id) { return MsGetNextAP(id) - MsGetSaveNextAP(id); }

int TkMenuGetGil(void) { return MsGetGIL(); }

int TkMsImportantGet(int id) { return MsImportantGet(id); }

s32 TkMenuGetHP(int idx) { return MsGetSavePlayerPtr(idx)->hp; }

void TkMenuSetHP(int idx, int hp) {
    PartySlot *player = MsGetSavePlayerPtr(idx);

    player->hp = hp;
    if (hp != 0) {
        player->recoveryBattles = 0;
    }
}

s32 TkMenuGetMaxHP(int idx) { return MsGetSavePlayerPtr(idx)->maxHp; }

u8 TkMenuGetLimit(int idx) { return MsGetSavePlayerPtr(idx)->overdrive; }

u8 TkMenuGetLimitMax(int idx) { return MsGetSavePlayerPtr(idx)->overdriveMax; }

s32 TkMenuGetMP(int idx) { return MsGetSavePlayerPtr(idx)->mp; }

void TkMenuSetMP(int idx, int mp) { MsGetSavePlayerPtr(idx)->mp = mp; }

s32 TkMenuGetMaxMP(int idx) { return MsGetSavePlayerPtr(idx)->maxMp; }

void TkMenuSetHelpRatioDiff2(int diff) {
    g_TkMenuHelpRatioDiff2 = diff;
}

int TkMenuGetHelpRatio(void) {
    return g_TkMenuHelpRatio;
}

void TkMenuSetSP(int idx, int sp) { MsGetSavePlayerPtr(idx)->sphereLevels = sp; }

/* Debug text carried by the September build and both European demos. */
#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define TK_MENU_TRACE
extern const char g_TkTraceTutorialMode[];
extern const char g_TkTraceAtelBinAddress[];
extern const char g_TkTraceAtelBinDone[];
extern const char g_TkTraceAtelMsbAddress[];
extern const char g_TkTraceAtelMsbDone[];
extern const char g_TkTraceReadIcon[];
extern const char g_TkTraceMenuSeparator[];
extern const char g_TkTraceMenuType[];
extern const char g_TkTraceMenuValue[];
extern const char g_TkTraceMenuRegistDone[];
extern const char g_TkTraceSetSaveParamAll[];
extern const char g_TkTraceNoWindow[];
extern const char g_TkTraceMenuCtrlFile[];
extern const char g_TkTraceHelpJump[];
extern const char g_TkTraceKeepFrameBuffer[];
extern const char g_TkTraceBrushInit[];
extern const char g_TkTraceBrushDone[];
extern const char g_TkTraceRecoverFrameBuffer[];
extern const char g_TkTracePauseTerm[];
extern const char g_TkTraceSamePlayer[];
extern const char g_TkTracePlayerSeparator[];
extern const char g_TkTracePlayerMask[];
extern const char g_TkTraceJoinedMask[];
extern const char g_TkTracePlayerMax[];
extern const char g_TkTracePlayerCount[];
extern const char g_TkTracePlayerSlot[];
extern const char g_TkTraceMemberListError[];
extern char g_TkTraceDrawUsedMax[];
extern u32 TkMn2GetDrawUsedMax(void);
#endif

void TkMenuUpdateAllPara(void)
{
#ifdef TK_MENU_TRACE
    printf(g_TkTraceSetSaveParamAll);
#endif
    abmap_update_all_para();
}

BattleItemData *TkMsGetRomItem(int id, u8 **out)
{
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana() != 0;
    BattleItemData *item = MsGetRomItem(id, &pos);

    pos += item->action.name.parts[hiragana].offset;
    *out = pos;
    return item;
}

u8 TkMenuGetPlayerFromIndex(int index) {
    index = index < 0 ? 0 : (index > TkMenuGetPlayerListMax() - 1 ? TkMenuGetPlayerListMax() - 1 : index);
    return g_TkMenuPlayerList[index];
}

int TkMenuGetPlayerFromIndex2(int index) {
    index = index < 0 ? 0 : (index > TkMenuGetPlayerListMax2() - 1 ? TkMenuGetPlayerListMax2() - 1 : index);
    return g_TkMenuPlayerList[index];
}

u8 TkMenuGetSummonFromIndex(int index) {
    index = index < 0 ? 0 : (index > g_TkMenuSummonListMax - 1 ? g_TkMenuSummonListMax - 1 : index);
    return g_TkMenuSummonList[index];
}

u8 TkMenuGetSummonIdFromIndex(int index) {
    index = index < 0 ? 0 : (index > g_TkMenuSummonTotalMax - 1 ? g_TkMenuSummonTotalMax - 1 : index);
    return g_TkMenuSummonIdTable[index];
}

int TkMenuGetSummonTotalMax(void) {
    return g_TkMenuSummonTotalMax;
}

int TkMenuGetPlayerListMax(void) {
    if (TkMenuMainGetIgnoreJoinFlag()) {
        return g_TkMenuPlayerCount;
    }
    return g_TkMenuPlayerListMax;
}

int TkMenuGetPlayerListMax2(void) {
    return g_TkMenuPlayerCount;
}

int TkMenuGetSummonListMax(void) {
    return g_TkMenuSummonListMax;
}

int TkMenuGetInPartyCount(void) {
    return g_TkMenuInPartyCount;
}

void MenuParty_RefreshMask(void) {
    int i;
    u8 player;

    g_TkMenuPartyBits = 0;
    for (i = 0; i < TkMenuGetInPartyCount(); i++) {
        player = g_TkMenuPlayerList[i];
        if (player != 0xFF) {
            g_TkMenuPartyBits |= 1 << player;
        }
    }
}

int TkMenuGetPartyBits(void) {
    return g_TkMenuPartyBits;
}

int TkMenuGetCurrentPlayer(void) {
    return g_TkMenuPlayerList[g_TkMenuCurrentPlayerPos];
}

void TkMenuSetCurrentPlayerPos(int pos) {
    g_TkMenuCurrentPlayerPos = pos;
}

int TkMenuGetCurrentSummon(void) {
    return g_TkMenuSummonList[g_TkMenuCurrentSummonPos];
}

int TkMenuGetCurrentPlayerPos(void) {
    return g_TkMenuCurrentPlayerPos;
}

int TkMenuGetCurrentSummonPos(void) {
    return g_TkMenuCurrentSummonPos;
}

void TkMenuSetNextPlayer(void)
{
    g_TkMenuCurrentPlayerPos++;
    if (g_TkMenuCurrentPlayerPos >= TkMenuGetPlayerListMax()) {
        g_TkMenuCurrentPlayerPos = 0;
    }
    g_TkMenuPlayerStep = 1;
}

int TkMenuGetPlayerSwitchEnabled(void) {
    return g_TkMenuPlayerSwitchEnabled;
}

int TkMenuSetPlayerSwitchEnabled(int unused) /* callers pass 0 or 1; the flag is always set */
{
    g_TkMenuPlayerSwitchEnabled = 1;
    NO_RESULT;
}

void TkMenuSetPrevPlayer(void)
{
    g_TkMenuCurrentPlayerPos--;
    if (g_TkMenuCurrentPlayerPos < 0) {
        g_TkMenuCurrentPlayerPos = TkMenuGetPlayerListMax() - 1;
    }
    g_TkMenuPlayerStep = -1;
}

void TkMenuSetNextPlayer2(void)
{
    g_TkMenuCurrentPlayerPos++;
    if (g_TkMenuCurrentPlayerPos >= TkMenuGetPlayerListMax2()) {
        g_TkMenuCurrentPlayerPos = 0;
    }
    g_TkMenuPlayerStep = 1;
}

void TkMenuSetPrevPlayer2(void)
{
    g_TkMenuCurrentPlayerPos--;
    if (g_TkMenuCurrentPlayerPos < 0) {
        g_TkMenuCurrentPlayerPos = TkMenuGetPlayerListMax2() - 1;
    }
    g_TkMenuPlayerStep = -1;
}

void TkMenuSetNextSummon(void) {
    g_TkMenuCurrentSummonPos++;
    if (g_TkMenuCurrentSummonPos >= g_TkMenuSummonListMax) {
        g_TkMenuCurrentSummonPos = 0;
    }
    g_TkMenuSummonStep = 1;
}

void TkMenuSetPrevSummon(void) {
    g_TkMenuCurrentSummonPos--;
    if (g_TkMenuCurrentSummonPos < 0) {
        g_TkMenuCurrentSummonPos = g_TkMenuSummonListMax - 1;
    }
    g_TkMenuSummonStep = -1;
}

s8 TkMenuGetPlayerStep(void) {
    return g_TkMenuPlayerStep;
}

s8 TkMenuGetSummonStep(void) {
    return g_TkMenuSummonStep;
}

u8 *TkMenuGetItemHelp(int id) {
    u8 *pos;
    int hiragana = AtelGetSaveConfigHiragana();
    BattleItemData *item = MsGetRomItem(id, &pos);

    if (hiragana != 0) {
        hiragana = 1;
    }
    pos += item->action.help.parts[hiragana].offset;
    return pos;
}

int MenuPlayer_DamageClass2(int id)
{
    int hp = TkMenuGetHP(id);
    int maxHp = TkMenuGetMaxHP(id);

    if (MsGetSavePlyJoin(id) == 0 && MsGetSavePlyJoined(id) == 1) {
        return 1;
    }
#ifdef FFX_MSG_EARLY
    return MsCalcWeakLevel(hp, maxHp) > 1 ? 2 : 0;
#else
    return MsCalcWeakLevel(hp, maxHp) > 0 ? 2 : 0;
#endif
}

int MenuPlayer_DamageClass(int id)
{
    int hp = TkMenuGetHP(id);
    int maxHp = TkMenuGetMaxHP(id);

    if (MsGetSavePlyJoin(id) == 0 && TkMenuMainGetIgnoreJoinFlag() == 0) {
        return 1;
    }
    if (MsGetSavePlyJoin(id) == 0 && MsGetSavePlyJoined(id) == 1) {
        return 1;
    }
#ifdef FFX_MSG_EARLY
    return MsCalcWeakLevel(hp, maxHp) > 1 ? 2 : 0;
#else
    return MsCalcWeakLevel(hp, maxHp) > 0 ? 2 : 0;
#endif
}

extern int g_TkMenuPlayerJoinedMask;
extern u8 *MsGetSaveInParty(int *);
extern u8 *MsGetSaveOutParty(int *);

void TOPlayerListInit(int openMode)
{
    int partyCount;
    int mode = openMode & TK_MENU_MODE_MASK;
    int joined_mask;
    int mask = 0;
    int count = 0;
    int i;
    u8 *party;

    g_TkMenuPlayerListMask = 0;
    g_TkMenuPlayerJoinedMask = 0;
    party = MsGetSaveInParty(&partyCount);
    joined_mask = 0;
    g_TkMenuPartyBits = 0;
    for (i = 0; i < partyCount; i++) {
        if (party[i] != 0xFF && party[i] != 7 && mode != TK_MENU_MODE_BTL_END) {
            g_TkMenuPlayerList[count] = party[i];
            count++;
            mask |= 1 << party[i];
            g_TkMenuPartyBits |= 1 << party[i];
        }
    }
    g_TkMenuInPartyCount = count;
    party = MsGetSaveOutParty(&partyCount);
    for (i = 0; i < partyCount; i++) {
        if (party[i] != 0xFF && party[i] != 7 && mode != TK_MENU_MODE_BTL_END) {
            g_TkMenuPlayerList[count] = party[i];
            count++;
            mask |= 1 << party[i];
        }
    }
    g_TkMenuPlayerListMax = count;
    g_TkMenuPlayerListMask = mask;
    for (i = 0; i < 8; i++) {
        if (MsGetSavePlyJoined(i) && i != 7 && mode != TK_MENU_MODE_BTL_END) {
            joined_mask |= 1 << i;
#ifdef TK_MENU_TRACE
            if ((mask >> i) & 1) {
                printf(g_TkTraceSamePlayer, i);
            } else {
#else
            if (!((mask >> i) & 1)) {
#endif
                g_TkMenuPlayerList[count] = i;
                count++;
            }
        }
    }
    g_TkMenuPlayerCount = count;
    g_TkMenuPlayerJoinedMask = joined_mask | mask;
#ifdef TK_MENU_TRACE
    printf(g_TkTracePlayerSeparator);
    printf(g_TkTracePlayerMask, g_TkMenuPlayerListMask);
    printf(g_TkTraceJoinedMask, g_TkMenuPlayerJoinedMask);
    printf(g_TkTracePlayerMax, g_TkMenuPlayerListMax);
    printf(g_TkTracePlayerCount, g_TkMenuPlayerCount);
    printf(g_TkTracePlayerSeparator);
#endif
    for (i = 0; i < count; i++) {
#ifdef TK_MENU_TRACE
        printf(g_TkTracePlayerSlot, i, g_TkMenuPlayerList[i]);
#endif
    }
    g_TkMenuCurrentPlayerPos = 0;
}

void TkMenuExchangePlayerPos(int first, int target)
{
    int outCount;
    int inCount;
    int position = target;
    int player = g_TkMenuPlayerList[first];
    int second = target;
    int other;
    int i;
    u8 *party;
    if (second >= g_TkMenuInPartyCount) {
        other = g_TkMenuPlayerList[second];
        position = -1;
        party = MsGetSaveOutParty(&outCount);
        for (i = 0; i < outCount; i++) {
            if (other == party[i]) {
                position = i + 3;
                break;
            }
        }
    } else {
        u8 *in_party = MsGetSaveInParty(&inCount);
        for (i = 0; i < inCount; i++) {
            if (player == in_party[i]) break;
        }
    }
#ifdef TK_MENU_TRACE
    if (position < 0) {
        printf(g_TkTraceMemberListError);
    } else
#else
    if (position >= 0)
#endif
    {
        u8 firstPlayer;
        u8 secondPlayer;
        MsExchangeSaveParty(player, position);
        firstPlayer = g_TkMenuPlayerList[first];
        secondPlayer = g_TkMenuPlayerList[second];
        g_TkMenuPlayerList[first] = secondPlayer;
        g_TkMenuPlayerList[second] = firstPlayer;
    }
    MenuParty_RefreshMask();
}

void TOSummonListInit(int unused)
{
    MenuCommandEntry *tbl = MsMenuStatusNum(0, 0);
    int i;
    int max;
    int ofs;
    u8 *slot;

    g_TkMenuSummonEnableMask = 0;
    slot = g_TkMenuSummonList;
    slot += 9;
    for (i = 9; i >= 0; i--) {
        *slot-- = 0xFF;
    }
    g_TkMenuSummonListMax = 0;
    max = TkMenuGetCommandMax(tbl, 5, 1, 0);
    ofs = TkMenuGetCommandOffset(tbl, 5, 1, 0);
    g_TkMenuSummonTotalMax = max;
    for (i = 0; i < max; i++) {
        u16 id = (tbl + i)[ofs].id;

        if (id == 0x64) {
            if (MsGetSavePlyJoin(0xF) != 0) {
                g_TkMenuSummonList[g_TkMenuSummonListMax++] = 0xF;
                g_TkMenuSummonEnableMask |= 1 << 0xF;
                g_TkMenuSummonList[g_TkMenuSummonListMax++] = 0x10;
                g_TkMenuSummonEnableMask |= 1 << 0x10;
                g_TkMenuSummonList[g_TkMenuSummonListMax++] = 0x11;
                g_TkMenuSummonEnableMask |= 1 << 0x11;
            }
        } else {
            if (MsGetSavePlyJoin(id) != 0) {
                g_TkMenuSummonList[g_TkMenuSummonListMax++] = id;
                g_TkMenuSummonEnableMask |= 1 << id;
            }
        }
        if (id == 0x64) {
            g_TkMenuSummonIdTable[i++] = 0xF;
            g_TkMenuSummonIdTable[i++] = 0x10;
            g_TkMenuSummonIdTable[i] = 0x11;
        } else {
            g_TkMenuSummonIdTable[i] = id;
        }
    }
    g_TkMenuCurrentSummonPos = 0;
}

void MenuMain_ResetWindow(Task *window) {
    s32 *entry;
    s32 index;

    index = 0xF;
    window->x00 = 0;
    window->x04 = 0;
    window->onRegister = 0;
    window->update = 0;
    window->draw = 0;
    window->canClose = 0;
    window->close = 0;
    window->control.check = 0;
    window->transition = 0;
    window->transitionStep = 0;
    window->selection = 0;
    window->extent = 0;
    window->playSound = 1;
    window->message = 0;
    window->state = 0;
    window->results[0] = -1;
    window->itemCount = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->group = 0;
    window->layer = 1;
    window->requiredSelections = 0;
    window->listMode = 0;
    window->results[1] = -1;
    window->owner = 1;
    window->switchMode = 0;
    window->active = 0;
    window->closeRequested = 0;
    window->selectionStep = 0;
    window->x = 0;
    window->y = 0;
    window->width = 0;
    window->x50 = 0;
    window->openRatio = 0;
    window->openStep = 0;
    entry = &MENU_RAW(window)->words[15];
    do {
        *entry = 0;
        index -= 1;
        entry = entry - 1;
    } while (index >= 0);
}

Task *MenuMain_ResetWindowRet(Task *window) {
    MenuMain_ResetWindow(window);
    return window;
}

void TkMenuMainFreeWindow(Task *window) {
    MenuMain_ResetWindow(window);
    window->active = 0;
    window->state = 0;
}

void TkMenuMainClearSelectWindow(Task *window) {
    if (window != 0) {
        window->selectionStep = 0;
        window->state = 0;
    }
}

void TkMenuMainRegistWindow(Task *window) {
    window->active = 1;
    window->state = 0;
    if (window->onRegister != 0) {
        window->onRegister(window);
    }
}

Task *TkMenuMainAllocWindow(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (g_TkMenuMainWindows[i].active == 0) {
            return MenuMain_ResetWindowRet(&g_TkMenuMainWindows[i]);
        }
    }
#ifdef TK_MENU_TRACE
    printf(g_TkTraceNoWindow, g_TkTraceMenuCtrlFile, 1630);
#endif
    return 0;
}

int TkMenuMainCountFreeWindows(void)
{
    int i;
    int count = 0;

    for (i = 0; i < 32; i++) {
        if (!g_TkMenuMainWindows[i].active) {
            count++;
        }
    }
    return count;
}

void TkMenuMainFreeWindowGroup(int group)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (g_TkMenuMainWindows[i].active == 1 && g_TkMenuMainWindows[i].group == group) {
            TkMenuMainFreeWindow(&g_TkMenuMainWindows[i]);
        }
    }
}

void TkMenuWindowStepFade(Task *window) {
    window->openRatio += window->openStep;
    if (window->openRatio < 0) {
        window->openRatio = 0;
    }
    if (window->openRatio >= 0x1000) {
        window->openRatio = 0x1000;
    }
}

void TOMenuCloseMainWindows(int owner)
{
    Task *window;
    int canClose;
    int i;

    for (i = 0; i < 16; i++) {
        window = &g_TkMenuMainWindows[i];
        if (window->owner != owner) {
            continue;
        }
        if (window->update != 0) {
            window->update(window);
        }
        if (window->closeRequested == 0) {
            continue;
        }
        canClose = 1;
        if (window->canClose != 0) {
            canClose = window->canClose(window);
        }
        if (canClose == 0) {
            continue;
        }
        if (window->close != 0) {
            window->close(window);
        } else {
            TkMenuMainFreeWindow(window);
        }
    }
}

void TkMenuDrawLayer(int layer)
{
    int i;

    if (g_TkMenuSkipUpperLayersFlag != 1 || layer < 6) {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
        TOSeqDrawLayer(1, layer);
        TOMenuDrawKickTmp();
        TkVU1SyncPath();
        for (i = 0; i < 16; i++) {
            if (g_TkMenuMainWindows[i].layer == layer && g_TkMenuMainWindows[i].draw != 0) {
                g_TkMenuMainWindows[i].draw(&g_TkMenuMainWindows[i]);
            }
        }
    }
}

void MenuMain_ResetAllWindows(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        i = i < 0 ? 0 : (i < 32 ? i : 31);
        MenuMain_ResetWindow(&g_TkMenuMainWindows[i]);
    }
}

void TkMenuMainRemoveMenu(int menu)
{
    V5Proc *procs;
    int index;

    index = menu < 0 ? 0 : (menu > TK_MENU_MAX - 1 ? TK_MENU_MAX - 1 : menu);
    procs = g_TkMenuMainMenus[index];
    g_TkMenuMainMenus[index] = 0;
    if (procs != 0 && procs->remove != 0) {
        procs->remove(procs);
    }
    g_TkMenuMainActiveMask &= ~(1 << index);
}

void TkMenuSetHelpMessage(u8 *message) {
    if (message != TkMenuHelpMessage) {
        g_TkMenuHelpMessagePtr = TkMenuHelpMessage;
        TkMenuHelpMessage = message;
        g_TkMenuHelpWindowAnim = 0;
    }
}

void TkMenuHelpWindowUpdate(Task *window)
{
    TkMenuMainGetCmdSlide();
    g_TkMenuHelpWindowAnim += 0x555;
    g_TkMenuHelpRatio += g_TkMenuHelpRatioDiff2;
    g_TkMenuHelpRatio = g_TkMenuHelpRatio < 0 ? 0 : (g_TkMenuHelpRatio > 0x1000 ? 0x1000 : g_TkMenuHelpRatio);
    if (g_TkMenuHelpWindowAnim >= 0x1000) {
        g_TkMenuHelpWindowAnim = 0x1000;
    }
}

void TkMenuHelpWindowDraw(Task *window)
{
    if (!(TkMenuMainGetMenuActiveMask() & ((1 << TK_MENU_HELP) | (1 << TK_MENU_ABILITY_MAP))))
    {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        TODrawMenuPlateXYWC2_Rfix(0x45, 0x46, g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpWinColor0, g_TOHelpWinColor1);
        TODrawMenuPlateXYWC2_Rfix(6, 7, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, g_TOHelpPlateColor0, g_TOHelpPlateColor1);
#ifdef FFX_TARGET_JP
        EE_PROTO(int (*)(int, int, int), TOMkpShapeXY)(0x3E, g_TOHelpWinX + 0x50, g_TOHelpWinY);
#else
        TOMkpShapeXY(0x3E, g_TOHelpWinX + 0x50, g_TOHelpWinY);
#endif
        if (TkMenuHelpMessage != 0)
        {
            TOMkpBaseMesFontPlain(TkMenuHelpMessage, g_TOHelpPlateX + g_TOHelpTextOfsX, g_TOHelpPlateY + g_TOHelpTextOfsY);
        }
#ifdef TK_MENU_TRACE
        if (TODebugGetPadPrintFlag()) {
            TODapsSetPos(312, 176);
            TODapsPrintf(g_TkTraceDrawUsedMax, TkMn2GetDrawUsedMax());
        }
#endif
        TOMenuDrawKickTmp();
        TkVU1SyncPath();
    }
}

void TOMenuMainWindowOpen(void)
{
    Task *window = TkMenuMainAllocWindow();

    g_TOMenuMainWindowTask = window;
    window->onRegister = 0;
    window->update = TkMenuHelpWindowUpdate;
    window->draw = TkMenuHelpWindowDraw;
    window->canClose = 0;
    window->close = 0;
    {
        MenuSelectionCheck *check = &window->control.check;
        *check = 0;
    }
    window->layer = 6;
    window->group = 1;
    window->x = 0;
    window->y = 9;
    window->width = 0x200;
    TkMenuHelpMessage = 0;
    g_TkMenuHelpMessagePtr = 0;
    g_TkMenuHelpWindowAnim = 0;
    g_TkMenuHelpRatio = 0;
    g_TkMenuHelpRatioDiff2 = 0;
    TkMenuMainRegistWindow(window);
}

void TOMenuFirstReadDrawNop(void) {
}

/* Early builds read the menu resources from a fixed file group. */
#ifdef FFX_MSG_EARLY
void TOReadMessageFileAsync(int id, void *buf, int unused);
#ifdef FFX_TARGET_JP
#define MENU_START_READ(group, id, buf) EE_PROTO(int (*)(int, void *, int), TOReadMessageFileAsync)(id, buf, 0)
#else
#define MENU_START_READ(group, id, buf) TOReadMessageFileAsync(id, buf, 0)
#endif
#else
#define MENU_START_READ(group, id, buf) TODVDFileStartRead(group, id, buf)
#endif

void TOMenuFirstReadProc(Task *task)
{
    s32 *state = &task->control.step;

    TOMenuGetControlPad();
    TOMenuGetControlPadTrg();
    switch (*state) {
    case 0:
        *state = 1;
        break;
    case 1:
        if (TkCdReadSync(1) == 0) {
            if ((g_TkMenuMainMode & TK_MENU_MODE_MASK) == TK_MENU_MODE_TUTO) {
#ifdef TK_MENU_TRACE
                printf(g_TkTraceTutorialMode);
#endif
                *state = 5;
            } else {
                *state = 9;
            }
        }
        break;
    case 2:
        *state = 3;
        break;
    case 3:
        if (TkCdReadSync(1) == 0) {
            *state = 4;
        }
        break;
    case 5:
#ifdef TK_MENU_TRACE
        printf(g_TkTraceAtelBinAddress, MENU_ATEL_SCRIPT);
#endif
        MENU_START_READ(0x12, 0xC, MENU_ATEL_SCRIPT);
        *state = 6;
        break;
    case 6:
        if (TODVDFileReadPoll() == 0) {
#ifdef TK_MENU_TRACE
            printf(g_TkTraceAtelBinDone);
#endif
            *state = 7;
        }
        break;
    case 7:
#ifdef TK_MENU_TRACE
        printf(g_TkTraceAtelMsbAddress, MENU_ATEL_TEXT);
#endif
        MENU_START_READ(TOGetMenuLangFileGroup(), 0xD, MENU_ATEL_TEXT);
        *state = 8;
        break;
    case 8:
        if (TODVDFileReadPoll() == 0) {
#ifdef TK_MENU_TRACE
            printf(g_TkTraceAtelMsbDone);
#endif
            MENU_CALL_AND_SET_STATE(TOMenuAtelStart(), state, 9);
        }
        break;
    case 9:
        MENU_START_READ(0x12, 0x12, (void *)TO_BUF_SMALL_FACE_ADDR);
        *state = 11;
        break;
    case 11:
        if (TODVDFileReadPoll() != 0) {
            break;
        }
    case 4:
        *state = 13;
        break;
    case 13:
        MENU_START_READ(0x12, 0x10, (void *)TO_BUF_SUB0_ADDR);
        *state = 15;
        break;
    case 15:
        if (TODVDFileReadPoll() == 0) {
            *state = 17;
        }
        break;
    case 17:
        MENU_START_READ(0x12, 0x11, (void *)TO_BUF_SUB1_ADDR);
        *state = 19;
        break;
    case 19:
        if (TODVDFileReadPoll() == 0) {
            *state = 22;
        }
        break;
    case 22:
#ifdef TK_MENU_TRACE
        printf(g_TkTraceReadIcon);
#endif
        MENU_READ_AND_SET_STATE(0x2A, 0, MENU_SAVE_ICON, state, 23);
        break;
    case 23:
        if (TkCdReadSync(1) == 0) {
            g_TkMenuMainActiveMask &= ~(1U << TK_MENU_FIRST_READ);
            *state = 24;
        }
        break;
    case 24:
        g_TOMenuFirstReadEndFlag = 1;
        break;
    }
}

#undef MENU_START_READ

void TOMenuFirstReadRegistNop(void) {
}

void TOMenuFirstReadRemoveNop(void) {
}

void TkMenuMainSleepMenu(int menu)
{
    V5Proc *procs;
    int index;

    index = menu < 0 ? 0 : (menu > TK_MENU_MAX - 1 ? TK_MENU_MAX - 1 : menu);
    procs = g_TkMenuMainMenus[index];
    if (procs != 0) {
        if (procs->active == 1 && procs->sleep != 0) {
            procs->sleep(procs);
        }
        procs->active = 0;
        procs->visible = 0;
        g_TkMenuMainActiveMask &= ~(1 << index);
    }
}

void TkMenuMainRegistMenu(int menu, V5Proc *procs)
{
    int index;

    if (menu >= 0) {
        if (menu > TK_MENU_MAX - 1) {
            index = TK_MENU_MAX - 1;
        } else {
            index = menu;
        }
    } else {
        index = 0;
    }
    procs->state = 0;
    g_TkMenuMainMenus[index] = procs;
    procs->active = 0;
    procs->visible = 0;
    if (procs != 0 && procs->onRegister != 0) {
        procs->onRegister(procs, g_TkMenuMainMode);
    }
}

void TkMenuMainActiveMenu(int menu, int arg)
{
    V5Proc *procs;

    menu = menu < 0 ? 0 : (menu > TK_MENU_MAX - 1 ? TK_MENU_MAX - 1 : menu);
    if (menu == TK_MENU_MAIN && (g_TkMenuMainMode & TK_MENU_MODE_MASK) == TK_MENU_MODE_TUTO) {
        menu = TK_MENU_TUTO;
    }
    procs = g_TkMenuMainMenus[menu];
    if (procs != 0) {
        if (procs->active == 0) {
            if (procs->activate != 0) {
                procs->activate(procs, arg);
            }
            if (procs->update != 0) {
                procs->update(procs);
            }
        }
        procs->active = 1;
        procs->visible = 1;
        g_TkMenuMainActiveMask |= 1 << menu;
    }
}

void TkMenuUpdateAll(void)
{
    int (*update)();
    V5Proc **entry;
    V5Proc *handle;
    int index;

    index = 0;
    TOMenuCloseMainWindows(0);
    entry = g_TkMenuMainMenus;
    do {
        handle = *entry;
        if (handle != 0 && !((g_TkMenuDrawSkipMask >> index) & 1) && (handle->active || handle->alwaysUpdate)) {
            update = handle->update;
            if (update != 0) {
                update(handle);
            }
        }
        index++;
        entry++;
    } while (index < TK_MENU_MAX);
    TOMenuCloseMainWindows(1);
    TOMenuCloseMainWindows(2);
    TOMenuCloseMainWindows(3);
    TOMenuCloseMainWindows(4);
    TOMenuCloseMainWindows(5);
    TOMenuCloseMainWindows(6);
    TOMenuCloseMainWindows(7);
    TOMenuCloseMainWindows(8);
    TOSeqCtrl(1);
}

extern u8 g_TkMenuColor0R, g_TkMenuColor0B, g_TkMenuColor0G, g_TkMenuColor0A;
extern u8 g_TkMenuColor1R, g_TkMenuColor1B, g_TkMenuColor1G, g_TkMenuColor1A;

void TkMenuDrawAll(void)
{
    int (*draw)();
    V5Proc **entry;
    V5Proc *handle;
    int index;
    u32 color0;
    u32 color1;

    TkMenuDrawInitString();
    TkMenuDrawScissorClear();
    color0 = g_TkMenuColor0R | (g_TkMenuColor0G << 8) | (g_TkMenuColor0B << 16) | (g_TkMenuColor0A << 24);
    color1 = g_TkMenuColor1R | (g_TkMenuColor1G << 8) | (g_TkMenuColor1B << 16) | (g_TkMenuColor1A << 24);
    if ((g_TkMenuMainMode & TK_MENU_MODE_MASK) == TK_MENU_MODE_HELP) {
        color0 = 0x80000000;
        color1 = 0x80000000;
    }
    TkMenuDrawRect(0, 0, MENU_SCREEN_W, MENU_SCREEN_H, color0, color1);
    index = 0;
    TkMenuDrawKick();
    TkVU1SyncPath();
    TkMenuDrawLayer(0);
    entry = g_TkMenuMainMenus;
    do {
        handle = *entry;
        if (handle != 0 && !((g_TkMenuDrawSkipMask >> index) & 1) && (handle->visible || handle->alwaysDraw)) {
            draw = handle->draw;
            if (draw != 0) {
                draw(handle);
            }
        }
        index++;
        entry++;
    } while (index < TK_MENU_MAX);
    if (g_TkMenuMainSaTask != 0) {
        g_TkMenuMainSaTask->enter.fn();
    }
    TkMenuDrawLayer(1);
    TkMenuDrawLayer(2);
    TkMenuDrawLayer(3);
    TkMenuDrawLayer(4);
    TkMenuDrawLayer(5);
    TkMenuDrawLayer(6);
    TkMenuDrawLayer(7);
    TkMenuDrawLayer(8);
    TkMenuDrawKick();
    TkVU1SyncPath();
}

void MenuMain_RemoveAllMenus(void) {
    int i;

    for (i = 0; i < TK_MENU_MAX; i++) {
        TkMenuMainRemoveMenu(i);
    }
}

void MenuMain_Reset(int mode, int arg)
{
    s32 i;
    for (i = 0; i < TK_MENU_MAX; i++) {
        g_TkMenuMainMenus[i] = 0;
    }
    g_TkMenuMainActiveMask = 0;
    g_TkMenuDrawSkipMask = 0;
    g_TkMenuMainDBuffIndex = 0;
    MenuMain_ResetAllWindows();
    TkMenuSetPlayerSwitchEnabled(1);
}

u32 MenuMain_BusyMask(void) {
    u32 mask = g_TkMenuMainActiveMask;

    if (TkCdReadSync(1)) {
        mask |= 0x80000000;
    }
    if (mask == 0) {
        mask = 0x80000000;
        if (AtelIsCallbackQue() != 1) {
            mask = 0;
        }
    }
    return mask;
}

int TkMenuMainGetMenuActiveMask(void) {
    return g_TkMenuMainActiveMask;
}

int TkMn2SetMainFrameRatioDiff(int diff) {
    g_TkMn2MainFrameRatioDiff = diff;
    NO_RESULT;
}

int TkMn2GetMainFrameRatio(void) {
    return g_TkMn2MainFrameRatio;
}

extern V5Proc g_TkMenuAbilityMap2Procs, g_TkMenuStatusProcs, g_TkMenuFirstReadProcs, g_TkMenuLoadProcs, g_TkMenuSaveProcs;
extern V5Proc g_TkMenuItemProcs, g_TkMenuSummonProcs, g_TkMenuAbilityProcs, g_TkMenuConfigProcs, g_TkMenuWorldMapProcs;
extern V5Proc g_TkMenuHelpProcs, g_TkMenuLimitProcs, g_TkMenuHddProcTable, g_TkMenuEquipProcs, g_TkMenuKaizouProcs;
extern V5Proc g_TkMenuBtlEndProcs, g_TkMenuNameEntryProcs, g_TkMenuIShopProcs, g_TkMenuWShopProcs, g_TkMenuTutoProcs, g_TkMenuMainProcs;
extern void TkMenuAppearMainCmdWindow(int alreadyOpen, int mode);

void TkMenuMainOpenMode(u32 mode, u32 arg)
{
    if (mode != TK_MENU_MODE_BTL_END && mode != TK_MENU_MODE_NAME_ENTRY && mode != TK_MENU_MODE_ITEM_SHOP && mode != TK_MENU_MODE_WEAPON_SHOP) {
        TkMenuMainRegistMenu(TK_MENU_ABILITY_MAP, &g_TkMenuAbilityMap2Procs);
        TkMenuMainRegistMenu(TK_MENU_STATUS, &g_TkMenuStatusProcs);
        TkMenuMainRegistMenu(TK_MENU_FIRST_READ, &g_TkMenuFirstReadProcs);
        TkMenuMainRegistMenu(TK_MENU_LOAD, &g_TkMenuLoadProcs);
        TkMenuMainRegistMenu(TK_MENU_SAVE, &g_TkMenuSaveProcs);
        TkMenuMainRegistMenu(TK_MENU_ITEM, &g_TkMenuItemProcs);
        TkMenuMainRegistMenu(TK_MENU_SUMMON, &g_TkMenuSummonProcs);
        TkMenuMainRegistMenu(TK_MENU_ABILITY, &g_TkMenuAbilityProcs);
        TkMenuMainRegistMenu(TK_MENU_CONFIG, &g_TkMenuConfigProcs);
        TkMenuMainRegistMenu(TK_MENU_WORLD_MAP, &g_TkMenuWorldMapProcs);
        TkMenuMainRegistMenu(TK_MENU_HELP, &g_TkMenuHelpProcs);
        TkMenuMainRegistMenu(TK_MENU_LIMIT, &g_TkMenuLimitProcs);
        TkMenuMainRegistMenu(TK_MENU_HDD, &g_TkMenuHddProcTable);
        TkMenuMainRegistMenu(TK_MENU_EQUIP, &g_TkMenuEquipProcs);
        TkMenuMainRegistMenu(TK_MENU_KAIZOU, &g_TkMenuKaizouProcs);
        TOMenuMainWindowOpen();
    }
#ifdef TK_MENU_TRACE
    printf(g_TkTraceMenuSeparator);
    printf(g_TkTraceMenuType, mode);
    printf(g_TkTraceMenuValue, arg);
    printf(g_TkTraceMenuSeparator);
#endif
    switch (mode) {
    case TK_MENU_MODE_BTL_END:
        TkMenuMainRegistMenu(TK_MENU_BTL_END, &g_TkMenuBtlEndProcs);
        TkMenuMainActiveMenu(TK_MENU_BTL_END, 0);
        break;
    case TK_MENU_MODE_NAME_ENTRY:
        TkMenuMainRegistMenu(TK_MENU_FIRST_READ, &g_TkMenuFirstReadProcs);
        TkMenuMainRegistMenu(TK_MENU_NAME_ENTRY, &g_TkMenuNameEntryProcs);
        TkMenuMainActiveMenu(TK_MENU_NAME_ENTRY, arg);
        if (arg >= 0x20) {
            TkMenuAppearMainCmdWindow(0, 0x18);
        } else {
            TkMenuAppearMainCmdWindow(0, TK_MENU_NAME_ENTRY);
        }
        TOMenuMainWindowOpen();
        break;
    case TK_MENU_MODE_ITEM_SHOP:
        TkMenuMainRegistMenu(TK_MENU_ITEM_SHOP, &g_TkMenuIShopProcs);
        TkMenuMainActiveMenu(TK_MENU_ITEM_SHOP, arg);
        TkMenuAppearMainCmdWindow(0, TK_MENU_ITEM_SHOP);
        TOMenuMainWindowOpen();
        break;
    case TK_MENU_MODE_WEAPON_SHOP:
        TkMenuMainRegistMenu(TK_MENU_WEAPON_SHOP, &g_TkMenuWShopProcs);
        TkMenuMainActiveMenu(TK_MENU_WEAPON_SHOP, arg);
        TkMenuAppearMainCmdWindow(0, TK_MENU_WEAPON_SHOP);
        TOMenuMainWindowOpen();
        break;
    case TK_MENU_MODE_LOAD:
        TkMenuMainActiveMenu(TK_MENU_LOAD, 0);
        TkMenuAppearMainCmdWindow(0, TK_MENU_LOAD);
        TOMenuMainWindowOpen();
        break;
    case TK_MENU_MODE_SAVE:
        TkMenuMainActiveMenu(TK_MENU_SAVE, 0);
        TkMenuAppearMainCmdWindow(0, TK_MENU_SAVE);
        TOMenuMainWindowOpen();
        break;
    case TK_MENU_MODE_HELP:
        TkMn2SetMainFrameRatioDiff(-0x10);
        TkMenuMainActiveMenu(TK_MENU_HELP, arg);
        break;
    case TK_MENU_MODE_TUTO:
        TkMenuMainRegistMenu(TK_MENU_TUTO, &g_TkMenuTutoProcs);
        TkMenuMainActiveMenu(TK_MENU_TUTO, arg);
        break;
    default:
        TkMenuMainRegistMenu(TK_MENU_MAIN, &g_TkMenuMainProcs);
        TkMenuAppearMainCmdWindow(0, TK_MENU_MAIN);
        TkMenuMainActiveMenu(TK_MENU_MAIN, 0);
        break;
    }
#ifdef TK_MENU_TRACE
    printf(g_TkTraceMenuRegistDone);
#endif
}

void MenuMain_SaveVram(void) {
    int i;
    u8 *backup = (u8 *)TK_VRAM_BACKUP_ADDR;
    int vramWord = MENU_VRAM_WORD;

    for (i = 0; i < SCREEN_BLOCKS; i++) {
        MenuMain_StoreVramBlock(backup, vramWord, BLOCK_BYTES);
        backup += BLOCK_BYTES;
        vramWord += BLOCK_WORDS;
    }
}

void MenuMain_SaveVram7Blocks(void) {
    int i;
    u8 *backup = (u8 *)TK_VRAM_BACKUP_ADDR;
    int vramWord = PAUSE_VRAM_WORD;

    for (i = 0; i < PAUSE_BLOCKS; i++) {
        MenuMain_StoreVramBlock(backup, vramWord, BLOCK_BYTES);
        backup += BLOCK_BYTES;
        vramWord += BLOCK_WORDS;
    }
}

void MenuMain_SaveFrameBuffer(void)
{
    SgDispEnv *disp = Sg_GetDBuffDC(&g_TkMenuMainDBuffIndex)->disp;
    int src;
    u8 *dst = (u8 *)TK_FRAME_BACKUP_ADDR;
    int i;

    g_TkMenuMainDBuffIndex &= 1;
    disp += g_TkMenuMainDBuffIndex;
    /* DISPFB stores the base in pages of 2048 words. */
    src = disp->dispfb.words[0] & 0x1FF;
    src <<= 11;
    for (i = 0; i < SCREEN_BLOCKS; i++) {
        MenuMain_StoreFrameBlock(dst, src, FRAME_BLOCK_BYTES);
        dst += FRAME_BLOCK_BYTES;
        src += BLOCK_WORDS;
    }
}

extern void TkMn2DrawScreenStrip(int x, int y, int alpha, int gray);

void TkMn2DrawScreenStrips(int alpha, int gray, int pos, int unused)
{
    int i;
    u8 *src = (u8 *)TK_FRAME_BACKUP_ADDR;
    int stripY = pos;
    int size = FRAME_BLOCK_BYTES;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    sceGsSyncPath(0, 0);
    for (i = 0; i < SCREEN_BLOCKS; i++) {
        sceGsSetDefLoadImage(&g_TkMenuLoadImage, PAUSE_VRAM_WORD / 64, MENU_SCREEN_W / 64, SCE_GS_PSMCT24,
                             0, 0, MENU_SCREEN_W, size / (3 * MENU_SCREEN_W));
        FlushCache(0);
        sceGsSyncPath(0, 0);
        sceGsExecLoadImage(&g_TkMenuLoadImage, src);
        sceGsSyncPath(0, 0);
        src += FRAME_BLOCK_BYTES;
        TkMn2DrawScreenStrip(pos, stripY, alpha, gray);
        stripY += BLOCK_LINES * 16; /* GS coordinates count sixteenths of a pixel. */
        TkMn2DrawKickSyncPacket();
    }
    sceGsSyncPath(0, 0);
}

void MenuMain_RestoreVram(void) {
    int i;
    u8 *src = (u8 *)TK_VRAM_BACKUP_ADDR;
    int dst = MENU_VRAM_WORD;

    for (i = 0; i < SCREEN_BLOCKS; i++) {
        MenuMain_LoadVramBlock(src, dst, BLOCK_BYTES);
        src += BLOCK_BYTES;
        dst += BLOCK_WORDS;
    }
}

void MenuMain_RestoreVram7Blocks(void) {
    int i;
    u8 *src = (u8 *)TK_VRAM_BACKUP_ADDR;
    int dst = PAUSE_VRAM_WORD;

    for (i = 0; i < PAUSE_BLOCKS; i++) {
        MenuMain_LoadVramBlock(src, dst, BLOCK_BYTES);
        src += BLOCK_BYTES;
        dst += BLOCK_WORDS;
    }
}

void TkMenuSetDispEnv2MagV(SgDispEnv *env)
{
    unsigned long dispfb = env->dispfb.value;
    unsigned long display;

    dispfb += 0x8000UL << 31;
    display = env->display;
    GS_DISPFB2 = dispfb;
    display |= 0x8000000;
    GS_DISPLAY2 = display;
}

void TkMenuSwapDBuffDc(SgDBuffDc *env, int frame)
{
    SgDispEnv *disp;
    unsigned long display;

    FlushCache(0);
    sceGsSwapDBuffDc(env, frame);
    disp = &env->disp[frame & 1];
    display = disp->display;
    GS_PMODE = disp->pmode | 0x8021;
    GS_DISPFB1 = disp->dispfb.value;
    GS_DISPFB2 = disp->dispfb.value;
    GS_DISPLAY2 = display;
    display -= 0x1000;
    GS_DISPLAY1 = display;
    sceGsSyncPath(0, 0);
}

extern void TOInitMenuGraph(void);
void AtelEnterMenuCallback(int mode);
extern void AtelExecVibrate(int);
extern void TOMenuGetPadStatus(void);
extern void AtelExecMenuCtrl(void);
extern void TkMenuUpdateAll(void);
extern void TOControlMessageWindowForMenu(void);
extern void TOTransTextureMenu(void);
extern int TkMenuGetDrawShadeRatio(void);
extern void TODrawMessageWindowForMenu(void);
extern void TOMenuAtelFree(void);
extern void AtelRecoverFromMenuCallback(void);

extern s32 D_00326494, D_00326498, D_0032649C;

void TkMenuMainLoop(int mode)
{
    int openMode;
    int arg;
    s32 dc[4];

    g_TkMenuMainMode = mode;
    D_00326494 = 0;
    openMode = mode & TK_MENU_MODE_MASK;
    D_00326498 = 0;
    D_0032649C = 0;
    arg = mode & 0xFFFF;
    if (openMode != TK_MENU_MODE_BTL_END) {
#ifdef TK_MENU_TRACE
        if (openMode == TK_MENU_MODE_HELP) {
            printf(g_TkTraceHelpJump);
        }
        printf(g_TkTraceKeepFrameBuffer);
#endif
        MenuMain_SaveVram();
        MenuMain_SaveFrameBuffer();
    }
    g_TkMn2MainFrameRatio = 0x80;
    TkMn2SetMainFrameRatioDiff(0);
    TOInitMenuGraph();
    TOSeqInitScene(1);
    AtelEnterMenuCallback(mode);
    MenuMain_Reset(openMode, arg);
    TkMenuMainOpenMode(openMode, arg);
#ifdef TK_MENU_TRACE
    printf(g_TkTraceBrushInit);
#endif
    TOClearAllEntries();
#ifdef TK_MENU_TRACE
    printf(g_TkTraceBrushDone);
#endif

    while (MenuMain_BusyMask() != 0) {
        g_TkMenuDrawSkipMask = 0;
        g_TkMenuFrameCount++;
        g_TkMenuDBuffFrameCount++;
        if (g_TkMenuAbmActive == 0) {
            TkSyncV(0);
            AtelExecVibrate(g_TkMenuFrameCount);
        } else {
            TkSyncV(2);
            AtelExecVibrate(g_TkMenuFrameCount);
            AtelExecVibrate(1);
            eiAbmFrameNop();
        }
        TkMenuSwapDBuffDc(Sg_GetDBuffDC(dc), g_TkMenuFrameCount);
        TOMenuGetPadStatus();
        FileReadMain();
#ifdef FFX_MSG_EARLY
        TOTransTextureMenu();
#endif
        AtelExecMenuCtrl();
        TkMenuUpdateAll();
        g_TkMenuDrawShadeRatio += g_TkMenuDrawShadeRatioStep;
        if (g_TkMenuDrawShadeRatio < 0) {
            g_TkMenuDrawShadeRatio = 0;
        }
        if (g_TkMenuDrawShadeRatio > 0x80) {
            g_TkMenuDrawShadeRatio = 0x80;
        }
        if (g_TkMenuAbmActive == 0) {
            if (g_TkMenuFrameCount & 1) {
                TOControlMessageWindowForMenu();
            }
        } else {
            TOControlMessageWindowForMenu();
        }
        TkMenuSndUpdate();
#ifndef FFX_MSG_EARLY
        TOTransTextureMenu();
#endif
        TkMenuDrawAll();
        TkMenuDraw();
        if (g_TkMenuMainActiveMask & (1 << TK_MENU_MAIN)) {
            TkVU1SyncPath();
            TOMenuOpenPktBuffTmp();
            TODrawScissorXYWH(0, 0, MENU_SCREEN_W - 1, MENU_SCREEN_H - 1);
            if (TkMenuGetDrawShadeRatio() != 0) {
                u32 color = (u32)g_TkMenuDrawShadeRatio << 24;
                TODrawBoxXYWHC2(0, 0, MENU_SCREEN_W, MENU_SCREEN_H, color, color);
            }
            TOMenuDrawKickTmp();
            TkVU1SyncPath();
        }
        TODrawMessageWindowForMenu();
        TODapsDraw();
        TkMenuDrawKick();
        TkMenuDrawKick();
        if (g_TkMn2MainFrameRatio != 0 && openMode != TK_MENU_MODE_BTL_END) {
            sceGsSyncPath(0, 0);
            TkMn2DrawScreenStrips(g_TkMn2MainFrameRatio, 0x80, 0, 0);
            sceGsSyncPath(0, 0);
        }
        g_TkMn2MainFrameRatio += g_TkMn2MainFrameRatioDiff;
        if (g_TkMn2MainFrameRatio < 0) {
            g_TkMn2MainFrameRatio = 0;
        }
        if (g_TkMn2MainFrameRatio > 0x80) {
            g_TkMn2MainFrameRatio = 0x80;
        }
    }

    TkMenuDrawKick();
    MenuMain_RemoveAllMenus();
    TOMenuAtelFree();
    AtelRecoverFromMenuCallback();
    TkMenuDrawKick();
    sceGsSyncPath(0, 0);
    if (openMode != TK_MENU_MODE_BTL_END) {
        SgDBuffDc *db;
#ifdef TK_MENU_TRACE
        printf(g_TkTraceRecoverFrameBuffer);
#endif
        sceGsSyncPath(0, 0);
        MenuMain_RestoreVram();
        TkMn2DrawScreenStrips(0x80, 0x80, 0, 0);
        db = Sg_GetDBuffDC(dc);
        TkSyncV(0);
        TkMenuSwapDBuffDc(db, g_TkMenuFrameCount + 1);
        TkMenuDrawInitString();
        TkMenuDrawEnv();
        TkMenuDrawKick();
        TkVU1SyncPath();
        TkMn2DrawScreenStrips(0x80, 0x80, 0, 0);
        TkSyncV(0);
        TkMenuSwapDBuffDc(db, g_TkMenuFrameCount);
        TkMenuDrawInitString();
        TkMenuDrawEnv();
        TkMenuDrawKick();
        TkVU1SyncPath();
        TkMn2DrawScreenStrips(0x80, 0x80, 0, 0);
    }
    TkMenuDrawKick();
    sceGsSyncPath(0, 0);
    TkSyncV(0);
}

void TkMenuRefreshPartyList(void) {
    TOPlayerListInit(0);
    TOSummonListInit(0);
}

void TkMenuPause(int flag)
{
    s32 frameCount;
    int done;
    int step;
    int mask = 0x800;
    EvGameState *prev;
    EvGameState *work;

    prev = AtelChangeCurrentCtrl(0);
    work = AtelGetCurCtrlWork();
    TkMn2SetFontShade(0x80, 0x80, 0x80, 0x80);
    if (flag != 0) {
        mask = 0xFFFF;
    }
    if (work->f210.b.b4) {
        SgDBuffDc *db = Sg_GetDBuffDC(&frameCount);
        int gray = 0x80;
        int waitRelease = 1;

        done = 0;
        step = -4;
        g_TkMenuFrameCount = ((u8)frameCount ^ 1) & 1;
        TkMenuSwapDBuffDc(db, g_TkMenuFrameCount);
        SndSoundMuteSet(6, 1);
        MenuMain_SaveFrameBuffer();
        MenuMain_SaveVram7Blocks();
        TkSyncV(0);
        TkSetVibrateOff(1);
        while (1) {
            int trg;
            int pad;

            g_TkMenuFrameCount++;
            db = Sg_GetDBuffDC(&frameCount);
            TkMenuSwapDBuffDc(db, g_TkMenuFrameCount);
            TOTransBtlMenuTexture();
            TkVU1SyncPath();
            TkMenuDrawInitString();
            TkMenuDrawEnv();
            TkMenuDrawKick();
            TkVU1SyncPath();
            TkMn2DrawScreenStrips(0x80, gray, 0, 0);
            TkVU1SyncPath();
            TkVU1SyncPath_thunk();
            TkMn2DrawInitPacket();
            if (gray == 0x40) {
                if (flag != 0) {
                    u8 *msg = TOMenuGetSaveMes(0x2032);
                    u32 wh = TkMn2StringWidthHeight(msg);
                    u32 x = MENU_SCREEN_W, y = MENU_SCREEN_H;
                    u32 w = wh & 0xFFFF, h = wh >> 16;
                    y -= h;
                    x -= w;
                    TkMn2DrawMesL(x >> 1, y >> 1, msg, 0);
                } else {
                    TkMn2DrawShapeXY(0x100, 0xD0, 0x1FD);
                }
            }
            TkMn2DrawKickSyncPacket();
            AtelExecVibrate(g_TkMenuFrameCount);
            if (g_TkMenuFrameCount & 1) {
                TkSndUpdate();
            }
            TOMenuGetPadStatus();
            trg = TOMenuGetControlPadTrg();
            pad = TOMenuGetControlPad();
            FileReadMain();
            if ((trg & mask) && waitRelease == 0 && gray == 0x40) {
                step = 4;
                done = 1;
            }
            if (!(pad & OP_PAD_START)) {
                waitRelease = 0;
            }
            if (done != 0 && gray == 0x80) {
                break;
            }
            gray += step;
            if (gray < 0x40) {
                gray = 0x40;
            }
            if (gray > 0x80) {
                gray = 0x80;
            }
            TkSyncV(0);
        }
        TkSyncV(0);
        TkMenuSwapDBuffDc(db, g_TkMenuFrameCount + 1);
        TkMenuDrawInitString();
        TkMenuDrawEnv();
        TkMenuDrawKick();
        TkVU1SyncPath();
        TkMn2DrawScreenStrips(0x80, 0x80, 0, 0);
        TkSyncV(0);
        TkMenuSwapDBuffDc(db, g_TkMenuFrameCount);
        TkMenuDrawInitString();
        TkMenuDrawEnv();
        TkMenuDrawKick();
        TkVU1SyncPath();
        TkMn2DrawScreenStrips(0x80, 0x80, 0, 0);
        MenuMain_RestoreVram7Blocks();
        TkSyncV(0);
        SndSoundMuteSet(6, 0);
        TkSndUpdate();
        TkSyncV(0);
        TkSetVibrateOff(0);
    }
    AtelSetCurrentCtrl(prev);
#ifdef TK_MENU_TRACE
    printf(g_TkTracePauseTerm);
#endif
}

extern char g_TkMenuSaTaskOverflowMsg[];
extern char g_TkMenuStartAssertEmptyMsg[];
extern int g_TkMenuCdGroup25File0Size;
extern int g_TkMenuSaveIconSize;
extern void TkMenuPause(int flag);
extern void TkMn2InitWork(void);
extern void TkMn2GetMainPos(void);
extern int TkCalcImportantListMax(void);
extern void TkMenuMainLoop(int mode);
extern int sa_task_buff_size_get(int);
extern SaTaskGroup *sa_task_init2(int, SaTaskGroup *, int);
void yiAssert(int cont, char *file, char *fmt, ...);


void TkMenuStart(int request)
{
    int frameCount;
    int mode = request & 0x7FFFFFFF;

    mode &= 0xBFFFFFFF;
    g_TkMenuScreenX2Flag = 1;
    if (mode & TK_MENU_MODE_PAUSE) {
        TkMenuPause(mode & 0xFFFF);
        return;
    }
    TkMn2InitWork();
    memset((void *)TK_VRAM_BACKUP_ADDR, 0, TK_WORK_SIZE);
    TkMn2GetMainPos();
    TkMenuDrawShadeRatioDiff(0);
    TkMenuSetDrawShadeRatioStep(0);
    g_TkMenuMainSaTask = 0;
    if (sa_task_buff_size_get(2) >= MENU_SA_TASK_SIZE) {
        yiAssert(1, g_TkMenuSaTaskOverflowMsg, g_TkMenuStartAssertEmptyMsg);
    }
    g_TkMenuMainSaTask = sa_task_init2(2, MENU_SA_TASK_WORK, 0);
    TOPlayerListInit(mode);
    TOSummonListInit(mode);
    Sg_GetDBuffDC(&frameCount);
    g_TkMenuFrameCount = (frameCount ^ 1) & 1;
    g_TkMenuDBuffFrameCount = (frameCount ^ 1) & 1;
    g_TOMenuFirstReadEndFlag = 0;
    Sg_SetTkAntiXYB(0, 0, 0x80);
    Sg_SetTkAntiEnable(0);
    g_TkMenuCdGroup25File0Size = TkCdSize(0x25, 0);
    g_TkMenuSaveIconSize = TkCdSize(0x2A, 0);
    TkCalcImportantListMax();
    TkMenuMainSetIgnoreJoinFlag(0);
    TkMenuMainLoop(mode);
    Sg_SetTkAntiXYB(2, 1, 0x80);
    Sg_SetTkAntiEnable(1);
    if (g_TkMenuMainSaTask != 0) {
        g_TkMenuMainSaTask->leave.fn();
    }
    g_TkMenuMainSaTask = 0;
}

void AtelInitTotalMenuHookStub(void) {
}

u32 func_00245458(void) { return MENU_SA_TASK_END; }

u32 TkMenuGetWorkAdrs(void) { return TO_BUF_TK_MENU_ADDR; }

SgDBuffDc *TOMenuGetDBuffDC(int *frameCount) {
    SgDBuffDc *dbuff = Sg_GetDBuffDC(0);

    if (frameCount) {
        *frameCount = g_TkMenuDBuffFrameCount;
    }
    return dbuff;
}

int TOMenuGetFirstReadEndFlag(void) {
    return g_TOMenuFirstReadEndFlag;
}

#ifndef FFX_PARTIAL_EE
/* First Read runs while the screen resources load, even before activation. */
V5Proc g_TkMenuFirstReadProcs PAL_DATA("tk_first_read") = {
    .update = (int (*)())TOMenuFirstReadProc,
    .draw = (int (*)())TOMenuFirstReadDrawNop,
    .onRegister = (void (*)(V5Proc *, int))TOMenuFirstReadRegistNop,
    .remove = (void (*)(V5Proc *))TOMenuFirstReadRemoveNop,
    .alwaysUpdate = 1,
    .alwaysDraw = 1,
};
#endif
