/* tu_269 0x242040-0x2454c0: low; ~Tk (config/tu_map.tsv) */
#define TOMenuAtelStart _hdr_TOMenuAtelStart
#include "common.h"
#include "ffx/gs_image.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_aeon.h"
#undef TOMenuAtelStart

int TOMenuAtelStart(void); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */

extern GsStoreImage g_TkMenuStoreImage;
extern GsLoadImage g_TkMenuLoadImage;

int TkMenuGetFrameCount(void) {
    return g_TkMenuFrameCount;
}

void TkInitMenuIconNop(void) {
}

void func_00242058(void) {
}

void MenuMain_StoreVramBlock(void *n, int y, int h)
{
    sceGsSetDefStoreImage(&g_TkMenuStoreImage, (s16)(y / 64), 8, 0, 0, 0, 0x200, (s16)(h / 2048));
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecStoreImage(&g_TkMenuStoreImage, n);
    func_002DA610(0, 0);
}

void MenuMain_LoadVramBlock(void *n, int y, int h)
{
    sceGsSetDefLoadImage(&g_TkMenuLoadImage, (s16)(y / 64), 8, 0, 0, 0, 0x200, (s16)(h / 2048));
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecLoadImage(&g_TkMenuLoadImage, n);
    func_002DA610(0, 0);
}

void MenuMain_StoreFrameBlock(void *n, int y, int size)
{
    sceGsSetDefStoreImage(&g_TkMenuStoreImage, (s16)(y / 64), 8, 1, 0, 0, 0x200, (s16)(size / 0x600));
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecStoreImage(&g_TkMenuStoreImage, n);
    func_002DA610(0, 0);
}

void MenuMain_LoadFrameBlock(void *n, int y, int size)
{
    sceGsSetDefLoadImage(&g_TkMenuLoadImage, (s16)(y / 64), 8, 1, 0, 0, 0x200, (s16)(size / 0x600));
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecLoadImage(&g_TkMenuLoadImage, n);
    func_002DA610(0, 0);
}

void MenuMain_LoadPsmt8Image256(void *n, int y)
{
    sceGsSetDefLoadImage(&g_TkMenuLoadImage, (s16)(y / 64), 4, 0x13, 0, 0, 0x100, 0x100);
    FlushCache(0);
    func_002DA610(0, 0);
    sceGsExecLoadImage(&g_TkMenuLoadImage, n);
    func_002DA610(0, 0);
}

int TkMenuGetPlayerListMask(void) {
    return g_TkMenuPlayerListMask;
}

int TkMenuSummonEnableMask(void) {
    return g_TkMenuSummonEnableMask;
}

s32 TkMenuGetTime(int idx) { return TkGetSaveEventAddress()->playSeconds; }

int TkMenuGetWeapon(int idx) { return MsGetSavePlayerPtr(idx)->weapon; }

u8 *TOGetSaveGilAddress(void) { return (u8 *)&TkGetSaveEventAddress()->party.gil; }

int TOBit16(u16 *a0, int a1) { return (a0[a1 / 16] >> (a1 % 16)) & 1; }

int TkMenuGetArmor(int idx) { return MsGetSavePlayerPtr(idx)->armor; }

int TkMenuGetSP(int id) { return MsGetSaveSP(id); }

int TkMenuGetNextAP(int a0) { return MsGetNextAP(a0) - MsGetSaveNextAP(a0); }

int TkMenuGetGil(void) { return MsGetGIL(); }

int TkMsImportantGet(int id) { return MsImportantGet(id); }

s32 TkMenuGetHP(int idx) { return MsGetSavePlayerPtr(idx)->hp; }

void TkMenuSetHP(int idx, int v) {
    PartySlot *s = MsGetSavePlayerPtr(idx);

    s->hp = v;
    if (v != 0) {
        s->recoveryBattles = 0;
    }
}

s32 TkMenuGetMaxHP(int idx) { return MsGetSavePlayerPtr(idx)->maxHp; }

u8 TkMenuGetLimit(int idx) { return MsGetSavePlayerPtr(idx)->overdrive; }

u8 TkMenuGetLimitMax(int idx) { return MsGetSavePlayerPtr(idx)->overdriveMax; }

s32 TkMenuGetMP(int idx) { return MsGetSavePlayerPtr(idx)->mp; }

void TkMenuSetMP(int idx, int v) { MsGetSavePlayerPtr(idx)->mp = v; }

s32 TkMenuGetMaxMP(int idx) { return MsGetSavePlayerPtr(idx)->maxMp; }

void TkMenuSetHelpRatioDiff2(int v) {
    g_TkMenuHelpRatioDiff2 = v;
}

int TkMenuGetHelpRatio(void) {
    return g_TkMenuHelpRatio;
}

void TkMenuSetSP(int idx, int v) { MsGetSavePlayerPtr(idx)->sphereLevels = v; }

void TkMenuUpdateAllPara(void) { abmap_update_all_para(); }

BattleItemData *TkMsGetRomItem(int id, u8 **out)
{
    u8 *pos;
    int k = AtelGetSaveConfigHiragana() != 0;
    BattleItemData *t = MsGetRomItem(id, &pos);

    pos += t->action.name.parts[k].offset;
    *out = pos;
    return t;
}

u8 TkMenuGetPlayerFromIndex(int i) {
    i = i < 0 ? 0 : (i > TkMenuGetPlayerListMax() - 1 ? TkMenuGetPlayerListMax() - 1 : i);
    return g_TkMenuPlayerList[i];
}

int TkMenuGetPlayerFromIndex2(int i) {
    i = i < 0 ? 0 : (i > TkMenuGetPlayerListMax2() - 1 ? TkMenuGetPlayerListMax2() - 1 : i);
    return g_TkMenuPlayerList[i];
}

u8 TkMenuGetSummonFromIndex(int i) {
    i = i < 0 ? 0 : (i > g_TkMenuSummonListMax - 1 ? g_TkMenuSummonListMax - 1 : i);
    return g_TkMenuSummonList[i];
}

u8 TkMenuGetSummonIdFromIndex(int i) {
    i = i < 0 ? 0 : (i > g_TkMenuSummonTotalMax - 1 ? g_TkMenuSummonTotalMax - 1 : i);
    return g_TkMenuSummonIdTable[i];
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
    u8 c;

    g_TkMenuPartyBits = 0;
    for (i = 0; i < TkMenuGetInPartyCount(); i++) {
        c = g_TkMenuPlayerList[i];
        if (c != 0xFF) {
            g_TkMenuPartyBits |= 1 << c;
        }
    }
}

int TkMenuGetPartyBits(void) {
    return g_TkMenuPartyBits;
}

int TkMenuGetCurrentPlayer(void) {
    return g_TkMenuPlayerList[g_TkMenuCurrentPlayerPos];
}

void TkMenuSetCurrentPlayerPos(int v) {
    g_TkMenuCurrentPlayerPos = v;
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

void func_002429E0(int unused) /* callers pass 0 or 1; the flag is always set */
{
    g_TkMenuPlayerSwitchEnabled = 1;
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
    int sel = AtelGetSaveConfigHiragana();
    BattleItemData *t = MsGetRomItem(id, &pos);

    if (sel != 0) {
        sel = 1;
    }
    pos += t->action.help.parts[sel].offset;
    return pos;
}

int MenuPlayer_DamageClass2(int id)
{
    int a = TkMenuGetHP(id);
    int b = TkMenuGetMaxHP(id);

    if (MsGetSavePlyJoin(id) == 0 && MsGetSavePlyJoined(id) == 1) {
        return 1;
    }
    return MsCalcWeakLevel(a, b) > 0 ? 2 : 0;
}

int MenuPlayer_DamageClass(int id)
{
    int a = TkMenuGetHP(id);
    int b = TkMenuGetMaxHP(id);

    if (MsGetSavePlyJoin(id) == 0 && TkMenuMainGetIgnoreJoinFlag() == 0) {
        return 1;
    }
    if (MsGetSavePlyJoin(id) == 0 && MsGetSavePlyJoined(id) == 1) {
        return 1;
    }
    return MsCalcWeakLevel(a, b) > 0 ? 2 : 0;
}

extern int _tk_g_TkMenuPlayerListMask __asm__("D_0069bbc0");
extern int _tk_g_TkMenuPlayerListMax __asm__("D_0069bba8");
extern int _tk_g_TkMenuInPartyCount __asm__("D_0069bbb0");
extern int _tk_g_TkMenuInPartyCount_2 __asm__("D_0069Bbb0");
extern int _tk_g_TkMenuPartyBits __asm__("D_0069bbb8");
extern u8 _tk_g_TkMenuPlayerList[] __asm__("D_0069bba0");
extern int g_TkMenuPlayerJoinedMask;
extern u8 *MsGetSaveInParty(int *);
extern u8 *MsGetSaveOutParty(int *);

int TOPlayerListInit(int a)
{
    int sp0;
    int mode = a & 0xFFFF0000;
    int joined_mask = 0;
    int mask = 0;
    int count = 0;
    int i;
    u8 *party;

    _tk_g_TkMenuPlayerListMask = 0;
    g_TkMenuPlayerJoinedMask = 0;
    party = MsGetSaveInParty(&sp0);
    _tk_g_TkMenuPartyBits = 0;
    for (i = 0; i < sp0; i++) {
        if (party[i] != 0xFF && party[i] != 7 && mode != 0x10000) {
            _tk_g_TkMenuPlayerList[count] = party[i];
            count++;
            mask |= 1 << party[i];
            _tk_g_TkMenuPartyBits |= 1 << party[i];
        }
    }
    _tk_g_TkMenuInPartyCount = count;
    party = MsGetSaveOutParty(&sp0);
    for (i = 0; i < sp0; i++) {
        if (party[i] != 0xFF && party[i] != 7 && mode != 0x10000) {
            _tk_g_TkMenuPlayerList[count] = party[i];
            count++;
            mask |= 1 << party[i];
        }
    }
    _tk_g_TkMenuPlayerListMax = count;
    _tk_g_TkMenuPlayerListMask = mask;
    for (i = 0; i < 8; i++) {
        if (MsGetSavePlyJoined(i) && i != 7 && mode != 0x10000) {
            joined_mask |= 1 << i;
            if (!((mask >> i) & 1)) {
                _tk_g_TkMenuPlayerList[count] = i;
                count++;
            }
        }
    }
    g_TkMenuPlayerCount = count;
    g_TkMenuPlayerJoinedMask = joined_mask | mask;
    for (i = 0; i < count; i++) {
    }
    g_TkMenuCurrentPlayerPos = 0;
}

void TkMenuExchangePlayerPos(int first, int unused_a1)
{
    int a1_in;
    int count[2];
    int position = a1_in;
    int player = g_TkMenuPlayerList[first];
    int second = position;
    int other;
    int i;
    u8 *party;
    if (second >= _tk_g_TkMenuInPartyCount_2) {
        other = g_TkMenuPlayerList[second];
        position = -1;
        party = MsGetSaveOutParty(&count[0]);
        for (i = 0; i < count[0]; i++) {
            if (other == party[i]) {
                position = i + 3;
                break;
            }
        }
    } else {
        u8 *in_party = MsGetSaveInParty(&count[1]);
        for (i = 0; i < count[1]; i++) {
            if (player == in_party[i]) break;
        }
    }
    if (position >= 0) {
        u8 tmp;
        u8 tmp2;
        MsExchangeSaveParty(player, position);
        tmp = g_TkMenuPlayerList[first];
        tmp2 = g_TkMenuPlayerList[second];
        g_TkMenuPlayerList[first] = tmp2;
        g_TkMenuPlayerList[second] = tmp;
    }
    MenuParty_RefreshMask();
}

void TOSummonListInit(int unused)
{
    MenuCommandEntry *tbl = MsMenuStatusNum(0, 0);
    int i;
    int max;
    int ofs;
    u8 *p;

    g_TkMenuSummonEnableMask = 0;
    p = g_TkMenuSummonList;
    p += 9;
    for (i = 9; i >= 0; i--) {
        *p-- = 0xFF;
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
    window->b43 = 0;
    window->results[1] = -1;
    window->owner = 1;
    window->b44 = 0;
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

Task *MenuMain_ResetWindowRet(Task *t) {
    MenuMain_ResetWindow(t);
    return t;
}

void TkMenuMainFreeWindow(Task *o) {
    MenuMain_ResetWindow(o);
    o->active = 0;
    o->state = 0;
}

void TkMenuMainClearSelectWindow(Task *o) {
    if (o != 0) {
        o->selectionStep = 0;
        o->state = 0;
    }
}

void TkMenuMainRegistWindow(Task *o) {
    o->active = 1;
    o->state = 0;
    if (o->onRegister != 0) {
        o->onRegister(o);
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
    return 0;
}

int TkMenuMainCountFreeWindows(void)
{
    int i;
    int n = 0;

    for (i = 0; i < 32; i++) {
        if (!g_TkMenuMainWindows[i].active) {
            n++;
        }
    }
    return n;
}

void TkMenuMainFreeWindowGroup(int a0)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (g_TkMenuMainWindows[i].active == 1 && g_TkMenuMainWindows[i].group == a0) {
            TkMenuMainFreeWindow(&g_TkMenuMainWindows[i]);
        }
    }
}

void TkMenuWindowStepFade(Task *o) {
    o->openRatio += o->openStep;
    if (o->openRatio < 0) {
        o->openRatio = 0;
    }
    if (o->openRatio >= 0x1000) {
        o->openRatio = 0x1000;
    }
}

void TOMenuCloseMainWindows(int owner)
{
    Task *t;
    int r;
    int i;

    for (i = 0; i < 16; i++) {
        t = &g_TkMenuMainWindows[i];
        if (t->owner != owner) {
            continue;
        }
        if (t->update != 0) {
            t->update(t);
        }
        if (t->closeRequested == 0) {
            continue;
        }
        r = 1;
        if (t->canClose != 0) {
            r = t->canClose(t);
        }
        if (r == 0) {
            continue;
        }
        if (t->close != 0) {
            t->close(t);
        } else {
            TkMenuMainFreeWindow(t);
        }
    }
}

void TkMenuDrawLayer(int layer)
{
    int i;

    if (g_TkMenuSkipUpperLayersFlag != 1 || layer < 6) {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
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

void TkMenuMainRemoveMenu(int i)
{
    V5Proc *o;
    int j;

    j = i < 0 ? 0 : (i > 24 ? 24 : i);
    o = g_TkMenuMainMenus[j];
    g_TkMenuMainMenus[j] = 0;
    if (o != 0 && o->remove != 0) {
        o->remove(o);
    }
    g_TkMenuMainActiveMask &= ~(1 << j);
}

void TkMenuSetHelpMessage(u8 *a) {
    if (a != TkMenuHelpMessage) {
        g_TkMenuHelpMessagePtr = TkMenuHelpMessage;
        TkMenuHelpMessage = a;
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

/* DEBT(CAST): integer-width views follow the existing shared interfaces. */
void TkMenuHelpWindowDraw(Task *window)
{
    if (!(TkMenuMainGetMenuActiveMask() & 0x80800))
    {
        TkVU1SyncPath();
        TOMenuOpenPktBuffTmp();
        CALL_TODrawMenuPlateXYWC2_Rfix_INT(0x45, 0x46, (s32) g_TOHelpWinX, (s32) g_TOHelpWinY, (s32) g_TOHelpWinW, (u32) g_TOHelpWinColor0, (u32) g_TOHelpWinColor1);
        CALL_TODrawMenuPlateXYWC2_Rfix_INT(6, 7, (s32) g_TOHelpPlateX, (s32) g_TOHelpPlateY, (s32) g_TOHelpPlateW, (u32) g_TOHelpPlateColor0, (u32) g_TOHelpPlateColor1);
        TOMkpShapeXY(0x3E, g_TOHelpWinX + 0x50, (s32) g_TOHelpWinY);
        if (TkMenuHelpMessage != 0)
        {
            TOMkpBaseMesFontPlain(TkMenuHelpMessage, g_TOHelpPlateX + g_TOHelpTextOfsX, g_TOHelpPlateY + g_TOHelpTextOfsY);
        }
        TOMenuDrawKickTmp();
        TkVU1SyncPath();
    }
}

void TOMenuMainWindowOpen(void)
{
    Task *t = TkMenuMainAllocWindow();

    g_TOMenuMainWindowTask = t;
    t->onRegister = 0;
    t->update = TkMenuHelpWindowUpdate;
    t->draw = TkMenuHelpWindowDraw;
    t->canClose = 0;
    t->close = 0;
    {
        MenuSelectionCheck *check = &t->control.check;
        *check = 0;
    }
    t->layer = 6;
    t->group = 1;
    t->x = 0;
    t->y = 9;
    t->width = 0x200;
    TkMenuHelpMessage = 0;
    g_TkMenuHelpMessagePtr = 0;
    g_TkMenuHelpWindowAnim = 0;
    g_TkMenuHelpRatio = 0;
    g_TkMenuHelpRatioDiff2 = 0;
    TkMenuMainRegistWindow(t);
}

void TOMenuFirstReadDrawNop(void) {
}

void TOMenuFirstReadProc(Task *o)
{
    s32 *state = &o->control.step;

    TOMenuGetControlPad();
    TOMenuGetControlPadTrg();
    switch (*state) {
    case 0:
        *state = 1;
        break;
    case 1:
        if (TkCdReadSync(1) == 0) {
            if ((g_TkMenuMainMode & 0xFFFF0000) == 0x800000) {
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
        TODVDFileStartRead(0x12, 0xC, (void *)0x1D36B00);
        *state = 6;
        break;
    case 6:
        if (TODVDFileReadPoll() == 0) {
            *state = 7;
        }
        break;
    case 7:
        TODVDFileStartRead(TOGetMenuLangFileGroup(), 0xD, (void *)0x1D3EB00);
        *state = 8;
        break;
    case 8:
        if (TODVDFileReadPoll() == 0) {
            MENU_CALL_AND_SET_STATE(TOMenuAtelStart(), state, 9);
        }
        break;
    case 9:
        TODVDFileStartRead(0x12, 0x12, (void *)0x1CC0000);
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
        TODVDFileStartRead(0x12, 0x10, (void *)0x1C80000);
        *state = 15;
        break;
    case 15:
        if (TODVDFileReadPoll() == 0) {
            *state = 17;
        }
        break;
    case 17:
        TODVDFileStartRead(0x12, 0x11, (void *)0x1CA0000);
        *state = 19;
        break;
    case 19:
        if (TODVDFileReadPoll() == 0) {
            *state = 22;
        }
        break;
    case 22:
        MENU_READ_AND_SET_STATE(0x2A, 0, (void *)0x1D60000, state, 23);
        break;
    case 23:
        if (TkCdReadSync(1) == 0) {
            g_TkMenuMainActiveMask &= 0xFFFFFFFE;
            *state = 24;
        }
        break;
    case 24:
        D_00326439 = 1;
        break;
    }
}

void TOMenuFirstReadRegistNop(void) {
}

void TOMenuFirstReadRemoveNop(void) {
}

void TkMenuMainSleepMenu(int i)
{
    V5Proc *o;
    int j;

    j = i < 0 ? 0 : (i > 24 ? 24 : i);
    o = g_TkMenuMainMenus[j];
    if (o != 0) {
        if (o->b18 == 1 && o->sleep != 0) {
            o->sleep(o);
        }
        o->b18 = 0;
        o->b19 = 0;
        g_TkMenuMainActiveMask &= ~(1 << j);
    }
}

void TkMenuMainRegistMenu(int i, V5Proc *p)
{
    int j;

    if (i >= 0) {
        if (i > 24) {
            j = 24;
        } else {
            j = i;
        }
    } else {
        j = 0;
    }
    p->w1C = 0;
    g_TkMenuMainMenus[j] = p;
    p->b18 = 0;
    p->b19 = 0;
    if (p != 0 && p->fn8 != 0) {
        p->fn8(p, g_TkMenuMainMode);
    }
}

int TkMenuMainActiveMenu(int i, int b)
{
    V5Proc *p;

    i = i < 0 ? 0 : (i > 24 ? 24 : i);
    if (i == 1 && (g_TkMenuMainMode & 0xFFFF0000) == 0x800000) {
        i = 0x16;
    }
    p = g_TkMenuMainMenus[i];
    if (p != 0) {
        if (p->b18 == 0) {
            if (p->activate != 0) {
                p->activate(p, b);
            }
            if (p->update != 0) {
                p->update(p);
            }
        }
        p->b18 = 1;
        p->b19 = 1;
        g_TkMenuMainActiveMask |= 1 << i;
    }
}

/* DEBT(CAST): the b18/b1A flags are tested through a word view. */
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
        if (handle != 0 && !((g_TkMenuDrawSkipMask >> index) & 1) && (*(u32 *)&handle->b18 & 0xFF00FF)) {
            update = handle->update;
            if (update != 0) {
                update(handle);
            }
        }
        index++;
        entry++;
    } while (index < 0x19);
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

extern int _tk_g_TkMenuDrawSkipMask __asm__("D_0069a870");
extern u8 g_TkMenuColor0R, g_TkMenuColor0B, g_TkMenuColor0G, g_TkMenuColor0A;
extern u8 g_TkMenuColor1R, g_TkMenuColor1B, g_TkMenuColor1G, g_TkMenuColor1A;

void TkMenuDrawAll(void)
{
    int (*draw)();
    V5Proc **entry;
    V5Proc *handle;
    int index;
    u32 c0;
    u32 c1;

    TkMenuDrawInitString();
    TkMenuDrawScissorClear();
    c0 = g_TkMenuColor0R | (g_TkMenuColor0G << 8) | (g_TkMenuColor0B << 16) | (g_TkMenuColor0A << 24);
    c1 = g_TkMenuColor1R | (g_TkMenuColor1G << 8) | (g_TkMenuColor1B << 16) | (g_TkMenuColor1A << 24);
    if ((g_TkMenuMainMode & 0xFFFF0000) == 0x400000) {
        c0 = 0x80000000;
        c1 = 0x80000000;
    }
    TkMenuDrawRect(0, 0, 0x200, 0x1A0, c0, c1);
    index = 0;
    TkMenuDrawKick();
    TkVU1SyncPath();
    TkMenuDrawLayer(0);
    entry = g_TkMenuMainMenus;
    do {
        handle = *entry;
        if (handle != 0 && !((_tk_g_TkMenuDrawSkipMask >> index) & 1) && (*(u32 *)&handle->b18 & 0xFF00FF00)) { /* DEBT(CAST): flags tested through a word view */
            draw = handle->draw;
            if (draw != 0) {
                draw(handle);
            }
        }
        index++;
        entry++;
    } while (index < 0x19);
    if (g_TkMenuMainSaTask != 0) {
        (*(void (**)(void))g_TkMenuMainSaTask)();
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

    for (i = 0; i < 25; i++) {
        TkMenuMainRemoveMenu(i);
    }
}

void MenuMain_Reset(int a0, int a1)
{
    s32 i;
    for (i = 0; i < 25; i++) {
        g_TkMenuMainMenus[i] = 0;
    }
    g_TkMenuMainActiveMask = 0;
    g_TkMenuDrawSkipMask = 0;
    g_TkMenuMainDBuffIndex = 0;
    MenuMain_ResetAllWindows();
    func_002429E0(1);
}

u32 MenuMain_BusyMask(void) {
    u32 r = g_TkMenuMainActiveMask;

    if (TkCdReadSync(1)) {
        r |= 0x80000000;
    }
    if (r == 0) {
        r = 0x80000000;
        if (AtelIsCallbackQue() != 1) {
            r = 0;
        }
    }
    return r;
}

int TkMenuMainGetMenuActiveMask(void) {
    return g_TkMenuMainActiveMask;
}

void TkMn2SetMainFrameRatioDiff(int v) {
    g_TkMn2MainFrameRatioDiff = v;
}

int TkMn2GetMainFrameRatio(void) {
    return g_TkMn2MainFrameRatio;
}

extern V5Proc g_TkMenuAbilityMap2Procs, g_TkMenuStatusProcs, g_TkMenuFirstReadProcs, g_TkMenuLoadProcs, g_TkMenuSaveProcs;
extern V5Proc g_TkMenuItemProcs, g_TkMenuSummonProcs, g_TkMenuAbilityProcs, g_TkMenuConfigProcs, g_TkMenuWorldMapProcs;
extern V5Proc g_TkMenuHelpProcs, g_TkMenuLimitProcs, g_TkMenuHddProcTable, g_TkMenuEquipProcs, g_TkMenuKaizouProcs;
extern V5Proc g_TkMenuBtlEndProcs, g_TkMenuNameEntryProcs, g_TkMenuIShopProcs, g_TkMenuWShopProcs, g_TkMenuTutoProcs, g_TkMenuMainProcs;
extern void _void_TkMenuMainActiveMenu(int, int) __asm__("TkMenuMainActiveMenu");
extern void TkMenuAppearMainCmdWindow(int, int);

void TkMenuMainOpenMode(u32 a0, u32 a1)
{
    if (a0 != 0x10000 && a0 != 0x80000 && a0 != 0x20000 && a0 != 0x40000) {
        TkMenuMainRegistMenu(0x13, &g_TkMenuAbilityMap2Procs);
        TkMenuMainRegistMenu(6, &g_TkMenuStatusProcs);
        TkMenuMainRegistMenu(0, &g_TkMenuFirstReadProcs);
        TkMenuMainRegistMenu(0xF, &g_TkMenuLoadProcs);
        TkMenuMainRegistMenu(0x10, &g_TkMenuSaveProcs);
        TkMenuMainRegistMenu(3, &g_TkMenuItemProcs);
        TkMenuMainRegistMenu(7, &g_TkMenuSummonProcs);
        TkMenuMainRegistMenu(2, &g_TkMenuAbilityProcs);
        TkMenuMainRegistMenu(0xA, &g_TkMenuConfigProcs);
        TkMenuMainRegistMenu(0x17, &g_TkMenuWorldMapProcs);
        TkMenuMainRegistMenu(0xB, &g_TkMenuHelpProcs);
        TkMenuMainRegistMenu(0x15, &g_TkMenuLimitProcs);
        TkMenuMainRegistMenu(0x14, &g_TkMenuHddProcTable);
        TkMenuMainRegistMenu(4, &g_TkMenuEquipProcs);
        TkMenuMainRegistMenu(9, &g_TkMenuKaizouProcs);
        TOMenuMainWindowOpen();
    }
    switch (a0) {
    case 0x10000:
        TkMenuMainRegistMenu(0x11, &g_TkMenuBtlEndProcs);
        _void_TkMenuMainActiveMenu(0x11, 0);
        break;
    case 0x80000:
        TkMenuMainRegistMenu(0, &g_TkMenuFirstReadProcs);
        TkMenuMainRegistMenu(0xE, &g_TkMenuNameEntryProcs);
        _void_TkMenuMainActiveMenu(0xE, a1);
        if (a1 >= 0x20) {
            TkMenuAppearMainCmdWindow(0, 0x18);
        } else {
            TkMenuAppearMainCmdWindow(0, 0xE);
        }
        TOMenuMainWindowOpen();
        break;
    case 0x20000:
        TkMenuMainRegistMenu(0xD, &g_TkMenuIShopProcs);
        TkMenuMainActiveMenu(0xD, a1);
        TkMenuAppearMainCmdWindow(0, 0xD);
        TOMenuMainWindowOpen();
        break;
    case 0x40000:
        TkMenuMainRegistMenu(0xC, &g_TkMenuWShopProcs);
        TkMenuMainActiveMenu(0xC, a1);
        TkMenuAppearMainCmdWindow(0, 0xC);
        TOMenuMainWindowOpen();
        break;
    case 0x200000:
        TkMenuMainActiveMenu(0xF, 0);
        TkMenuAppearMainCmdWindow(0, 0xF);
        TOMenuMainWindowOpen();
        break;
    case 0x100000:
        TkMenuMainActiveMenu(0x10, 0);
        TkMenuAppearMainCmdWindow(0, 0x10);
        TOMenuMainWindowOpen();
        break;
    case 0x400000:
        TkMn2SetMainFrameRatioDiff(-0x10);
        TkMenuMainActiveMenu(0xB, a1);
        break;
    case 0x800000:
        TkMenuMainRegistMenu(0x16, &g_TkMenuTutoProcs);
        TkMenuMainActiveMenu(0x16, a1);
        break;
    default:
        TkMenuMainRegistMenu(1, &g_TkMenuMainProcs);
        TkMenuAppearMainCmdWindow(0, 1);
        TkMenuMainActiveMenu(1, 0);
        break;
    }
}

void MenuMain_SaveVram(void) {
    int i;
    u8 *src = (u8 *)0x1B00000;
    int dst = 0xBC000;

    for (i = 0; i < 13; i++) {
        MenuMain_StoreVramBlock(src, dst, 0x10000);
        src += 0x10000;
        dst += 0x4000;
    }
}

void MenuMain_SaveVram7Blocks(void) {
    int i;
    u8 *src = (u8 *)0x1B00000;
    int dst = 0x68000;

    for (i = 0; i < 7; i++) {
        MenuMain_StoreVramBlock(src, dst, 0x10000);
        src += 0x10000;
        dst += 0x4000;
    }
}

void MenuMain_SaveFrameBuffer(void)
{
    SgDispEnv *r = Sg_GetDBuffDC(&g_TkMenuMainDBuffIndex)->disp;
    int src;
    u8 *dst = (u8 *)0x1BD0000;
    int i;

    g_TkMenuMainDBuffIndex &= 1;
    r += g_TkMenuMainDBuffIndex;
    src = r->dispfb.words[0] & 0x1FF;
    src <<= 11;
    for (i = 0; i < 13; i++) {
        MenuMain_StoreFrameBlock(dst, src, 0xC000);
        dst += 0xC000;
        src += 0x4000;
    }
}

extern void TkMn2DrawScreenStrip(int, int, int, int);

void TkMn2DrawScreenStrips(int a0, int a1, int a2, int a3)
{
    int i;
    u8 *src = (u8 *)0x1BD0000;
    int y = a2;
    int size = 0xC000;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    func_002DA610(0, 0);
    for (i = 0; i < 13; i++) {
        sceGsSetDefLoadImage(&g_TkMenuLoadImage, (s16)(0x68000 / 64), 8, 1, 0, 0, 0x200, (s16)(size / 0x600));
        FlushCache(0);
        func_002DA610(0, 0);
        sceGsExecLoadImage(&g_TkMenuLoadImage, src);
        func_002DA610(0, 0);
        src += 0xC000;
        TkMn2DrawScreenStrip(a2, y, a0, a1);
        y += 0x200;
        TkMn2DrawKickSyncPacket();
    }
    func_002DA610(0, 0);
}

void MenuMain_RestoreVram(void) {
    int i;
    u8 *src = (u8 *)0x1B00000;
    int dst = 0xBC000;

    for (i = 0; i < 13; i++) {
        MenuMain_LoadVramBlock(src, dst, 0x10000);
        src += 0x10000;
        dst += 0x4000;
    }
}

void MenuMain_RestoreVram7Blocks(void) {
    int i;
    u8 *src = (u8 *)0x1B00000;
    int dst = 0x68000;

    for (i = 0; i < 7; i++) {
        MenuMain_LoadVramBlock(src, dst, 0x10000);
        src += 0x10000;
        dst += 0x4000;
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

void TkMenuSwapDBuffDc(SgDBuffDc *env, int i)
{
    SgDispEnv *e;
    unsigned long disp;

    FlushCache(0);
    sceGsSwapDBuffDc(env, i);
    e = &env->disp[i & 1];
    disp = e->display;
    GS_PMODE = e->pmode | 0x8021;
    GS_DISPFB1 = e->dispfb.value;
    GS_DISPFB2 = e->dispfb.value;
    GS_DISPLAY2 = disp;
    disp -= 0x1000; /* DEBT(ORDER): in-place update keeps the register allocation */
    GS_DISPLAY1 = disp;
    func_002DA610(0, 0);
}


extern void TOInitMenuGraph(void);
int AtelEnterMenuCallback(int mode);
extern void AtelExecVibrate(int);
extern void TOMenuGetPadStatus(void);
extern void FileReadMain(void);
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
    int hi;
    int lo;
    s32 dc[4];

    g_TkMenuMainMode = mode;
    D_00326494 = 0;
    hi = mode & 0xFFFF0000;
    D_00326498 = 0;
    D_0032649C = 0;
    lo = mode & 0xFFFF;
    if (hi != 0x10000) {
        MenuMain_SaveVram();
        MenuMain_SaveFrameBuffer();
    }
    g_TkMn2MainFrameRatio = 0x80;
    TkMn2SetMainFrameRatioDiff(0);
    TOInitMenuGraph();
    TOSeqInitScene(1);
    AtelEnterMenuCallback(mode);
    MenuMain_Reset(hi, lo);
    TkMenuMainOpenMode(hi, lo);
    TOClearAllEntries();

    while (MenuMain_BusyMask() != 0) {
        g_TkMenuDrawSkipMask = 0;
        g_TkMenuFrameCount++;
        g_TkMenuDBuffFrameCount++;
        if (D_00326438 == 0) {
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
        AtelExecMenuCtrl();
        TkMenuUpdateAll();
        g_TkMenuDrawShadeRatio += g_TkMenuDrawShadeRatioStep;
        if (g_TkMenuDrawShadeRatio < 0) {
            g_TkMenuDrawShadeRatio = 0;
        }
        if (g_TkMenuDrawShadeRatio > 0x80) {
            g_TkMenuDrawShadeRatio = 0x80;
        }
        if (D_00326438 == 0) {
            if (g_TkMenuFrameCount & 1) {
                TOControlMessageWindowForMenu();
            }
        } else {
            TOControlMessageWindowForMenu();
        }
        TkMenuSndUpdate();
        TOTransTextureMenu();
        TkMenuDrawAll();
        TkMenuDraw();
        if (g_TkMenuMainActiveMask & 2) {
            TkVU1SyncPath();
            TOMenuOpenPktBuffTmp();
            TODrawScissorXYWH(0, 0, 0x1FF, 0x19F);
            if (TkMenuGetDrawShadeRatio() != 0) {
                u32 col = (u32)g_TkMenuDrawShadeRatio << 24;
                TODrawBoxXYWHC2(0, 0, 0x200, 0x1A0, col, col);
            }
            TOMenuDrawKickTmp();
            TkVU1SyncPath();
        }
        TODrawMessageWindowForMenu();
        TODapsDraw();
        TkMenuDrawKick();
        TkMenuDrawKick();
        if (g_TkMn2MainFrameRatio != 0 && hi != 0x10000) {
            func_002DA610(0, 0);
            TkMn2DrawScreenStrips(g_TkMn2MainFrameRatio, 0x80, 0, 0);
            func_002DA610(0, 0);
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
    func_002DA610(0, 0);
    if (hi != 0x10000) {
        SgDBuffDc *db;
        func_002DA610(0, 0);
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
    func_002DA610(0, 0);
    TkSyncV(0);
}

void TkMenuRefreshPartyList(void) {
    TOPlayerListInit(0);
    TOSummonListInit(0);
}

void TkMenuPause(int flag)
{
    s32 dc;
    int done;
    int step;
    int mask = 0x800;
    EvGameState *prev;
    u8 *work;

    prev = AtelChangeCurrentCtrl(0);
    work = (u8 *)AtelGetCurCtrlWork();
    TkMn2SetFontShade(0x80, 0x80, 0x80, 0x80);
    if (flag != 0) {
        mask = 0xFFFF;
    }
    if ((*(u32 *)(work + 0x210) >> 4) & 1) {
        SgDBuffDc *db = Sg_GetDBuffDC(&dc);
        int alpha = 0x80;
        int waitRel = 1;

        done = 0;
        step = -4;
        g_TkMenuFrameCount = ((u8)dc ^ 1) & 1;
        TkMenuSwapDBuffDc(db, g_TkMenuFrameCount);
        func_002D8870(6, 1);
        MenuMain_SaveFrameBuffer();
        MenuMain_SaveVram7Blocks();
        TkSyncV(0);
        TkSetVibrateOff(1);
        while (1) {
            int trg;
            int pad;

            g_TkMenuFrameCount++;
            db = Sg_GetDBuffDC(&dc);
            TkMenuSwapDBuffDc(db, g_TkMenuFrameCount);
            TOTransBtlMenuTexture();
            TkVU1SyncPath();
            TkMenuDrawInitString();
            TkMenuDrawEnv();
            TkMenuDrawKick();
            TkVU1SyncPath();
            TkMn2DrawScreenStrips(0x80, alpha, 0, 0);
            TkVU1SyncPath();
            TkVU1SyncPath_thunk();
            TkMn2DrawInitPacket();
            if (alpha == 0x40) {
                if (flag != 0) {
                    u8 *msg = TOMenuGetSaveMes(0x2032);
                    u32 wh = TkMn2StringWidthHeight(msg);
                    u32 x = 0x200U, y = 0x1A0U;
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
            if ((trg & mask) && waitRel == 0 && alpha == 0x40) {
                step = 4;
                done = 1;
            }
            if (!(pad & 0x800)) {
                waitRel = 0;
            }
            if (done != 0 && alpha == 0x80) {
                break;
            }
            alpha += step;
            if (alpha < 0x40) {
                alpha = 0x40;
            }
            if (alpha > 0x80) {
                alpha = 0x80;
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
        func_002D8870(6, 0);
        TkSndUpdate();
        TkSyncV(0);
        TkSetVibrateOff(0);
    }
    AtelSetCurrentCtrl(prev);
}

extern char g_TkMenuSaTaskOverflowMsg[];
extern char g_TkMenuStartAssertEmptyMsg[];
extern int g_TkMenuCdGroup25File0Size;
extern int D_0032648C;
extern void TkMenuPause(int);
extern void TkMn2InitWork(void);
extern void TkMn2GetMainPos(void);
extern void TkMenuDrawShadeRatioDiff(int);
extern void TkMenuSetDrawShadeRatioStep(int);
extern void TkMenuMainSetIgnoreJoinFlag(int);
extern int TkCalcImportantListMax(void);
extern void TkMenuMainLoop(int);
extern int sa_task_buff_size_get(int);
extern void *sa_task_init2(int, void *, int);
void yiAssert(int cont, char *file, char *fmt, ...);
extern s32 TkCdSize(int, int);

typedef struct {
    void (*enter)(void);
    void (*leave)(void);
} TkSaTask;

extern int _tk_g_TkMenuDBuffFrameCount __asm__("D_0069bbf8");

void TkMenuStart(int a)
{
    int sp;
    int mode = a & 0x7FFFFFFF;

    mode &= 0xBFFFFFFF;
    g_TkMenuScreenX2Flag = 1;
    if (mode & 0x1000000) {
        TkMenuPause(mode & 0xFFFF);
        return;
    }
    TkMn2InitWork();
    func_002EF0D0((void *)0x1B00000, 0, 0x500000);
    TkMn2GetMainPos();
    TkMenuDrawShadeRatioDiff(0);
    TkMenuSetDrawShadeRatioStep(0);
    g_TkMenuMainSaTask = 0;
    if (sa_task_buff_size_get(2) > 0x7FFF) {
        yiAssert(1, g_TkMenuSaTaskOverflowMsg, g_TkMenuStartAssertEmptyMsg);
    }
    g_TkMenuMainSaTask = (SysIf *)sa_task_init2(2, (void *)0x1D46B00, 0);
    TOPlayerListInit(mode);
    TOSummonListInit(mode);
    Sg_GetDBuffDC(&sp);
    g_TkMenuFrameCount = (sp ^ 1) & 1;
    _tk_g_TkMenuDBuffFrameCount = (sp ^ 1) & 1;
    D_00326439 = 0;
    Sg_SetTkAntiXYB(0, 0, 0x80);
    Sg_SetTkAntiEnable(0);
    g_TkMenuCdGroup25File0Size = TkCdSize(0x25, 0);
    D_0032648C = TkCdSize(0x2A, 0);
    TkCalcImportantListMax();
    TkMenuMainSetIgnoreJoinFlag(0);
    TkMenuMainLoop(mode);
    Sg_SetTkAntiXYB(2, 1, 0x80);
    Sg_SetTkAntiEnable(1);
    if (g_TkMenuMainSaTask != 0) {
        ((TkSaTask *)g_TkMenuMainSaTask)->leave();
    }
    g_TkMenuMainSaTask = 0;
}

void func_00245450(void) {
}

u32 func_00245458(void) { return 0x1D4EB00; }

u32 func_00245468(void) { return 0x1E00000; }

SgDBuffDc *TOMenuGetDBuffDC(int *p) {
    SgDBuffDc *r = Sg_GetDBuffDC(0);

    if (p) {
        *p = g_TkMenuDBuffFrameCount;
    }
    return r;
}

int TOMenuGetFirstReadEndFlag(void) {
    return D_00326439;
}
