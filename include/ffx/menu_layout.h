#ifndef FFX_V4_H
#define FFX_V4_H
/* declarations added by worker v4 (chunks c_1EC020..c_221418) */

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"

/* menu message names (rodata strings) */
extern char g_TOBtlLimitBreakSeqBevent[];
extern char g_TOBtlLimitBreakSeqBeventlay[];
extern char g_TOBtlLimitBreakSeqBlimit[];
extern char g_TOBtlLimitBreakSeqBlimitlay[];
extern char g_TOBtlLimitBreakSeqBtwo[];
extern char g_TOBtlLimitBreakSeqBtwolay[];

/* same prototypes as in t4.h (not included by these chunks) */
int MsCheckLeftWindow(int id);
int TOOpenBtlWinMain(BattleMenuWindow *window);

extern s8 g_TOBtlInfoWinMesOpen;
/* popup window rectangle (follows the four BattleMessagePopup records at g_TOBtlInfoWinMesPopups) */
extern s16 g_TOBtlInfoWinMesScissorX1;
extern s16 g_TOBtlInfoWinMesScissorY1;
extern s16 g_TOBtlInfoWinMesScissorX2;
extern s16 g_TOBtlInfoWinMesScissorY2;
void TODrawScissorXY2(int x0, int y0, int x1, int y1);

int MsGetCommandMP(int owner, BattleActionData *ent); /* as in t4.h */
void TOMkpValueFontLClutRightType(int a, int text, int x, int y, int c);

struct MenuCmd;
s32 _TOWaitMessageWaitNormal(struct MenuCmd *m);
void TOTextScrollTick(struct MenuCmd *m);

int AtelGetHyoukaMenuEnable(void);
void TOTransTextureMenu(void);
void TOSeqBuffFlashScene(int i);
void TkMenuStart(int a);
void TOSwapInternationalMessageWindow(void);
extern s32 g_TOMenuOpenEnglish;

/* id lists filled from TOGetSaveWindow (count word, then u16 ids) */
extern s32 g_TOBtlAllyCount;
extern u16 g_TOBtlAllyIds[];
extern s32 g_TOBtlEnemyCount;
extern u16 g_TOBtlEnemyIds[];

/* 0x24-byte menu command definitions: handlers copied into MenuCmd.fn[0..4], fD4, fD8, f10C */
typedef struct V4MenuDef {
    MessageHandler fn[5];
    MessageHandler draw;
    MessageHandler initText;
    MessageHandler initWindow;
    u8 pad20[4];
} V4MenuDef;
extern V4MenuDef g_TOMessageCallbackTable[];
s32 TOGetMessageWindowMode(void);
s32 _TODrawMovieMessageWaitNamesp(struct MenuCmd *m);

extern s16 g_TOBtlHelpMesWH[]; /* text size (w, h) of g_TOBtlHelpMesText */
extern s16 D_0069247A; /* height half of the pair above (passed separately to _TOGetMessageWH) */

int MsSetVoice(int id, int a, int b, Actor *c, int *d); /* as defined in c_1DF4E8.c */

/* 16-byte per-member records cleared by TOBtlInitEnemyLimit. DEBT(NAME) */
typedef struct V4Bar {
    s32 w0;
    s32 w4;
    u8 pad8[8];
} V4Bar;
extern V4Bar g_TOBtlEnemyLimitBars[];
extern s16 g_TOBtlGaugeFillW;
int MsGetChrLimitBarFlag(int id);

void *TODVDFileReadAuto(int group, int id); /* as defined in c_20C700.c */
extern void *g_TOMacroDicFile; /* last block returned by TODVDFileReadAuto */

/* 4 x s16 rectangle and 4-byte colour views of MenuSlot members (copied whole by _TODrawWindowHelp) */
typedef struct V4Rect4 {
    s16 v[4];
} V4Rect4;

typedef struct V4ColRect {
    V4Rgba4 col;
    s16 rc[4];
    u8 pad0C[0x20 - 0x0C]; /* DEBT(PADDING): rest of the record unknown (frame size) */
} V4ColRect;
/* window layout constants (g_TOHelpWinX..) */
extern s16 g_TOHelpWinX;
extern s16 g_TOHelpWinY;
extern s16 g_TOHelpWinW;
extern s32 g_TOHelpWinColor0;
extern s32 g_TOHelpWinColor1;
extern s16 g_TOHelpPlateX;
extern s16 g_TOHelpPlateY;
extern s16 g_TOHelpPlateW;

void TOTransTexture(void);

int MsGetCommandTarget2(int id, int a, int b, int c);
/* debug format strings (rodata) */
extern char g_MsCommandTargetDebugFmt[];
extern char g_MsCommandTargetIdFmt[];
extern char g_MsCommandScriptTargetNewlineStr[];

extern char g_TOFmtFixed2[]; /* number format string */

extern s32 g_TOSeqWindowColor0; /* window colours */
extern s32 g_TOSeqWindowColor1;

sptr MovieGetMsgWorkBase(void);
int MovieGetMsgWorkSize(void);
void TOTransImageLH(void *dst, int a, int b, int c, int d, int e, int f); /* as defined in c_20B6A8.c */
/* GS frame-buffer setup (c_20C700) */
extern sptr g_TOMovieMsgWorkBase;
extern s32 g_TOMovieMsgWorkSize;
extern s32 g_TOMovieMsgImageBufSize;
extern sptr g_TOMovieMsgPktBuf;
extern s32 g_TOMovieMsgPktBufSize;
extern s16 g_TOMovieMessageX;
extern s16 g_TOMovieMessageY;

void TOApplyMacroCommandBaseType(int i);
void TOSetMacroCommandBaseType(int r, int c, int v);
void TOSetMacroCommandNumber(int r, int c, MenuMacroValue v);
extern u8 *g_BtlEndLegendText;

/* icon tables copied to the stack by TOBtlDrawInfoWinElementLamp */
extern V4Rect4 g_TOBtlElementLampIconShapeIds;
extern V4Rect4 g_TOBtlElementLampOffShapeIds;

extern char g_MsSePlayDebugFmt[];

void *TOAddPktShapeXYWHC2(void *list, int b, int c, int d, int e, int f, u32 g, u32 h); /* as defined in c_1FDD78.c */

void TOFuncPadMessageInputValue(int id);

extern V4Rgba4 g_TOFontNumberSymbolChars; /* replacement characters for '-', '.', '/' (TONumberFontString) */

/* c_21D038 initialisers */
void TOBtlInitTargetWork(int a, int b);
int TOBtlMakeTargetListBit(void);
void TOBtlMakeTargetGroupBit(void);
void TOBtlMakeTargetChrStatusBit(void);
void TOBtlMakeTargetCommandBit(void);
void TOBtlMakeTargetTargetBit(void);
extern s32 g_TOBtlTwoSelectMode;

/* icon id tables copied to the stack by TOMkpPadShapeByIndex */
typedef struct V4IconTbl {
    s16 id[9][4];
} V4IconTbl;
typedef struct V4IconTbl2 {
    s16 id[10];
} V4IconTbl2;
extern V4IconTbl g_TOPadDpadShapeIds;
extern V4IconTbl2 g_TOPadButtonShapeIds;

#endif
