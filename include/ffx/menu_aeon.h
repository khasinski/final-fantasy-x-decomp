#ifndef FFX_R5_H
#define FFX_R5_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* DEBT(NAME): menu list view; the byte index selects a one-based halfword entry. */
int TkMn2IsLastAbilitySlotFree(SaveEquipment *equipment);

#ifndef SYS_TBL
#define SYS_TBL ((SysEntry *)0x1D57300)
#endif

extern SgDBuffDc *g_TOMenuDBuffDc; /* draw environment from Sg_GetDBuffDC (TOInitMenuGraph) */
extern s32 g_TOMenuDrawBuffIdx;
extern int g_TkMenuWeaponKindCount;
extern ExcelTable *g_MenuWShopWeaponTable;

/* DEBT(NAME): record with a halfword counter at 0x30 (g_TkMenuNameEntryWindow) */
typedef struct R5A { u8 pad00[0x30]; u16 h30; } R5A;
extern R5A *g_TkMenuNameEntryWindow;
extern u8 *g_TkMenuPacketBase;
extern char g_TkMenuTargetSeqPosLinmLine[];
extern char g_TkMenuTargetSeqPosRinmLine[];
extern s16 g_TkMenuTargetIconPosA[];
extern s16 g_TkMenuTargetIconPosB[];

extern Task *g_TkMenuEquipWeaponWindow;
extern Task *g_TkMenuSummonWindow;
extern Task *g_MenuWShopListWindow;
extern Task *g_TkMenuSubCmdWindow0;
extern s32 g_TkMenuSummonCmdCount;
extern int g_TkMenuEquipAbilityGear;
extern s16 g_TkMn2SummonNamePlatePos[];
extern char g_TkMenuLimitSeqScene0[];
extern char g_TkMenuLimitSeqScene14[];
extern u16 *g_MenuKaizouWeaponList;
extern int g_TkMenuIShopShopId;
extern ExcelTable *g_TkMenuIShopPriceTable;
extern int g_TkMenuNameEntryChrId;
/* 4-byte records, first byte is an in-use flag */
typedef struct Flag4 { u8 on; u8 b1; u8 b2; u8 pad3; } Flag4; /* g_TkMenuNameEntryChars: text cells, on = first byte of the character */
extern Flag4 g_TkMenuNameEntryChars[];
extern Task *TkMenuOpenSubCmdWindowMain(MenuSelectionCheck check, u8 **labels, u8 **help, s32 count, s32 width, s32 mode);
/* DEBT(TYPE): the shop sign-extends the result of this call. The definition returns int. */
long NkzGetItemSellPrice(int shop, int price);

extern Task g_TkMenuMainWindows[32];
extern char g_TkMenuDebugStateFmt[];
extern char g_TkMenuDebugLabelStateFmt[];
/* TkMenuWShopDebugDraw / TkMenuIShopDebugDraw debug overlay format strings and labels */
extern char g_TkMenuWShopDebugNewlineStr[], g_TkMenuWShopDebugMaxFmt[], g_TkMenuWShopDebugFreeFmt[], g_TkMenuWShopDebugTimerFmt[], g_TkMenuWShopDebugShopIdFmt[], g_TkMenuWShopDebugRatioFmt[], g_TkMenuWShopDebugPadFmt[];
extern char g_TkMenuWShopDebugPadRepeatFmt[], g_TkMenuWShopDebugPadTriggerFmt[], g_TkMenuWShopDebugSubLabel[], g_TkMenuWShopDebugBuyLabel[], g_TkMenuWShopDebugSellLabel[], g_TkMenuWShopDebugBuyNumLabel[], g_TkMenuWShopDebugSellNumLabel[];
extern char g_TkMenuWShopDebugShopLabel[], g_TkMenuWShopDebugCtrlLabel[];
extern char g_TkMenuIShopDebugNewlineStr[], g_TkMenuIShopDebugMaxFmt[], g_TkMenuIShopDebugFreeFmt[], g_TkMenuIShopDebugTimerFmt[], g_TkMenuIShopDebugShopIdFmt[], g_TkMenuIShopDebugRatioFmt[], g_TkMenuIShopDebugPadFmt[];
extern char g_TkMenuIShopDebugPadRepeatFmt[], g_TkMenuIShopDebugPadTriggerFmt[], g_TkMenuIShopDebugSubLabel[], g_TkMenuIShopDebugBuyLabel[], g_TkMenuIShopDebugSellLabel[], g_TkMenuIShopDebugBuyNumLabel[], g_TkMenuIShopDebugSellNumLabel[];
extern char g_TkMenuIShopDebugCtrlLabel[];
extern char g_MenuSaveIconFileName[];
extern int g_MenuWShopHasEmptyWeapon;
extern s16 g_TkMn2StatusBGDiff;
extern s16 g_TkMn2StatusBGValue;
extern s16 g_TkMenuMainFade;
int MenuShop_WeaponPrice(SaveEquipment *w);
extern int TODapsPrintf();
void TODapsSetPos(int x, int y);
s32 Get_g_AtelShopRatio(void);

/* DEBT(NAME): two floats, the second one is an angle kept in [-pi, pi] */
typedef struct R5Ang { float f0; float ang; } R5Ang;
extern R5Ang g_TOBtlActiveChrCursorAng;
extern u16 g_TkMn2StatusWeaponMesTextOfs[];
extern u16 g_TkMn2StatusWeaponMesPlateShifted[];
extern u16 g_TkMn2StatusWeaponMesPlate[];
extern u16 g_TkMn2StatusWeaponMes2PlateShifted[];
extern u16 g_TkMn2StatusWeaponMes2Plate[];
extern char g_TkMn2StatusSeqScene11[];
extern char g_TkMn2StatusSeqScene12[];
extern char g_TkMenuSummonSeqScene11[];
extern Task *g_TkMenuSummonStatusWindow;
extern s16 g_TkMenuSelListRightColPos[];
extern s16 g_TkMenuSelListRowPos[2]; /* x, y */
extern u32 g_TkMn2StatusBGColor0;
extern u32 g_TkMn2StatusBGColor1;
extern s16 g_TkMenuKaizouIconPosY;
extern u8 g_TkMenuConfigCursor;
extern MenuConfigItem **g_TkMenuConfigRowList;

/* Offsets select the current and base values in PartySlot. */
typedef struct AeonStat {
    int index;
    int helpId;
    int nameId;
    u16 currentOffset;
    u16 baseOffset;
    s32 width;
    s32 limit;
    int (*materialCost)(int aeonId, int currentValue);
} AeonStat;

extern AeonStat D_00325900[10];
extern u8 g_TkBtlEndListCount;
extern s32 g_TkBtlEndState;
extern s32 g_TkBtlEndDrawState;
extern u8 g_TkBtlEndFinished;
extern s16 g_TkMenuLimitIconPos[];
extern s16 g_TkMenuLimitPageRect[];
extern ExcelTable *g_TkMenuIShopStockTable;
extern char g_TkMenuEquipSeqRectSomojiplt[];
extern char g_TkMenuEquipSeqPosSobiplt[];
extern char g_TkMenuEquipSeqRectSomojiplt2[];
extern char g_TkMenuEquipSeqPosSoabplt[];
extern char g_TkMenuEquipSeqRectSoscrol[];
extern CmdRec *g_TkMn2DrawCursor;
extern s16 g_TkMenuEquipFrameRectA[];
extern s16 g_TkMenuEquipListPos[];
extern s16 g_TkMenuEquipFrameRectB[];
extern s16 g_TkMenuEquipAbilityPos[];
extern s16 g_TkMenuEquipScrollBarRect[];
extern void (*g_TODrawMenuFuncTable[])();

extern s32 g_TkMenuFaceSlideRatio;
extern s32 g_TkMenuFaceSlideFromPos;
extern s32 g_TkMenuFaceSlideToPos;
extern s32 g_TkMenuFacePlayerPos;
extern Task *g_TkMenuStatusMainWindow;
extern char g_TkMn2StatusSeqScene0[];
extern char g_TkMenuSummonSeqScene0[];
extern char g_TkMenuSummonSeqScene15[];
extern s32 g_BtlEndSwapping;
extern s32 g_BtlEndSpoilWeaponSide;
extern s32 g_BtlEndEquipSlot;
extern s32 g_BtlEndSpoilWeaponTop;
extern u16 *g_BtlEndSaveWeaponList;
extern void MenuSummon_CmdWindowCtrl();
extern void MenuSummon_WindowDraw();
extern int MenuSummon_CmdSelectionCheck(Task *window, int index, int action);
extern void TOMenuDrawWorldMapWindow();
extern void MenuStatus_DrawMainWindow();
extern void UpdateGearCustomizationMenuState();
extern void MenuKaizou_Draw();
extern void MenuKaizou_ResetState(Task *window);
extern void MenuWShop_StockWindowCtrl();
extern void MenuWShop_DrawBuyList();
extern void MenuIShop_BuyWindowCtrl();
extern void MenuIShop_BuyListDraw();
extern void MenuIShop_DrawGil(Task *window);
extern void TkMenuHelpWindowUpdate(Task *window);
extern void TkMenuHelpWindowDraw(Task *window);

extern int g_MenuKaizouWeaponCount;
/* Item counts are stored as words. Task initialization reads the low half. */
typedef union ShopCount {
    s32 value;
    u16 low;
} ShopCount;
extern ShopCount g_TkMenuWShopCount;
extern ShopCount g_TkMenuIShopCount;
extern Task *g_TOMenuMainWindowTask;

void TkMenuEquip_DrawCursor(void);
/* DEBT(TYPE): this caller retains the legacy implicit-int declaration view. */
#define CALL_TkMenuEquip_DrawCursor_INT ((int (*)(void))TkMenuEquip_DrawCursor)


/* Active-character cursor vertices and colors. */
extern float g_TOBtlActiveChrCursorVtxTop[4];
extern float g_TOBtlActiveChrCursorVtxLeft[4];
extern float g_TOBtlActiveChrCursorVtxRight[4];
extern float g_TOBtlActiveChrCursorVtx2Top[4];
extern float g_TOBtlActiveChrCursorVtx2Left[4];
extern float g_TOBtlActiveChrCursorVtx2Right[4];
extern const char g_TOBtlActiveChrCursorSeqDum75[];
extern const char g_TOBtlActiveChrCursorSeqDum76[];
extern const char g_TOBtlActiveChrCursorSeqDum77[];
extern const char g_TOBtlActiveChrCursorSeqDum78[];
extern int g_TOBtlActiveChrCursorColorA;
extern int g_TOBtlActiveChrCursorColorB;
extern int g_TOBtlActiveChrCursorColorC;
extern int g_TOBtlActiveChrCursorColorD;

/* Active-character cursor transforms and projected vertices. */
extern float g_TOBtlActiveChrHeadPos[4];
extern float g_TOBtlActiveChrCursorUnitMtx[4][4], g_TOBtlActiveChrCursorWorldMtx[4][4], g_TOBtlActiveChrCursorViewMtx[4][4];
extern float g_TOBtlActiveChrCursorScreenMtx[4][4], g_TOBtlScreenMtx[4][4], g_TOBtlCameraMtx[4][4];
extern int g_TOBtlActiveChrCursorScrTop[4], g_TOBtlActiveChrCursorScrLeft[4], g_TOBtlActiveChrCursorScrRight[4];
extern void MsGetChrHeadPos(int character, float *position);
extern float MsRotTransPers(void *screen, void *matrix, void *vertex, int mode);
extern void TOMkpActiveChrCursor(int x0, int y0, int x1, int y1, int x2, int y2, u32 color0, u32 color1);

#endif
