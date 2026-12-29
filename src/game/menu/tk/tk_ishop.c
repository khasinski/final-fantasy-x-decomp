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
#include "ffx/menu_screens.h"
#include "ffx/battle_ids.h"

enum { ISHOP_FILES = 47, ISHOP_PRICE_TABLE = 1, ISHOP_STOCK_TABLE = 3 };
enum { ISHOP_BUY, ISHOP_SELL, ISHOP_EXIT, ISHOP_OPTIONS };
enum { ISHOP_ROWS = 10, ISHOP_HEIGHT = ISHOP_ROWS * TK_ROW_HEIGHT };
enum { ISHOP_GIL_LAYER = 2, ISHOP_LIST_LAYER, ISHOP_POPUP_LAYER };

/* Buy and sell have the same quantity selector. Up and down change tens, left and right units. */
enum {
    QUANTITY_OPEN, QUANTITY_START, QUANTITY_ENABLE, QUANTITY_CHOOSE,
    QUANTITY_ACCEPT, QUANTITY_DONE, QUANTITY_CANCEL, QUANTITY_CANCELLED
};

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
    TkMn2GetCommonPlate(&g_TkMn2IShopRowPlate, g_TkMn2IShopSeqRectAprplt, g_TkMn2IShopSeqColAprplt0, g_TkMn2IShopSeqColAprplt1, TK_SHAPE_ROW_LEFT, TK_SHAPE_ROW_BAR);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuySellPlate, g_TkMn2IShopSeqRectGokei, g_TkMn2IShopSeqColMssgwind0, g_TkMn2IShopSeqColMssgwind1, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuySellGokeiwPlate, g_TkMn2IShopSeqRectGokeiw, g_TkMn2IShopSeqColGokeiw, g_TkMn2IShopSeqColGokeiw, 0, 0);
    TkMn2GetCommonPlate(&g_TkMn2IShopBuySellItemPlate, g_TkMn2IShopSeqRect2shohiplt, g_TkMn2IShopSeqCol2shohiplt0, g_TkMn2IShopSeqCol2shohiplt1, TK_SHAPE_ROW_LEFT, TK_SHAPE_ROW_BAR);
}

void MenuIShop_Start(void)
{
    u8 *labels[4];
    u8 *help[4];

    MenuIShop_OpenGilWindow();
    labels[ISHOP_BUY] = TkMenuMainMes(WSHOP_TEXT_BUY);
    labels[ISHOP_SELL] = TkMenuMainMes(WSHOP_TEXT_SELL);
    labels[ISHOP_EXIT] = TkMenuMainMes(WSHOP_TEXT_EXIT);
    help[ISHOP_BUY] = TkMenuMainHelp(WSHOP_TEXT_BUY);
    help[ISHOP_SELL] = TkMenuMainHelp(WSHOP_TEXT_SELL);
    help[ISHOP_EXIT] = TkMenuMainHelp(WSHOP_TEXT_EXIT);
    TkMenuOpenSubCmdWindowRect(0, labels, help, ISHOP_OPTIONS, TK_SWITCH_NONE, g_TkMn2IShopChoPlateWidth);
    g_TkMenuIShopSelWindow = 0;
    g_TkMenuIShopSellListWindow = 0;
}

int MenuShop_Price(int id)
{
    s64 cost;
    ShopPrice *price = TkMn2GetExcelData(id & BTL_ROW_MASK, g_TkMenuIShopPriceTable);

    cost = (u32)price->gil;
    cost *= Get_g_AtelShopRatio();
    cost /= 100;
    if (cost == 0) {
        cost = 1;
    }
    return cost;
}

int MenuShop_SellPrice(int id)
{
    long sellPrice;
    ShopPrice *price = TkMn2GetExcelData(id & BTL_ROW_MASK, g_TkMenuIShopPriceTable);

    sellPrice = NkzGetItemSellPrice(g_TkMenuIShopShopId, price->gil);
    return sellPrice;
}

void MenuIShop_CountSlots(void)
{
    ShopStock *stock = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
    int count;
    int i;

#ifdef ISHOP_TRACE
    printf(g_TkMenuIShopIdFmt, g_TkMenuIShopShopId);
    printf(g_TkMenuIShopPriceFmt, stock->pricePercent);
#endif
    count = 0;
    for (i = 0; i < 16; i++) {
        if (stock->ids[i] != BTL_EMPTY_SLOT && stock->ids[i] != 0) {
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
    if (maxCount + MENU_SHOP(window)->owned > BTL_ITEM_STACK_MAX) {
        maxCount = BTL_ITEM_STACK_MAX - MENU_SHOP(window)->owned;
    }
    st = window->state;
    state = &window->state;
    for (;;) {
        switch (st) {
        case QUANTITY_OPEN:
            *state = QUANTITY_START;
            return;
        case QUANTITY_START:
            st = QUANTITY_ENABLE;
            continue;
        case QUANTITY_ENABLE:
            *state = QUANTITY_CHOOSE;
            /* fallthrough */
        case QUANTITY_CHOOSE:
            if (trig & OP_PAD_CIRCLE) {
                st = QUANTITY_ACCEPT;
                continue;
            }
            if (trig & OP_PAD_CROSS) {
                st = QUANTITY_CANCEL;
                continue;
            }
            if (held & OP_PAD_DOWN) {
                if (window->selection < 2) {
                    return;
                }
                PLAY_SE(MENU_SE_CURSOR);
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
                PLAY_SE(MENU_SE_CURSOR);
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
                PLAY_SE(MENU_SE_CURSOR);
                window->selection -= 1;
                return;
            }
            if (held & OP_PAD_RIGHT) {
                if (window->selection >= maxCount) {
                    return;
                }
                PLAY_SE(MENU_SE_CURSOR);
                window->selection += 1;
            }
            return;
        case QUANTITY_ACCEPT:
            window->selectionStep = 1;
            PLAY_SE(MENU_SE_GIL);
            MsSaveItemUse(MENU_SHOP(window)->item, window->selection);
            MsPayGIL(window->selection * MENU_SHOP(window)->price);
            st = QUANTITY_DONE;
            break;
        case QUANTITY_CANCEL:
            window->selectionStep = -1;
            PLAY_SE(MENU_SE_CANCEL);
            st = QUANTITY_CANCELLED;
            break;
        case QUANTITY_DONE:
        case QUANTITY_CANCELLED:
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

    t->layer = ISHOP_POPUP_LAYER;
    t->group = TK_GROUP_SUBMENU;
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
        case QUANTITY_OPEN:
            *state = QUANTITY_START;
            return;
        case QUANTITY_START:
            st = QUANTITY_ENABLE;
            continue;
        case QUANTITY_ENABLE:
            *state = QUANTITY_CHOOSE;
            /* fallthrough */
        case QUANTITY_CHOOSE:
            if (trig & OP_PAD_CIRCLE) {
                st = QUANTITY_ACCEPT;
                continue;
            }
            if (trig & OP_PAD_CROSS) {
                st = QUANTITY_CANCEL;
                continue;
            }
            if (held & OP_PAD_DOWN) {
                if (window->selection < 2) {
                    return;
                }
                PLAY_SE(MENU_SE_CURSOR);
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
                PLAY_SE(MENU_SE_CURSOR);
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
                PLAY_SE(MENU_SE_CURSOR);
                window->selection -= 1;
                return;
            }
            if (held & OP_PAD_RIGHT) {
                if (window->selection >= maxCount) {
                    return;
                }
                PLAY_SE(MENU_SE_CURSOR);
                window->selection += 1;
            }
            return;
        case QUANTITY_ACCEPT:
            window->selectionStep = 1;
            PLAY_SE(MENU_SE_GIL);
            MsSaveItemUse(MENU_SHOP(window)->item, -window->selection);
            MsPayGIL(window->selection * -MENU_SHOP(window)->price);
            st = QUANTITY_DONE;
            break;
        case QUANTITY_CANCEL:
            window->selectionStep = -1;
            PLAY_SE(MENU_SE_CANCEL);
            st = QUANTITY_CANCELLED;
            break;
        case QUANTITY_DONE:
        case QUANTITY_CANCELLED:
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
    t->layer = ISHOP_POPUP_LAYER;
    t->group = TK_GROUP_SUBMENU;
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

/* The stock list is already visible while the buy/sell/exit choice has focus. */
void MenuIShop_BuyWindowCtrl(Task *t)
{
    ShopStock *stock;

    if (g_TkMenuSubCmdWindow0->selectionStep > 0) {
        TkMenuCtrlSelFileWindow(t);
        stock = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
        TkMenuSetHelpMessage(TkMn2GetItemHelp(stock->ids[t->selection]));
    }
}

int MenuShop_CanBuy(int id)
{
    int price = MenuShop_Price(id);

    if (MsGetSaveItemNum(id) >= BTL_ITEM_STACK_MAX || MsGetGIL() < price) {
        return 0;
    }
    return 1;
}


void MenuShop_DrawRow(Task *t, int x, int y, int index, int mode, ShopStock *stock)
{
    u16 id;
    int price;
    FlagRec rec;

    if (mode == TK_WIPE_STATIC) {
        y -= t->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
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
    TkMn2DrawShapeXY(x + g_TkMn2IShopRowIconOfs[0] + 0x60, y + g_TkMn2IShopRowIconOfs[1], TK_SHAPE_PRICE_ICON);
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
        y += TK_ROW_HEIGHT;
    } while (i <= ISHOP_ROWS);
}

void MenuIShop_BuyListCursor(Task *t, int x, int y) {
    x += 0xC;
    y += 1;
    TkMn2DrawHandCursor(x + g_TkMn2IShopRowRect.x, y + g_TkMn2IShopRowRect.y + (t->selection - t->firstRow) * TK_ROW_HEIGHT, 0);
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
    TkMn2DrawShapeXY(px, py, TK_SHAPE_COUNT_OWNED);
    if (t->selectionStep >= 0) {
        int cnt = MsGetSaveItemNum(list->ids[t->selection]);
        TkMn2DrawValueMR(px + g_TkMenuIShopBuyCountPos[0], py + g_TkMenuIShopBuyCountPos[1], cnt, 0);
    }
    y = g_TkMn2IShopRowRect.y;
    if (t->firstRow == t->targetRow) {
        TkMn2DrawScissorWipeY(y, ISHOP_HEIGHT, TK_WIPE_STATIC, t->transition);
        MenuShop_DrawRows(t, TK_WIPE_STATIC, t->firstRow, 0, -TK_ROW_HEIGHT, list);
    } else {
        TkMn2DrawScissorWipeY(y, ISHOP_HEIGHT, TK_WIPE_OUT, t->transition);
        MenuShop_DrawRows(t, TK_WIPE_OUT, t->firstRow, 0, -TK_ROW_HEIGHT, list);
        TkMn2DrawScissorWipeY(y, ISHOP_HEIGHT, TK_WIPE_IN, t->transition);
        MenuShop_DrawRows(t, TK_WIPE_IN, t->targetRow, 0, -(t->transition * ISHOP_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT, list);
    }
    TkMn2DrawScissorClear();
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != ISHOP_EXIT) {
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
    window->layer = ISHOP_LIST_LAYER;
    window->group = TK_GROUP_SUBMENU;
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
    window->extent = ISHOP_ROWS;
    g_TkMenuIShopSelWindow = window;
    TkMenuMainRegistWindow(window);
    TkMn2SeqStartScene(g_TkMn2IShopSeqScene18);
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

    if (mode == TK_WIPE_STATIC) {
        y -= t->transition / (TK_WIPE_FULL / TK_ROW_HEIGHT);
    }
    if (index >= 0 && index < (u16)t->itemCount) {
        e += index;
        TkMn2DrawShapeByKind(x, y, TK_PLATE_ITEM);
        TkMn2DrawShapeXY(x + g_TkMenuWeaponAbilityIconOfs[0] + 0x58, y + g_TkMenuWeaponAbilityIconOfs[1], TK_SHAPE_ROW_ICON);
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
    /* Two columns of inventory, including one row above and below the visible page. */
    for (i = 0; i < ISHOP_ROWS + 2; i++) {
        MenuItem_DrawRow(t, x + g_TkMenuIShopRowPairPos[0], y, left, mode);
        left += 2;
        MenuItem_DrawRow(t, x + g_TkMenuIShopRowPairRightX, y, right, mode);
        TkMn2DrawKickSyncPacket2();
        y += TK_ROW_HEIGHT;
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
    TkMn2DrawHandCursor(x, y + (t->selection / 2 - t->firstRow) * TK_ROW_HEIGHT, 0);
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
        TkMn2DrawScissorWipeY(y - 4, ISHOP_HEIGHT + 4, TK_WIPE_STATIC, t->transition);
        MenuItem_DrawRowPairs(t, TK_WIPE_STATIC, t->firstRow, 0, -TK_ROW_HEIGHT);
    } else {
        TkMn2DrawScissorWipeY(y - 4, ISHOP_HEIGHT + 4, TK_WIPE_OUT, t->transition);
        MenuItem_DrawRowPairs(t, TK_WIPE_OUT, t->firstRow, 0, -TK_ROW_HEIGHT);
        TkMn2DrawScissorWipeY(y - 4, ISHOP_HEIGHT + 4, TK_WIPE_IN, t->transition);
        MenuItem_DrawRowPairs(t, TK_WIPE_IN, t->targetRow, 0, -(t->transition * ISHOP_HEIGHT) / TK_WIPE_FULL - TK_ROW_HEIGHT);
    }
    TkMn2DrawScissorClear();
    TkMn2DrawVertBar(g_TkMenuIShopSellScrollBarRect[0], g_TkMenuIShopSellScrollBarRect[1], g_TkMenuIShopSellScrollBarRect[2], g_TkMenuIShopSellScrollBarRect[3], t->firstRow, t->extent, ((u16)t->itemCount + 1) >> 1);
    if (g_TkMenuSubCmdWindow0->selectionStep > 0 && g_TkMenuSubCmdWindow0->selection != ISHOP_EXIT) {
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

    TkMn2RefreshList(TK_LIST_ITEM_SELL);
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = MenuIShop_SellWindowCtrl;
    t->draw = MenuIShop_DrawSellWindow;
    t->canClose = MenuIShop_SellWindowCanClose;
    t->control.check = MenuIShop_UsableByte;
    t->layer = ISHOP_LIST_LAYER;
    t->group = TK_GROUP_SUBMENU;
    t->requiredSelections = 1;
    t->itemCount = TkMn2GetListMax();
    t->selectionStep = 0;
    t->playSound = 0;
    t->extent = ISHOP_ROWS;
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
    t->layer = ISHOP_GIL_LAYER;
    t->group = TK_GROUP_SUBMENU;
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

extern s32 g_TkMenuIShopPriceTableSize;
extern s32 g_TkMenuIShopStockTableSize;

enum {
    ISHOP_INIT, ISHOP_READ_PRICES, ISHOP_WAIT_PRICES, ISHOP_READ_STOCK, ISHOP_WAIT_STOCK,
    ISHOP_FADE_IN, ISHOP_RESTART_COMMAND, ISHOP_COMMAND,
    ISHOP_OPEN_STOCK, ISHOP_RETRY_BUY, ISHOP_CHOOSE_STOCK, ISHOP_CAN_BUY,
    ISHOP_LEAVE_STOCK, ISHOP_BUY_ERROR, ISHOP_WAIT_ERROR,
    ISHOP_OPEN_PURCHASE, ISHOP_WAIT_PURCHASE, ISHOP_BOUGHT, ISHOP_CANCEL_PURCHASE,
    ISHOP_OPEN_INVENTORY, ISHOP_RETRY_SELL, ISHOP_CHOOSE_INVENTORY, ISHOP_CAN_SELL,
    ISHOP_LEAVE_INVENTORY,
    ISHOP_OPEN_SALE = 26, ISHOP_WAIT_SALE, ISHOP_SOLD, ISHOP_CANCEL_SALE,
    ISHOP_CLOSE_LISTS, ISHOP_FADE_OUT, ISHOP_FINISH
};

/* Checks whether the selected item can be bought, with sound. Returns the next state of TkMenuCtrlIShop. */
static inline int MenuIShop_BuySelected(void)
{
    ShopStock *stock = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);

    if (MenuShop_CanBuy(stock->ids[g_TkMenuIShopSelWindow->selection]) != 0) {
        PLAY_SE(MENU_SE_CURSOR);
        return ISHOP_CAN_BUY;
    }
    PLAY_SE(MENU_SE_ERROR);
    return ISHOP_BUY_ERROR;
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
    case ISHOP_INIT:
        /* Stock starts at the next 64-byte boundary after the price records. */
        g_TkMenuIShopPriceTableSize = TkCdSize(ISHOP_FILES, ISHOP_PRICE_TABLE);
        g_TkMenuIShopStockTableSize = TkCdSize(ISHOP_FILES, ISHOP_STOCK_TABLE);
        g_TkMenuIShopPriceTable = TOMenuGetAbilitymapWorkAdrs_thunk();
        g_TkMenuIShopStockTable = (ExcelTable *)((u8 *)TOMenuGetAbilitymapWorkAdrs_thunk() + ((g_TkMenuIShopPriceTableSize + 0x3F) / 64) * 64);
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopPricesAddrFmt, g_TkMenuIShopPriceTable);
        printf(g_TkMenuIShopStockAddrFmt, g_TkMenuIShopStockTable);
#endif
        *state = ISHOP_READ_PRICES;
        /* fallthrough */
    case ISHOP_READ_PRICES:
        if (TkCdReadSync(1) != 0) {
            break;
        }
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopPricesStart);
#endif
        MENU_READ_AND_SET_STATE(ISHOP_FILES, ISHOP_PRICE_TABLE, g_TkMenuIShopPriceTable, state, ISHOP_WAIT_PRICES);
        break;
    case ISHOP_WAIT_PRICES:
        if (TkCdReadSync(1) != 0) {
            break;
        }
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopPricesDone);
#endif
        *state = ISHOP_READ_STOCK;
        break;
    case ISHOP_READ_STOCK:
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopStockStart);
#endif
        MENU_READ_AND_SET_STATE(ISHOP_FILES, ISHOP_STOCK_TABLE, g_TkMenuIShopStockTable, state, ISHOP_WAIT_STOCK);
        /* fallthrough */
    case ISHOP_WAIT_STOCK:
        if (TkCdReadSync(1) != 0) {
            break;
        }
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopStockDone);
#endif
        MenuIShop_CountSlots();
        TkMn2SetMainFrameRatioDiff(-0x10);
        MenuIShop_Start();
        *state = ISHOP_FADE_IN;
        st = ISHOP_FADE_IN;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ISHOP_FADE_IN:
        if (TkMn2GetMainFrameRatio() > 0) {
            break;
        }
        *state = ISHOP_COMMAND;
        st = ISHOP_COMMAND;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ISHOP_RESTART_COMMAND:
        /* EE_PROTO in this file: the original probably had no prototype here: the code keeps $v0 free for an int result. */
        EE_PROTO(int (*)(void), TkMenuRestartSubCmdWindow2)();
        *state = ISHOP_COMMAND;
        st = ISHOP_COMMAND;
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ISHOP_COMMAND:
        switch (g_TkMenuSubCmdWindow0->selection) {
        case ISHOP_BUY:
            if (g_TkMenuIShopSelWindow == 0) {
                MenuIShop_OpenSelWindow();
            }
            MenuIShop_CloseSellWindow();
            break;
        case ISHOP_SELL:
            if (g_TkMenuIShopSellListWindow == 0) {
                MenuIShop_OpenSellWindow();
            }
            MenuIShop_CloseSelWindow();
            break;
        case ISHOP_EXIT:
            break;
        }
        if (g_TkMenuSubCmdWindow0->selectionStep < 0) {
            *state = ISHOP_CLOSE_LISTS;
            st = ISHOP_CLOSE_LISTS;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        if (g_TkMenuSubCmdWindow0->selectionStep != 0) {
            switch (g_TkMenuSubCmdWindow0->selection) {
            case ISHOP_BUY:
                *state = ISHOP_OPEN_STOCK;
                break;
            case ISHOP_SELL:
                *state = ISHOP_OPEN_INVENTORY;
                break;
            case ISHOP_EXIT:
                *state = ISHOP_CLOSE_LISTS;
                st = ISHOP_CLOSE_LISTS;
                goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
            default:
                *state = ISHOP_RESTART_COMMAND;
                break;
            }
        }
        break;
    case ISHOP_OPEN_STOCK:
    case ISHOP_RETRY_BUY:
        MenuIShop_RestartSelWindow();
        *state = ISHOP_CHOOSE_STOCK;
        break;
    case ISHOP_CHOOSE_STOCK:
        if (g_TkMenuIShopSelWindow->selectionStep < 0) {
            *state = ISHOP_LEAVE_STOCK;
            break;
        }
        if (g_TkMenuIShopSelWindow->selectionStep != 0) {
            st = MenuIShop_BuySelected();
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ISHOP_CAN_BUY:
        *state = ISHOP_OPEN_PURCHASE;
        break;
    case ISHOP_BUY_ERROR: {
        ShopStock *stock = TkMn2GetExcelData(g_TkMenuIShopShopId, g_TkMenuIShopStockTable);
        u8 *msg;

        if (MsGetSaveItemNum(stock->ids[g_TkMenuIShopSelWindow->selection]) >= BTL_ITEM_STACK_MAX) {
            msg = TkMenuMainMes(WSHOP_TEXT_NO_ROOM);
        } else {
            msg = TkMenuMainMes(WSHOP_TEXT_NO_GIL);
        }
        TkMenuOpenSubCmdWindow(msg, 0, 0);
        TOMenuGetYesNoWindow()->layer = ISHOP_POPUP_LAYER;
        *state = ISHOP_WAIT_ERROR;
        break;
    }
    case ISHOP_WAIT_ERROR: {
        Task *yn = TOMenuGetYesNoWindow();

        if (yn != 0 && yn->selectionStep != 0) {
            MENU_CALL_AND_SET_STATE(EE_PROTO(int (*)(void), TOMenuCloseYesNoWindow)(), state, ISHOP_RETRY_BUY);
        }
        break;
    }
    case ISHOP_OPEN_PURCHASE:
        MenuShop_OpenBuyWindow(g_TkMenuIShopSelWindow);
        *state = ISHOP_WAIT_PURCHASE;
        break;
    case ISHOP_WAIT_PURCHASE:
        if (g_TkMenuIShopBuyWindow->selectionStep < 0) {
            st = ISHOP_CANCEL_PURCHASE;
        } else if (g_TkMenuIShopBuyWindow->selectionStep != 0) {
            st = ISHOP_BOUGHT;
        } else {
            break;
        }
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ISHOP_BOUGHT:
    case ISHOP_CANCEL_PURCHASE:
        TkMenuIShopCloseWindow();
        *state = ISHOP_RETRY_BUY;
        break;
    case ISHOP_OPEN_INVENTORY:
    case ISHOP_RETRY_SELL:
        MenuIShop_RestartSellWindow();
        *state = ISHOP_CHOOSE_INVENTORY;
        break;
    case ISHOP_CHOOSE_INVENTORY:
        if (g_TkMenuIShopSellListWindow->selectionStep < 0) {
            *state = ISHOP_LEAVE_INVENTORY;
            break;
        }
        if (g_TkMenuIShopSellListWindow->selectionStep != 0) {
            PLAY_SE(MENU_SE_CURSOR);
            st = ISHOP_CAN_SELL;
            goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
        }
        break;
    case ISHOP_CAN_SELL:
        *state = ISHOP_OPEN_SALE;
        break;
    case ISHOP_LEAVE_STOCK:
    case ISHOP_LEAVE_INVENTORY:
        *state = ISHOP_RESTART_COMMAND;
        break;
    case ISHOP_OPEN_SALE:
        MenuShop_OpenSellWindow(g_TkMenuIShopSellListWindow);
        *state = ISHOP_WAIT_SALE;
        break;
    case ISHOP_WAIT_SALE:
        if (g_TkMenuIShopSellWindow->selectionStep < 0) {
            st = ISHOP_CANCEL_SALE;
        } else if (g_TkMenuIShopSellWindow->selectionStep != 0) {
            st = ISHOP_SOLD;
        } else {
            break;
        }
        goto again; /* goto: state machine, not a loop (docs/GOTO_EVIDENCE.md) */
    case ISHOP_SOLD:
        TkMenuIShopCloseWindow2();
        TkMn2RefreshList(TK_LIST_ITEM_SELL);
        *state = ISHOP_RETRY_SELL;
        break;
    case ISHOP_CANCEL_SALE:
        TkMenuIShopCloseWindow2();
        *state = ISHOP_RETRY_SELL;
        break;
    case ISHOP_CLOSE_LISTS:
        MenuIShop_CloseSellWindow();
        MenuIShop_CloseSelWindow();
        MENU_CALL_AND_SET_STATE(TkMn2SetMainFrameRatioDiff(0x10), state, ISHOP_FADE_OUT);
        break;
    case ISHOP_FADE_OUT:
        if (TkMn2GetMainFrameRatio() < 0x80) {
            break;
        }
        *state = ISHOP_FINISH;
        break;
    case ISHOP_FINISH:
#ifdef ISHOP_TRACE
        printf(g_TkMenuIShopTerm);
#endif
        TkMenuCloseSubCmdWindow();
        TkMenuMainSleepMenu(TK_MENU_ITEM_SHOP);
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
