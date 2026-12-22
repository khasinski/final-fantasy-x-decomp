#ifndef FFX_R5_H
#define FFX_R5_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* DEBT(NAME): menu list view; the byte index selects a one-based halfword entry. */
int func_002249B8(SaveEquipment *equipment);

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
extern char D_00573300[];
extern char D_00573310[];
extern s16 g_TkMenuTargetIconPosA[];
extern s16 g_TkMenuTargetIconPosB[];

extern Task *g_TkMenuEquipWeaponWindow;
extern Task *g_TkMenuSummonWindow;
extern Task *g_MenuWShopListWindow;
extern Task *g_TkMenuSubCmdWindow0;
extern s32 g_TkMenuSummonCmdCount;
extern int D_00693AC0;
extern s16 D_00693888[];
extern char D_00571E00[];
extern char D_00571E08[];
extern u16 *g_MenuKaizouWeaponList;
extern int D_00694110;
extern ExcelTable *g_TkMenuIShopPriceTable;
extern int D_00693E20;
/* 4-byte records, first byte is an in-use flag */
typedef struct Flag4 { u8 on; u8 b1; u8 b2; u8 pad3; } Flag4; /* g_TkMenuNameEntryChars: text cells, on = first byte of the character */
extern Flag4 g_TkMenuNameEntryChars[];
extern Task *TkMenuOpenSubCmdWindowMain(MenuSelectionCheck check, u8 **labels, u8 **help, s32 count, s32 width, s32 mode);
/* DEBT(TYPE): the shop sign-extends the result of this call. The definition returns int. */
long func_00266DE8(int shop, int price);

extern Task D_0069A880[32];
extern char D_005726B8[];
extern char D_005726C8[];
/* TkMenuWShopDebugDraw / TkMenuIShopDebugDraw debug overlay format strings and labels */
extern char D_005726D0[], D_005726D8[], D_005726E8[], D_005726F8[], D_00572708[], D_00572718[], D_00572728[];
extern char D_00572738[], D_00572748[], D_00572758[], D_00572760[], D_00572768[], D_00572770[], D_00572778[];
extern char D_00572780[], D_00572788[];
extern char D_00572B10[], D_00572B18[], D_00572B28[], D_00572B38[], D_00572B48[], D_00572B58[], D_00572B68[];
extern char D_00572B78[], D_00572B88[], D_00572B98[], D_00572BA0[], D_00572BA8[], D_00572BB0[], D_00572BB8[];
extern char D_00572BC0[];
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
extern u16 D_006938B8[];
extern u16 g_TkMn2StatusWeaponMesPlateShifted[];
extern u16 D_00693960[];
extern u16 g_TkMn2StatusWeaponMes2PlateShifted[];
extern u16 g_TkMn2StatusWeaponMes2Plate[];
extern char D_00571838[];
extern char D_005717D0[];
extern char D_00571B70[];
extern Task *D_00693B7C;
extern s16 g_TkMenuSelListRightColPos[];
extern s16 g_TkMenuSelListRowPos[2]; /* x, y */
extern u32 g_TkMn2StatusBGColor0;
extern u32 g_TkMn2StatusBGColor1;
extern s16 D_00693D6A;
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
extern u8 D_006930B2;
extern s16 g_TkMenuLimitIconPos[];
extern s16 g_TkMenuLimitPageRect[];
extern ExcelTable *g_TkMenuIShopStockTable;
extern char D_00571860[];
extern char D_00571870[];
extern char D_00571880[];
extern char D_00571890[];
extern char D_005718A0[];
extern CmdRec *D_0069384C;
extern s16 g_TkMenuEquipFrameRectA[];
extern s16 g_TkMenuEquipListPos[];
extern s16 g_TkMenuEquipFrameRectB[];
extern s16 g_TkMenuEquipAbilityPos[];
extern s16 g_TkMenuEquipScrollBarRect[];
extern void (*g_TODrawMenuFuncTable[])();

extern s32 D_003258C8;
extern s32 D_003258CC;
extern s32 D_003258D0;
extern s32 g_TkMenuFacePlayerPos;
extern Task *g_TkMenuStatusMainWindow;
extern char D_00571830[];
extern char D_00571CB8[];
extern char D_00571B68[];
extern s32 g_BtlEndSwapping;
extern s32 g_BtlEndSpoilWeaponSide;
extern s32 g_BtlEndEquipSlot;
extern s32 g_BtlEndSpoilWeaponTop;
extern u16 *g_BtlEndSaveWeaponList;
extern void MenuSummon_CmdWindowCtrl();
extern void MenuSummon_WindowDraw();
extern int func_0022F9E8(Task *window, int index, int action);
extern void TOMenuDrawWorldMapWindow();
extern void MenuStatus_DrawMainWindow();
extern void UpdateGearCustomizationMenuState();
extern void MenuKaizou_Draw();
extern void MenuKaizou_ResetState(Task *window);
extern void MenuWShop_StockWindowCtrl();
extern void MenuWShop_DrawBuyList();
extern void MenuWShop_BuyWindowCtrl();
extern void MenuWShop_BuyListDraw();
extern void MenuWShop_DrawGil(Task *window);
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
extern float D_00692980[4];
extern float D_00692990[4];
extern float D_006929A0[4];
extern const char D_00571178[];
extern const char D_00571180[];
extern const char D_00571188[];
extern const char D_00571190[];
extern int g_TOBtlActiveChrCursorColorA;
extern int g_TOBtlActiveChrCursorColorB;
extern int D_00692BF8;
extern int D_00692BFC;

/* Active-character cursor transforms and projected vertices. */
extern float g_TOBtlActiveChrHeadPos[4];
extern float g_TOBtlActiveChrCursorUnitMtx[4][4], D_00692A10[4][4], D_00692A50[4][4];
extern float D_00692AD0[4][4], g_TOBtlScreenMtx[4][4], g_TOBtlCameraMtx[4][4];
extern int g_TOBtlActiveChrCursorScrTop[4], g_TOBtlActiveChrCursorScrLeft[4], g_TOBtlActiveChrCursorScrRight[4];
extern void MsGetChrHeadPos(int character, float *position);
extern float MsRotTransPers(void *screen, void *matrix, void *vertex, int mode);
extern void TOMkpActiveChrCursor(int x0, int y0, int x1, int y1, int x2, int y2, u32 color0, u32 color1);

#endif
