#ifndef FFX_Q6_H
#define FFX_Q6_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

#include "ffx/menu_work_addr.h"

extern int g_MenuKaizouState;
extern Task *g_TkMenuAskYesNoWindow;
extern Task *g_TOMenuYesNoWindow;
extern int g_TkMenuTutoActive;
extern u8 g_TkMenuSaveSyncPort;
extern u8 g_TkMenuSaveSyncStep;
extern u8 g_TkMenuDummyControlerFlag;
extern int g_TkMenuDummyControler[];
extern int g_TkMenuDummyControlerPending;
extern u8 g_TkMenuBuildDateStringA[];
extern u8 g_TkMenuScreenX2Flag;
extern int g_TkMenuMainMode;
extern int g_TkMenuDrawShadeRatio;
extern int g_TkMenuDrawShadeRatioStep;
extern struct SaTaskGroup *g_TkMenuMainSaTask;
extern int g_TkMenuMainIgnoreJoinFlag;
extern u8 g_TkMenuFrameCount;
extern int g_TkMenuPlayerListMask;
extern int g_TkMenuSummonEnableMask;
extern int g_TkMenuHelpRatioDiff2;
extern int g_TkMenuHelpRatio;
extern int g_TkMenuSummonTotalMax;
extern int g_TkMenuPlayerCount;
extern int g_TkMenuSummonListMax;
extern int g_TkMenuInPartyCount;
extern int g_TkMenuPartyBits;
extern int g_TkMenuCurrentPlayerPos;
extern int g_TkMenuCurrentSummonPos;
extern int g_TkMenuPlayerSwitchEnabled;
extern s8 g_TkMenuPlayerStep;
extern s8 g_TkMenuSummonStep;
extern int g_TkMenuMainActiveMask;
extern int g_TkMn2MainFrameRatioDiff;
extern int g_TkMn2MainFrameRatio;
extern s8 g_TOMenuFirstReadEndFlag;
extern u8 g_TkMenuBuildDateStringB[];
extern int g_TkMenuMainCmdSlide;
extern int g_TkMenuMainMaxOptions;
extern int g_TkMenuItemListMax;
extern int g_TkMenuImportantListMax;
extern int g_TkMenuImportantCounter;
extern int g_TkMenuAbilityListMax;
extern u8 g_AbmapBuildDateStr[];
extern float g_NkzAuronLimitTimeTable[];
extern float g_NkzTidusLimitTimeTable[];
extern T6_PrOps g_pppPropOpsFull[];
extern u8 g_OpBattleStreamOn;

extern Task *g_MenuKaizouWeaponWindow;
extern Task *g_MenuKaizouItemWindow;
extern Task *g_TkMenuSubCmdWindow0;
extern Task *g_TkMenuSubCmdWindow1;
extern Task *g_TkMenuSaveChoiceWindow;
extern Task *g_TkMenuSaveLoadSubWindow;
extern Task *g_TkMenuSaveMesWindow;
extern Task *g_TkMenuSaveFileWindow;

extern Task *g_TkMenuIShopSelWindow;
extern Task *g_TkMenuIShopSellListWindow;

extern Task *g_MenuWShopListWindow;
extern Task *g_MenuWShopSubWindow1;
extern Task *g_MenuWShopBuyWindow;
extern Task *g_MenuWShopSellWindow;
extern Task *g_TkMenuWShopSubWindow4;
extern Task *g_TkMenuIShopBuyWindow;
extern Task *g_TkMenuIShopSellWindow;
extern Task *g_TkMenuIShopGilWindow;



/* Line of the main menu (TkMenuMainGetOptionMenu, TkMenuMainGetOptionEnabled). */
typedef struct TkMenuMainOption {
    int menu;
    s16 enabled;
    s16 playerSelect; /* 0: opens at once, 1: choose a character first, 2: the same with TkMenuMainSetIgnoreJoinFlag(1) */
} TkMenuMainOption;

extern int g_TkMenuSaveRequiredKB;
extern u8 g_TkMenuPlayerList[];
extern u8 g_TkMenuSummonList[];
extern u8 *TkMenuHelpMessage;
extern u8 *g_TkMenuHelpMessagePtr;
extern int g_TkMenuHelpWindowAnim;
extern TkMenuMainOption g_TkMenuMainOptionTable[];
extern Task *g_TkMenuMainCmdWindow;
extern int g_TkMenuMainCmdDone;
extern u8 g_TkMenuAbmActive;
extern int g_TkMenuHelpParam;
extern u8 g_TkMenuNameEntrySeqScene0[];
extern u8 g_TkMenuNameEntrySeqScene22[];
extern u8 g_TkMenuConfigSeqScene4[];
extern u8 g_TkMenuConfigSeqScene17[];
extern MenuConfigItem **g_TkMenuConfigRowList;
extern int g_TkMenuNameEntryKeyCell;

typedef struct Pt16s { s16 x, y; } Pt16s;
extern u16 *g_MenuKaizouWeaponList;
extern Pt16s g_TkMn2WShopListOfs;
extern Pt16s g_TkMn2IShopRowRect;

extern int g_TkMenuWShopShopId;
extern int g_MenuWShopStockOwner;
extern u8 g_TkMn2WShopSeqScene0[];
extern u8 g_TkMn2WShopSeqScene19[];
extern int g_TkMenuIShopShopId;
extern u8 g_TkMn2IShopSeqScene0[];
extern int g_TkMenuTutoIndex;
extern u8 g_TkMenuSaveScanSlot;
extern u8 g_TkMenuSaveScanState;
extern int g_MenuSaveCounter;
extern int g_TkMenuSaveLatestSlot;
extern int g_TkMenuPlayerListMax;
extern int g_TkMenuDBuffFrameCount;
extern u8 g_MenuAbilitySeqScene10[];
extern u8 g_TkMn2IShopSeqScene18[];
extern u8 g_TkMn2IShopSeqScene9[];
extern u8 g_TkMenuSummonIdTable[];
extern u8 g_OpEventEffectInitMsg[];
extern u8 g_OpEventEffectFreeMsg[];
extern u8 g_OpEventEffect;

extern s16 g_TkMenuMainFade;

void AbmapRectTweenIn(AbmMenuWindow *w); /* window resize callback */

Task *TkMenuMainAllocWindow(void);
int TkMn2ArmsRefreshArms(s32 *p);
void MenuNameEntry_DrawSideNames(Task *window);
int MenuNameEntry_SideSelectionCheck(Task *window, int index, int action);
void MenuWShop_SubWindow4Draw(Task *window);
extern char g_TkMenuKaizouModelQueueName[];
extern u8 g_TkMenuKaizouSeqScene0[];
extern u8 g_TkMenuKaizouSeqScene21[];
extern u8 g_TkMenuKaizouSeqScene23[];
extern int g_TkMenuNameEntryInSide;
extern int g_TkMenuNameEntrySideCursor;
extern int g_TkMenuNameEntrySideNameStepY;
extern FlagRec g_TkMenuNameEntrySidePlate;
extern Pt16s g_TkMenuNameEntrySideNamePos;
extern s32 g_TkMenuConfigRows; /* Word count; MenuConfig_CursorPrev reads its low byte. */
extern Pt16s g_TkMn2WShopPanelPos;
extern FlagRec g_TkMn2IShopBuySellPlate;

extern u8 g_TkMenuDummyAnalogLeft[4];
extern u8 g_TkMenuDummyAnalogRight[4];
void TkMenuInitSaveChoice(Task *window);
void TkMenuDrawSaveChoice(Task *window);
void MenuSave_DrawMesBox(Task *window);

extern u8 g_TkMenuPlayerList[];
extern int g_TkMenuPartyBits;

extern GsAdPacket *g_TkMenuPacketPtr;
void *TOAdpCursorFlip(void *list, int x, int y, int flip);
void *TOAdpBlackBarXYWDefault(void *list, int x, int y, int w);
struct TkBoxParam;
GsAdPacket *MenuDraw_CurvedBox(GsAdPacket *packet, int flags, struct TkBoxParam *box);

extern u8 g_MenuItemSeqScene9[];
extern u8 g_MenuItemSeqScene19[];
extern void (*g_MenuHelpDrawFunc)(void);
extern struct V5Proc *g_TkMenuMainMenus[];
extern int g_TkMenuDrawSkipMask;
extern int g_TkMenuMainDBuffIndex;

extern int g_AbmapMoveCostLimit;
extern int g_AbmapMoveLinkCost;
extern int g_AbmapMoveTraversedBit;
extern int g_SqsSeTimePlayCounter;
extern int g_SqsIopInitArg;
extern int g_SqsMusicInfoDst;

#endif
