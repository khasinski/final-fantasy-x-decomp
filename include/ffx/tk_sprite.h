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
void MenuWShop_DrawSellList(Task *t);
void MenuWShop_InitCursor(Task *t);
s32 TkMn2GetListCount(void);
s32 TkMn2GetListMax(void);
void MenuIShop_DrawSellWindow(Task *t);
void MenuSummon_StatusWindowDraw(struct Task *unused);
void MenuSummon_GrowWindowDraw(Task *window);
void MenuSummon_GrowWindowCtrl(Task *window);
void MenuItem_DrawGearList(Task *window);
SaveEquipment *MenuWShop_GetRecord(int id);
void MenuKaizou_BuildItemList(int index);
void DrawGearCustomizationMenu(Task *window);
void TkMn2DrawSheetCellPlate(int x, int y, int cell);
void TkMn2DrawValueMR(int x, int y, int value, int color);
int MenuShop_SellPrice(int id);
extern char g_TkBtlEndSeqPosGilshape2[];
int BtlEnd_GetGil(void);
void MenuWeapon_BuildKindList(int player, int isArmor);
Task *TkMenuMainAllocWindow(void);
void TkMenuMainRegistWindow(Task *window);
int MenuShop_WeaponSellPrice(SaveEquipment *weapon);
void MenuStatus_DrawSummonPlate(int x, int y, int chr, int mode, s32 *slideRatio, s32 *slideFrom, s32 *slideTo, s32 *playerPos);
void TkMenuDrawRect(int x, int y, int w, int h, u32 c0, u32 c1);
extern int g_TkMenuListIsItemFlag, g_TkMenuItemCursorMode;
extern char g_MenuItemSeqScene0[];
Task *MenuItem_OpenListWindow(int listMode);
void TkMenuItemImportantRefresh(void);
extern FlagRec g_TkMn2KaizouItemPlate;
extern TkSpriteTable g_TkMenuSpriteTable;
void TkMenuDrawSp3StretchR(TkSpr *spr, int x, int y, int w);
void TkMenuDrawSp3StretchD(TkSpr *spr, int x, int y, int h);
void TkMenuDrawSp3StretchRD(TkSpr *spr, int x, int y, int w, int h);
TkSpr *TkMenuGetTableEntry(u32 id, TkSpriteTable *table);
void TkMenuDrawSp3(int x, int y, int id);
extern MenuPos g_TkMn2MainPlatePos;
extern int g_TkMn2MainPlateColor0, g_TkMn2MainPlateColor1;
extern s16 g_TkMn2MainPlateHeight;
void TOMenuDrawYesNoWindow(Task *window);
void MenuSelList_DrawRow(Task *t, int x, int y, int idx, int mode);
void MenuItem_DrawRow(Task *t, int x, int y, int index, int mode);
void MenuSubCmd_DrawItems(Task *window);
void TOMenuCtrlYesNoWindow(Task *window);
void *TOAddPktChrNameIcon(void *list, int id, int x, int y, int clut);
extern s16 g_TOHelpWinX, g_TOHelpWinY, g_TOHelpWinW, g_TOHelpPlateX, g_TOHelpPlateY, g_TOHelpPlateW, g_TOHelpTextOfsX, g_TOHelpTextOfsY; /* separate variables: TOSeqGetRect and TOSeqGetPoint fill them one by one */
extern int g_TOHelpWinColor0, g_TOHelpWinColor1, g_TOHelpPlateColor0, g_TOHelpPlateColor1;
void *TOMenuDrawChrStatusPlate(void *list, int chr, int x, int y);
void *TOMenuDrawChrSmallPlate(void *list, int chr, int x, int y);
extern char g_TkMenuNameEntrySeqRectFchplt[], g_TkMenuNameEntrySeqColFchplt[], g_TkMenuNameEntrySeqRectNmfwnd[], g_TkMenuNameEntrySeqColNmfwnd0[], g_TkMenuNameEntrySeqColNmfwnd1[], g_TkMenuNameEntrySeqRectNmnplt[], g_TkMenuNameEntrySeqColNmnplt[], g_TkMenuNameEntrySeqNumFchplt[], g_TkMenuNameEntrySeqNumName1[], g_TkMenuNameEntrySeqNumName2[], g_TkMenuNameEntrySeqColNmline[], g_TkMenuNameEntrySeqPosNface[], g_TkMenuNameEntrySeqPosFchfont[], g_TkMenuNameEntrySeqPosNmline[], g_TkMenuNameEntrySeqPosName[], g_TkMenuNameEntrySeqPosKanaa[], g_TkMenuNameEntrySeqPosKanama[], g_TkMenuNameEntrySeqPosKanaga[], g_TkMenuNameEntrySeqPosAce[], g_TkMenuNameEntrySeqRectNmline[];
extern s16 g_TkMenuNameEntryFacePos[2], g_TkMenuNameEntryKeyUsePosA[2], g_TkMenuNameEntryKeyUsePosB[2], g_TkMenuNameEntryKeyBlockPos0[2], g_TkMenuNameEntryKeyBlockPos1[2], g_TkMenuNameEntryKeyBlockPos2[2], g_TkMenuNameEntryAcePos[2];
extern s16 g_TkMenuNameEntryKeyUseCellRect[4];
extern int g_TkMenuNameEntryKeyColWidth, g_TkMenuNameEntryKeyRowHeight, g_TkMenuNameEntryKeyUseColor;
extern FlagRec g_TkMenuNameEntryKeyUsePlate;
extern char g_TkMenuSummonSeqRectSnoplt[], g_TkMenuSummonSeqColSnoplt0[], g_TkMenuSummonSeqColSnoplt1[], g_TkMenuSummonSeqRectShohiplt[], g_TkMenuSummonSeqColShohiplt0[], g_TkMenuSummonSeqColShohiplt1[], g_TkMenuSummonSeqPosShiplt[], g_TkMenuSummonSeqPosShshape[], g_TkMenuSummonSeqPosLshohi[], g_TkMenuSummonSeqPosRshohi[], g_TkMenuSummonSeqRectShabscroll[], g_TkMenuSummonSeqRectShmojiplt1[], g_TkMenuSummonSeqRectShmojiplt2[], g_TkMenuSummonSeqPosShs[], g_TkMenuSummonSeqPosSnoplt[], g_TkMenuSummonSeqPosSnomoji[], g_TkMenuSummonSeqPosSno2moji[], g_TkMenuSummonSeqPos5nameplt[], g_TkMenuSummonSeqPosNamestr[], g_TkMenuSummonSeqPosShabplt[], g_TkMenuSummonSeqNum5nameplt[];
extern s16 g_TkMn2SummonReqCellOfs[2], g_TkMn2SummonReqIconOfs[2], g_TkMn2SummonReqValueOfs[2], g_TkMn2SummonReqRemainValueOfs[2], g_TkMenuSummonGrowValuePos[2], g_TkMn2SummonCountPlatePos[2], g_TkMn2SummonCountPosA[2], g_TkMn2SummonCountPosB[2], g_TkMenuSummonListPos[2], g_TkMenuSummonListCursorPos[2];
extern s16 g_TkMenuSummonScrollBarRect[4], g_TkMenuSummonWindowFrameRectA[4], g_TkMenuSummonWindowFrameRectB[4];
extern int g_TkMenuSummonListRowOffsetY;
extern FlagRec g_TkMn2SummonBattleCountPlate, g_TkMn2SummonItemPlate;
extern char g_TkMenuKaizouSeqRectKbackplt[], g_TkMenuKaizouSeqColShohiplt0[], g_TkMenuKaizouSeqColShohiplt1[], g_TkMenuKaizouSeqPosKzonmplt[], g_TkMenuKaizouSeqRectKmojiplt1[], g_TkMenuKaizouSeqRectKmojiplt2[], g_TkMenuKaizouSeqPosKabplt[], g_TkMenuKaizouSeqPosKsobiplt[];
extern char g_TkMenuKaizouSeqRectKscrol[], g_TkMenuKaizouSeqRectKmojiplt3[], g_TkMenuKaizouSeqPosKbackplt[], g_TkMenuKaizouSeqPosKitmplt[], g_TkMenuKaizouSeqRectKmojiplt4[], g_TkMenuKaizouSeqPosKmaru[], g_TkMenuKaizouSeqPosKlshohi[], g_TkMenuKaizouSeqPosKrshohi[], g_TkMenuKaizouSeqPosKsobiplt2[];
extern s16 g_TkMenuKaizouIconPos[2], g_TkMenuKaizouFrameRectA[4], g_TkMenuKaizouFrameRectB[4], g_TkMenuKaizouAbilityPos[2], g_TkMenuKaizouScrollBarRect[4], g_TkMenuKaizouWeaponTitlePos[2]; /* pos_ = x, y; r_ = rect */
extern s16 g_TkMn2KaizouReqFrameOfs[2], g_TkMn2KaizouReqItemOfs[2], g_TkMn2KaizouReqMojiPlate4Rect[4], g_TkMn2KaizouReqIconOfs[2], g_TkMenuKaizouMojiPlate3Rect[4], g_TkMn2KaizouReqValueOfs[2], g_TkMn2KaizouReqRemainValueOfs[2];
extern s32 g_TkMn2FontShade0[], g_TkMn2FontShade1[], g_TkMn2FontShade2[], g_TkMn2FontShade3[];
extern u8 g_TkMenuItemGearMode;
extern char g_MenuItemSeqScene32[], g_MenuItemSeqScene31[];
void TkMenuDrawValueFontSRight(int value, int right, int y, int style);
extern char g_TkMn2DumpPlateXFmt[], g_TkMn2DumpPlateYFmt[], g_TkMn2DumpPlateWFmt[], g_TkMn2DumpPlateHFmt[], g_TkMn2DumpPlateC0Fmt[], g_TkMn2DumpPlateC1Fmt[]; /* "x = %d\n" .. "c1 = 0x%x\n" */
void TkMn2DrawChrStatusPlate(int x, int y, int chr);
void DrawLimitPageOverDrive(int x, int y, int chr);

/* entries of the g_TkMenuMainMenus process table (TkMenuMainRegistMenu registers, TkMenuMainActiveMenu / TkMenuMainSleepMenu /
 * TkMenuMainRemoveMenu switch state, TkMenuUpdateAll / TkMenuDrawAll run the update / draw passes) */
typedef struct V5Proc {
    /* 0x00 */ int (*update)();
    /* 0x04 */ int (*draw)();
    /* 0x08 */ void (*onRegister)(struct V5Proc *p, int mode);
    /* 0x0C */ void (*activate)(struct V5Proc *p, int arg);
    /* 0x10 */ void (*sleep)(struct V5Proc *p);
    /* 0x14 */ void (*remove)(struct V5Proc *p);
    /* 0x18 */ s8 active; /* active or alwaysUpdate set: update is called */
    /* 0x19 */ u8 visible; /* guess; visible or alwaysDraw set: draw is called */
    /* 0x1A */ u8 alwaysUpdate; /* guess */
    /* 0x1B */ u8 alwaysDraw; /* guess */
    /* 0x1C */ int state;
} V5Proc;
extern V5Proc g_TkMenuWShopProcs, g_TkMenuIShopProcs;

/* call a void(void) function through an int-returning type (caller compiled against an int prototype) */
#define V5_INT0(f) EE_PROTO(int (*)(void), f) /* DEBT(TYPE) */

/* resource tables filled by the loaders (TkMn2GetStatusPos, TkMn2GetWShopPos, TkMn2GetIShopPos, ...) */
extern char g_TkMn2WShopSeqRectWshplt[], g_TkMn2WShopSeqRectWshscrol[], g_TkMn2WShopSeqRectWgokei[], g_TkMn2WShopSeqRectWgokeiw[], g_TkMn2WShopSeqRectGomojiplt2[], g_TkMn2WShopSeqRectWmojiplt1[], g_TkMn2WShopSeqRectWmojiplt2[], g_TkMn2WShopSeqPosWshnmplt[], g_TkMn2WShopSeqPosWshnm[], g_TkMn2WShopSeqPosWsobipplt[], g_TkMn2WShopSeqPosWabplt[], g_TkMn2WShopSeqPosWshabplt[], g_TkMn2WShopSeqPosWgokeiw[], g_TkMn2WShopSeqPosWsobiplt[], g_TkMn2WShopSeqPosGomojiplt2[], g_TkMn2WShopSeqPosWgilshape1[], g_TkMn2WShopSeqPosWgilshape2[], g_TkMn2WShopSeqPosWgil1[], g_TkMn2WShopSeqPosWgil2[], g_TkMn2WShopSeqColWgokeiw[], g_TkMn2WShopSeqColWgilshape1[], g_TkMn2WShopSeqColWgilshape2[], g_TkMn2WShopSeqColWshplt1[], g_TkMn2WShopSeqColWshplt2[], g_TkMn2WShopSeqColMssgwind0[], g_TkMn2WShopSeqColMssgwind1[];
extern s16 g_TkMn2WShopCompareWeaponOfs[2], g_TkMn2WShopCompareAbilitiesPos0[2], g_TkMn2WShopCompareAbilitiesPos1[2], g_TkMn2WShopGokeiwPos[2], g_TkMn2WShopBuySellWeaponOfs[2], g_TkMn2WShopBuySellGilPlatePos[2], g_TkMn2WShopBuySellGilShapeOfs1[2], g_TkMn2WShopBuySellGilShapeOfs2[2], g_TkMn2WShopBuySellPriceOfs[2], g_TkMn2WShopBuySellRemainGilOfs[2];
extern s16 g_TkMn2WShopComparePlateRect[4], g_TkMn2WShopScrollBarRect[4], g_TkMn2WShopBuySellItemPlateRect[4], g_TkMn2WShopBuySellGilPlateRect[4], g_TkMn2WShopCompareIcon0Pos[4], g_TkMn2WShopCompareIcon1Pos[4];
extern int g_TkMn2WShopGokeiwColor, g_TkMn2WShopGilShapeColor1, g_TkMn2WShopGilShapeColor2, g_TkMn2WShopPlateColor0, g_TkMn2WShopPlateColor1;
extern FlagRec g_TkMn2WShopComparePlate, g_TkMn2WShopBuySellPlate, g_TkMn2WShopBuySellItemPlate;
extern char g_TkMn2IShopSeqRectAshchoplt[], g_TkMn2IShopSeqRectAshmojiplt1[], g_TkMn2IShopSeqRectAshnoplt[], g_TkMn2IShopSeqRect2shohiplt[], g_TkMn2IShopSeqRectGomojiplt[], g_TkMn2IShopSeqRectAshscrol[], g_TkMn2IShopSeqRectAprplt[], g_TkMn2IShopSeqRectGokei[], g_TkMn2IShopSeqRectGokeiw[], g_TkMn2IShopSeqPosAshgil[], g_TkMn2IShopSeqPosAshnoplt[], g_TkMn2IShopSeqPosGomojiplt[], g_TkMn2IShopSeqPosAprline[], g_TkMn2IShopSeqPosAprice[], g_TkMn2IShopSeqPosAshmaru[], g_TkMn2IShopSeqPosAshno[], g_TkMn2IShopSeqPosCgilshape1[], g_TkMn2IShopSeqPosCgilshape2[], g_TkMn2IShopSeqPosCgil1[], g_TkMn2IShopSeqPosCgil2[], g_TkMn2IShopSeqPosGokeiw[], g_TkMn2IShopSeqPos2shohiplt[], g_TkMn2IShopSeqPos2shiplt[], g_TkMn2IShopSeqPos2shshape[], g_TkMn2IShopSeqPos2lshohi[], g_TkMn2IShopSeqPos2rshohi[], g_TkMn2IShopSeqColAshnoplt0[], g_TkMn2IShopSeqColAshnoplt1[], g_TkMn2IShopSeqColAprplt0[], g_TkMn2IShopSeqColAprplt1[], g_TkMn2IShopSeqCol2shohiplt0[], g_TkMn2IShopSeqCol2shohiplt1[], g_TkMn2IShopSeqColGokeiw[], g_TkMn2IShopSeqColCgilshape1[], g_TkMn2IShopSeqColCgilshape2[], g_TkMn2IShopSeqPosItmlplt[], g_TkMn2IShopSeqPosItmrplt[], g_TkMn2IShopSeqRectIscroll[], g_TkMn2IShopSeqColMssgwind0[], g_TkMn2IShopSeqColMssgwind1[], g_TkMn2IShopSeqPosGilstr[], g_TkMn2IShopSeqPosGilshape[];
extern s16 g_TkMn2IShopBuyListPlatePos[2], g_TkMn2IShopBuySellGilPlatePos[2], g_TkMn2IShopRowIconOfs[2], g_TkMn2IShopRowPriceOfs[2], g_TkMn2IShopBuyListRowOfs[2], g_TkMenuIShopBuyCountPos[2], g_TkMn2IShopBuySellGilShapeOfs1[2], g_TkMn2IShopBuySellGilShapeOfs2[2], g_TkMn2IShopBuySellPriceOfs[2], g_TkMn2IShopBuySellRemainGilOfs[2], g_TkMn2IShopGokeiwPos[2], g_TkMn2IShop2ShohiPltPos[2], g_TkMn2IShopBuySellItemOfs[2], g_TkMn2IShopBuySellCountIconOfs[2], g_TkMn2IShopBuySellCountOfs[2], g_TkMn2IShopBuySellMaxCountOfs[2];
extern s16 g_TkMn2IShopChoPlateRect[4], g_TkMn2IShopMojiPlate1Rect[4], g_TkMn2IShopBuyListPlateRect[4], g_TkMn2IShop2ShohiPltRect[4], g_TkMn2IShopBuySellGilPlateRect[4], g_TkMn2IShopScrollBarRect[4], g_TkMn2IShopBuySellPlateRect[4], g_TkMn2IShopGokeiwRect[4], g_TkMenuIShopSellScrollBarRect[4];
extern int g_TkMn2IShopBuyListPlateColor0, g_TkMn2IShopBuyListPlateColor1, g_TkMn2IShopRowPlateColor0, g_TkMn2IShopRowPlateColor1, g_TkMn2IShop2ShohiPltColor0, g_TkMn2IShop2ShohiPltColor1, g_TkMn2IShopGokeiwColor, g_TkMn2IShopGilShapeColor1, g_TkMn2IShopGilShapeColor2, g_TkMn2IShopBuySellPlateColor0, g_TkMn2IShopBuySellPlateColor1;
extern FlagRec g_TkMn2IShopBuyListPlate, g_TkMn2IShopRowPlate, g_TkMn2IShopBuySellGokeiwPlate, g_TkMn2IShopBuySellItemPlate;
extern char g_TkMn2StatusSeqColMenubg0[], g_TkMn2StatusSeqColMenubg1[], g_TkMn2StatusSeqRect3nameplt[], g_TkMn2StatusSeqPos6nameplt[], g_TkMn2StatusSeqRectWpnbplt[], g_TkMn2StatusSeqRectWpnlplt[], g_TkMn2StatusSeqRectWpnrplt[], g_TkMn2StatusSeqRectWpnbline[], g_TkMn2StatusSeqPosWpnlplt[], g_TkMn2StatusSeqRectLg[], g_TkMn2StatusSeqPosLg[], g_TkMn2StatusSeqColLmtg0[], g_TkMn2StatusSeqColLmtg1[], g_TkMn2StatusSeqColWpnbplt[], g_TkMn2StatusSeqColWpnlplt0[], g_TkMn2StatusSeqColWpnlplt1[], g_TkMn2StatusSeqColWpnrplt0[], g_TkMn2StatusSeqColWpnrplt1[], g_TkMn2StatusSeqColLmtgf0[], g_TkMn2StatusSeqPosLpmplt[], g_TkMn2StatusSeqPosRpmplt[], g_TkMn2StatusSeqPosPmshape[], g_TkMn2StatusSeqNumPmplt[], g_TkMn2StatusSeqRectLgplt[], g_TkMn2StatusSeqColLgplt0[], g_TkMn2StatusSeqColLgplt1[], g_TkMn2StatusSeqRect3lgplt[], g_TkMn2StatusSeqCol3lgplt0[], g_TkMn2StatusSeqCol3lgplt1[], g_TkMn2StatusSeqRectLtplt[], g_TkMn2StatusSeqColLtplt0[], g_TkMn2StatusSeqColLtplt1[], g_TkMn2StatusSeqRectLtbplt[], g_TkMn2StatusSeqColLtbplt[], g_TkMn2StatusSeqRectStsmw[], g_TkMn2StatusSeqColMssgwind0[], g_TkMn2StatusSeqColMssgwind1[], g_TkMn2StatusSeqPosExtex[], g_TkMn2StatusSeqPosExmssg[], g_TkMn2StatusSeqNumWpnplt[], g_TkMn2StatusSeqPosTypshape[], g_TkMn2StatusSeqPosLtstr[], g_TkMn2StatusSeqPosLgshape[], g_TkMn2StatusSeqPos3lgshape[], g_TkMn2StatusSeqPosWpnmoji[], g_TkMn2StatusSeqPosWpnicon[], g_TkMn2StatusSeqPosWpnnm[], g_TkMn2StatusSeqNumStaplt[], g_TkMn2StatusSeqNumFace1[], g_TkMn2StatusSeqNumFace2[], g_TkMn2StatusSeqPosFace[], g_TkMn2StatusSeqRectSmojiplt[], g_TkMn2StatusSeqPosLstaplt[], g_TkMn2StatusSeqPosRstaplt[], g_TkMn2StatusSeqPosFaceb[];
extern s16 g_TkMn2SummonCmdRowPos[2], g_TkMn2OverDriveGaugePos[2], g_TkMn2StatusLeftStatPos[2], g_TkMn2StatusRightStatPos[2], g_TkMn2StatusIconOfs[2], g_TkMn2StatusLabelOfs[2], g_TkMn2Status6NamePltPos2[2], g_TkMn2LimitPageIconPos[2], g_TkMn2LimitPageLtstrPos[2], g_TkMn2LimitPageTextPosA[2], g_TkMn2LimitPageTextPosB[2], g_TkMn2StatusWeaponNameOfs[2], g_TkMn2StatusNoArmorMesOfs[2], g_TkMn2LimitPageOverDriveNameOfs[2], g_TkMn2StatusFaceSlidePos[2], g_TkMn2StatusWindowLeftPos[2], g_TkMn2StatusWindowRightPos[2];
extern s16 g_TkMn2StatusNamePlateRect[4], g_TkMn2StatusWeaponPlateBRect[4], g_TkMn2StatusWeaponMesPlateRect[4], g_TkMn2StatusWeaponMes2PlateRect[4], g_TkMn2StatusEquipPlate2Rect[4], g_TkMn2OverDriveGaugeRect[4], g_TkMn2StatusWindowHeadRect[4];
extern int g_TkMn2OverDriveGaugeColorB, g_TkMn2OverDriveGaugeColorA, g_TkMn2StatusWeaponPlateBColor, g_TkMn2StatusWeaponPlateLColor0, g_TkMn2StatusWeaponPlateLColor1, g_TkMn2StatusWeaponMes2PlateColor0, g_TkMn2StatusWeaponMes2PlateColor1, g_TkMn2OverDriveGaugeColor, g_TkMn2StatusStatPlateStepY, g_TkMn2StatusWindowRowStep, g_TkMn2FaceSlideWidth, g_TkMn2FaceSlideHeight;
extern FlagRec g_TkMn2StatusEquipPlateShifted, g_TkMn2StatusEquipPlate2Shifted;
extern FlagRec g_TkMenuConfigRowPlate;
extern char g_TkMenuConfigSeqRectCnameplt[], g_TkMenuConfigSeqColCnameplt0[], g_TkMenuConfigSeqColCnameplt1[], g_TkMenuConfigSeqNumCnameplt[], g_TkMenuConfigSeqRectCnamepltNonHdd[], g_TkMenuConfigSeqNumCnamepltNonHdd[], g_TkMenuConfigSeqRectCchoplt[], g_TkMenuConfigSeqRectCbline[], g_TkMenuConfigSeqRectCscroll[], g_TkMenuConfigSeqPosCchoplt[], g_TkMenuConfigSeqPosCname[], g_TkMenuConfigSeqPosCbline[], g_TkMenuConfigSeqColCbline0[], g_TkMenuConfigSeqColCbline1[], g_TkMenuConfigSeqColHelpplt0[], g_TkMenuConfigSeqColHelpplt1[];
extern s16 g_TkMenuConfigRowRect[4], g_TkMenuConfigCbLineRect[4], g_TkMenuConfigScrollRect[4], g_TkMenuConfigRowPos[2], g_TkMenuConfigOptionPos[2], g_TkMenuConfigCbLinePos[2];
extern int g_TkMenuConfigRowStepY, g_TkMenuConfigCbLineColor0, g_TkMenuConfigCbLineColor1, g_TkMenuConfigPlateColorA, g_TkMenuConfigPlateColorB;
extern FlagRec g_TkMn2LimitPageGaugePlate, g_TkMn2LimitPageTypePlate, g_TkMn2LimitPageOverDriveNamePlate, g_TkMn2StatusEquipPlate, g_TkMn2StatusEquipPlate2, g_TkMn2StatusCommonPlate;

void TOMenuCloseMainWindows(int owner);

#endif
