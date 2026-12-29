#ifndef FFX_V4_H
#define FFX_V4_H

/* TOAddPktMenuIcon indices. The equipped marker overlays the equipment icon. */
enum { MENU_ICON_CHARACTER_NAME = 0x13, MENU_ICON_EQUIPPED = 0x31 };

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

extern s8 g_TOBtlInfoWinMesOpen;
/* popup window rectangle (follows the four BattleMessagePopup records at g_TOBtlInfoWinMesPopups) */
extern s16 g_TOBtlInfoWinMesScissorX1;
extern s16 g_TOBtlInfoWinMesScissorY1;
extern s16 g_TOBtlInfoWinMesScissorX2;
extern s16 g_TOBtlInfoWinMesScissorY2;
void TODrawScissorXY2(int x0, int y0, int x1, int y1);


struct TOMsgWindow;
s32 _TOWaitMessageWaitNormal(struct TOMsgWindow *win);
void TOTextScrollTick(struct TOMsgWindow *window);

int AtelGetHyoukaMenuEnable(void);
void TOTransTextureMenu(void);
void TOSeqBuffFlashScene(int bank);
void TkMenuStart(int request);
#ifndef FFX_MSG_EARLY
void TOSwapInternationalMessageWindow(void);
#endif
extern s32 g_TOMenuOpenEnglish;

/* id lists filled from TOGetSaveWindow (count word, then u16 ids) */
extern s32 g_TOBtlAllyCount;
extern u16 g_TOBtlAllyIds[];
extern s32 g_TOBtlEnemyCount;
extern u16 g_TOBtlEnemyIds[];

/* 0x24-byte menu command definitions: handlers copied into TOMsgWindow.fn[0..4], fD4, fD8, f10C */
typedef struct V4MenuDef {
    MessageHandler fn[5];
    MessageHandler draw;
    MessageHandler initText;
    MessageHandler initWindow;
    u8 pad20[4];
} V4MenuDef;
extern const V4MenuDef g_TOMessageCallbackTable[];
s32 TOGetMessageWindowMode(void);
s32 _TODrawMovieMessageWaitNamesp(struct TOMsgWindow *win);

extern s16 g_TOBtlHelpMesWH[]; /* text size (w, h) of g_TOBtlHelpMesText */
extern s16 g_TOBtlHelpMesHeight; /* height half of the pair above (passed separately to _TOGetMessageWH) */

int MsSetVoice(int id, int a, int b, Actor *c, int *d); /* as defined in c_1DF4E8.c */

/* Overdrive gauge of an enemy: the drawn width grows by 6 per frame up to targetWidth (TOBtlCtrlEnemyLimit). */
typedef struct BtlLimitBar {
    s32 targetWidth;
    s32 width;
    u8 pad8[8];
} BtlLimitBar;
extern BtlLimitBar g_TOBtlEnemyLimitBars[];
extern s16 g_TOBtlGaugeFillW;
int MsGetChrLimitBarFlag(int id);

void *TODVDFileReadAuto(int group, int id); /* as defined in c_20C700.c */
extern struct MacroDic *g_TOMacroDicFile; /* last block returned by TODVDFileReadAuto */

typedef struct V4Rect4 {
    s16 v[4];
} V4Rect4;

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
void TOTransImageLH(void *dst, int sbp, int psm, int x, int y, int w, int h);
/* GS frame-buffer setup (c_20C700) */
extern sptr g_TOMovieMsgWorkBase;
extern s32 g_TOMovieMsgWorkSize;
extern s32 g_TOMovieMsgImageBufSize;
extern sptr g_TOMovieMsgPktBuf;
extern s32 g_TOMovieMsgPktBufSize;
extern s16 g_TOMovieMessageX;
extern s16 g_TOMovieMessageY;

void TOApplyMacroCommandBaseType(int id);
void TOSetMacroCommandBaseType(int id, int index, int type);
void TOSetMacroCommandNumber(int id, int index, MenuMacroValue value);
extern u8 *g_BtlEndLegendText;

/* icon tables copied to the stack by TOBtlDrawInfoWinElementLamp */
extern V4Rect4 g_TOBtlElementLampIconShapeIds;
extern V4Rect4 g_TOBtlElementLampOffShapeIds;

extern char g_MsSePlayDebugFmt[];

void *TOAddPktShapeXYWHC2(void *list, int id, int x, int y, int w, int h, u32 leftColor, u32 rightColor); /* as defined in c_1FDD78.c */

void TOFuncPadMessageInputValue(int id);

extern V4Rgba4 g_TOFontNumberSymbolChars; /* replacement characters for '-', '.', '/' (TONumberFontString) */

/* c_21D038 initialisers */
void TOBtlInitTargetWork(int owner, int commandId);
int TOBtlMakeTargetListBit(void);
void TOBtlMakeTargetGroupBit(void);
void TOBtlMakeTargetChrStatusBit(void);
void TOBtlMakeTargetCommandBit(void);
int TOBtlMakeTargetTargetBit(void); /* no return value */
extern s32 g_TOBtlTwoSelectMode;

/* TOMakePktShapeCursor selects both a shape and a color. */
enum { TO_CURSOR_HAND = 0, TO_CURSOR_ALLY = 4, TO_CURSOR_ENEMY = 5 };
enum { SCENARIO_RIKKU_PORTRAIT_CHANGE = 0x434 };

/* Shape numbers of the TOAdp... and TOMkpShape... functions. Below 0xC8 and from _A2 the shapes of g_TOShapeBank0, from _B those of
 * g_TOShapeBank1, from _C those of g_TOShapeBank2, see TOGetEasyShapeAdrs. */
enum {
    MENU_SHAPE_SHEET_A2 = 0xC8, MENU_SHAPE_SHEET_B = 0x190, MENU_SHAPE_SHEET_C = 0x258,

    /* window frame: the top left corner, and the parts that are stretched */
    MENU_SHAPE_WINDOW_TOP_LEFT = 0xC8, MENU_SHAPE_WINDOW_TOP = 0xC9,
    MENU_SHAPE_WINDOW_LEFT = 0xCA, MENU_SHAPE_WINDOW_BODY = 0xCB,

    /* window frame of the battle, in order of the columns */
    MENU_SHAPE_BTL_WINDOW_TOP_LEFT = 0x190, MENU_SHAPE_BTL_WINDOW_LEFT = 0x191, MENU_SHAPE_BTL_WINDOW_BOTTOM_LEFT = 0x192,
    MENU_SHAPE_BTL_WINDOW_TOP = 0x193, MENU_SHAPE_BTL_WINDOW_BODY = 0x194, MENU_SHAPE_BTL_WINDOW_BOTTOM = 0x195,
    MENU_SHAPE_BTL_WINDOW_TOP_RIGHT = 0x196, MENU_SHAPE_BTL_WINDOW_RIGHT = 0x197, MENU_SHAPE_BTL_WINDOW_BOTTOM_RIGHT = 0x198,

    /* Plates for TODrawMenuPlateXYWC2_Rfix and TOMkpShapePair: the left end, and the part that is stretched. */
    MENU_SHAPE_CHR_PLATE = 4, MENU_SHAPE_CHR_PLATE_BAR = 5,       /* name, HP and MP of a character */
    MENU_SHAPE_HELP_PLATE = 6, MENU_SHAPE_HELP_PLATE_BAR = 7,     /* g_TOHelpPlateX, behind the help text */
    MENU_SHAPE_ALLY_CURSOR = 8, MENU_SHAPE_ENEMY_CURSOR = 9,
    MENU_SHAPE_HELP_WINDOW = 0x45, MENU_SHAPE_HELP_WINDOW_BAR = 0x46, /* g_TOHelpWinX */
    MENU_SHAPE_PLACE_SUB_PLATE_A2 = 0xD2, MENU_SHAPE_PLACE_SUB_PLATE_BAR_A2 = 0xD3, /* g_TkMenuMainPlateAX, named after g_TOSeqKeyRectPlaceSubPlt */
    MENU_SHAPE_PLACE_PLATE_A2 = 0xD8, MENU_SHAPE_PLACE_PLATE_BAR_A2 = 0xD9,         /* g_TkMenuMainPlateBX, after g_TOSeqKeyRectPlacePlt */

    /* Labels: each stands beside the numbers it names */
    MENU_SHAPE_HP = 0x21, MENU_SHAPE_MP = 0x22, MENU_SHAPE_SPHERE_LEVEL = 0x3F,
    MENU_SHAPE_PROMPT_ICON = 0x2B, MENU_SHAPE_HAND_CURSOR = 0x2D,
    MENU_SHAPE_HELP_LABEL = 0x3E,                                 /* on the help window */
    MENU_SHAPE_CHR_PLATE_LINE = 0x1F,                             /* over the whole width at the plate of a character */

    /* battle */
    MENU_SHAPE_STATUS_MARK = 0x199, MENU_SHAPE_STATUS_MARK_BAR = 0x19A, /* row of the status window on turn or aimed at */
    MENU_SHAPE_CTB_CURSOR = 0x1AD, MENU_SHAPE_CTB_CURSOR_TOP = 0x1AE,   /* target in the turn list; the first in the cursor color */
    MENU_SHAPE_CTB_MORE_ABOVE = 0x1B6, MENU_SHAPE_CTB_MORE_BELOW = 0x1B7,
    MENU_SHAPE_FACE_0 = 0x1B8,                                    /* and the character number, up to 7 */
    MENU_SHAPE_FACE_SUMMON = 0x1C0, MENU_SHAPE_FACE_ENEMY = 0x1C1, /* one picture for all aeons, one for the other enemies */
    MENU_SHAPE_FACE_6_EARLY = 0x1D4,                              /* character 6 before scenario 0x434 */
    MENU_SHAPE_CTB_FIRST = 0x1D8,                                 /* behind the first row of the turn list */
    MENU_SHAPE_TIDUS_CURSOR = 0x1DD,                              /* moving marker on the Overdrive bar */
    MENU_SHAPE_LIBRA_STRENGTH = 0x1F8, MENU_SHAPE_LIBRA_MAGIC = 0x1F9,

    /* digits, ten in a row: TOMkpBtlRatioNumber and TOMkpBtlLimitLuluMidareCounter */
    MENU_SHAPE_RATIO_POINT = 0x1DF, MENU_SHAPE_RATIO_0 = 0x1E0, MENU_SHAPE_COUNTER_0 = 0x1EA
};
/* The same shape by its other number: n and n + 0xC8 have the same parts and the same texture (TOAdpEasyShapeXYWHC2). */
#define MENU_SHAPE_A2(shape) (MENU_SHAPE_SHEET_A2 + (shape))

/* Shapes of the pad buttons for the TOMkpShape... functions. A direction is always drawn, ..._ON when it is pressed. */
enum {
    MENU_SHAPE_PAD_UP = 0x258, MENU_SHAPE_PAD_UP_ON = 0x259,
    MENU_SHAPE_PAD_RIGHT = 0x25A, MENU_SHAPE_PAD_RIGHT_ON = 0x25B,
    MENU_SHAPE_PAD_DOWN = 0x25C, MENU_SHAPE_PAD_DOWN_ON = 0x25D,
    MENU_SHAPE_PAD_LEFT = 0x25E, MENU_SHAPE_PAD_LEFT_ON = 0x25F,
    MENU_SHAPE_PAD_TRIANGLE = 0x260, MENU_SHAPE_PAD_CIRCLE = 0x261,
    MENU_SHAPE_PAD_CROSS = 0x262, MENU_SHAPE_PAD_SQUARE = 0x263,
    MENU_SHAPE_PAD_L1 = 0x264, MENU_SHAPE_PAD_R1 = 0x265,
    MENU_SHAPE_PAD_L2 = 0x266, MENU_SHAPE_PAD_R2 = 0x267,
    MENU_SHAPE_PAD_START = 0x268, MENU_SHAPE_PAD_SELECT = 0x269
};

/* icon id tables copied to the stack by TOMkpPadShapeByIndex */
typedef struct V4IconTbl {
    s16 id[9][4];
} V4IconTbl;
typedef struct V4IconTbl2 {
    s16 id[10];
} V4IconTbl2;
extern V4IconTbl g_TOPadDpadShapeIds;
extern V4IconTbl2 g_TOPadButtonShapeIds;

#ifndef FFX_MSG_EARLY
int TOSwapRenewMessage(TOMsgWindow *window);
#endif
void TOMkpBaseMesFontLClut(int id, void *text, int x, int y, int clut);
void TOSeqSetScenePosByName(int bank, const char *name, int x, int y);
void TOMkpUIPicture(int x, int y, int leftColor, int rightColor);
void TOBtlSetInfoWinParam(int chr);

#endif
