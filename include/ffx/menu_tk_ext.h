#ifndef FFX_S5_H
#define FFX_S5_H

#include "ffx/types.h"
#include "ffx/text.h"

extern s32 g_TkMenuMainCursorPlayer;
int TkMenuMainGetOptionMenu(int option);
extern s32 g_TkMenuMainOptionCursor;

extern u8 g_TkMenuSaveSlotStates[99];
extern s32 g_TkMenuSaveHasValidSlot;

extern char g_MenuSaveProductSlps25088[], g_MenuSaveProductSlus20312[], g_MenuSaveProductSces50490[], g_MenuSaveProductSces50492[], g_MenuSaveProductSces50494[], g_MenuSaveProductSces50493[];
extern char g_MenuSaveProductSces50491[], g_MenuSaveProductSlpm65115[], g_MenuSaveProductTestKr[], g_MenuSaveFileSuffixFmt[], g_MenuSaveFilePath[];
extern s32 g_TkMenuSaveLoadLangSwapPending;
void TkMenuSetHelpMessage(u8 *message);
void MenuKaizou_OpenWindow(void);
u16 TOMenuGetControlPad(void);
u16 TOMenuGetControlPadRep(void);
u16 TOMenuGetControlPadTrg(void);

extern s32 g_TkMenuMainSwapRows[2];
extern s32 g_TkMenuSkipUpperLayersFlag;
extern char g_TkMenuOptionSeqScene25[], g_TkMenuOptionSeqScene26[], g_TkMenuOptionSeqScene27[], g_TkMenuOptionSeqScene28[], g_TkMenuOptionSeqScene29[], g_TkMenuOptionSeqScene1[];
void TOSeqInitScene(int bank);

void MenuStatus_WindowDraw(Task *window);

Task *TOMenuGetYesNoWindow(void);
int TkMenuGetYesNoWindowHeight(Task *window);
void TOMenuCloseYesNoWindow(void);
extern char g_TkMenuWShopSellNameBuf[];
extern s16 g_TkMn2WShopPanelPosY;

extern s16 g_TkMenuListFirstUsable;
extern s32 g_TkMenuWShopBoughtSlot;
int TODVDFileReadPoll(void);
void TODVDFileStartRead(int group, int id, void *buffer);
Task *TOMenuOpenWorldMapWindow(void);
int TkMenuWorldMapWindowWord64(void);
void TkMenuWorldMapWindowSetWord68(int step);
void MenuWorldMap_CloseWindow(void);
extern char g_TOMenuWorldMapSeqScene30[];

/* 8-byte rows (4 x u16) copied by TkSetLegendAbility */
extern u16 g_TkLegendAbilitySetsChr0[][4], g_TkLegendAbilitySetsChr1[][4], g_TkLegendAbilitySetsChr2[][4], g_TkLegendAbilitySetsChr3[][4], g_TkLegendAbilitySetsChr4[][4], g_TkLegendAbilitySetsChr5[][4], g_TkLegendAbilitySetsChr6[][4], g_TkLegendAbilitySetsChr7[][4], g_TkLegendAbilitySetsChr8[][4], g_TkLegendAbilitySetsChr9[][4], g_TkLegendAbilitySetsChr10[][4], g_TkLegendAbilitySetsChr11[][4], g_TkLegendAbilitySetsChr12[][4], g_TkLegendAbilitySetsChr13[][4], g_TkLegendAbilitySetsChr14[][4], g_TkLegendAbilitySetsChr15[][4], g_TkLegendAbilitySetsChr16[][4], g_TkLegendAbilitySetsChr17[][4];
SaveEquipment *TkFindLegendWeapon(int chr);

int TkCdReadSync(int v);
void TkCdReadNB(int group, int file, void *dest);
int TOMenuAtelStart(void); /* no return value */
int TkMenuRefreshSubCmdHelp(void); /* no return value */
int TOMenuGetFirstReadEndFlag(void);
int TkMenuGetSummonListMax(void);
void TkMenuSetPrevSummon(void);
void TkMenuSetNextSummon(void);
void Menu_CursorEase(int summon, s32 *ratio, s32 *from, s32 *to, s32 *current);

int TkMn2CalcStatusBGRatio(void); /* no return value */
int TMn2SetStatusBGDiff(int diff); /* returns no value */
void TkMenuCloseStatusPageWindow(int page);
Task *TkMenuOpenStatusPageWindow(int mode, int page, int kind, int sub);

extern s32 g_TkMenuConfigVibrationItemEnabled;
extern s32 g_TkMenuConfigEnglish;
extern Task *g_TkMenuConfigWindows;
void MenuConfig_CursorNext(void);
int TOSwapInternationalEnvExecNonBlock(void);
void TOSwapInternationalEnvInitMenu(int english);
int TOSwapInternationalEnvExecMenu(void);
void TOClearAllEntries(void);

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
int TODrawMenuPlateXYWC2_Rfix(int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor);
void TOMkpShapeXY(int id, int x, int y);
int BtlEnd_GetApLeft(int id);
void TOMkpShapeXYWHC2(int id, int x, int y, int w, int h, int leftColor, int rightColor);
int TOMkpValueFontMClutRight(int value, int x, int y, int clut); /* no return value */
int BtlEnd_GetSP(int id);
void TOMkpFont3d80StringColour(char *text, int x, int y, int clut);

#include "ffx/menu_sound.h"

#include "ffx/menu_work_addr.h"

int TkMenuGetPlayerListMax(void);
extern u8 g_TkMenuTargetIsSingle;
extern u16 g_TkMenuTargetMask;
extern u8 g_TkMenuItemTargetCursorMemo[];

int TkMenuGetCurrentSummon(void);
int TkMenuGetPlayerSwitchEnabled(void);
void TkMenuFlushSummonCommand(int chr);
extern char g_TkMenuSummonSeqScene24[];

void TkMenuSetPrevPlayer(void);
void TkMenuSetNextPlayer(void);

void TkMenuMainFreeWindowGroup(int group);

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


/* The setup shared by the list windows: cursor on the first row, callbacks and drawing layer. */
static __inline__ void TkMenuInitWindow(Task *t, MenuWindowCallback update, MenuWindowCallback draw, MenuWindowCloseCheck canClose, int layer)
{
    t->selection = 0;
    t->firstRow = 0;
    t->targetRow = 0;
    t->update = update;
    t->draw = draw;
    t->canClose = canClose;
    t->layer = layer;
}

#endif
