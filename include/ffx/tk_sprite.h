#ifndef FFX_V5_H
#define FFX_V5_H

typedef struct TkSprPart {
    u8 u;
    u8 v;
    s8 dx;
    s8 dy;
    u16 tw;
    u16 th;
    u16 w;
    u16 h;
} TkSprPart;

typedef struct TkSpr {
    u32 count;
    TkSprPart parts[1];
} TkSpr;

typedef struct TkSpriteTable {
    u32 count;
    u32 offsets[1]; /* byte offsets from the start of the table */
} TkSpriteTable;


void TkMn2DrawSummonPlateCheckHP(int x, int y, int id);
int TkMenuGetCurrentPlayer(void);
int TkMenuMainGetCmdSlide(void);
int abs(int x);
void MenuWShop_DrawSellList();
void MenuWShop_InitCursor(Task *t);
s32 func_002249A8(void);
s32 TkMn2GetListMax(void);
void MenuWShop_DrawSellWindow();
void MenuSummon_StatusWindowDraw();
void MenuSummon_GrowWindowDraw();
void MenuSummon_GrowWindowCtrl();
void MenuItem_DrawGearList();
SaveEquipment *MenuWShop_GetRecord(int a);
void func_00231780(int a0);
void DrawGearCustomizationMenu();
void func_00226210(int x, int y, int k);
void TkMn2DrawValueMR(int a, int b, int c, int d);
int MenuShop_SellPrice(int a);
extern char D_005712C8[];
int BtlEnd_GetGil(void);
void MenuWeapon_BuildKindList(int a, int b);
Task *TkMenuMainAllocWindow(void);
void TkMenuMainRegistWindow(Task *o);
int MenuShop_WeaponSellPrice(SaveEquipment *w);
void func_0022A728(int a, int b, int c, int mode);
void TkMenuDrawRect(int x, int y, int w, int h, u32 c0, u32 c1);
extern int g_TkMenuListIsItemFlag, g_TkMenuItemCursorMode;
extern char D_00573608[];
Task *MenuItem_OpenListWindow(int a);
void TkMenuItemImportantRefresh(void);
extern FlagRec g_TkMn2KaizouItemPlate;
extern TkSpriteTable g_TkMenuSpriteTable;
void TkMenuDrawSp3StretchR(TkSpr *a, int b, int c, int d);
void TkMenuDrawSp3StretchD(TkSpr *a, int b, int c, int d);
void TkMenuDrawSp3StretchRD(TkSpr *a, int b, int c, int d, int e);
TkSpr *TkMenuGetTableEntry(u32 i, TkSpriteTable *tbl);
void TkMenuDrawSp3(int a, int b, int c);
extern struct S6Pt g_TkMn2MainPlatePos; /* s16 x, y (S6Pt, s6.h) */
extern int g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1;
extern s16 g_TkMn2MainPlateHeight;
void TOMenuDrawYesNoWindow();
void MenuSelList_DrawRow(Task *a, int x, int y, int n, int b);
void MenuItem_DrawRow(Task *t, int x, int y, int n, int b);
void MenuSubCmd_DrawItems();
void TOMenuCtrlYesNoWindow(Task *o);
void *TOAddPktChrNameIcon(void *list, int id, int x, int y, int z);
extern s16 g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, g_TOHelpTextOfsX, g_TOHelpTextOfsY; /* DEBT(NAME): two frame records {x, y, w, c0, c1} and an offset */
extern int g_TOHelpWinColor0, g_TOHelpWinColor1, g_TOHelpPlateColor0, g_TOHelpPlateColor1;
void *TOMenuDrawChrStatusPlate(void *list, int k, int x, int y);
void *TOMenuDrawChrSmallPlate(void *list, int k, int x, int y);
extern char D_00572080[], D_00572090[], D_005720A0[], D_005720B0[], D_005720C0[], D_005720D0[], D_005720E0[], D_005720F0[], D_00572100[], D_00572110[], D_00572120[], D_00572130[], D_00572140[], D_00572150[], D_00572160[], D_00572170[], D_00572180[], D_00572190[], D_005721A0[], D_005721A8[];
extern s16 g_TkMenuNameEntryFacePos[2], g_TkMenuNameEntryKeyUsePosA[2], g_TkMenuNameEntryKeyUsePosB[2], g_TkMenuNameEntryKeyBlockPos0[2], g_TkMenuNameEntryKeyBlockPos1[2], g_TkMenuNameEntryKeyBlockPos2[2], D_00693F10[2];
extern s16 g_TkMenuNameEntryKeyUseCellRect[4];
extern int g_TkMenuNameEntryKeyColWidth, g_TkMenuNameEntryKeyRowHeight, g_TkMenuNameEntryKeyUseColor;
extern FlagRec g_TkMenuNameEntryKeyUsePlate;
extern char D_005719D0[], D_005719E0[], D_005719F0[], D_00571A00[], D_00571A10[], D_00571A20[], D_00571A30[], D_00571A40[], D_00571A50[], D_00571A60[], D_00571A70[], D_00571A80[], D_00571A90[], D_00571AA0[], D_00571AA8[], D_00571AB8[], D_00571AC8[], D_00571AD8[], D_00571AE8[], D_00571AF8[], D_00571B08[];
extern s16 g_TkMn2SummonReqCellOfs[2], g_TkMn2SummonReqIconOfs[2], g_TkMn2SummonReqValueOfs[2], D_00325A70[2], g_TkMenuSummonGrowValuePos[2], g_TkMn2SummonCountPlatePos[2], g_TkMn2SummonCountPosA[2], g_TkMn2SummonCountPosB[2], g_TkMenuSummonListPos[2], g_TkMenuSummonListCursorPos[2];
extern s16 g_TkMenuSummonScrollBarRect[4], g_TkMenuSummonWindowFrameRectA[4], g_TkMenuSummonWindowFrameRectB[4];
extern int g_TkMenuSummonListRowOffsetY;
extern FlagRec g_TkMn2SummonBattleCountPlate, g_TkMn2SummonItemPlate;
extern char D_00571E90[], D_00571EA0[], D_00571EB0[], D_00571EC0[], D_00571ED0[], D_00571EE0[], D_00571EF0[], D_00571F00[];
extern char D_00571F10[], D_00571F20[], D_00571F30[], D_00571F40[], D_00571F50[], D_00571F60[], D_00571F70[], D_00571F80[], D_00571F90[];
extern s16 g_TkMenuKaizouIconPos[2], g_TkMenuKaizouFrameRectA[4], g_TkMenuKaizouFrameRectB[4], g_TkMenuKaizouAbilityPos[2], g_TkMenuKaizouScrollBarRect[4], g_TkMenuKaizouWeaponTitlePos[2]; /* pos_ = x, y; r_ = rect */
extern s16 g_TkMn2KaizouReqFrameOfs[2], D_00325AE8[2], D_00325AF0[4], D_00325AF8[2], D_00325B00[4], D_00325B08[2], D_00325B10[2];
extern s32 g_TkMn2FontShade0[], g_TkMn2FontShade1[], g_TkMn2FontShade2[], g_TkMn2FontShade3[];
extern u8 g_TkMenuItemGearMode;
extern char D_00573398[], D_005733A0[];
void func_00246670(int value, int x, int y, int flag);
extern char D_00571390[], D_00571398[], D_005713A0[], D_005713A8[], D_005713B0[], D_005713C0[]; /* "x = %d\n" .. "c1 = 0x%x\n" */
void func_00225F30(int x, int y, int k);
void DrawLimitPageOverDrive(int x, int y, int k);

/* entries of the D_0069A808 process table (TkMenuMainRegistMenu registers, TkMenuMainActiveMenu / TkMenuMainSleepMenu /
 * TkMenuMainRemoveMenu switch state, TkMenuCloseAll / TkMenuDrawAll run the update / draw passes) */
typedef struct V5Proc {
    /* 0x00 */ int (*update)();
    /* 0x04 */ int (*draw)();
    /* 0x08 */ void (*fn8)(struct V5Proc *p, int arg);
    /* 0x0C */ void (*activate)(struct V5Proc *p, int arg);
    /* 0x10 */ void (*sleep)(struct V5Proc *p);
    /* 0x14 */ void (*remove)(struct V5Proc *p);
    /* 0x18 */ s8 b18; /* 1 = active */
    /* 0x19 */ u8 b19;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ int w1C;
} V5Proc;
extern V5Proc g_TkMenuWShopProcs, g_TkMenuIShopProcs;

/* call a void(void) function through an int-returning type (caller compiled against an int prototype) */
#define V5_INT0(f) ((int (*)(void))(f)) /* DEBT(TYPE) */
#define V5_TkMn2SeqGetNum_int(n) (((int (*)(const void *))TkMn2SeqGetNum)(n)) /* DEBT(TYPE): defined returning s16, these callers were compiled against int */
#define V5_TkMn2DrawInitPacket_void() (((void (*)(void))TkMn2DrawInitPacket)()) /* DEBT(TYPE): funcs.h declares int, this caller uses it as void */

/* resource tables filled by the loaders (TkMn2GetStatusPos, TkMn2GetWShopPos, TkMn2GetIShopPos, ...) */
extern char D_00572420[], D_00572430[], D_00572440[], D_00572450[], D_00572460[], D_00572470[], D_00572480[], D_00572490[], D_005724A0[], D_005724B0[], D_005724C0[], D_005724D0[], D_005724E0[], D_005724F0[], D_00572500[], D_00572510[], D_00572520[], D_00572530[], D_00572540[], D_00572550[], D_00572560[], D_00572570[], D_00572580[], D_00572590[], D_005725A0[], D_005725B0[];
extern s16 g_TkMn2WShopCompareWeaponOfs[2], g_TkMn2WShopCompareAbilitiesPos0[2], g_TkMn2WShopCompareAbilitiesPos1[2], D_00694098[2], D_00326100[2], D_003260E0[2], D_003260D0[2], D_003260D8[2], D_003260F0[2], D_003260F8[2];
extern s16 D_003260B0[4], g_TkMn2WShopScrollBarRect[4], D_003260C8[4], D_003260E8[4], g_TkMn2WShopCompareIcon0Pos[4], g_TkMn2WShopCompareIcon1Pos[4];
extern int D_00694094, D_0069409C, D_006940A0, g_TkMn2WShopPlateColor0, g_TkMn2WShopPlateColor1;
extern FlagRec g_TkMn2WShopComparePlate, g_TkMn2WShopBuySellPlate, D_00326130;
extern char D_00572790[], D_005727A0[], D_005727B0[], D_005727C0[], D_005727D0[], D_005727E0[], D_005727F0[], D_00572800[], D_00572810[], D_00572820[], D_00572830[], D_00572840[], D_00572850[], D_00572860[], D_00572870[], D_00572880[], D_00572890[], D_005728A0[], D_005728B0[], D_005728C0[], D_005728D0[], D_005728E0[], D_005728F0[], D_00572900[], D_00572910[], D_00572920[], D_00572930[], D_00572940[], D_00572950[], D_00572960[], D_00572970[], D_00572980[], D_00572990[], D_005729A0[], D_005729B0[], D_005729C0[], D_005729D0[], D_005729E0[], D_005729F0[], D_00572A00[], D_00572A10[], D_00572A20[];
extern s16 D_003261C8[2], D_00326238[2], g_TkMn2IShopRowIconOfs[2], g_TkMn2IShopRowPriceOfs[2], g_TkMn2IShopBuyListRowOfs[2], g_TkMenuWShopBuyCountPos[2], D_00326248[2], D_00326250[2], D_00326268[2], D_00326270[2], D_006940D0[2], D_006940D8[2], D_003261C0[2], D_00326230[2], g_TkMn2IShopBuySellCountOfs[2], g_TkMn2IShopBuySellMaxCountOfs[2];
extern s16 D_00326288[4], D_00326170[4], D_006940A8[4], D_006940B0[4], D_00326240[4], g_TkMn2IShopScrollBarRect[4], D_006940B8[4], D_006940C0[4], g_TkMenuIShopSellScrollBarRect[4];
extern int D_006940DC, D_006940E0, D_006940E4, D_006940E8, D_006940EC, D_006940F0, D_006940F4, D_006940F8, D_006940FC, D_00694100, D_00694104;
extern FlagRec g_TkMn2IShopBuyListPlate, g_TkMn2IShopRowPlate, D_00326200, D_00326218;
extern char D_00571470[], D_00571480[], D_00571490[], D_005714A0[], D_005714B0[], D_005714C0[], D_005714D0[], D_005714E0[], D_005714F0[], D_00571500[], D_00571508[], D_00571510[], D_00571520[], D_00571530[], D_00571540[], D_00571550[], D_00571560[], D_00571570[], D_00571580[], D_00571590[], D_005715A0[], D_005715B0[], D_005715C0[], D_005715D0[], D_005715E0[], D_005715F0[], D_00571600[], D_00571610[], D_00571620[], D_00571630[], D_00571640[], D_00571650[], D_00571660[], D_00571670[], D_00571680[], D_00571690[], D_005716A0[], D_005716B0[], D_005716C0[], D_005716D0[], D_005716E0[], D_005716F0[], D_00571700[], D_00571710[], D_00571720[], D_00571730[], D_00571740[], D_00571750[], D_00571760[], D_00571770[], D_00571780[], D_00571790[], D_005717A0[], D_005717B0[], D_005717C0[];
extern s16 g_TkMn2SummonCmdRowPos[2], D_00693A38[2], D_006938D8[2], D_006938E0[2], g_TkMn2StatusIconOfs[2], g_TkMn2StatusLabelOfs[2], D_00693A28[2], g_TkMn2LimitPageIconPos[2], D_00693A10[2], g_TkMn2LimitPageTextPosA[2], g_TkMn2LimitPageTextPosB[2], D_006938C0[2], D_006938C8[2], D_006938D0[2], g_TkMn2StatusFaceSlidePos[2], g_TkMn2StatusWindowLeftPos[2], g_TkMn2StatusWindowRightPos[2];
extern s16 D_00693880[4], D_00693890[4], D_003258B8[4], D_003258C0[4], D_006938B0[4], g_TkMn2OverDriveGaugeRect[4], g_TkMn2StatusWindowHeadRect[4];
extern int g_TkMn2OverDriveGaugeColorB, g_TkMn2OverDriveGaugeColorA, D_00693898, D_0069389C, D_006938A0, D_006938A4, D_006938A8, g_TkMn2OverDriveGaugeColor, D_006938E4, g_TkMn2StatusWindowRowStep, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight;
extern FlagRec g_TkMn2StatusEquipPlateShifted, g_TkMn2StatusEquipPlate2Shifted;
extern FlagRec g_TkMenuConfigRowPlate;
extern char D_00572230[], D_00572240[], D_00572250[], D_00572260[], D_00572270[], D_00572288[], D_005722A0[], D_005722B0[], D_005722C0[], D_005722D0[], D_005722E0[], D_005722F0[], D_00572300[], D_00572310[], D_00572320[], D_00572330[];
extern s16 g_TkMenuConfigRowRect[4], D_00693FA0[4], D_00693FC0[4], g_TkMenuConfigRowPos[2], g_TkMenuConfigOptionPos[2], D_00693FA8[2];
extern int g_TkMenuConfigRowStepY, D_00693FB4, D_00693FB8, g_TkMenuConfigPlateColorA, g_TkMenuConfigPlateColorB;
extern FlagRec D_006938E8, D_00693918, D_00693930, D_00693948, g_TkMn2StatusEquipPlate2, g_TkMn2StatusCommonPlate;

void TOMenuCloseMainWindows(int);

#endif
