/* tu_264 0x23a450-0x23c658: medium; ~Tk (config/tu_map.tsv) */
/* Item shop screen (menu 0xD, opened in menu mode 0x20000 with the shop number). A state machine reads the price and
 * stock tables from the disc, runs the buy / sell / exit choice, the two item lists and the quantity window, and then
 * moves the items and the gil in the save data. A purchase stops at 99 of an item or when the gil runs out. The
 * layout positions and colours come from the TkMn2 sequence data. */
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
#include "ffx/op_pad.h"

#if defined(FFX_TARGET_SEP28) || defined(FFX_TARGET_EUDEMO) || defined(FFX_TARGET_EUBETA)
#define ISHOP_TRACE
extern char g_TkMenuIShopIdFmt[];
extern char g_TkMenuIShopPriceFmt[];
extern char g_TkMenuIShopPricesAddrFmt[];
extern char g_TkMenuIShopStockAddrFmt[];
extern char g_TkMenuIShopPricesStart[];
extern char g_TkMenuIShopPricesDone[];
extern char g_TkMenuIShopStockStart[];
extern char g_TkMenuIShopStockDone[];
extern char g_TkMenuIShopTerm[];
extern char g_TkMenuIShopActivateFmt[];
#endif


void TkMn2GetIShopPos(void)
{
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectAshchoplt, g_TkMn2IShopChoPlateRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectAshmojiplt1, g_TkMn2IShopMojiPlate1Rect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectAshnoplt, g_TkMn2IShopBuyListPlateRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRect2shohiplt, g_TkMn2IShop2ShohiPltRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectGomojiplt, g_TkMn2IShopBuySellGilPlateRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectAshscrol, g_TkMn2IShopScrollBarRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectAprplt, &g_TkMn2IShopRowRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectGokei, g_TkMn2IShopBuySellPlateRect);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectGokeiw, g_TkMn2IShopGokeiwRect);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosAshgil, g_TkMn2IShopGilPlatePos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosAshnoplt, g_TkMn2IShopBuyListPlatePos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosGomojiplt, g_TkMn2IShopBuySellGilPlatePos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosAprline, g_TkMn2IShopRowIconOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosAprice, g_TkMn2IShopRowPriceOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosAshmaru, g_TkMn2IShopBuyListRowOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosAshno, g_TkMenuIShopBuyCountPos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosCgilshape1, g_TkMn2IShopBuySellGilShapeOfs1);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosCgilshape2, g_TkMn2IShopBuySellGilShapeOfs2);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosCgil1, g_TkMn2IShopBuySellPriceOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosCgil2, g_TkMn2IShopBuySellRemainGilOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosGokeiw, g_TkMn2IShopGokeiwPos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPos2shohiplt, g_TkMn2IShop2ShohiPltPos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPos2shiplt, g_TkMn2IShopBuySellItemOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPos2shshape, g_TkMn2IShopBuySellCountIconOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPos2lshohi, g_TkMn2IShopBuySellCountOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPos2rshohi, g_TkMn2IShopBuySellMaxCountOfs);
    g_TkMn2IShopBuyListPlateColor0 = TkMn2SeqGetColor(g_TkMn2IShopSeqColAshnoplt0);
    g_TkMn2IShopBuyListPlateColor1 = TkMn2SeqGetColor(g_TkMn2IShopSeqColAshnoplt1);
    g_TkMn2IShopRowPlateColor0 = TkMn2SeqGetColor(g_TkMn2IShopSeqColAprplt0);
    g_TkMn2IShopRowPlateColor1 = TkMn2SeqGetColor(g_TkMn2IShopSeqColAprplt1);
    g_TkMn2IShop2ShohiPltColor0 = TkMn2SeqGetColor(g_TkMn2IShopSeqCol2shohiplt0);
    g_TkMn2IShop2ShohiPltColor1 = TkMn2SeqGetColor(g_TkMn2IShopSeqCol2shohiplt1);
    g_TkMn2IShopGokeiwColor = TkMn2SeqGetColor(g_TkMn2IShopSeqColGokeiw);
    g_TkMn2IShopGilShapeColor1 = TkMn2SeqGetColor(g_TkMn2IShopSeqColCgilshape1);
    g_TkMn2IShopGilShapeColor2 = TkMn2SeqGetColor(g_TkMn2IShopSeqColCgilshape2);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosItmlplt, g_TkMenuIShopRowPairPos);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosItmrplt, &g_TkMenuIShopRowPairRightX);
    TkMn2SeqGetRect(g_TkMn2IShopSeqRectIscroll, g_TkMenuIShopSellScrollBarRect);
    g_TkMn2IShopBuySellPlateColor0 = TkMn2SeqGetColor(g_TkMn2IShopSeqColMssgwind0);
    g_TkMn2IShopBuySellPlateColor1 = TkMn2SeqGetColor(g_TkMn2IShopSeqColMssgwind1);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosGilstr, g_TkMn2GillPlateValueOfs);
    TkMn2SeqGetPos(g_TkMn2IShopSeqPosGilshape, g_TkMn2GillPlateBaseOfs);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuyListPlate, g_TkMn2IShopSeqRectAshnoplt, g_TkMn2IShopSeqColAshnoplt0, g_TkMn2IShopSeqColAshnoplt1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2IShopRowPlate, g_TkMn2IShopSeqRectAprplt, g_TkMn2IShopSeqColAprplt0, g_TkMn2IShopSeqColAprplt1, 0xda, 0xdb);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuySellPlate, g_TkMn2IShopSeqRectGokei, g_TkMn2IShopSeqColMssgwind0, g_TkMn2IShopSeqColMssgwind1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuySellGokeiwPlate, g_TkMn2IShopSeqRectGokeiw, g_TkMn2IShopSeqColGokeiw, g_TkMn2IShopSeqColGokeiw, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuySellItemPlate, g_TkMn2IShopSeqRect2shohiplt, g_TkMn2IShopSeqCol2shohiplt0, g_TkMn2IShopSeqCol2shohiplt1, 0xda, 0xdb);
}

void MenuIShop_Start(void)
{
    u8 *labels[4];
    u8 *help[4];

    MenuIShop_OpenGilWindow();
    labels[0] = TkMenuMainMes(0x16);
    labels[1] = TkMenuMainMes(0x17);
    labels[2] = TkMenuMainMes(0x18);
    help[0] = TkMenuMainHelp(0x16);
    help[1] = TkMenuMainHelp(0x17);
    help[2] = TkMenuMainHelp(0x18);
    TkMenuOpenSubCmdWindowRect(0, labels, help, 3, 2, g_TkMn2IShopChoPlateWidth);
    g_TkMenuIShopSelWindow = 0;
    g_TkMenuIShopSellListWindow = 0;
}

int MenuShop_Price(int id)
{
    s64 r;

    ShopPrice *price = TkMn2GetExcelData(id & 0xFFF, g_TkMenuIShopPriceTable);
    r = (u32)price->gil;
    r *= Get_g_AtelShopRatio();
    r /= 100;
    if (r == 0) {
        r = 1;
    }
    return r;
}

int MenuShop_SellPrice(int id)
{
    long sellPrice;
    ShopPrice *price = TkMn2GetExcelData(id & 0xFFF, g_TkMenuIShopPriceTable);

    sellPrice = NkzGetItemSellPrice(g_TkMenuIShopShopId, price->gil);
    return sellPrice;
}

void MenuIShop_CountSlots(void)
{
    ShopStock *p = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
    int count;
    int i;

#ifdef ISHOP_TRACE
    printf(g_TkMenuIShopIdFmt, g_TkMenuIShopShopId);
    printf(g_TkMenuIShopPriceFmt, p->pricePercent);
#endif
    count = 0;
    for (i = 0; i < 16; i++) {
        if (p->ids[i] != 0xFF && p->ids[i] != 0) {
            count++;
        } else {
            break;
        }
    }
    g_TkMenuIShopCount.value = count;
}

void MenuShop_BuyWindowCtrl(Task *window)
{
    s32 *state;
    u16 held;
    u16 trig;
    int maxCount;
    int affordable;
    int st;
    int price;

    price = MENU_SHOP(window)->price;
    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    affordable = MsGetGIL() / price;
    maxCount = affordable;
    if (maxCount + MENU_SHOP(window)->owned >= 100) {
        maxCount = 99 - MENU_SHOP(window)->owned;
    }
    st = window->state;
    state = &window->state;
    for (;;) {
        switch (st) {
        case 0:
            *state = 1;
            return;
        case 1:
            st = 2;
            continue;
        case 2:
            *state = 3;
            /* fallthrough */
        case 3:
            if (trig & OP_PAD_CIRCLE) {
                st = 4;
                continue;
            }
            if (trig & OP_PAD_CROSS) {
                st = 6;
                continue;
            }
            if (held & OP_PAD_DOWN) {
                if (window->selection < 2) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection -= 10;
                if (window->selection > 0) {
                    return;
                }
                window->selection = 1;
                return;
            }
            if (held & OP_PAD_UP) {
                if (window->selection >= maxCount) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection += 10;
                if (maxCount < window->selection) {
                    window->selection = maxCount;
                }
                return;
            }
            if (held & OP_PAD_LEFT) {
                if (window->selection < 2) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection -= 1;
                return;
            }
            if (held & OP_PAD_RIGHT) {
                if (window->selection >= maxCount) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection += 1;
            }
            return;
        case 4:
            window->selectionStep = 1;
            PLAY_SE(0x8000000E);
            MsSaveItemUse(MENU_SHOP(window)->item, window->selection);
            MsPayGIL(window->selection * MENU_SHOP(window)->price);
            st = 5;
            break;
        case 6:
            window->selectionStep = -1;
            PLAY_SE(0x80000004);
            st = 7;
            break;
        case 5:
        case 7:
        default:
            return;
        }
        *state = st;
        return;
    }
}

void MenuShop_DrawBuySellPanel(Task *t) {
    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2BuySellWindow(g_TkMn2IShopBuySellPlate.rect[0], g_TkMn2IShopBuySellPlate.rect[1], MENU_SHOP(t)->item, t->selection, t->selection + MENU_SHOP(t)->owned, MENU_SHOP(t)->price, MENU_SHOP(t)->gil);
    TkMn2DrawKickSyncPacket();
}

int MenuShop_BuyWindowCanClose(Task *window) { return 1; }

Task *MenuShop_OpenBuyWindow(Task *src)
{
    Task *t = TkMenuMainAllocWindow();
    ShopStock *tbl = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);

    t->layer = 4;
    t->group = 3;
    MENU_SHOP(t)->source = src;
    t->update = MenuShop_BuyWindowCtrl;
    t->draw = MenuShop_DrawBuySellPanel;
    t->canClose = MenuShop_BuyWindowCanClose;
    MENU_SHOP(t)->item = tbl->ids[src->selection];
    MENU_SHOP(t)->price = MenuShop_Price(MENU_SHOP(t)->item);
    MENU_SHOP(t)->owned = MsGetSaveItemNum(MENU_SHOP(t)->item);
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    g_TkMenuIShopBuyWindow = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuIShopCloseWindow(void) {
    Task *t;

    if (g_TkMenuIShopBuyWindow) {
        g_TkMenuIShopBuyWindow->closeRequested = 1;
        t = g_TkMenuIShopBuyWindow;
        g_TkMenuIShopBuyWindow = 0;
        t->draw = 0;
    }
}

void MenuShop_SellWindowCtrl(Task *window)
{
    s32 *state = &window->state;
    u16 held;
    u16 trig;
    int maxCount;
    int st;

    TOMenuGetControlPad();
    held = TOMenuGetControlPadRep();
    trig = TOMenuGetControlPadTrg();
    maxCount = MENU_SHOP(window)->owned;
    st = window->state;
    for (;;) {
        switch (st) {
        case 0:
            *state = 1;
            return;
        case 1:
            st = 2;
            continue;
        case 2:
            *state = 3;
            /* fallthrough */
        case 3:
            if (trig & OP_PAD_CIRCLE) {
                st = 4;
                continue;
            }
            if (trig & OP_PAD_CROSS) {
                st = 6;
                continue;
            }
            if (held & OP_PAD_DOWN) {
                if (window->selection < 2) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection -= 10;
                if (window->selection > 0) {
                    return;
                }
                window->selection = 1;
                return;
            }
            if (held & OP_PAD_UP) {
                if (window->selection >= maxCount) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection += 10;
                if (maxCount < window->selection) {
                    window->selection = maxCount;
                }
                return;
            }
            if (held & OP_PAD_LEFT) {
                if (window->selection < 2) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection -= 1;
                return;
            }
            if (held & OP_PAD_RIGHT) {
                if (window->selection >= maxCount) {
                    return;
                }
                PLAY_SE(0x80000001);
                window->selection += 1;
            }
            return;
        case 4:
            window->selectionStep = 1;
            PLAY_SE(0x8000000E);
            MsSaveItemUse(MENU_SHOP(window)->item, -window->selection);
            MsPayGIL(window->selection * -MENU_SHOP(window)->price);
            st = 5;
            break;
        case 6:
            window->selectionStep = -1;
            PLAY_SE(0x80000004);
            st = 7;
            break;
        case 5:
        case 7:
        default:
            return;
        }
        *state = st;
        return;
    }
}

void MenuShop_DrawSellPanel(Task *t) {
    int gain;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    gain = -MENU_SHOP(t)->price;
    TkMn2BuySellWindow(g_TkMn2IShopBuySellPlate.rect[0], g_TkMn2IShopBuySellPlate.rect[1], MENU_SHOP(t)->item, t->selection, MENU_SHOP(t)->owned - t->selection, gain, MENU_SHOP(t)->gil);
    TkMn2DrawKickSyncPacket();
}

int MenuShop_SellWindowCanClose(Task *window) { return 1; }

Task *MenuShop_OpenSellWindow(Task *src)
{
    MenuListRow *e = SYS_TBL;
    Task *t;

    e = &e[src->selection];
    t = TkMenuMainAllocWindow();

    TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
    t->layer = 4;
    t->group = 3;
    MENU_SHOP(t)->source = src;
    t->update = MenuShop_SellWindowCtrl;
    t->draw = MenuShop_DrawSellPanel;
    t->canClose = MenuShop_SellWindowCanClose;
    MENU_SHOP(t)->item = e->id;
    MENU_SHOP(t)->price = MenuShop_SellPrice(e->id);
    MENU_SHOP(t)->owned = MsGetSaveItemNum(e->id);
    MENU_SHOP(t)->gil = MsGetGIL();
    t->selection = 1;
    g_TkMenuIShopSellWindow = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuIShopCloseWindow2(void) {
    Task *t;

    if (g_TkMenuIShopSellWindow) {
        g_TkMenuIShopSellWindow->closeRequested = 1;
        t = g_TkMenuIShopSellWindow;
        g_TkMenuIShopSellWindow = 0;
        t->draw = 0;
    }
}

void MenuIShop_BuyWindowCtrl(Task *t)
{
    ShopStock *p;

    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        TkMenuCtrlSelFileWindow(t);
        p = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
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


void MenuShop_DrawRow(Task *t, int x, int y, int index, int mode, ShopStock *stock)
{
    u16 id;
    int price;
    FlagRec rec;

    if (mode == 0) {
        y -= t->transition / 0x80;
    }
    if (index < 0 || index >= (u16)t->itemCount) {
        return;
    }
    id = stock->ids[index];
    price = MenuShop_Price(id);
    rec = g_TkMn2IShopRowPlate;
    rec.rect[0] = x;
    rec.rect[1] = y;
    TkMn2DrawCommonPlateL(&rec);
    TkMn2DrawShapeXY(x + g_TkMn2IShopRowIconOfs[0] + 0x60, y + g_TkMn2IShopRowIconOfs[1], 0xD4);
    TkMn2DrawValueSR(x + g_TkMn2IShopRowWidth - g_TkMn2IShopRowPriceOfs[0], y + g_TkMn2IShopRowPriceOfs[1], price, 0x25);
    TkMn2DrawMenuItem(id, x, y, MenuShop_CanBuy(id) == 0);
}

void MenuShop_DrawRows(Task *task, int mode, int firstRow, int dx, int dy, ShopStock *items)
{
    s32 x;
    s32 i;
    s32 y;

    x = dx + g_TkMn2IShopRowRect.x;
    y = dy + g_TkMn2IShopRowRect.y;
    i = -1;
    do
    {
        MenuShop_DrawRow(task, x, y, i + firstRow, mode, items);
        i += 1;
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
    } while (i < 0xB);
}

void MenuIShop_BuyListCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2IShopRowRect.x, y + g_TkMn2IShopRowRect.y + ((t->selection - t->firstRow) << 5), 0);
}


void MenuIShop_BuyListDraw(Task *t)
{
    ShopStock *list;
    int px, py;
    int y;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    list = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
    TkMn2DrawCommonWindow(&g_TkMn2IShopBuyListPlate);
    TkMn2DrawSheetCellPlateShade(g_TkMn2IShopMojiPlate1Rect[0], g_TkMn2IShopMojiPlate1Rect[1], 9);
    px = g_TkMn2IShopBuyListPlate.rect[0] + g_TkMn2IShopBuyListRowOfs[0];
    py = g_TkMn2IShopBuyListPlate.rect[1] + g_TkMn2IShopBuyListRowOfs[1];
    TkMn2DrawShapeXY(px, py, 0xFD);
    if (t->selectionStep >= 0) {
        int cnt = MsGetSaveItemNum(list->ids[t->selection]);
        TkMn2DrawValueMR(px + g_TkMenuIShopBuyCountPos[0], py + g_TkMenuIShopBuyCountPos[1], cnt, 0);
    }
    y = g_TkMn2IShopRowRect.y;
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, 0x140, 0, t->transition);
        MenuShop_DrawRows(t, 0, t->firstRow, 0, -0x20, list);
    } else {
        TkMn2DrawScissorWipeY(y, 0x140, 1, t->transition);
        MenuShop_DrawRows(t, 1, t->firstRow, 0, -0x20, list);
        TkMn2DrawScissorWipeY(y, 0x140, 2, t->transition);
        MenuShop_DrawRows(t, 2, t->targetRow, 0, -(t->transition * 0x140) / 0x1000 - 0x20, list);
    }
    TkMn2DrawScissorClear();
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != 2) {
        MenuIShop_BuyListCursor(t, 0, 0);
    }
    TkMn2DrawVertBar(g_TkMn2IShopScrollBarRect[0], g_TkMn2IShopScrollBarRect[1], g_TkMn2IShopScrollBarRect[2], g_TkMn2IShopScrollBarRect[3], t->firstRow, t->extent, (u16)t->itemCount);
    TkMn2DrawKickSyncPacket();
}

int MenuIShop_SelWindowCanClose(Task *window) { return 1; }

Task *MenuIShop_OpenSelWindow(void) {
    Task *window;
    u16 count;

    window = TkMenuMainAllocWindow();
    window->group = window->layer = 3;
    window->requiredSelections = 1;
    count = g_TkMenuIShopCount.low;
    window->selection = 0;
    window->firstRow = 0;
    window->targetRow = 0;
    window->update = MenuIShop_BuyWindowCtrl;
    window->draw = MenuIShop_BuyListDraw;
    window->canClose = MenuIShop_SelWindowCanClose;
    window->itemCount = (s16)count;
    window->selectionStep = -1;
    window->playSound = 0;
    window->extent = 0xA;
    g_TkMenuIShopSelWindow = window;
    TkMenuMainRegistWindow(window);
    TkMn2SeqStartScene((s8 *) g_TkMn2IShopSeqScene18);
    return window;
}

void MenuIShop_CloseSelWindow(void)
{
    Task *t;

    if (g_TkMenuIShopSelWindow) {
        g_TkMenuIShopSelWindow->closeRequested = 1;
        t = g_TkMenuIShopSelWindow;
        t->layer = 2;
        g_TkMenuIShopSelWindow = 0;
        t->draw = 0;
    }
    TkMn2SeqStopScene(g_TkMn2IShopSeqScene18);
}

void MenuIShop_RestartSelWindow(void) {
    if (g_TkMenuIShopSelWindow) {
        TkMenuRestartSelFileWindow(g_TkMenuIShopSelWindow);
    }
}

void MenuIShop_SellWindowCtrl(Task *window)
{
    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        TkMn2CtrlSelItemsWindow(window);
    }
}

void MenuItem_DrawRow(Task *t, int x, int y, int index, int mode)
{
    FlagRec rec; /* DEBT(PADDING): not used; MenuItem_DrawGearRow fills the same plate and does not draw it either */
    MenuListRow *e = SYS_TBL;

    if (mode == 0) {
        y -= t->transition / 128;
    }
    if (index >= 0 && index < (u16)t->itemCount) {
        e += index;
        TkMn2DrawShapeByKind(x, y, 10);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], 0xD7);
        if (e->b3 != 0) {
            TkMn2DrawValueMR(x + 0xD3, y + 6, MsGetSaveItemNum(e->id), 0);
            TkMn2DrawMenuItem(e->id, x, y, 0);
        }
        TkMn2DrawKickSyncPacket2();
    }
}

void MenuItem_DrawRowPairs(Task *t, int mode, int page, int x, int y)
{
    int i;
    int right = page * 2 - 1;
    int left = page * 2 - 2;

    y += g_TkMenuIShopRowPairPos[1];
    for (i = 0; i < 12; i++) {
        MenuItem_DrawRow(t, x + g_TkMenuIShopRowPairPos[0], y, left, mode);
        left += 2;
        MenuItem_DrawRow(t, x + g_TkMenuIShopRowPairRightX, y, right, mode);
        TkMn2DrawKickSyncPacket2();
        y += 0x20;
        right += 2;
    }
}

void MenuIShop_SellWindowCursor(Task *t, int x, int y)
{
    int y0;

    if (t->selection & 1) {
        int x0 = x + 0xC;
        x = x0 + g_TkMenuIShopRowPairRightX;
    } else {
        int x1 = x + 0xC;
        x = x1 + g_TkMenuIShopRowPairPos[0];
    }
    y0 = y + 1;
    y = y0 + g_TkMenuIShopRowPairPos[1];
    TkMn2DrawHandCursor(x, y + ((t->selection / 2 - t->firstRow) << 5), 0);
}

void MenuIShop_DrawSellWindow(Task *t)
{
    int y;

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
    y = g_TkMenuIShopRowPairPos[1];
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y - 4, 0x144, 0, t->transition);
        MenuItem_DrawRowPairs(t, 0, t->firstRow, 0, -0x20);
    } else {
        TkMn2DrawScissorWipeY(y - 4, 0x144, 1, t->transition);
        MenuItem_DrawRowPairs(t, 1, t->firstRow, 0, -0x20);
        TkMn2DrawScissorWipeY(y - 4, 0x144, 2, t->transition);
        MenuItem_DrawRowPairs(t, 2, t->targetRow, 0, -(t->transition * 0x140) / 0x1000 - 0x20);
    }
    TkMn2DrawScissorClear();
    TkMn2DrawVertBar(g_TkMenuIShopSellScrollBarRect[0], g_TkMenuIShopSellScrollBarRect[1], g_TkMenuIShopSellScrollBarRect[2], g_TkMenuIShopSellScrollBarRect[3], t->firstRow, t->extent, ((u16)t->itemCount + 1) >> 1);
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != 2) {
        MenuIShop_SellWindowCursor(t, 0, 0);
    }
    TkMn2DrawKickSyncPacket();
}

int MenuIShop_SellWindowCanClose(Task *window) { return 1; }

int MenuIShop_UsableByte(Task *window, int idx, int action)
{
    MenuListRow *e = SYS_TBL;

    e += idx;
    return e->b3;
}
Task *MenuIShop_OpenSellWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    TkMn2RefreshList(7);
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = MenuIShop_SellWindowCtrl;
    t->draw = MenuIShop_DrawSellWindow;
    t->canClose = MenuIShop_SellWindowCanClose;
    t->control.check = MenuIShop_UsableByte;
    t->layer = 3;
    t->group = 3;
    t->requiredSelections = 1;
    t->itemCount = TkMn2GetListMax();
    t->selectionStep = 0;
    t->playSound = 0;
    t->extent = 10;
    g_TkMenuIShopSellListWindow = t;
    TkMenuMainRegistWindow(t);
    TkMn2SeqStartScene(g_TkMn2IShopSeqScene9);
    return t;
}

void MenuIShop_CloseSellWindow(void) {
    Task *t;

    if (g_TkMenuIShopSellListWindow) {
        g_TkMenuIShopSellListWindow->closeRequested = 1;
        t = g_TkMenuIShopSellListWindow;
        t->layer = 2;
        g_TkMenuIShopSellListWindow = 0;
        t->draw = 0;
        TkMn2SeqStopScene(g_TkMn2IShopSeqScene9);
    }
}

void MenuIShop_RestartSellWindow(void) {
    if (g_TkMenuIShopSellListWindow) {
        TkMenuRestartWindow(g_TkMenuIShopSellListWindow);
    }
}

void MenuIShop_GilWindowCtrlNop(Task *window) {
}

void MenuIShop_DrawGil(Task *window)
{
    int gil = MsGetGIL();

    TkMenuDrawKick();
    TkMenuDrawKick();
    TkVU1SyncPath_thunk();
    TkMn2DrawInitPacket();
    TkMn2DrawGillPlate(g_TkMn2IShopGilPlatePos[0], g_TkMn2IShopGilPlatePos[1], gil);
    TkMn2DrawKickSyncPacket();
}

int MenuIShop_GilWindowCanClose(Task *window) { return 1; }

Task *MenuIShop_OpenGilWindow(void)
{
    Task *t = TkMenuMainAllocWindow();

    t->update = MenuIShop_GilWindowCtrlNop;
    t->draw = MenuIShop_DrawGil;
    t->canClose = MenuIShop_GilWindowCanClose;
    t->layer = 0x2;
    t->group = 0x3;
    g_TkMenuIShopGilWindow = t;
    TkMenuMainRegistWindow(t);
    return t;
}

void TkMenuIShopCloseGilWindow(void) {
    Task *t;

    if (g_TkMenuIShopGilWindow) {
        g_TkMenuIShopGilWindow->closeRequested = 1;
        t = g_TkMenuIShopGilWindow;
        g_TkMenuIShopGilWindow = 0;
        t->draw = 0;
    }
}

extern s32 g_TkMenuIShopStockSize;
extern s32 g_TkMenuIShopPart3Size;

/* Checks whether the selected item can be bought, with sound. Returns the next state of TkMenuCtrlIShop. */
static inline int MenuIShop_BuySelected(void)
{
    ShopStock *p = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);

    if (MenuShop_CanBuy(p->ids[g_TkMenuIShopSelWindow->selection]) != 0) {
        PLAY_SE(0x80000001);
        return 0xB;
    }
    PLAY_SE(0x80000003);
    return 0xD;
}

void TkMenuCtrlIShop(Task *task)
{
    s32 *state = &task->control.step;
    int st;

    TOMenuGetControlPad();
    TOMenuGetControlPadRep();
    TOMenuGetControlPadTrg();
    st = task->control.step;

again:
    switch (st) {
    case 0:
        g_TkMenuIShopStockSize = TkCdSize(0x2F, 1);
        g_TkMenuIShopPart3Size = TkCdSize(0x2F, 3);
        g_TkMenuIShopPriceTable = TOMenuGetAbilitymapWorkAdrs_thunk();
        g_TkMenuIShopStockTable = (ExcelTable *)((u8 *)TOMenuGetAbilitymapWorkAdrs_thunk() + ((g_TkMenuIShopStockSize + 0x3F) / 64) * 64);
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopPricesAddrFmt, g_TkMenuIShopPriceTable);
        printf(g_TkMenuIShopStockAddrFmt, g_TkMenuIShopStockTable);
#endif
        *state = 1;
    case 1:
        if (TkCdReadSync(1) != 0) {
            break;
        }
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopPricesStart);
#endif
        MENU_READ_AND_SET_STATE(0x2F, 1, g_TkMenuIShopPriceTable, state, 2);
        break;
    case 2:
        if (TkCdReadSync(1) != 0) {
            break;
        }
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopPricesDone);
#endif
        *state = 3;
        break;
    case 3:
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopStockStart);
#endif
        MENU_READ_AND_SET_STATE(0x2F, 3, g_TkMenuIShopStockTable, state, 4);
    case 4:
        if (TkCdReadSync(1) != 0) {
            break;
        }
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopStockDone);
#endif
        MenuIShop_CountSlots();
        TkMn2SetMainFrameRatioDiff(-0x10);
        MenuIShop_Start();
        *state = 5;
        st = 5;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 5:
        if (TkMn2GetMainFrameRatio() > 0) {
            break;
        }
        *state = 7;
        st = 7;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 6:
        /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
        EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
        *state = 7;
        st = 7;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 7:
        switch (g_TkMenuSubCmdWindow0->selection) {
        case 0:
            if (g_TkMenuIShopSelWindow == 0) {
                MenuIShop_OpenSelWindow();
            }
            MenuIShop_CloseSellWindow();
            break;
        case 1:
            if (g_TkMenuIShopSellListWindow == 0) {
                MenuIShop_OpenSellWindow();
            }
            MenuIShop_CloseSelWindow();
            break;
        case 2:
            break;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
            *state = 0x1E;
            st = 0x1E;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (g_TkMenuSubCmdWindow0->selectionStep != 0) {
            switch (g_TkMenuSubCmdWindow0->selection) {
            case 0:
                *state = 8;
                break;
            case 1:
                *state = 0x13;
                break;
            case 2:
                *state = 0x1E;
                st = 0x1E;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            default:
                *state = 6;
                break;
            }
        }
        break;
    case 8:
    case 9:
        MenuIShop_RestartSelWindow();
        *state = 0xA;
        break;
    case 0xA:
        if (g_TkMenuIShopSelWindow->selectionStep < 0) {
            *state = 0xC;
            break;
        }
        if (g_TkMenuIShopSelWindow->selectionStep != 0) {
            st = MenuIShop_BuySelected();
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case 0xB:
        *state = 0xF;
        break;
    case 0xD: {
        ShopStock *p = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
        u8 *msg;

        if (MsGetSaveItemNum(p->ids[g_TkMenuIShopSelWindow->selection]) >= 99) {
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
            MENU_CALL_AND_SET_STATE(EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)(), state, 9);
        }
        break;
    }
    case 0xF:
        MenuShop_OpenBuyWindow(g_TkMenuIShopSelWindow);
        *state = 0x10;
        break;
    case 0x10:
        if (g_TkMenuIShopBuyWindow->selectionStep < 0) {
            st = 0x12;
        } else if (g_TkMenuIShopBuyWindow->selectionStep != 0) {
            st = 0x11;
        } else {
            break;
        }
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x11:
    case 0x12:
        TkMenuIShopCloseWindow();
        *state = 9;
        break;
    case 0x13:
    case 0x14:
        MenuIShop_RestartSellWindow();
        *state = 0x15;
        break;
    case 0x15:
        if (g_TkMenuIShopSellListWindow->selectionStep < 0) {
            *state = 0x17;
            break;
        }
        if (g_TkMenuIShopSellListWindow->selectionStep != 0) {
            PLAY_SE(0x80000001);
            st = 0x16;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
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
        MenuShop_OpenSellWindow(g_TkMenuIShopSellListWindow);
        *state = 0x1B;
        break;
    case 0x1B:
        if (g_TkMenuIShopSellWindow->selectionStep < 0) {
            st = 0x1D;
        } else if (g_TkMenuIShopSellWindow->selectionStep != 0) {
            st = 0x1C;
        } else {
            break;
        }
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case 0x1C:
        TkMenuIShopCloseWindow2();
        TkMn2RefreshList(7);
        *state = 0x14;
        break;
    case 0x1D:
        TkMenuIShopCloseWindow2();
        *state = 0x14;
        break;
    case 0x1E:
        MenuIShop_CloseSellWindow();
        MenuIShop_CloseSelWindow();
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(0x10), state, 0x1F);
        break;
    case 0x1F:
        if (TkMn2GetMainFrameRatio() < 0x80) {
            break;
        }
        *state = 0x20;
        break;
    case 0x20:
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopTerm);
#endif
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
    TkMn2DrawKickSyncPacket();
    TkMenuIShopDebugDraw();
}

void TkMenuIShopLoadLayout(void) { TkMn2GetIShopPos(); TkMn2GetWShopPos(); TkMn2GetStatusPos(); }

void TkMenuIShopActivate(int unused, int shopId) {
#ifdef ISHOP_TRACE
    printf(g_TkMenuIShopActivateFmt, shopId);
#endif
    g_TkMenuIShopShopId = shopId;
    TkMn2SeqStartScene(g_TkMn2IShopSeqScene0);
}

void TkMenuIShopCloseAll(void) {
    TkMenuIShopCloseGilWindow();
    TkMenuCloseSubCmdWindow();
    TkMn2SeqStopScene(g_TkMn2IShopSeqScene0);
    TkMn2SeqStopScene(g_TkMn2IShopSeqScene9);
    TkMn2SeqStopScene(g_TkMn2IShopSeqScene18);
}

void TkMenuIShopRemoveNop(void) {
}


void TkMenuIShopDebugDraw(void)
{
#if !defined(FFX_TARGET_JP) && !defined(FFX_TARGET_OPM)
    s32 pad;
    s32 rep;
    s32 trg;

    pad = TOMenuGetControlPad();
    rep = TOMenuGetControlPadRep();
    trg = TOMenuGetControlPadTrg();
    if (TODebugGetPadPrintFlag() != 0) {
        TODapsSetPos(0x138, 0xB0);
        TODapsPrintf(g_TkMenuIShopDebugNewlineStr);
        TODapsPrintf(g_TkMenuIShopDebugMaxFmt, TkMn2GetDrawEndMax());
        TODapsPrintf(g_TkMenuIShopDebugFreeFmt, TkMenuMainCountFreeWindows());
        TODapsPrintf(g_TkMenuIShopDebugTimerFmt, TkMenuGetFrameCount());
        TODapsPrintf(g_TkMenuIShopDebugShopIdFmt, g_TkMenuIShopShopId);
        TODapsPrintf(g_TkMenuIShopDebugRatioFmt, Get_g_AtelShopRatio());
        TODapsPrintf(g_TkMenuIShopDebugPadFmt, pad);
        TODapsPrintf(g_TkMenuIShopDebugPadRepeatFmt, rep);
        TODapsPrintf(g_TkMenuIShopDebugPadTriggerFmt, trg);
        EE_PROTO(s32 (*)(char *, Task *), TkMenuDebugPrintTaskState)(g_TkMenuIShopDebugSubLabel, g_TkMenuSubCmdWindow0);
        EE_PROTO(s32 (*)(char *, Task *), TkMenuDebugPrintTaskState)(g_TkMenuIShopDebugBuyLabel, g_TkMenuIShopSelWindow);
        EE_PROTO(s32 (*)(char *, Task *), TkMenuDebugPrintTaskState)(g_TkMenuIShopDebugSellLabel, g_TkMenuIShopSellListWindow);
        EE_PROTO(s32 (*)(char *, Task *), TkMenuDebugPrintTaskState)(g_TkMenuIShopDebugBuyNumLabel, g_TkMenuIShopBuyWindow);
        TkMenuDebugPrintTaskState(g_TkMenuIShopDebugSellNumLabel, g_TkMenuIShopSellWindow);
        TkMenuDebugPrintProcState(g_TkMenuIShopDebugCtrlLabel, &g_TkMenuIShopProcs);
    }
#endif
}

#ifndef FFX_PARTIAL_EE
V5Proc g_TkMenuIShopProcs PAL_DATA("tk_ishop") = {
    .update = (int (*)())TkMenuCtrlIShop,
    .draw = (int (*)())TkMenuIShopDrawDebug,
    .onRegister = (void (*)(V5Proc *, int))TkMenuIShopLoadLayout,
    .activate = (void (*)(V5Proc *, int))TkMenuIShopActivate,
    .sleep = (void (*)(V5Proc *))TkMenuIShopCloseAll,
    .remove = (void (*)(V5Proc *))TkMenuIShopRemoveNop,
};
#endif

#ifndef FFX_PARTIAL_EE
/* TkMn2GetIShopPos writes four s16 fields per rectangle. The row origin and
 * g_TkMn2IShopRowWidth refer to offsets 0 and 4 of the same rectangle. */
s16 g_TkMn2IShopMojiPlate1Rect[4] PAL_DATA("ishop_text1") = { 0 };
s16 g_TkMn2IShopBuyListRowOfs[2] PAL_DATA("ishop_buy_row") = { 0 };
s16 g_TkMn2IShopScrollBarRect[4] PAL_DATA("ishop_scroll") = { 0 };
FlagRec g_TkMn2IShopBuyListPlate PAL_DATA("ishop_buy_list") = { 0 };
FlagRec g_TkMn2IShopRowPlate PAL_DATA("ishop_row") = { 0 };
s16 g_TkMn2IShopRowPriceOfs[2] PAL_DATA("ishop_row_price") = { 0 };
s16 g_TkMn2IShopBuySellItemOfs[2] PAL_DATA("ishop_buy_item_pos") = { 0 };
s16 g_TkMn2IShopBuyListPlatePos[2] PAL_DATA("ishop_list_pos") = { 0 };
s16 g_TkMn2IShopGilPlatePos[2] PAL_DATA("ishop_gil_pos") = { 0 };
s16 g_TkMn2IShopRowBounds[4] PAL_DATA("ishop_row_bounds") = { 0 };
s16 g_TkMn2IShopRowIconOfs[2] PAL_DATA("ishop_row_icon") = { 0 };
FlagRec g_TkMn2IShopBuySellPlate PAL_DATA("ishop_buy") = { 0 };
FlagRec g_TkMn2IShopBuySellGokeiwPlate PAL_DATA("ishop_buy_total") = { 0 };
FlagRec g_TkMn2IShopBuySellItemPlate PAL_DATA("ishop_buy_item") = { 0 };
s16 g_TkMn2IShopBuySellCountIconOfs[2] PAL_DATA("ishop_count_icon") = { 0 };
s16 g_TkMn2IShopBuySellGilPlatePos[2] PAL_DATA("ishop_buy_gil_pos") = { 0 };
s16 g_TkMn2IShopBuySellGilPlateRect[4] PAL_DATA("ishop_buy_gil_rect") = { 0 };
s16 g_TkMn2IShopBuySellGilShapeOfs1[2] PAL_DATA("ishop_gil_shape1") = { 0 };
s16 g_TkMn2IShopBuySellGilShapeOfs2[2] PAL_DATA("ishop_gil_shape2") = { 0 };
s16 g_TkMn2IShopBuySellCountOfs[2] PAL_DATA("ishop_count") = { 0 };
s16 g_TkMn2IShopBuySellMaxCountOfs[2] PAL_DATA("ishop_max_count") = { 0 };
s16 g_TkMn2IShopBuySellPriceOfs[2] PAL_DATA("ishop_price") = { 0 };
s16 g_TkMn2IShopBuySellRemainGilOfs[2] PAL_DATA("ishop_remain") = { 0 };
s16 g_TkMn2GillPlateValueOfs[2] PAL_DATA("ishop_gil_value") = { 0 };
s16 g_TkMn2GillPlateBaseOfs[2] PAL_DATA("ishop_gil_base") = { 0 };
s16 g_TkMn2IShopChoPlateRect[4] PAL_DATA("ishop_choice") = { 0 };
#endif
