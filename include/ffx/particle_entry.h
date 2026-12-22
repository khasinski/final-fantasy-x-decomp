#ifndef FFX_Q6_H
#define FFX_Q6_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

#define SYS_TBL ((SysEntry *)0x1D57300)

extern int g_MenuKaizouState;
extern Task *g_TkMenuAskYesNoWindow;
extern Task *g_TOMenuYesNoWindow;
extern int D_00323954;
extern u8 D_0069A686;
extern u8 g_TkMenuSaveSyncStep;
extern u8 g_TkMenuDummyControlerFlag;
extern int D_0069A7D8[];
extern int g_TkMenuDummyControlerPending;
extern u8 D_00572FD0[];
extern u8 g_TkMenuScreenX2Flag;
extern int D_0069A87C;
extern int g_TkMenuDrawShadeRatio;
extern int g_TkMenuDrawShadeRatioStep;
extern SysIf *D_0069A7F4;
extern int D_0069A7F0;
extern u8 g_TkMenuFrameCount;
extern int D_0069BBC0;
extern int g_TkMenuSummonEnableMask;
extern int g_TkMenuHelpRatioDiff2;
extern int g_TkMenuHelpRatio;
extern int g_TkMenuSummonTotalMax;
extern int g_TkMenuPlayerCount;
extern int D_0069BBE4;
extern int g_TkMenuInPartyCount;
extern int g_TkMenuPartyBits;
extern int g_TkMenuCurrentPlayerPos;
extern int D_0069BBE8;
extern int D_0069A7F8;
extern s8 D_0069BBBC;
extern s8 D_0069BBF4;
extern int D_0069A86C;
extern int g_TkMn2MainFrameRatioDiff;
extern int g_TkMn2MainFrameRatio;
extern s8 D_00326439;
extern u8 D_00573078[];
extern int g_TkMenuMainCmdSlide;
extern int g_TkMenuMainMaxOptions;
extern int g_TkMenuItemListMax;
extern int g_TkMenuImportantListMax;
extern int g_TkMenuImportantCounter;
extern int D_0069BE50;
extern u8 D_00573A90[];
extern float g_NkzAuronLimitTimeTable[];
extern float g_NkzTidusLimitTimeTable[];
extern u8 D_00370918[];
extern u8 g_OpBattleStreamOn;

extern Task *g_MenuKaizouWeaponWindow;
extern Task *g_MenuKaizouItemWindow;
extern Task *g_TkMenuSubCmdWindow0;
extern Task *g_TkMenuSubCmdWindow1;
extern Task *g_TkMenuSaveChoiceWindow;
extern Task *g_TkMenuSaveLoadSubWindow;
extern Task *g_TkMenuSaveMesWindow;
extern Task *D_0069A644;

extern Task *g_TkMenuWShopSelWindow;
extern Task *g_TkMenuIShopSellListWindow;

extern Task *g_MenuWShopListWindow;
extern Task *g_MenuWShopSubWindow1;
extern Task *g_MenuWShopBuyWindow;
extern Task *g_MenuWShopSellWindow;
extern Task *g_TkMenuWShopSubWindow4;
extern Task *g_TkMenuIShopBuyWindow;
extern Task *g_TkMenuIShopSellWindow;
extern Task *g_TkMenuIShopGilWindow;



/* DEBT(NAME): 8-byte table entry, members guessed */
typedef struct Q6Ent8 { int w0; s16 h4; s16 h6; } Q6Ent8;

extern int g_TkMenuSaveRequiredKB;
extern u8 g_TkMenuPlayerList[];
extern u8 D_0069BBC8[];
extern u8 *TkMenuHelpMessage;
extern u8 *g_TkMenuHelpMessagePtr;
extern int g_TkMenuHelpWindowAnim;
extern Q6Ent8 g_TkMenuMainOptionTable[];
extern Task *g_TkMenuMainCmdWindow;
extern int g_TkMenuMainCmdDone;
extern u8 D_00326438;
extern int g_TkMenuHelpParam;
extern u8 D_00572218[];
extern u8 D_00572220[];
extern u8 D_00572370[];
extern u8 D_00572378[];
extern MenuConfigItem **g_TkMenuConfigRowList;
extern int D_00693E30;

typedef struct Pt16s { s16 x, y; } Pt16s;
extern u16 *g_MenuKaizouWeaponList;
extern Pt16s g_TkMn2WShopListOfs;
extern Pt16s g_TkMn2IShopRowRect;

extern int g_TkMenuWShopShopId;
extern int g_MenuWShopStockOwner;
extern u8 D_005726A8[];
extern u8 D_005726B0[];
extern int D_00694110;
extern u8 D_00572B08[];
extern int g_TkMenuTutoIndex;
extern u8 g_TkMenuSaveScanSlot;
extern u8 g_TkMenuSaveScanState;
extern int g_MenuSaveCounter;
extern int D_0069A67C;
extern int D_0069BBA8;
extern int D_0069BBF8;
extern u8 D_00573618[];
extern u8 D_00572A70[];
extern u8 D_00572A78[];
extern u8 g_TkMenuSummonIdTable[];
extern u8 D_00574D88[];
extern u8 D_00574DA8[];
extern u8 g_OpEventEffect;

extern s16 g_TkMenuMainFade;

void AbmapRectTweenIn(AbmMenuWindow *w); /* window resize callback */

Task *TkMenuMainAllocWindow(void);
int TkMn2ArmsRefreshArms(s32 *p);
void MenuItem_DrawTargetNames(Task *a);
int MenuItem_IsUsable2(Task *window, int a1, int action);
void func_002396F8(Task *window);
extern char D_00572078[];
extern u8 D_00572068[];
extern u8 D_00572070[];
extern u8 D_00571FA0[];
extern int g_TkMenuNameEntryInSide;
extern int g_TkMenuNameEntrySideCursor;
extern int g_TkMenuNameEntryTargetNameStepY;
extern FlagRec g_TkMenuNameEntryTargetPlate;
extern Pt16s g_TkMenuNameEntryTargetNamePos;
extern s32 g_TkMenuConfigRows; /* Word count; MenuParty_CursorPrev reads its low byte. */
extern Pt16s g_TkMn2WShopPanelPos;
extern FlagRec g_TkMn2IShopBuySellPlate;

extern u8 g_TkMenuDummyAnalogLeft[4];
extern u8 g_TkMenuDummyAnalogRight[4];
void TkMenuInitSaveChoice();
void TkMenuDrawSaveChoice(Task *window);
void MenuSave_DrawMesBox();

extern u8 g_TkMenuPlayerList[];
extern int g_TkMenuPartyBits;

extern u8 *D_0069BCDC;
u8 *func_001F85A8();
u8 *func_001F91D8();
u8 *MenuDraw_CurvedBox();

extern u8 D_005733A8[];
extern u8 D_00573610[];
extern void (*g_MenuHelpDrawFunc)(void);
extern struct V5Proc *D_0069A808[];
extern int g_TkMenuDrawSkipMask;
extern int D_0069A874;

extern int D_006A3910;
extern int D_006A3914;
extern int D_006A3918;
extern int g_SqsSeTimePlayCounter;
extern int g_SqsIopInitArg;
extern int g_SqsMusicInfoDst;

#endif
