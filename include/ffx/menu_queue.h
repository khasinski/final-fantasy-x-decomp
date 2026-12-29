#ifndef FFX_Q5_H
#define FFX_Q5_H

#include "common.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/menu_draw.h"

enum { TO_MESSAGE_SLOTS = 8, TO_MACRO_SLOTS = 32 };
extern MessageInput *g_TOMsgSelects[TO_MESSAGE_SLOTS];

/* The frame state indexes the first five message callbacks. TOControlMessage
 * runs the active callback. Slots 6 to 9 remember handlers for later frames. */
enum {
    TO_MSG_IDLE, TO_MSG_OPENING, TO_MSG_OPEN, TO_MSG_CLOSING, TO_MSG_CLEAR,
    TO_MSG_ACTIVE_FN, TO_MSG_LAST_INIT, TO_MSG_LAST_SCROLL, TO_MSG_LAST_WAIT, TO_MSG_LAST_CLOSE
};
/* Results from TOGetMessageStatus are separate from the frame state. */
enum { TO_MSG_INACTIVE, TO_MSG_REVEALING, TO_MSG_WAITING, TO_MSG_DONE };
enum { TO_INPUT_IDLE, TO_INPUT_ACTIVE, TO_INPUT_DONE };
enum { TO_MSG_MOVIE = 1 };
enum {
    TO_MSG_TYPE_MASK = 0xF,
    TO_MSG_AUTO_PAGE = 0x400,
    TO_MSG_ALWAYS_DRAW = 0x1000,
    TO_MSG_EDGE = 0x2000,
    TO_MSG_AL_BHED = 0x4000,
    TO_MSG_ITALIC = 0x8000
};

/* Message routing and sequence playback use different indices for battle. */
enum TOMessageArea { TO_AREA_FIELD = 0, TO_AREA_BATTLE = 1, TO_AREA_MENU = 2 };
enum TOSequenceBank { TO_SEQ_SYSTEM = 0, TO_SEQ_MENU = 1, TO_SEQ_BATTLE = 2 };

/* Message archive groups and file IDs used at startup and on a language change. */
enum { TO_GROUP_DEFAULT = 0x12, TO_GROUP_ENGLISH = 4 };
enum {
    TO_FILE_FTC = 0, TO_FILE_DICTIONARY = 4, TO_FILE_AL_BHED = 5, TO_FILE_MACROS = 6,
    TO_FILE_SJIS = 7, TO_FILE_PALETTES = 8, TO_FILE_BATTLE = 0xA, TO_FILE_MENU = 0xB,
    TO_FILE_ATEL_TEXT = 0xD, TO_FILE_ICONS = 0xE, TO_FILE_STRINGS = 0xF,
    TO_FILE_TEXTURE = 0x13, TO_FILE_SYSTEM_SEQ = 0x14, TO_FILE_MENU_SEQ = 0x15, TO_FILE_BATTLE_SEQ = 0x16
};

/* Banks of g_BtlMenuText shared by the label and help lookups. */
enum MenuTextBank {
    MENU_TEXT_MENU1 = 1,
    MENU_TEXT_MENU2 = 2,
    MENU_TEXT_SAVE = 3,
    MENU_TEXT_ARMS = 5,
    MENU_TEXT_BUILD = 6,
    MENU_TEXT_CONFIG = 7,
    MENU_TEXT_ITEM = 8,
    MENU_TEXT_MAIN = 9,
    MENU_TEXT_NAME = 10,
    MENU_TEXT_STATUS = 11,
    MENU_TEXT_SUMMON = 12
};

/* SndPlayClick takes the sound index without the SndSepPlaySimple flag. */
enum {
    TO_CLICK_CURSOR = 1,
    TO_CLICK_OPEN = 2,
    TO_CLICK_ERROR = 3,
    TO_CLICK_CANCEL = 4,
    TO_CLICK_OVERDRIVE_SUCCESS = 0x68,
    TO_CLICK_OVERDRIVE_MISS = 0x69
};

/* Each macro argument keeps the original type while the formatter edits its working copy. */
typedef struct MenuMacroArg {
    s8 baseType;
    s8 type;
    u8 pad02[2];
    sptr value; /* number, or the address of the text for type 0 */
} MenuMacroArg;
extern MenuMacroArg *g_TOMacroCmds[][TO_MACRO_SLOTS];

/* Pad state of the menus, 0x40 bytes: TOGetPadStatus and TOMenuGetPadStatus fill it. The words at 0x12..0x1C are also
   g_TOMenuPadHold, g_TOMenuPadTrigger, g_TOMenuPadRepeat and g_TOMenuPadHold2 to g_TOMenuPadRepeat2.
   The bits are those of op_pad.h, with one exception: for all languages but Japanese Pad_ReadCurrDevice exchanges circle
   and cross of the first pad, so OP_PAD_CIRCLE is always the button that confirms and OP_PAD_CROSS the one that cancels. */
typedef struct PadBlock {
    /* 0x00 */ s8 scanRequest; /* set after each drawn frame, cleared by TOGetPadStatus */
    /* 0x01 */ s8 b1;
    /* 0x02 */ s8 repeatTimer[16]; /* one per button bit */
    /* 0x12 */ u16 hold;
    /* 0x14 */ u16 trigger;
    /* 0x16 */ u16 repeat;
    /* 0x18 */ u16 hold2; /* the same three with history step -1 added */
    /* 0x1A */ u16 trigger2;
    /* 0x1C */ u16 repeat2;
    /* 0x1E */ u8 leftX; /* left stick, 0x80 is the centre */
    /* 0x1F */ u8 leftY;
    /* 0x20 */ u8 rightX; /* right stick by its place and its centre 0x80, never read */
    /* 0x21 */ u8 rightY;
    /* 0x22 */ u16 stickHold; /* buttons, with the left stick as direction keys */
    /* 0x24 */ u16 stickTrigger;
    /* 0x26 */ u16 stickRepeat;
    /* 0x28 */ u8 pad28[0x18];
} PadBlock;
extern PadBlock toPad;

/* TOMenuQueuePushA/B store both arguments in parallel arrays. Only the count is read. */
typedef struct ReqQueue {
    /* 0x00 */ s16 count;
    /* 0x02 */ u8 pad02[2];
    /* 0x04 */ s16 secondArg[4];
    /* 0x0C */ s32 firstArg[4];
} ReqQueue;
extern ReqQueue g_TOMenuQueueA;
extern ReqQueue g_TOMenuQueueB;

extern TOMsgWindow *g_TOMsgWindows[TO_MESSAGE_SLOTS];
extern MenuSlot *g_TOWindows[];

extern s8 g_BtlDoublecastActions;

extern u8 g_MsNativeBuildDateString[];

extern u8 g_TOFreeBuff[];

extern s32 g_TOAddPktEnabled;

typedef struct AlbhedTbl {
    u8 f0;
    u8 letter; /* Al Bhed character code */
    u8 primer; /* bit in g_TOAlbhedFlg: the letter is known */
    u8 f3;
} AlbhedTbl;

#ifdef FFX_MSG_EARLY
extern AlbhedTbl *g_TOFFXToAlbhedTable;
#else
extern AlbhedTbl g_TOFFXToAlbhedTable[];
#endif


extern u8 g_TOMesTextBuildDateString[];

extern u8 g_TOMessageBuildDateString[];

extern u8 *g_TOChangeMacroTablePtr;

extern u8 g_TOWinBuildDateString[];

extern s32 g_TOExeMessageWindowArea;

extern s32 g_TOMessageWindowMode;

extern s32 g_TOLang;

extern s32 g_TOLangSwapFlag;

extern s32 g_TOVideoMode;

extern u8 *g_TOMenuTexAdrs;

extern u8 *g_TOBtlMenuTexAdrs;

extern u8 *g_TOStrTexAdrs;

extern u8 *g_TOIconTexAdrs;

extern u8 *g_TOClutPackAdrs;

extern u8 g_TOSeqSysData[];

extern u8 g_TOSeqMenuData[];

extern u8 g_TOSeqBattleData[];

extern s32 g_TOSwapEnvExecFlag;

extern u8 g_TOMeswinBuildDateString[];

extern s8 g_TODebugPrintFlag;

extern s16 D_003249A8;

extern s8 g_TOBtlStatusWinDisp;

typedef struct InfoWinParam {
    s16 character;
    s16 framesLeft;
    s16 statusIndex, statusCount;
    u16 statusText[38];
    s16 hp, maxHp;
} InfoWinParam;

typedef struct LibraState {
    s16 phase;
    InfoWinParam info;
} LibraState;

extern InfoWinParam g_TOBtlInfoWinParam;
extern LibraState g_TOBtlLibraState;




extern s8 g_TOBtlStatusWinMode;

extern u16 g_TOMenuPadHold;

extern u16 g_TOMenuPadTrigger;

extern u16 g_TOMenuPadRepeat;

extern u16 g_TOMenuPadHold2;

extern u16 g_TOMenuPadTrigger2;

extern u16 g_TOMenuPadRepeat2;

extern s32 g_TOMenuOpenParam;

extern s32 g_TOMenuHelpExtMode;

extern s32 g_TOMenuHelpExtArg;

extern s32 g_BtlGetDataGil;

extern GsAdPacket *g_TkMn2DrawEndMax;

extern u32 g_TkMn2DrawUsedMax;

extern s32 g_TkMn2ListMax;

extern s32 g_TkMn2ListCount;

extern s16 g_TkMn2StatusBGDiff;

extern s16 g_TkMn2StatusBGValue;




void TOSeqDraw(int bank, int layer);

void TODapsInit(void);

extern float g_TOBtlLimitTimerNowTime;

extern float g_TOBtlLimitTimerStartTime;

extern s8 g_TOBtlMainWinFirstOpen;

extern s32 g_TkBtlEndDrawFlag;

extern s16 g_TOScreenWidth;

extern s16 g_TOScreenHeight;

extern s32 g_TkMenuEquipIsArmor;

extern s32 g_TkMn2FontShade0[]; /* 2 entries, [0] is current */

extern s32 g_TkMn2FontShade1[]; /* 2 entries, [0] is current */

extern s32 g_TkMn2FontShade2[]; /* 2 entries, [0] is current */

extern s32 g_TkMn2FontShade3[]; /* 2 entries, [0] is current */

extern s32 g_TkMn2SummonGrowMax;

extern u32 *g_TOPktBuf;

extern sptr g_TOPktBufEnd;

extern sptr g_TOPktBuffKickLimit;

s32 TOGetWordCount(s32 id, u8 *text);
int TOGetWordCountLimit(int id, u8 *text, int limit);
s32 TOTextScrollStepLang(TOMsgWindow *win);
s32 _TOCloseMessageWaitNormal(TOMsgWindow *win);

void *TOAdpSetEnvScreenScissor(void *list);

void *TOAdpSetEnvSubFont(void *list);

void *TOAddPktMenuIcon(void *list, int x, int y, u8 icon);

void *TOAdpBtlIcon(void *list, int icon, int x, int y);

void *TOAdpButtonIcon(void *list, int id, int x, int y);

void *TOAddPktBaseMesFontPlain(void *list, void *text, int x, int y);

void *TOAdpWindowFrameSheet3E00(void *list, int x0, int y0, int x1, int y1);

void *TOAdpWindowFrameSheet3F00(void *list, int x0, int y0, int x1, int y1);

void *TOAddPktMesValue(void *list, int value, int x, int y, int clut);

void *TOAdpValueFontLClutRight(void *list, int value, int x, int y, int clut);

void *TOAddPktBaseMesFont(void *list, void *text, int x, int y, int clut);

void *TOAddPktBaseMesFontL(void *list, int id, void *text, int x, int y);

void *TOAdpShapeDaDb(void *list, int x, int y, int w, int color0, int color1);

void *TOAdpShapeDaDbIconD7(void *list, int x, int y, int w, int color0, int color1);

void *TOAdpShapeDaDbIcon10b(void *list, int x, int y, int w, int color0, int color1);

void *TOAdpShapeDaDbIcon10a(void *list, int x, int y, int w, int color0, int color1);

void *TOAdpMenuIconWeaponName(void *list, int id, int x, int y, int clut);

void *TOAdpMenuIconAbilityName(void *list, int id, int x, int y, int clut);

void *TOAdpMenuIconImportantName(void *list, int id, int x, int y, int clut);

void *TOAdpMenuIconChrName(void *list, int id, int x, int y, int clut);

void *TOAdpValueFontM(void *list, int value, int x, int y, int clut);

void *TOAdpValueFontMClutRight(void *list, int value, int x, int y, int clut);

void *TOAdpValueFont3d80(void *list, int value, int x, int y, int clut);

void *TODrawUIPicture(void *list, int x, int y, int leftColor, int rightColor);

void *TOAddPktMesValueType(void *list, int digits, int value, int x, int y, int clut);

void *TOAdpValueFontLClutRightType(void *list, int digits, int value, int x, int y, int clut);

void *TOAddPktBaseMesFontAlpha(void *list, void *text, int x, int y, int clut, int alpha);

void *TOAddPktBaseMesFontLClut(void *list, int id, void *text, int x, int y, int clut);

void *TOAddPktMesFont1612Grey(void *list, u8 *text, int x, int y, int clut, int inter);

void *TOAdpFaceSprite(void *list, int id, int x, int y, int r, int g, int b, int a);

void *TOAdpFacePlySmnSprite(void *list, int id, int x, int y, int r, int g, int b, int a);

void *TOAdpMovieImage(void *list, int tex, int x, int y, int w, int h);

void *TOAdpBtlIconRGBA(void *list, int icon, int x, int y, u8 r, u8 g, u8 b, u8 a);

void *TOAdpBlackBarXYW(void *list, int a, int b, int c, int d, int e, int f, u8 g);

void *TOAddPktBaseMesFontLClutAlpha(void *list, int id, void *text, int x, int y, int clut, int alpha);

void *TOAdpBtlDamageNumRGBA(void *list, int digit, int x, int y, u8 r, u8 g, u8 b, u8 a);

void *TOAdpShapePartIndexXYWHC2(void *list, int id, int x, int y, int w, int h, int leftColor, int rightColor);

extern Task *g_TOMenuWorldMapTask;

extern Task *g_TkMenuEquipWeaponWindow;

extern Task *g_TkMenuSummonWindow;

extern Task *g_TkMenuLimitWindow;

extern Task *g_TkMenuLimitModeWindow;

void TODrawPlainText(u8 *text, int x, int y, u8 clut, u8 alpha);

void TkMenuDrawThreePartBarH14(int x, int y, int w);

extern s8 g_TOBtlInfoWinOpen;

extern s16 g_TOBtlInfoWinLastTarget;

extern s32 g_TOPktSide;

extern s8 g_TODrawMenuMode2Flag;

extern s16 g_TODrawMenuMode;

void SndStartStream(void);

extern s8 g_TOBtlHelpWinOpenFlag;

extern u8 g_TOBtlHelpMesText[];

extern s16 g_TOBtlCursorQueueCount;

extern TOBtlCursor g_TOBtlCursorQueue[];

void TOInitWindowCallBack(MenuSlot *window);

s32 TOWinGrowRightEnd(MenuSlot *window);

void *TOAdpCursorFlipRGBA(void *list, int x, int y, int flip, u8 r, u8 g, u8 b, u8 a);

void *TOAdpBarCaps(void *list, int x, int y, int w, u8 r, u8 g, u8 b, u8 a);

void *TOAdpThreePartBarH18RGBA(void *list, int x, int y, int w, u8 r, u8 g, u8 b, u8 a);

void *TOAdpButtonIconRGBA(void *list, int id, int x, int y, u8 r, u8 g, u8 b, u8 a);

extern MenuShapeBank g_TOShapeBank0;

extern MenuShapeBank g_TOShapeBank1;

extern MenuShapeBank g_TOShapeBank2;

extern char g_TOBtlWakkaLimitSeqBwakk[];

extern s8 g_TOBtlWakkaLimitWinState;

extern char g_TOBtlWinSeqBclose[];

extern char g_TOBtlAuronLimitSeqBgood[];

int TOSeqCheckTermScene(int bank, const char *name);

extern s32 g_TOMenuOpenFlag;

extern s32 g_TkMenuTutoActive;



void TOMenuClearControlPadBuff(void);

extern GsAdPacket *g_TkMn2DrawCursor;

extern Task *g_TkMenuSummonGrowWindow;

extern char g_TkMenuSummonSeqScene16[];

extern Task *g_TkMenuSummonStatWindow;

/* Title bar that opens to its width; the names are guessed from TOMoveEntry and TOAddPktWindowEntryBar. */
typedef struct Slot16 {
    s16 active;
    s16 x;
    s16 y;
    s16 width;
    s16 drawWidth; /* grows to width */
    s16 frame;
    s16 frameCount;
    s16 keepWidth; /* 1: a move does not start the opening again */
} Slot16;
extern Slot16 g_TOWindowEntries[];

void SetSummonGrowMax(void);

int MsEffectGetCameraBuf(int v);


void MsMoveSplineSet(int v);

extern s8 g_BtlForceActionEndCamera;

int MsEffectSetGuard(int v);

extern char g_TOBtlWinSeqBleftw[];

extern char g_TOBtlWinSeqBleftwlay[];

extern char g_TOBtlWinSeqBrightw[];

extern char g_TOBtlWinSeqBrightwlay[];

extern char g_TOBtlWinSeqBsub[];

extern char g_TOBtlWinSeqBsublay[];

extern char g_TkMenuEquipSeqScene0[];

extern char g_TkMenuEquipSeqScene11[];

extern char g_TkMenuEquipSeqScene20[];

extern s32 g_TOBtlActiveChrMask;

extern s32 D_00690698;

extern u8 D_00690678[];

int TOSeqStartSceneDrawContinue(int bank, const char *name);

extern u8 g_TOMenuAtelActiveFlag;

extern Task *g_TkMenuStatusPageWindowTasks[];

extern s32 g_TkMenuSummonGrowState;

void TOSetNewPageMessage(int id);

typedef struct Ent32 {
    s16 state;     /* names guessed from TOSeqDraw and TOSeqStartScene. 0: free, 1: start, 2: runs, 3: loops, 4: stop */
    s16 keep;      /* 1: stays when all scenes are stopped */
    s16 loop;
    u8 pad6[2];
    char name[0x14];
    s32 scene;     /* handle, see TkMenuGetSceneHandle */
} Ent32;
extern Ent32 g_TOSeqSlots[][8];

typedef struct LimitTimerState {
    s32 state;
    s16 x, y;
    s32 unk08;
    float elapsedFrames;
    float duration, remaining, displayed;
} LimitTimerState;
extern LimitTimerState g_TOBtlLimitTimer;

void TOInitPadData(void);

void TOSetExeMessageWindowArea(int area);

extern s32 g_TOBtlWindowActive;

extern char g_TOBtlLimitWinSeqDum225[];

extern s16 g_TOBtlLimitWinTextY;

extern s32 g_TkMenuSummonCmdCount;


extern R4Ptrs *g_TOMessageWindows[];

void TOOpenWindow(int id);

void TOOpenMessage(int id);

extern char g_TODapsBuf[]; /* text with inline control codes (8 = locate), built by to_daps.c */

extern s16 g_TODapsPosY;

extern s16 g_TODapsBufPos;

extern s16 g_TODapsPosX;

extern char g_TOBtlHelpWinSeqBhline[];

int TOSeqStartSceneNoErase(int bank, const char *name);

extern s32 g_BtlMessageLast;


extern Rec0E g_BtlEndListEntries[];

typedef struct Rec12 {
    s16 active; /* names guessed from TODrawNumberQueue */
    s16 h2;
    s16 x;
    s16 y;
    s32 value;
} Rec12;
extern Rec12 g_TONumberQueue[];

extern s32 g_TONumberQueueCount;

extern u8 *g_BtlEndMessagePrev;

extern u8 *g_BtlEndMessage;

extern s16 g_BtlEndFadeTicker;

extern s32 g_BtlEndSpoilWeaponTop;

extern s32 g_TkBtlEndSpoilWeaponCursor[];

extern u16 *g_BtlEndSaveWeaponList;


void _TOBtlGetMainPad(BattleMenuWindow *window);

extern u32 g_TkBtlEndGilStep;

extern u32 g_BtlEndGilLeft;

extern s32 g_TkMenuEquipFade;

extern s32 g_TkMenuEquipListOpen;

void TkMn2GetStatusWeaponMesPos(s16 *dst, int shifted);



void AtelCommonSetUp(int ctrl_id, u8 *actorWork, ScrBlobQ *bin, AtelTextEntry *messages, int scriptFlags, AtelDbgWork *dbg);

#endif
