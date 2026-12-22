#ifndef FFX_S5_H
#define FFX_S5_H

#include "ffx/types.h"
#include "ffx/text.h"

extern s32 D_0069BCEC;
/* DEBT(TYPE): TkMenuMainOpenOption calls it without setting $a0, so the caller sees no prototype */
int TkMenuMainGetOptionMenu();
extern s32 g_TkMenuMainOptionCursor;

extern u8 D_0069A690[99];
extern s32 D_0069A670;

extern char D_00326E50[], D_00326E60[], D_00326E70[], D_00326E80[], D_00326E90[], D_00326EA0[];
extern char D_00326EB0[], D_00326EC0[], D_00326ED0[], D_00326EE0[], g_MenuSaveFilePath[];
extern s32 D_003263E0;
void TkMenuSetHelpMessage(u8 *a);
void MenuKaizou_OpenWindow(void);
u16 TOMenuGetControlPad(void);
u16 TOMenuGetControlPadRep(void);
u16 TOMenuGetControlPadTrg(void);

extern s32 g_TkMenuMainSwapRows[2];
extern s32 D_0032643C;
extern char D_00573240[], D_00573248[], D_00573250[], D_00573258[], D_00573260[], D_00573268[];
void TOSeqInitScene(int a);

void MenuStatus_WindowDraw(Task *o);

Task *TOMenuGetYesNoWindow(void);
int TkMenuGetYesNoWindowHeight(Task *t);
void TOMenuCloseYesNoWindow(void);
extern char g_TkMenuWShopSellNameBuf[];
extern s16 D_003260C2;

extern s16 D_0069BE72;
extern s32 g_TkMenuWShopBoughtSlot;
int TODVDFileReadPoll(void);
void TODVDFileStartRead(int group, int id, void *buffer);
Task *TOMenuOpenWorldMapWindow(void);
int TkMenuWorldMapWindowWord64(void);
void TkMenuWorldMapWindowSetWord68(int a);
void MenuWorldMap_CloseWindow(void);
extern char D_005712E0[];

/* 8-byte rows (4 x u16) copied by func_00227FD8 */
extern u16 D_0036E878[][4], D_0036E888[][4], D_0036E8D8[][4], D_0036E898[][4], D_0036E8A8[][4], D_0036E8B8[][4], D_0036E8C8[][4], D_0036E8E8[][4], D_0036E8F8[][4], D_0036E908[][4], D_0036E918[][4], D_0036E928[][4], D_0036E938[][4], D_0036E958[][4], D_0036E948[][4], D_0036E968[][4], D_0036E978[][4], D_0036E988[][4];
SaveEquipment *TkSetLegendAbility(int id);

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

extern s32 D_00325F1C;
extern s32 g_TkMenuConfigEnglish;
extern Task *g_TkMenuConfigWindows;
void MenuParty_CursorNext(void);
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
extern char D_00571280[];
u16 Math_SinLookup(int a);
void TODrawMenuPlateXYWC2_Rfix(int a, int b, int c, int d, int e, int f, int g);
void TOMkpShapeXY(int a, int b, int c);
int BtlEnd_GetResult(int a);
void TOMkpShapeXYWHC2(int a, int b, int c, int d, int e, int f, int g);
void TOMkpValueFontMClutRight(int a, int b, int c, int d);
int BtlEnd_GetSP(int a);
void TOMkpFont3d80StringColour(char *a, int b, int c, int d);

#include "ffx/menu_sound.h"

#define SYS_TBL2 ((u16 *)0x1D56F00)

int TkMenuGetPlayerListMax(void);
extern u8 D_0069BE6C;
extern u16 g_TkMenuTargetMask;
extern u8 g_TkMenuItemTargetCursorMemo[];

int TkMenuGetCurrentSummon(void);
int func_002429D0(void);
void TkMenuFlushSummonCommand(int a);
extern char D_00571B18[];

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
int func_0013B068(Actor *a);
int ChN_DataDispose(int, int);
int Ch_DataRead(int);

/* DEBT(TYPE): preserve the integer-result declaration view used by this legacy caller. */
#define CALL_TODrawMenuPlateXYWC2_Rfix_INT ((int (*)(int, int, int, int, int, int, int))TODrawMenuPlateXYWC2_Rfix)

#endif
