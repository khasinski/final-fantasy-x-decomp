/* tu_264 0x23a450-0x23c658: medium; ~Tk (config/tu_map.tsv) */
#define TOMenuCloseYesNoWindow _hdr_TOMenuCloseYesNoWindow
#define TkMn2SetMainFrameRatioDiff _hdr_TkMn2SetMainFrameRatioDiff
#include "common.h"
#include "ffx/menu_transition.h"
#include "ffx/menu_aeon.h"
#include "ffx/menu_tk_ui_ext.h"
#include "ffx/particle_entry.h"
#include "ffx/menu_tk_ext.h"
#include "ffx/status_history.h"
#include "ffx/particle_tables.h"
#include "ffx/menu_popup.h"
#include "ffx/tk_sprite.h"
#include "ffx/globals.h"
#undef TOMenuCloseYesNoWindow
#undef TkMn2SetMainFrameRatioDiff

int TOMenuCloseYesNoWindow(void); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */
int TkMn2SetMainFrameRatioDiff(int a); /* DEBT(TYPE): implicit int in C89 reserves $v0 after call */

void TkMn2GetIShopPos(void)
{
    TkMn2SeqGetRect(D_00572790, D_00326288);
    TkMn2SeqGetRect(D_005727A0, D_00326170);
    TkMn2SeqGetRect(D_005727B0, D_006940A8);
    TkMn2SeqGetRect(D_005727C0, D_006940B0);
    TkMn2SeqGetRect(D_005727D0, D_00326240);
    TkMn2SeqGetRect(D_005727E0, D_00326180);
    TkMn2SeqGetRect(D_005727F0, &D_003261D8);
    TkMn2SeqGetRect(D_00572800, D_006940B8);
    TkMn2SeqGetRect(D_00572810, D_006940C0);
    TkMn2SeqGetPos(D_00572820, D_003261D0);
    TkMn2SeqGetPos(D_00572830, D_003261C8);
    TkMn2SeqGetPos(D_00572840, D_00326238);
    TkMn2SeqGetPos(D_00572850, D_003261E0);
    TkMn2SeqGetPos(D_00572860, D_003261B8);
    TkMn2SeqGetPos(D_00572870, D_00326178);
    TkMn2SeqGetPos(D_00572880, D_006940C8);
    TkMn2SeqGetPos(D_00572890, D_00326248);
    TkMn2SeqGetPos(D_005728A0, D_00326250);
    TkMn2SeqGetPos(D_005728B0, D_00326268);
    TkMn2SeqGetPos(D_005728C0, D_00326270);
    TkMn2SeqGetPos(D_005728D0, D_006940D0);
    TkMn2SeqGetPos(D_005728E0, D_006940D8);
    TkMn2SeqGetPos(D_005728F0, D_003261C0);
    TkMn2SeqGetPos(D_00572900, D_00326230);
    TkMn2SeqGetPos(D_00572910, D_00326258);
    TkMn2SeqGetPos(D_00572920, D_00326260);
    D_006940DC = TkMn2SeqGetColor(D_00572930);
    D_006940E0 = TkMn2SeqGetColor(D_00572940);
    D_006940E4 = TkMn2SeqGetColor(D_00572950);
    D_006940E8 = TkMn2SeqGetColor(D_00572960);
    D_006940EC = TkMn2SeqGetColor(D_00572970);
    D_006940F0 = TkMn2SeqGetColor(D_00572980);
    D_006940F4 = TkMn2SeqGetColor(D_00572990);
    D_006940F8 = TkMn2SeqGetColor(D_005729A0);
    D_006940FC = TkMn2SeqGetColor(D_005729B0);
    TkMn2SeqGetPos(D_005729C0, D_00694138);
    TkMn2SeqGetPos(D_005729D0, &D_00694140);
    TkMn2SeqGetRect(D_005729E0, D_00694148);
    D_00694100 = TkMn2SeqGetColor(D_005729F0);
    D_00694104 = TkMn2SeqGetColor(D_00572A00);
    TkMn2SeqGetPos(D_00572A10, D_00326278);
    TkMn2SeqGetPos(D_00572A20, D_00326280);
    TkMn2GetCommonPlate(&D_00326188, D_005727B0, D_00572930, D_00572940, 0, 0);
    TkMn2GetCommonPlate(&D_003261A0, D_005727F0, D_00572950, D_00572960, 0xda, 0xdb);
    TkMn2GetCommonPlate(&D_003261E8, D_00572800, D_005729F0, D_00572A00, 0, 0);
    TkMn2GetCommonPlate(&D_00326200, D_00572810, D_00572990, D_00572990, 0, 0);
    TkMn2GetCommonPlate(&D_00326218, D_005727C0, D_00572970, D_00572980, 0xda, 0xdb);
}

void MenuWShop_Start(void)
{
    u8 *labels[4];
    u8 *help[4];

    MenuWShop_OpenWindow3();
    labels[0] = TkMenuMainMes(0x16);
    labels[1] = TkMenuMainMes(0x17);
    labels[2] = TkMenuMainMes(0x18);
    help[0] = TkMenuMainHelp(0x16);
    help[1] = TkMenuMainHelp(0x17);
    help[2] = TkMenuMainHelp(0x18);
    TkMenuOpenSubCmdWindowRect(0, labels, help, 3, 2, D_0032628C);
    D_00694124 = 0;
    D_00694128 = 0;
}

int MenuShop_Price(int id)
{
    long r;

    ShopPrice *price = TkMn2GetExcelData(id & 0xFFF, D_00694118);
    r = func_002EAC30((u32)price->gil, Get_g_AtelShopRatio());
    r = func_002E9C38(r, 100);
    if (r == 0) {
        r = 1;
    }
    return r;
}

int MenuShop_SellPrice(int a0)
{
    ShopPrice *price = TkMn2GetExcelData(a0 & 0xFFF, D_00694118);

    return func_00266DE8(D_00694110, price->gil);
}

void MenuWShop_CountSlots(void)
{
    ShopStock *p = TkMn2GetExcelData(D_00694110, D_0069411C);
    int n = 0;
    int i;

    for (i = 0; i < 16; i++) {
        if (p->ids[i] != 0xFF && p->ids[i] != 0) {
            n++;
        } else {
            break;
        }
    }
    D_00694114.value = n;
}

void MenuShop_BuyWindowCtrl(Task *o)
{
    s32 *state;
    u16 held;
    u16 trig;
    int n;
    int q;
    int st;
    int d;

    d = MENU_SHOP(o)->price;
    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    q = MsGetGIL() / d;
    n = q;
    if (n + MENU_SHOP(o)->owned >= 100) {
        n = 99 - MENU_SHOP(o)->owned;
    }
    st = o->state;
    state = &o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
    for (;;) {
        {
            switch (st) {
            case 0:
                *state = 1;
                return;
            case 1:
                st = 2;
                continue;
            case 2:
                *state = 3;
            case 3:
                if (trig & 0x20) {
                    st = 4;
                    continue;
                }
                if (trig & 0x40) {
                    st = 6;
                    continue;
                }
                if (held & 0x4000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 10;
                    if (o->selection > 0) {
                        return;
                    }
                    o->selection = 1;
                    return;
                }
                if (held & 0x1000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 10;
                    if (n < o->selection) {
                        o->selection = n;
                    }
                    return;
                }
                if (held & 0x8000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    return;
                }
                if (held & 0x2000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                }
                return;
            case 4:
                o->selectionStep = 1;
                PLAY_SE(0x8000000E);
                MsSaveItemUse(MENU_SHOP(o)->item, o->selection);
                MsPayGIL(o->selection * MENU_SHOP(o)->price);
                st = 5;
                break;
            case 6:
                o->selectionStep = -1;
                PLAY_SE(0x80000004);
                st = 7;
                break;
            case 5:
            case 7:
            default:
                return;
            }
            *state = st;
        }
        break;
    }
}

void MenuShop_DrawBuySellPanel(Task *t) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2BuySellWindow(D_003261E8.rect[0], D_003261E8.rect[1], MENU_SHOP(t)->item, t->selection, t->selection + MENU_SHOP(t)->owned, MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    func_00225B00();
}

int func_0023AD38(Task *window) { return 1; }

Task *MenuShop_OpenBuyWindow(Task *src)
{
    Task *t = TkMenuMainAllocWindow();
    ShopStock *tbl = TkMn2GetExcelData(D_00694110, D_0069411C);

    t->layer = 4;
    t->group = 3;
    MENU_SHOP(t)->source = src;
    t->update = MenuShop_BuyWindowCtrl;
    t->draw = MenuShop_DrawBuySellPanel;
    t->canClose = func_0023AD38;
    MENU_SHOP(t)->item = tbl->ids[src->selection];
    MENU_SHOP(t)->price = MenuShop_Price(MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = MsGetSaveItemNum(MENU_SHOP(t)->item);
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    D_0069412C = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuWShopCloseWindow(void) {
    Task *t;

    if (D_0069412C) {
        D_0069412C->closeRequested = 1;
        t = D_0069412C;
        D_0069412C = 0;
        t->draw = 0;
    }
}

void MenuShop_SellWindowCtrl(Task *o)
{
    s32 *state = &o->state;
    u16 held;
    u16 trig;
    int n;
    int st;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    n = MENU_SHOP(o)->owned;
    st = o->state;
    /* DEBT(GOTO): state machine re-dispatches with goto (no loop alignment in the original) */
    for (;;) {
        {
            switch (st) {
            case 0:
                *state = 1;
                return;
            case 1:
                st = 2;
                continue;
            case 2:
                *state = 3;
            case 3:
                if (trig & 0x20) {
                    st = 4;
                    continue;
                }
                if (trig & 0x40) {
                    st = 6;
                    continue;
                }
                if (held & 0x4000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 10;
                    if (o->selection > 0) {
                        return;
                    }
                    o->selection = 1;
                    return;
                }
                if (held & 0x1000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 10;
                    if (n < o->selection) {
                        o->selection = n;
                    }
                    return;
                }
                if (held & 0x8000) {
                    if (o->selection < 2) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection -= 1;
                    return;
                }
                if (held & 0x2000) {
                    if (o->selection >= n) {
                        return;
                    }
                    PLAY_SE(0x80000001);
                    o->selection += 1;
                }
                return;
            case 4:
                o->selectionStep = 1;
                PLAY_SE(0x8000000E);
                MsSaveItemUse(MENU_SHOP(o)->item, -o->selection);
                MsPayGIL(o->selection * -MENU_SHOP(o)->price);
                st = 5;
                break;
            case 6:
                o->selectionStep = -1;
                PLAY_SE(0x80000004);
                st = 7;
                break;
            case 5:
            case 7:
            default:
                return;
            }
            *state = st;
        }
        break;
    }
}

void MenuShop_DrawSellPanel(Task *t) {
    int a, b; /* DEBT(ORDER): temporaries only steer load order */

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    a = -MENU_SHOP(t)->price;
    b = MENU_SHOP(t)->owned - t->selection;
    TkMn2BuySellWindow(D_003261E8.rect[0], D_003261E8.rect[1], MENU_SHOP(t)->item, t->selection, b, a, MENU_SHOP(t)->gil);
    func_00225B00();
}

int func_0023B0B0(Task *window) { return 1; }

Task *MenuShop_OpenSellWindow(Task *src)
{
    SysEntry *e = SYS_TBL;
    Task *t;

    e = &e[src->selection];
    t = TkMenuMainAllocWindow();

    TkMn2GetExcelData(D_00694110, D_0069411C);
    t->layer = 4;
    t->group = 3;
    MENU_SHOP(t)->source = src;
    t->update = MenuShop_SellWindowCtrl;
    t->draw = MenuShop_DrawSellPanel;
    t->canClose = func_0023B0B0;
    MENU_SHOP(t)->item = e->h0;
    MENU_SHOP(t)->price = MenuShop_SellPrice(e->h0);
    MENU_SHOP(t)->owned = MsGetSaveItemNum(e->h0);
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    D_00694130 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuWShopCloseWindow2(void) {
    Task *t;

    if (D_00694130) {
        D_00694130->closeRequested = 1;
        t = D_00694130;
        D_00694130 = 0;
        t->draw = 0;
    }
}

void MenuWShop_BuyWindowCtrl(Task *t)
{
    ShopStock *p;

    if (D_00326030->selectionStep > 0) {
        TkMenuCtrlSelFileWindow(t);
        p = TkMn2GetExcelData(D_00694110, D_0069411C);
        TkMenuSetHelpMessage(TkMn2GetItemHelp(p->ids[t->selection]));
    }
}

int MenuShop_CanBuy(int id)
{
    int price = MenuShop_Price(id);

    if (MsGetSaveItemNum(id) >= 99 || MsGetGIL() < price) {
        return 0;
    }
    return 1;
}

void TkMn2DrawCommonPlateL(FlagRec *r);

void MenuShop_DrawRow(Task *t, int x, int y, int i, int b, ShopStock *tbl)
{
    u16 id;
    int price;
    FlagRec rec;

    if (b == 0) {
        y -= t->transition / 0x80;
    }
    if (i < 0 || i >= (u16)t->itemCount) {
        return;
    }
    id = tbl->ids[i];
    price = MenuShop_Price(id);
    rec = D_003261A0;
    rec.rect[0] = x;
    rec.rect[1] = y;
    TkMn2DrawCommonPlateL(&rec);
    func_00226E10(x + D_003261E0[0] + 0x60, y + D_003261E0[1], 0xD4);
    TkMn2DrawValueSR(x + D_003261DC - D_003261B8[0], y + D_003261B8[1], price, 0x25);
    TkMn2DrawMenuItem(id, x, y, MenuShop_CanBuy(id) == 0);
}

void MenuShop_DrawRows(Task *task, int mode, int firstRow, int dx, int dy, ShopStock *items)
{
    s32 x;
    s32 i;
    s32 y;

    x = dx + D_003261D8.x;
    y = dy + D_003261D8.y;
    i = -1;
    do
    {
        MenuShop_DrawRow(task, x, y, i + firstRow, mode, items);
        i += 1;
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
    } while (i < 0xB);
}

void MenuWShop_BuyListCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    func_002270F8(x + D_003261D8.x, y + D_003261D8.y + ((t->selection - t->firstRow) << 5), 0);
}

void func_002274A0(int, int, int, int);
void TkMn2DrawVertBar(int, int, int, int, int, int, int);

void MenuWShop_BuyListDraw(Task *t)
{
    ShopStock *list;
    int px, py;
    int y;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    V5_TkMn2DrawInitPacket_void();
    list = TkMn2GetExcelData(D_00694110, D_0069411C);
    TkMn2DrawCommonWindow(&D_00326188);
    func_00226290(D_00326170[0], D_00326170[1], 9);
    px = D_00326188.rect[0] + D_00326178[0];
    py = D_00326188.rect[1] + D_00326178[1];
    func_00226E10(px, py, 0xFD);
    if (t->selectionStep >= 0) {
        int cnt = MsGetSaveItemNum(list->ids[t->selection]);
        TkMn2DrawValueMR(px + D_006940C8[0], py + D_006940C8[1], cnt, 0);
    }
    y = D_003261D8.y;
    if (t->firstRow == t->targetRow) {
        func_002274A0(y, 0x140, 0, t->transition);
        MenuShop_DrawRows(t, 0, t->firstRow, 0, -0x20, list);
    } else {
        func_002274A0(y, 0x140, 1, t->transition);
        MenuShop_DrawRows(t, 1, t->firstRow, 0, -0x20, list);
        func_002274A0(y, 0x140, 2, t->transition);
        MenuShop_DrawRows(t, 2, t->targetRow, 0, -(t->transition * 0x140) / 0x1000 - 0x20, list);
    }
    TkMn2DrawScissorClear();
    if (D_00326030->selectionStep > 0 && D_00326030->selection != 2) {
        MenuWShop_BuyListCursor(t, 0, 0);
    }
    TkMn2DrawVertBar(D_00326180[0], D_00326180[1], D_00326180[2], D_00326180[3], t->firstRow, t->extent, (u16)t->itemCount);
    func_00225B00();
}

int func_0023B700(Task *window) { return 1; }

Task *MenuWShop_OpenSelWindow(void) {
    Task *temp_2;
    u16 count;

    temp_2 = TkMenuMainAllocWindow();
    temp_2->group = temp_2->layer = 3;
    temp_2->requiredSelections = 1;
    count = D_00694114.low;
    temp_2->selection = 0;
    temp_2->firstRow = 0;
    temp_2->targetRow = 0;
    temp_2->update = MenuWShop_BuyWindowCtrl;
    temp_2->draw = MenuWShop_BuyListDraw;
    temp_2->canClose = func_0023B700;
    temp_2->itemCount = (s16)count;
    temp_2->selectionStep = -1;
    temp_2->playSound = 0;
    temp_2->extent = 0xA;
    D_00694124 = temp_2;
    TkMenuMainRegistWindow(temp_2);
    TkMn2SeqStartScene((s8 *) D_00572A70);
    return temp_2;
}

void MenuTuto_CloseWindow(void)
{
    Task *t;

    if (D_00694124) {
        D_00694124->closeRequested = 1;
        t = D_00694124;
        t->layer = 2;
        D_00694124 = 0;
        t->draw = 0;
    }
    TkMn2SeqStopScene(D_00572A70);
}

void MenuTuto_RestartWindow(void) {
    if (D_00694124) {
        TkMenuRestartSelFileWindow(D_00694124);
    }
}

void MenuWShop_SellWindowCtrl(Task *a)
{
    if (D_00326030->selectionStep > 0) {
        TkMn2CtrlSelItemsWindow(a);
    }
}

void MenuItem_DrawRow(Task *t, int x, int y, int n, int b)
{
    U3Box box; /* DEBT(PADDING): preserve the unused plate slot in the shop row stack frame. */
    SysEntry *e = SYS_TBL;

    if (b == 0) {
        y -= t->transition / 128;
    }
    if (n >= 0 && n < (u16)t->itemCount) {
        e += n;
        func_00226D88(x, y, 10);
        func_00226E10(x + D_00325878[0] + 0x58, y + D_00325878[1], 0xD7);
        if (e->b3 != 0) {
            TkMn2DrawValueMR(x + 0xD3, y + 6, MsGetSaveItemNum(e->h0), 0);
            TkMn2DrawMenuItem(e->h0, x, y, 0);
        }
        TkMn2DrawKickSyncPacket2_int();
    }
}

void MenuItem_DrawRowPairs(Task *t, int b, int page, int x, int y)
{
    int i;
    int r = page * 2 - 1;
    int l = page * 2 - 2;

    y += D_00694138[1];
    for (i = 0; i < 12; i++) {
        MenuItem_DrawRow(t, x + D_00694138[0], y, l, b);
        l += 2;
        MenuItem_DrawRow(t, x + D_00694140, y, r, b);
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
        r += 2;
    }
}

void MenuWShop_SellWindowCursor(Task *t, int x, int y)
{
    int y0;

    if (t->selection & 1) {
        int x0 = x + 0xC;
        x = x0 + D_00694140;
    } else {
        int x1 = x + 0xC;
        x = x1 + D_00694138[0];
    }
    y0 = y + 1;
    y = y0 + D_00694138[1];
    func_002270F8(x, y + ((t->selection / 2 - t->firstRow) << 5), 0);
}

void MenuWShop_DrawSellWindow(Task *t)
{
    int y;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    V5_TkMn2DrawInitPacket_void();
    TkMn2GetExcelData(D_00694110, D_0069411C);
    y = D_00694138[1];
    if (t->firstRow == t->targetRow) {
        func_002274A0(y - 4, 0x144, 0, t->transition);
        MenuItem_DrawRowPairs(t, 0, t->firstRow, 0, -0x20);
    } else {
        func_002274A0(y - 4, 0x144, 1, t->transition);
        MenuItem_DrawRowPairs(t, 1, t->firstRow, 0, -0x20);
        func_002274A0(y - 4, 0x144, 2, t->transition);
        MenuItem_DrawRowPairs(t, 2, t->targetRow, 0, -(t->transition * 0x140) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    TkMn2DrawVertBar(D_00694148[0], D_00694148[1], D_00694148[2], D_00694148[3], t->firstRow, t->extent, ((u16)t->itemCount + 1) >> 1);
    if (D_00326030->selectionStep > 0 && D_00326030->selection != 2) {
        MenuWShop_SellWindowCursor(t, 0, 0);
    }
    func_00225B00();
}

int func_0023BC28(Task *window) { return 1; }

int MenuWShop_UsableByte(Task *window, int idx, int action)
{
    SysEntry *e = SYS_TBL;

    e += idx;
    return e->b3;
}
Task *MenuWShop_OpenSellWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    TkMn2RefreshList(7);
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = MenuWShop_SellWindowCtrl;
    t->draw = MenuWShop_DrawSellWindow;
    t->canClose = func_0023BC28;
    t->control.check = MenuWShop_UsableByte;
    t->layer = 3;
    t->group = 3;
    t->requiredSelections = 1;
    t->itemCount = TkMn2GetListMax();
    t->selectionStep = 0;
    t->playSound = 0;
    t->extent = 10;
    D_00694128 = t;
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(D_00572A78);
    return t;
}

void MenuTuto_CloseWindow2(void) {
    Task *t;

    if (D_00694128) {
        D_00694128->closeRequested = 1;
        t = D_00694128;
        t->layer = 2;
        D_00694128 = 0;
        t->draw = 0;
        TkMn2SeqStopScene(D_00572A78);
    }
}

void MenuTuto_RestartWindow2(void) {
    if (D_00694128) {
        TkMenuRestartWindow(D_00694128);
    }
}

void func_0023BD60(Task *window) {
}

void MenuWShop_DrawGil(Task *window)
{
    int n = MsGetGIL();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawGillPlate(D_003261D0[0], D_003261D0[1], n);
    func_00225B00();
}

int func_0023BDC8(Task *window) { return 1; }

Task * MenuWShop_OpenWindow3(void)
{
    Task *t = TkMenuMainAllocWindow();

    t->update = func_0023BD60;
    t->draw = MenuWShop_DrawGil;
    t->canClose = func_0023BDC8;
    t->layer = 0x2;
    t->group = 0x3;
    D_00694120 = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuWShopCloseWindow3(void) {
    Task *t;

    if (D_00694120) {
        D_00694120->closeRequested = 1;
        t = D_00694120;
        D_00694120 = 0;
        t->draw = 0;
    }
}

extern s32 D_00694108;
extern s32 D_0069410C;

void TkMenuCtrlWShop(Task *o)
{
    s32 *state = &o->control.step;
    int st;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = o->control.step;

again:
    switch (st) {
    case 0:
        D_00694108 = TkCdSize(0x2F, 1);
        D_0069410C = TkCdSize(0x2F, 3);
        D_00694118 = TOMenuGetAbilitymapWorkAdrs_thunk();
        D_0069411C = (ExcelTable *)((u8 *)TOMenuGetAbilitymapWorkAdrs_thunk() + ((D_00694108 + 0x3F) / 64) * 64);
        *state = 1;
    case 1:
        if (TkCdReadSync(1) != 0) {
            break;
        }
        MENU_READ_AND_SET_STATE(0x2F, 1, D_00694118, state, 2);
        break;
    case 2:
        if (TkCdReadSync(1) != 0) {
            break;
        }
        *state = 3;
        break;
    case 3:
        MENU_READ_AND_SET_STATE(0x2F, 3, D_0069411C, state, 4);
    case 4:
        if (TkCdReadSync(1) != 0) {
            break;
        }
        MenuWShop_CountSlots();
        TkMn2SetMainFrameRatioDiff(-0x10);
        MenuWShop_Start();
        *state = 5;
        st = 5;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 5:
        if (TkMn2GetMainFrameRatio() > 0) {
            break;
        }
        *state = 7;
        st = 7;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 6:
        TkMenuRestartSubCmdWindow2();
        *state = 7;
        st = 7;
        goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
    case 7:
        switch (D_00326030->selection) {
        case 0:
            if (D_00694124 == 0) {
                MenuWShop_OpenSelWindow();
            }
            MenuTuto_CloseWindow2();
            break;
        case 1:
            if (D_00694128 == 0) {
                MenuWShop_OpenSellWindow();
            }
            MenuTuto_CloseWindow();
            break;
        case 2:
            break;
        }
        if (D_00326030->selectionStep < 0) {
            *state = 0x1E;
            st = 0x1E;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (D_00326030->selectionStep != 0) {
            switch (D_00326030->selection) {
            case 0:
                *state = 8;
                break;
            case 1:
                *state = 0x13;
                break;
            case 2:
                *state = 0x1E;
                st = 0x1E;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            default:
                *state = 6;
                break;
            }
        }
        break;
    case 8:
    case 9:
        MenuTuto_RestartWindow();
        *state = 0xA;
        break;
    case 0xA:
        if (D_00694124->selectionStep < 0) {
            *state = 0xC;
            break;
        }
        if (D_00694124->selectionStep != 0) {
            ShopStock *p = TkMn2GetExcelData(D_00694110, D_0069411C);
            if (MenuShop_CanBuy(p->ids[D_00694124->selection]) != 0) {
                PLAY_SE(0x80000001);
                st = 0xB;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            } else {
                PLAY_SE(0x80000003);
                st = 0xD;
                goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
            }
        }
        break;
    case 0xB:
        *state = 0xF;
        break;
    case 0xD: {
        ShopStock *p = TkMn2GetExcelData(D_00694110, D_0069411C);
        u8 *msg;

        if (MsGetSaveItemNum(p->ids[D_00694124->selection]) >= 99) {
            msg = TkMenuMainMes(0x19);
        } else {
            msg = TkMenuMainMes(0x1A);
        }
        TkMenuOpenSubCmdWindow(msg, 0, 0);
        TOMenuGetYesNoWindow()->layer = 4;
        *state = 0xE;
        break;
    }
    case 0xE: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn != 0 && yn->selectionStep != 0) {
            MENU_CALL_AND_SET_STATE(TOMenuCloseYesNoWindow(), state, 9);
        }
        break;
    }
    case 0xF:
        MenuShop_OpenBuyWindow(D_00694124);
        *state = 0x10;
        break;
    case 0x10:
        if (D_0069412C->selectionStep < 0) {
            st = 0x12;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (D_0069412C->selectionStep != 0) {
            st = 0x11;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x11:
    case 0x12:
        TkMenuWShopCloseWindow();
        *state = 9;
        break;
    case 0x13:
    case 0x14:
        MenuTuto_RestartWindow2();
        *state = 0x15;
        break;
    case 0x15:
        if (D_00694128->selectionStep < 0) {
            *state = 0x17;
            break;
        }
        if (D_00694128->selectionStep != 0) {
            PLAY_SE(0x80000001);
            st = 0x16;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x16:
        *state = 0x1A;
        break;
    case 0xC:
    case 0x17:
        *state = 6;
        break;
    case 0x1A:
        MenuShop_OpenSellWindow(D_00694128);
        *state = 0x1B;
        break;
    case 0x1B:
        if (D_00694130->selectionStep < 0) {
            st = 0x1D;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        if (D_00694130->selectionStep != 0) {
            st = 0x1C;
            goto again; /* DEBT(GOTO): preserve ee-gcc CFG */
        }
        break;
    case 0x1C:
        TkMenuWShopCloseWindow2();
        TkMn2RefreshList(7);
        *state = 0x14;
        break;
    case 0x1D:
        TkMenuWShopCloseWindow2();
        *state = 0x14;
        break;
    case 0x1E:
        MenuTuto_CloseWindow2();
        MenuTuto_CloseWindow();
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(0x10), state, 0x1F);
        break;
    case 0x1F:
        if (TkMn2GetMainFrameRatio() < 0x80) {
            break;
        }
        *state = 0x20;
        break;
    case 0x20:
        TkMenuCloseSubCmdWindow();
        TkMenuMainSleepMenu(0xD);
        break;
    }
}

void TkMenuIShopDrawDebug(void) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    func_00225B00();
    TkMenuIShopDebugDraw();
}

void func_0023C428(void) { TkMn2GetIShopPos(); TkMn2GetWShopPos(); TkMn2GetStatusPos(); }

void func_0023C450(int a, int b) {
    D_00694110 = b;
    TkMn2SeqStartScene(D_00572B08);
}

void TkMenuIShopCloseAll(void) {
    TkMenuWShopCloseWindow3();
    TkMenuCloseSubCmdWindow();
    TkMn2SeqStopScene(D_00572B08);
    TkMn2SeqStopScene(D_00572A78);
    TkMn2SeqStopScene(D_00572A70);
}

void func_0023C4B0(void) {
}

s32 TkMenuDebugPrintTaskState(char *label, Task *t);
void TkMenuDebugPrintProcState(char *label, V5Proc *p);

void TkMenuIShopDebugDraw(void)
{
    s32 pad;
    s32 rep;
    s32 trg;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (TODebugGetPadPrintFlag() != 0) {
        TODapsSetPos(0x138, 0xB0);
        TODapsPrintf(D_00572B10);
        TODapsPrintf(D_00572B18, TkMn2GetDrawEndMax());
        TODapsPrintf(D_00572B28, TkMenuMainCountFreeWindows());
        ((void (*)(const char *, ...))TODapsPrintf)(D_00572B38, TkMenuGetFrameCount());
        TODapsPrintf(D_00572B48, D_00694110);
        TODapsPrintf(D_00572B58, Get_g_AtelShopRatio());
        TODapsPrintf(D_00572B68, pad);
        TODapsPrintf(D_00572B78, rep);
        ((void (*)(const char *, ...))TODapsPrintf)(D_00572B88, trg);
        TkMenuDebugPrintTaskState(D_00572B98, D_00326030);
        TkMenuDebugPrintTaskState(D_00572BA0, D_00694124);
        TkMenuDebugPrintTaskState(D_00572BA8, D_00694128);
        TkMenuDebugPrintTaskState(D_00572BB0, D_0069412C);
        TkMenuDebugPrintTaskState(D_00572BB8, D_00694130);
        TkMenuDebugPrintProcState(D_00572BC0, &D_00326148);
    }
}
