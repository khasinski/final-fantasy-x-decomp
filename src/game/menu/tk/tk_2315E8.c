/* tu_257 0x2315e8-0x232c88: medium; ~Tk (config/tu_map.tsv) */
#include "common.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/particle_tables.h"
#include "ffx/tk_sprite.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/menu_popup.h"


void TkMenuKaizouLoadLayout(void)
{
    TkMn2GetCommonPlate(&g_TkMn2KaizouItemPlate, g_TkMenuKaizouSeqRectKbackplt, g_TkMenuKaizouSeqColShohiplt0, g_TkMenuKaizouSeqColShohiplt1, 0, 0);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKzonmplt, g_TkMenuKaizouIconPos);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt1, g_TkMenuKaizouFrameRectA);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt2, g_TkMenuKaizouFrameRectB);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKabplt, g_TkMenuKaizouAbilityPos);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKsobiplt, &g_TkMenuKaizouRowsPos);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKscrol, g_TkMenuKaizouScrollBarRect);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt3, g_TkMenuKaizouMojiPlate3Rect);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKbackplt, g_TkMn2KaizouReqFrameOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKitmplt, g_TkMn2KaizouReqItemOfs);
    TkMn2SeqGetRect(g_TkMenuKaizouSeqRectKmojiplt4, g_TkMn2KaizouReqMojiPlate4Rect);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKmaru, g_TkMn2KaizouReqIconOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKlshohi, g_TkMn2KaizouReqValueOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKrshohi, g_TkMn2KaizouReqRemainValueOfs);
    TkMn2SeqGetPos(g_TkMenuKaizouSeqPosKsobiplt2, g_TkMenuKaizouWeaponTitlePos);
}

void MenuKaizou_AddAbility(SaveEquipment *r, int id) {
    int i;

    for (i = 0; i < r->slots; i++) {
        u16 v = r->abilities[i];

        if (v == 0 || v == 0xFF) {
            r->abilities[i] = id;
            break;
        }
    }
    TkMsSetSaveParamAll();
}

void MenuKaizou_BuildItemList(int a0)
{
    u8 *buf;

    TkMn2BuildItemList_thunk(5, (sptr)MsGetSaveWeapon(g_MenuKaizouWeaponList[a0], &buf));
}

int MenuEquip_IsSelectable(int id, int b)
{
    u8 *buf[4];
    SaveEquipment *p = MsGetSaveWeapon(id, buf);

    if (p->occupied == 0) {
        return 0;
    }
    if ((p->flags >> 1) & 1) {
        return 0;
    }
    if (b != 0) {
        return 1;
    }
    if ((p->flags >> 2) & 1) {
        return 0;
    }
    if ((p->flags >> 3) & 1) {
        return 0;
    }
    return TkMn2IsLastAbilitySlotFree(p);
}

extern char g_TkMenuKaizouCloseMsg[];
extern char g_TkMenuKaizouSelCounterFmt[];
extern char g_TkMenuKaizouOkCancelMsg[];
extern char g_TkMenuKaizouSndMsg[];
extern char g_TkMenuKaizouNameBufA[];
extern char g_TkMenuKaizouNameBufB[];
void MenuKaizou_OpenListWindow(int a0);
void MenuKaizou_RestartItemList(void);
void TkMenuKaizouCloseWindow2(void);

void UpdateGearCustomizationMenuState(Task *t)
{
    union {
        u8 *weaponBase;
        u8 *prompt;
    } scratch;
    u8 *name;
    s32 *state;
    int st;

    EE_PROTO(int (*)(void), TkMn2CalcStatusBGRatio)();
    state = &g_MenuKaizouState;
    st = *state;
loop:
    switch (st) {
    case 0:
        *state = 2;
        st = 2;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 1:
        TkMenuSetHelpMessage(TkMenuMainHelp(7));
        TkMenuRestartSelFileWindow(t);
        TMn2SetStatusBGDiff(-0x155);
        *state = 2;
        st = 2;
        goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 2:
        EE_PROTO(int (*)(Task *), TkMenuCtrlSelFileWindow)(t);
        if (t->selectionStep > 0) {
            if (MenuEquip_IsSelectable(g_MenuKaizouWeaponList[t->selection], 0) != 0) {
                PLAY_SE(0x80000001);
                st = 5;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                SaveEquipment *p;

                PLAY_SE(0x80000003);
                p = MsGetSaveWeapon(g_MenuKaizouWeaponList[t->selection], &scratch.weaponBase);
                if (((p->flags >> 2) & 1) || ((p->flags >> 3) & 1)) {
                    scratch.prompt = TOMenuGetSummonMes(0x1A);
                } else {
                    scratch.prompt = TOMenuGetSummonMes(0x1B);
                }
                TkMenuOpenSubCmdWindow(scratch.prompt, 0, 0);
                TOMenuGetYesNoWindow()->layer = 4;
                st = 3;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 3:
        *state = 4;
        break;
    case 4: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn != 0 && yn->selectionStep != 0) {
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *state = 1;
        }
        break;
    }
    case 5:
        TMn2SetStatusBGDiff(0x155);
        MenuKaizou_OpenListWindow(t->selection);
        *state = 7;
        break;
    case 6:
        MenuKaizou_RestartItemList();
        MenuKaizou_BuildItemList(t->selection);
        *state = 7;
        break;
    case 7:
        if (g_MenuKaizouItemWindow->selectionStep < 0) {
            *state = 8;
            break;
        }
        if (g_MenuKaizouItemWindow->selectionStep != 0) {
            MenuListRow *slot = SYS_TBL;
            u8 *mes;

            slot += g_MenuKaizouItemWindow->selection;
            EE_PROTO(int (*)(int, int, int), TkMn2SetMacroParam)(1, 0x35, slot->id);
            switch (slot->b2) {
            case 0xB:
                PLAY_SE(0x80000001);
                st = 0xB;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            case 0xE:
                mes = TOMenuGetSummonMes(6);
                break;
            case 0xF:
                mes = TOMenuGetSummonMes(0x1D);
                break;
            case 0x10:
                mes = TOMenuGetSummonMes(0x1B);
                break;
            case 0xC:
            case 0xD:
            default:
                mes = TOMenuGetSummonMes(0x1C);
                break;
            }
            PLAY_SE(0x80000003);
            TkMenuOpenSubCmdWindow(mes, 0, 0);
            TOMenuGetYesNoWindow()->layer = 4;
            st = 9;
            goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 8:
        TkMn2SeqStopScene(g_TkMenuKaizouSeqScene23);
        TkMenuKaizouCloseWindow2();
        EE_PROTO(int (*)(void), TkMn2InitStatusBG)();
        *state = 1;
        break;
    case 9:
        *state = 0xA;
        break;
    case 0xA: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn != 0 && yn->selectionStep != 0) {
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *state = 6;
        }
        break;
    }
    case 0xB: {
        u8 *m0 = TOMenuGetSummonMes(0x21);
        u8 *m1 = TOMenuGetSummonMes(0xB);
        u8 *m2 = TOMenuGetSummonMes(0xC);
        Task *yn;

        TkMenuOpenSubCmdWindow(m0, m1, m2);
        yn = TOMenuGetYesNoWindow();
        yn->layer = 4;
        yn->playSound = 0;
        *state = 0xC;
        break;
    }
    case 0xC: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn->selectionStep < 0) {
            func_002EF240(g_TkMenuKaizouCloseMsg);
            func_002EF240(g_TkMenuKaizouSelCounterFmt, yn->selectionStep);
            EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)();
            *state = 6;
        } else if (yn->selectionStep != 0) {
            int sel;

            func_002EF240(g_TkMenuKaizouSelCounterFmt, yn->selectionStep);
            sel = yn->selection;
            TOMenuCloseYesNoWindow();
            if (sel == 0) {
                st = 0xD;
                goto loop; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
            PLAY_SE(0x80000001);
            func_002EF240(g_TkMenuKaizouOkCancelMsg);
            *state = 6;
        }
        break;
    }
    case 0xD: {
        MenuListRow *slot = SYS_TBL;
        BattleUpgrade *tbl;
        SaveEquipment *w;
        u8 *mes;

        slot += g_MenuKaizouItemWindow->selection;
        tbl = &TkMn2GetKaizou()[slot->b3];
        w = MsGetSaveWeapon(g_MenuKaizouWeaponList[g_MenuKaizouWeaponWindow->selection], &name);
        func_002F072C(g_TkMenuKaizouNameBufA, (char *)name);
        MenuKaizou_AddAbility(w, slot->id);
        MsSetWeaponName(w);
        MsSaveItemUse(tbl->materialId, -tbl->amount);
        func_002EF240(g_TkMenuKaizouSndMsg);
        SndSepPlaySimple(0x80000063);
        MsGetSaveWeapon(g_MenuKaizouWeaponList[g_MenuKaizouWeaponWindow->selection], &name);
        func_002F072C(g_TkMenuKaizouNameBufB, (char *)name);
        if (func_002F05E8(g_TkMenuKaizouNameBufB, g_TkMenuKaizouNameBufA) == 0) {
            mes = TOMenuGetSummonMes(0x1E);
        } else {
            mes = TOMenuGetSummonMes(0x1F);
        }
        TkMn2SetMacroParam(0, 0, (sptr)g_TkMenuKaizouNameBufA);
        TkMn2SetMacroParam(2, 0, (sptr)g_TkMenuKaizouNameBufB);
        TkMenuOpenSubCmdWindow(mes, 0, 0);
        TOMenuGetYesNoWindow()->layer = 4;
        *state = 0xA;
        break;
    }
    }
}

int MenuKaizou_WeaponByte4(Task *t)
{
    u8 *buf;
    SaveEquipment *p = MsGetSaveWeapon(g_MenuKaizouWeaponList[t->selection], &buf);

    if (p->occupied == 0) {
        return -1;
    }
    return p->owner;
}

void MenuKaizou_DrawStatusBG(int level)
{
    int alpha = level >> 5;
    u32 c0;
    u32 c1;

    alpha <<= 24;
    if (alpha) {
        c0 = (g_TkMn2StatusBGColor0 & 0xFFFFFF) | alpha;
        c1 = (g_TkMn2StatusBGColor1 & 0xFFFFFF) | alpha;
        TkMn2DrawRect(0, g_TkMenuKaizouIconPosY, 0x200, 0x1A0 - g_TkMenuKaizouIconPosY, c0, c1);
    }
}

void TkMn2DrawMenuWeapon(int, int, int, int);

void MenuKaizou_DrawRow(Task *t, int x, int y, int i, int b)
{
    u8 *buf[4];
    SaveEquipment *p;

    if (b == 0) {
        y -= t->transition / 128;
    }
    if (i < 0 || i >= *(u16 *)&t->itemCount) {
        return;
    }
    TkMn2DrawShapeByKind(x, y, 0);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    p = MsGetSaveWeapon(g_MenuKaizouWeaponList[i], buf);
    if (p->occupied == 0) {
        return;
    }
    if ((p->flags >> 1) & 1) {
        return;
    }
    b = MenuEquip_IsSelectable(g_MenuKaizouWeaponList[i], 0) == 0;
    TkMn2DrawMenuWeapon(g_MenuKaizouWeaponList[i], x, y, b);
}

void MenuKaizou_DrawRows(Task *t, int b, int c, int x, int y)
{
    int i;

    x += g_TkMenuKaizouRowsPos.x;
    y += g_TkMenuKaizouRowsPos.y;
    for (i = -1; i < 10; i++) {
        MenuKaizou_DrawRow(t, x, y, i + c, b);
        TkMn2DrawKickSyncPacket2();
        y += 32;
    }
}

void TkMenuDrawMenuAbility(int, int, int, int);

void MenuKaizou_DrawWeaponAbilities(int i)
{
    u8 *buf[4];
    SaveEquipment *p = MsGetSaveWeapon(g_MenuKaizouWeaponList[i], buf);
    int x;
    int y;
    int j;

    if (p->occupied == 0) {
        return;
    }
    x = g_TkMenuKaizouAbilityPos[0];
    y = g_TkMenuKaizouAbilityPos[1];
    for (j = 0; j < p->slots; j++, y += 0x20) {
        TkMn2DrawShapeByKind(x, y, 0x10);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    }
    x = g_TkMenuKaizouAbilityPos[0];
    y = g_TkMenuKaizouAbilityPos[1];
    for (j = 0; j < 4; j++, y += 0x20) {
        u16 id = p->abilities[j];

        if (id != 0 && id != 0xFF) {
            TkMenuDrawMenuAbility(id, x, y, 0);
        }
    }
}

void MenuKaizou_DrawCursor(Task *o, int a1, int a2) { TkMn2DrawHandCursor(a1, a2 + ((o->selection - o->firstRow) << 5), 0); }

void MenuKaizou_Draw(Task *t)
{
    s16 y;

    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMenuGetCurrentPlayer();
    y = g_TkMenuKaizouRowsPos.y;
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, t->transition);
        MenuKaizou_DrawRows(t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, t->transition);
        MenuKaizou_DrawRows(t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y, 0x120, 2, t->transition);
        MenuKaizou_DrawRows(t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    y = g_TkMenuKaizouRowsPos.y;
    MenuKaizou_DrawCursor(t, g_TkMenuKaizouRowsPos.x + 0xC, y + 1);
    TkMn2DrawVertBar(g_TkMenuKaizouScrollBarRect[0], g_TkMenuKaizouScrollBarRect[1], g_TkMenuKaizouScrollBarRect[2], g_TkMenuKaizouScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawSheetCellPlate(g_TkMenuKaizouFrameRectB[0], g_TkMenuKaizouFrameRectB[1], 7);
    TkMn2DrawSheetCellPlate(g_TkMenuKaizouFrameRectA[0], g_TkMenuKaizouFrameRectA[1], 6);
    MenuKaizou_DrawStatusBG(TkMn2GetStatusBG());
    MenuKaizou_DrawWeaponAbilities(t->selection);
    TkMn2DrawChrStatusPlate(g_TkMenuKaizouIconPos[0], g_TkMenuKaizouIconPos[1], MenuKaizou_WeaponByte4(t));
    TkMn2DrawKickSyncPacket();
}

int MenuKaizou_WindowCanClose(Task *window) { return 1; }

void MenuKaizou_ResetState(Task *window) {
    g_MenuKaizouState = 0;
}

int MenuKaizou_IsSelectable(Task *window, int i, int action) {
    return MenuEquip_IsSelectable(g_MenuKaizouWeaponList[i], 1) != 0;
}

void MenuKaizou_OpenWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    t->layer = 1;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->onRegister = MenuKaizou_ResetState;
    t->update = UpdateGearCustomizationMenuState;
    t->draw = MenuKaizou_Draw;
    t->canClose = MenuKaizou_WindowCanClose;
    t->control.check = MenuKaizou_IsSelectable;
    t->owner = 1;
    t->requiredSelections = 1;
    t->itemCount = g_MenuKaizouWeaponCount;
    t->group = 3;
    t->playSound = 0;
    t->extent = 9;
    TkMenuMainRegistWindow(t);
    g_MenuKaizouWeaponWindow = t;
}

void MenuKaizou_RestartWeaponList(void) {
    if (g_MenuKaizouWeaponWindow) {
        TkMenuRestartSelFileWindow(g_MenuKaizouWeaponWindow);
    }
}

void TkMenuKaizouCloseWindow(void) {
    if (g_MenuKaizouWeaponWindow) {
        g_MenuKaizouWeaponWindow->closeRequested = 1;
        g_MenuKaizouWeaponWindow = 0;
    }
}

void MenuKaizou_ListWindowCtrl(Task *o) {
    TkMenuCtrlSelFileWindow(o);
    TkMn2DrawSelItemsHelp(o);
}

int MenuKaizou_ItemUsable(Task *window, int idx, int action)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->b3 != 0xFF;
}
void MenuKaizou_DrawWeaponTitle(int x, int y, int i)
{
    u8 *buf[4];

    MsGetSaveWeapon(g_MenuKaizouWeaponList[i], buf);
    TkMn2DrawShapeByKind(x, y, 0);
    TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
    TkMn2DrawMesL(x + 0x1D, y + 1, buf[0], 0);
}

void MenuKaizouItem_DrawRow(Task *task, int x, int y, int index, int page)
{
    if (page == 0) {
        y -= task->transition / 128;
    }
    if (index >= 0 && index < (u16)task->itemCount) {
        MenuListRow *entry = SYS_TBL;

        entry += index;
        TkMn2DrawShapeByKind(x, y, 0x10);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        if (entry->b3 != 0xFF) {
            int mode;
            int type = entry->b2;

            mode = 1;
            if (type >= 9) {
                mode = 0;
                if (type != 11) {
                    mode = 1;
                    __asm__("");
                }
            }
            TkMenuDrawMenuAbility(entry->id, x, y, mode);
        }
    }
}

void MenuKaizouItem_DrawCursor(Task *o, int a1, int a2) { TkMn2DrawHandCursor(a1, a2 + ((o->selection - o->firstRow) << 5), 0); }

void MenuKaizouItem_DrawRows(Task *task, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_19;
    s32 temp_7;
    s32 var_16;
    s32 var_17;
    s32 var_6;

    var_16 = -1;
    temp_19 = arg3 + g_TkMenuKaizouRowsPos.x;
    var_17 = arg4 + g_TkMenuKaizouRowsPos.y;
    var_6 = var_17;
    do {
        temp_7 = var_16 + arg2;
        MenuKaizouItem_DrawRow(task, temp_19, var_6, temp_7, arg1);
        var_16 += 1;
        var_17 += 0x20;
        TkMn2DrawKickSyncPacket2();
        var_6 = var_17;
    } while (var_16 < 0xA);
}

void TkMn2DrawScissorWipeY(int, int, int, int);
void TkMn2DrawVertBar(int, int, int, int, int, int, int);

void DrawGearCustomizationMenu(Task *t)
{
    u8 *base = (u8 *)0x01D57300; /* DEBT(CAST): hardcoded table address 0x01D57300 */
    u8 *slot;
    int item, cost;
    int y;

    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    slot = base + t->selection * 4;
    if (slot[3] != 0xFF) {
        BattleUpgrade *tbl = &TkMn2GetKaizou()[slot[3]];
        item = tbl->materialId;
        cost = tbl->amount;
    } else {
        item = -1;
        cost = 100;
    }
    if (item >= 0) {
        EE_PROTO(int (*)(int, int, int, int, int), TkMn2ItemRequireWindow)(g_TkMn2KaizouItemPlate.rect[0], g_TkMn2KaizouItemPlate.rect[1], item, cost, 0);
        TkMn2DrawSheetCellPlate(g_TkMenuKaizouMojiPlate3Rect[0], g_TkMenuKaizouMojiPlate3Rect[1], 0x10);
    }
    TkMenuGetCurrentPlayer();
    TkMn2DrawSheetCellPlate(g_TkMenuKaizouFrameRectA[0], g_TkMenuKaizouFrameRectA[1], 7);
    y = g_TkMenuKaizouRowsPos.y;
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x120, 0, t->transition);
        MenuKaizouItem_DrawRows(t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y, 0x120, 1, t->transition);
        MenuKaizouItem_DrawRows(t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y, 0x120, 2, t->transition);
        MenuKaizouItem_DrawRows(t, 2, t->targetRow, 0, -(t->transition * 0x120) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    y = g_TkMenuKaizouRowsPos.y;
    MenuKaizouItem_DrawCursor(t, g_TkMenuKaizouRowsPos.x + 0xC, y + 1);
    TkMn2DrawVertBar(g_TkMenuKaizouScrollBarRect[0], g_TkMenuKaizouScrollBarRect[1], g_TkMenuKaizouScrollBarRect[2], g_TkMenuKaizouScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    MenuKaizou_DrawWeaponTitle(g_TkMenuKaizouWeaponTitlePos[0], g_TkMenuKaizouWeaponTitlePos[1], g_MenuKaizouWeaponWindow->selection);
    TkMn2DrawKickSyncPacket();
}

int MenuKaizou_ListWindowCanClose(Task *window) { return 1; }

void MenuKaizou_ListWindowInit(Task *o) { o->state = 0; }

void MenuKaizou_OpenListWindow(int a)
{
    Task *t = TkMenuMainAllocWindow();

    MenuKaizou_BuildItemList(a);
    MENU_RAW(t)->words[0] = a;
    t->layer = 3;
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->onRegister = MenuKaizou_ListWindowInit;
    t->update = MenuKaizou_ListWindowCtrl;
    t->draw = DrawGearCustomizationMenu;
    t->canClose = MenuKaizou_ListWindowCanClose;
    t->control.check = MenuKaizou_ItemUsable;
    t->owner = 2;
    t->requiredSelections = 1;
    t->itemCount = TkMn2GetListCount();
    t->group = 3;
    t->playSound = 0;
    t->extent = 9;
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(g_TkMenuKaizouSeqScene23);
    g_MenuKaizouItemWindow = t;
}

void MenuKaizou_RestartItemList(void) {
    if (g_MenuKaizouItemWindow) {
        TkMenuRestartSelFileWindow(g_MenuKaizouItemWindow);
    }
}

void TkMenuKaizouCloseWindow2(void) {
    if (g_MenuKaizouItemWindow) {
        g_MenuKaizouItemWindow->closeRequested = 1;
        g_MenuKaizouItemWindow = 0;
    }
}

void TkMenuCtrlKaizou(Task *o)
{
    s32 *state = &o->control.step;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    switch (*state) {
    case 0:
        MenuKaizou_OpenWindow();
        *state = 1;
    case 1:
        if (g_MenuKaizouWeaponWindow->selectionStep < 0) {
            *state = 2;
        }
        break;
    case 2:
        *state = 3;
    case 3:
        *state = 4;
    case 4:
        TkMenuMainSleepMenu(9);
        TkMenuMainActiveMenu(1, 0);
        break;
    }
}

void MenuKaizou_DrawEmptyPacket(void) { TkVU1SyncPath_thunk(); TkMn2DrawInitPacket(); TkMn2DrawKickSyncPacket(); }

void MenuKaizou_InitScene(void) { TkMenuKaizouLoadLayout(); }


void MenuKaizou_InitList(Task *o)
{
    s32 count;
    u8 *idx;
    int i;

    o->control.step = 0;
    g_MenuKaizouWeaponList = MsGetSaveWeaponList(-1, -1, 0, &count);
    for (i = count - 1; i > 0; i--) {
        if (MsGetSaveWeapon(g_MenuKaizouWeaponList[i], &idx)->occupied != 0) {
            i++;
            break;
        }
    }
    g_MenuKaizouWeaponCount = i;
    TkMn2InitStatusBG();
    TkMn2SeqStartScene(g_TkMenuKaizouSeqScene0);
    TkMn2SeqStartScene(g_TkMenuKaizouSeqScene21);
}

void MenuKaizou_Exit(void) {
    TkMsSetSaveParamAll();
    TkMenuKaizouCloseWindow();
    AtelRegistCallbackQue2(0, TkMn2ArmsRefreshArms, g_TkMenuKaizouModelQueueName);
    TkMn2InitStatusBG();
    TkMn2SeqStopScene(g_TkMenuKaizouSeqScene0);
    TkMn2SeqStopScene(g_TkMenuKaizouSeqScene21);
    TkMn2SeqStopScene(g_TkMenuKaizouSeqScene23);
}

void MenuKaizou_RemoveNop(void) {
}

int func_00232C80(void) { return 1; }
