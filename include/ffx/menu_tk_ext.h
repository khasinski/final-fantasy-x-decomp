#ifndef FFX_S5_H
#define FFX_S5_H

#include "ffx/types.h"
#include "ffx/text.h"

extern s32 g_TkMenuMainCursorPlayer;
/* DEBT(TYPE): TkMenuMainOpenOption calls it without setting $a0, so the caller sees no prototype */
int TkMenuMainGetOptionMenu();
extern s32 g_TkMenuMainOptionCursor;

extern u8 g_TkMenuSaveSlotStates[99];
extern s32 g_TkMenuSaveHasValidSlot;

extern char g_MenuSaveProductSlps25088[], g_MenuSaveProductSlus20312[], g_MenuSaveProductSces50490[], g_MenuSaveProductSces50492[], g_MenuSaveProductSces50494[], g_MenuSaveProductSces50493[];
extern char g_MenuSaveProductSces50491[], g_MenuSaveProductSlpm65115[], g_MenuSaveProductTestKr[], g_MenuSaveFileSuffixFmt[], g_MenuSaveFilePath[];
extern s32 g_TkMenuSaveLoadLangSwapPending;
void TkMenuSetHelpMessage(u8 *a);
void MenuKaizou_OpenWindow(void);
u16 TOMenuGetControlPad(void);
u16 TOMenuGetControlPadRep(void);
u16 TOMenuGetControlPadTrg(void);

extern s32 g_TkMenuMainSwapRows[2];
extern s32 g_TkMenuSkipUpperLayersFlag;
extern char g_TkMenuOptionSeqScene25[], g_TkMenuOptionSeqScene26[], g_TkMenuOptionSeqScene27[], g_TkMenuOptionSeqScene28[], g_TkMenuOptionSeqScene29[], g_TkMenuOptionSeqScene1[];
void TOSeqInitScene(int a);

void MenuStatus_WindowDraw(Task *o);

Task *TOMenuGetYesNoWindow(void);
int TkMenuGetYesNoWindowHeight(Task *t);
void TOMenuCloseYesNoWindow(void);
extern char g_TkMenuWShopSellNameBuf[];
extern s16 g_TkMn2WShopPanelPosY;

extern s16 g_TkMenuListFirstUsable;
extern s32 g_TkMenuWShopBoughtSlot;
int TODVDFileReadPoll(void);
void TODVDFileStartRead(int group, int id, void *buffer);
Task *TOMenuOpenWorldMapWindow(void);
int TkMenuWorldMapWindowWord64(void);
void TkMenuWorldMapWindowSetWord68(int a);
void MenuWorldMap_CloseWindow(void);
extern char g_TOMenuWorldMapSeqScene30[];

/* 8-byte rows (4 x u16) copied by TkSetLegendAbility */
extern u16 g_TkLegendAbilitySetsChr0[][4], g_TkLegendAbilitySetsChr1[][4], g_TkLegendAbilitySetsChr2[][4], g_TkLegendAbilitySetsChr3[][4], g_TkLegendAbilitySetsChr4[][4], g_TkLegendAbilitySetsChr5[][4], g_TkLegendAbilitySetsChr6[][4], g_TkLegendAbilitySetsChr7[][4], g_TkLegendAbilitySetsChr8[][4], g_TkLegendAbilitySetsChr9[][4], g_TkLegendAbilitySetsChr10[][4], g_TkLegendAbilitySetsChr11[][4], g_TkLegendAbilitySetsChr12[][4], g_TkLegendAbilitySetsChr13[][4], g_TkLegendAbilitySetsChr14[][4], g_TkLegendAbilitySetsChr15[][4], g_TkLegendAbilitySetsChr16[][4], g_TkLegendAbilitySetsChr17[][4];
SaveEquipment *TkFindLegendWeapon(int id);

int TkCdReadSync(int v);
void TkCdReadNB(int group, int file, void *dest);
void TOMenuAtelStart(void);
void TkMenuRefreshSubCmdHelp(void);
int TOMenuGetFirstReadEndFlag(void);
int TkMenuGetSummonListMax(void);
void TkMenuSetPrevSummon(void);
void TkMenuSetNextSummon(void);
void Menu_CursorEase(int a, s32 *b, s32 *c, s32 *d, s32 *e);

void TkMn2CalcStatusBGRatio(void);
void TMn2SetStatusBGDiff(int v);
void TkMenuCloseStatusPageWindow(int a);
Task *TkMenuOpenStatusPageWindow(int a0, int idx, int a2, int a3);

extern s32 g_TkMenuConfigVibrationItemEnabled;
extern s32 g_TkMenuConfigEnglish;
extern Task *g_TkMenuConfigWindows;
void MenuConfig_CursorNext(void);
int TOSwapInternationalEnvExecNonBlock(void);
void TOSwapInternationalEnvInitMenu(int a);
int TOSwapInternationalEnvExecMenu(void);
void TOClearAllEntries(void);

/* DEBT(TYPE): prototypes inferred from call sites only */
extern s16 g_TOChrPlateWidth;
extern s32 g_TOChrPlateColor0;
extern s32 g_TOChrPlateColor1;
extern s16 g_TOChrPlateNameX;
extern s16 g_TOChrPlateNameY;
extern s16 g_TOChrPlateApBaseX;
extern s16 g_TOChrPlateApBaseY;
extern s16 g_TOChrPlateSLvValueDX;
extern s16 g_TOChrPlateSLvValueDY;
extern char g_TkBtlEndMaxSLvApStr[];
u16 Math_ExpEaseLookup(int a);
void TODrawMenuPlateXYWC2_Rfix(int a, int b, int c, int d, int e, int f, int g);
void TOMkpShapeXY(int a, int b, int c);
int BtlEnd_GetApLeft(int a);
void TOMkpShapeXYWHC2(int a, int b, int c, int d, int e, int f, int g);
void TOMkpValueFontMClutRight(int a, int b, int c, int d);
int BtlEnd_GetSP(int a);
void TOMkpFont3d80StringColour(char *a, int b, int c, int d);

#include "ffx/menu_sound.h"

#define SYS_TBL2 ((u16 *)0x1D56F00)

int TkMenuGetPlayerListMax(void);
extern u8 g_TkMenuTargetIsSingle;
extern u16 g_TkMenuTargetMask;
extern u8 g_TkMenuItemTargetCursorMemo[];

int TkMenuGetCurrentSummon(void);
int TkMenuGetPlayerSwitchEnabled(void);
void TkMenuFlushSummonCommand(int a);
extern char g_TkMenuSummonSeqScene24[];

void TkMenuSetPrevPlayer(void);
void TkMenuSetNextPlayer(void);

void TkMenuMainFreeWindowGroup(int a);

/* DEBT(TYPE): same situation as PLAY_SE for TMn2SetStatusBGDiff, which is defined void in c_228AD8.c */
#define SET_ANGLE_I(v) ((int (*)(int))TMn2SetStatusBGDiff)(v)

/* DEBT(TYPE): prototypes inferred from the call sites of TkMn2ArmsRefreshArms only */
int AtelGetTotalActorNumber2(void);
Chr *TkCh_Allocate(int id);
void TkCh_BindToElem(int a, Chr *b, Chr *c, int d, int e);
extern s32 g_TkMn2ArmsRefreshIndex;
extern s32 g_TkMenuEquipCharWeaponIds[];
extern s32 g_TkMenuEquipCharArmorIds[];

int Ch_DataReadSync(int v);
int AtelGetBoundPcId(Actor *a);
int ChN_DataDispose(int, int);
int Ch_DataRead(int);

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_TODrawMenuPlateXYWC2_Rfix_INT ((int (*)(int, int, int, int, int, int, int))TODrawMenuPlateXYWC2_Rfix)

#endif
