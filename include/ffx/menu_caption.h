#ifndef FFX_R4_H
#define FFX_R4_H

/* Declarations for the 0x1EE1C8-0x21E178 chunks (r4). */

#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/gs_image.h"
#include "ffx/menu_queue.h"

/* JP always uses Japanese text. Early localized releases select it by language. */
#ifdef FFX_TARGET_JP
#define TO_USE_JAPANESE_FONT() 1
#elif defined(FFX_MSG_EARLY)
#define TO_USE_JAPANESE_FONT() (FFXGetLang() == 0)
#else
#define TO_USE_JAPANESE_FONT() (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 0)
#endif

/* Cross and circle swap places in the English mode of the Japanese release
 * and in the two Asian locales of the International release. */
#ifdef FFX_MSG_EARLY
#define TO_SWAP_PAD_ICONS() 0
#elif defined(FFX_TARGET_INTL)
#define TO_SWAP_PAD_ICONS() ((TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 1) || \
                             TOGetFFXLang() == 0x11 || TOGetFFXLang() == 0x12)
#else
#define TO_SWAP_PAD_ICONS() (TOGetFFXLang() == 0 && MsGetSaveConfigEnglish() == 1)
#endif

typedef struct MenuFont {
    u8 *pixels;
#ifndef FFX_MSG_EARLY
    u8 *widths;
    u32 pixelSize; /* bytes */
    s16 width;
    s16 height;
#else
    u32 pixelSize;
    s32 width, height;
#endif
} MenuFont;

typedef struct MenuCaption {
    s32 visible;
    s32 font;
    u8 *text;
    s16 width;
    s16 height;
} MenuCaption;

/* Track command positions count 16-bit words. */
typedef struct MenuTrack {
    s32 idAndFlags;
    u16 remainingFrames;
    s16 duration;
    u16 position;
    u16 previousPosition;
    s16 waitTrack; /* -1 until the referenced track is found */
    u16 loopStart;
    s16 loopCount;
    u8 pad12[2];
} MenuTrack;

/* GS register PMODE as a whole and by fields */
typedef union R4Pmode {
    u64 word;
    struct {
        u8 en1 : 1;
        u8 en2 : 1;
        u8 crtmd : 3;
        u8 mmod : 1;
        u8 amod : 1;
        u8 slbg : 1;
        u8 alp;
        u8 pad[6];
    } bits;
} R4Pmode;

#define GS_PMODE (*(volatile u64 *)0x12000000) /* volatile: GS PMODE (HW MMIO) */

typedef struct MacroDic {
    s32 sections[0x20]; /* addresses; section n belongs to text code 19 + n, see MacroDic_Section */
} MacroDic;

typedef struct R4Vt { /* view of the SysVt of GetCD */
    int (*f0)();
    u8 pad04[4];
    int (*fn8)(int);
    u8 pad0C[4];
    int (*f10)();
    int (*f14)();
} R4Vt;

typedef struct R4Quad {
    s16 x[4];
    s16 y[4];
    u8 r[4]; /* per-corner colour */
    u8 g[4];
    u8 b[4];
    u8 a[4];
} R4Quad;

typedef struct R4Pair {
    s16 on;
    s16 val;
} R4Pair;

extern s8 *g_BtlVoiceEvent;
extern s32 g_BtlFramesSinceAction;
extern MenuFont g_TOFonts[];
extern MenuCaption g_TOBtlSimpleHelpMes[];
extern MenuSceneBank *g_TkMenuSceneBankTable[8];
extern MacroDic *g_TOMacroDic[];
extern SysVt *g_TOCdLib;
extern DmaChannel *g_TODmaChannel;

s8 Native_70cf_btlGetReverbe(void);
float Native_70f0_btlGetCameraCount(void);
u8 *TOGetFontImageAdrs(int font);
u8 *TOGetFontWidthTblAdrs(int font);
void TODrawFontStringEx(u8 *text, s16 x, s16 y, int clut);
void TODrawFontString(u8 *text, s16 x, s16 y);
void TOBtlHideSimpleHelpMes(int index);
void TOBtlCloseSimpleHelpMes(void);
void TOBtlCloseSignWindow(void);
void TOFuncPadMessageNewPage(int id);
u8 *TOGetAbilityName(int id);
void TOSetScreenWH(s16 w, s16 h);
void TOInitScreen(void);
void TOSetPolyG4A_XYWH(R4Quad *quad, int x, int y, int w, int h);
void TOSetPolyG4A_XY4(R4Quad *quad, int x0, int y0, int x1, int y1);
/* display-list builders: first argument is the write cursor (g_TOPktCursor), returned advanced */
void *TOAddPktBaseMesFontLClutTypeRGBA(void *list, int id, void *text, int x, int y, int clut, int fontMode, int r, int g, int b, int a);
void *TOAddPktMesFontLRGBA(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int a);
void *TOAddPktMesFontLKeyRGBA(void *list, int id, u8 *text, int x, int y, int clut, int r, int g, int b, int a);
void *TOAddPktMesFontLStyle(void *list, void *text, int x, int y, int clut);

extern s8 g_TOMsgSelectBufA7Cursor;
extern char g_TODapsIntegerFmt[];

void *TOMenuDrawChrHpMpPlateStd(void *list, int chr, int x, int y);
void *TOMenuDrawChrNamePlateStd(void *list, int chr, int x, int y);
void *TOAddPktMesFontLKeyStyle(void *list, int id, u8 *text, int x, int y, int clut);
void *TOAddPktMesFontLKeyStyleAlpha(void *list, int id, u8 *text, int x, int y, int clut, int alpha);
void *TOAddPktBaseMesFontLClutRGBA_copy(void *list, int id, void *text, int x, int y, int clut, int r, int g, int b, int a);
int _TOOpenMessageNoWaitNormal(TOMsgWindow *win);
void TODapsString(char *text);
void TOBtlSetLimitTimerDuration(float seconds);

float TOEaseOutSquare(int step, int count);
void TOSetMessageArea(int id, int x, int y, int w, int h);
void TOSetWindowRect(int id, int x, int y, int w, int h);
u16 *MenuScene_TrackJump(u16 *pc, MenuTrack *track, u8 *root, int position, s32 *commands, int savePrevious);
void TOBtlSetTargetCallback(BattleMenuWindow *window);
int TOWaitBtlWinStart(BattleMenuWindow *window);
void TOBtlInitSimpleHelpMes(int index);
void TOMkpButtonIconCode(u8 *code, int x, int y);
int TOIsMessageStatus3Pressed(int id);

int TOOpenBtlWinTarget(BattleMenuWindow *window);
int TOWaitBtlWinMain(BattleMenuWindow *window);

extern int g_TODrawFbp;

/* The display-list cursor g_TOPktCursor is advanced one 16-byte quadword at a time; packet words are stored through the
 * Qword union (types.h), so GIF_CUR() is the quadword the next store goes to. */
#define GIF_CUR() ((Qword *)g_TOPktCursor)
#define GIF_NEXT() (g_TOPktCursor = GIF_CUR() + 1)

/* one GIF A+D entry: register data, register address. Plain braces on purpose: a do { } while (0) wrapper changes the
 * instruction scheduling of the functions that use it. */
#define GIF_AD(data, reg) \
    { \
        GIF_CUR()->ul64[0] = (data); \
        GIF_CUR()->ul64[1] = (reg); \
        GIF_NEXT(); \
    }

/* GIF tag for NLOOP entries, EOP set, packed A+D */
#define GIF_AD_TAG(nloop) \
    { \
        GIF_CUR()->ul64[0] = 0x1000000000008000UL | (nloop); \
        GIF_CUR()->ul64[1] = 0xE; \
        GIF_NEXT(); \
    }

/* GS register values (same shape as the SCE_GS_SET_xxx macros) */
#define GS_SET_SCISSOR(x0, x1, y0, y1) ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define GS_SET_FRAME(fbp, fbw, psm, fbmsk) ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))

int TOGetGroup(u8 code);
void TONumberQueuePush(int x, int y, int value);
MenuScene *TkMenuIsStartScene(int bank, int handle);
MenuScene *TkMenuIsTermScene(int bank, int handle);
u16 *MenuScene_TrackAdvance(u16 *pc, MenuTrack *track, int op, int savePrevious);
int Native_710e_btlGetWakkaLimitSkill(void);
void TOMkpMenuIconCommandName(int id, int x, int y, int clut);
int TOControlWindow(int id);
extern u8 g_TkMenuSceneOpLengthTable[];

void *TOAddPktMenuIconRGBA(void *list, int x, int y, u8 icon, u8 r, u8 g, u8 b, u8 a);
void TOMkpStrFontMCode(u8 *text, int x, int y);
void *TOAdpStrFontM(void *list, char *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpEasyStrFontM(char *text, int x, int y);
void *TOAdpFontM_ASCII(void *list, char *text, int x, int y, int clut, int r, int g, int b, int alpha);
void TOMkpFontM_ASCII(char *text, int x, int y);
void *TODrawFont3d80String(void *list, char *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpFont3d80String(char *text, int x, int y);
void *TODrawFont3d80SmallString(void *list, char *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpFont3d80SmallString(char *text, int x, int y);
void TOMkpShapeXYC2(int id, int x, int y, int leftColor, int rightColor);
void TOMkpStrFontMCodeColour(u8 *text, int x, int y, int clut);
void TOMkpStrFontMCodeAlpha(u8 *text, int x, int y, int clut, int alpha);
void TOMkpStrFontM(char *text, int x, int y, int clut);
void TOMkpStrFontMAlpha(char *text, int x, int y, int clut, int alpha);
void TOMkpFont3d80StringAlpha(char *text, int x, int y, int clut, int alpha);
void TOMkpFont3d80SmallStringColour(char *text, int x, int y, int clut);
void TOMkpFont3d80SmallStringAlpha(char *text, int x, int y, int clut, int alpha);
void TOMkpBaseMesFontRGBA(void *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpStrFontMCodeRGBA(u8 *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpStrFontMRGBA(char *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpFont3d80StringRGBA(char *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpFont3d80SmallStringRGBA(char *text, int x, int y, int clut, int r, int g, int b, int a);
void TOMkpBaseMesFontLClutRGBA(int id, void *text, int x, int y, int clut, int r, int g, int b, int a);

extern u8 *g_TOTextureImage;
u8 *MsBattleGetFontAddress(void);

int MsSetChrEffect8(int a, int b, int c, int d);
int MsComBufAdd(int a, int b, int c);
int MsMagicEffectStart(int id, int v);
int MsCheckStartEffect(int id, int v);
extern char g_AtelTestPrintMsg[];
float MsGetChrCamWidth(int id);
extern const WindowCallbacks g_TOWindowCallbacks[13];
extern u8 g_TOBtlLuluLimitThresholdTbl[];
void TOSeqClearSlots(void);
void TOSeqInitParam(void);
int TOControlMessage(int id);

u16 *TOGetSaveWindow(int chr, int kind, s32 *out);

#include "ffx/varargs.h"
#define R4_VA_START(ap, last) VA_START_SLOTS(ap, last, 7)
int vsprintf(char *buf, char *fmt, va_list ap);

int TOSeqGetSceneStatus(int bank, const char *name);
int TOSeqHasScene(int bank, const char *name);

/* Same packet writers on an explicit list pointer (builders that take and return the cursor). */
#define GIFP_AD(p, data, reg) \
    { \
        (p)->ul64[0] = (data); \
        (p)->ul64[1] = (reg); \
        (p)++; \
    }
#define GIFP_AD_TAG(p, nloop) GIFP_AD(p, 0x1000000000008000UL | (nloop), 0xE)
extern char g_TOFmtDecimal[];
void *TOAdpFontMCode(void *list, u8 *text, int x, int y, int clut, int r, int g, int b, int alpha);
void *TODrawFont3d80Glyph(void *list, char *text, int x, int y, int clut, int r, int g, int b, int alpha);

void TOBtlSetLibraWindowParam(int chr);
void TOBtlDrawChangeSeqAnm0(int chr, int x, int y);
void *TOAdpStrFontS(void *list, u8 *text, int x, int y, int clut);
void TONumberFontString(const char *text, u8 *out);
extern char g_TOSeqPrimMesTestStr[];
/* TOBtlPadScrollUp and TOBtlPadScrollDown copy {5, 4, 5} to the stack.
 * Neither routine reads the local copy. */
typedef struct BtlPadScrollData {
    s8 values[3];
} BtlPadScrollData;
extern BtlPadScrollData g_TOBtlPadScrollData;

#define R4PT(i) (g_TOMessageWindows[i])
void TOFuncPadMessageSelect(int id);

extern BattleMenuWindow g_TOBtlMenuWindowStack[8];

typedef struct BattleCursorSave {
    s16 isTarget;
    s16 selectionCount;
    s16 selectedRows[4];
    u16 selectedItems[4];
    u16 commandId;
    s16 top;
    s16 targetSide;
    s16 targetMode;
    s32 targetMask;
    s16 cursor;
    s16 h22;
} BattleCursorSave;

extern u8 g_TOBtlCursorMemorySetFlags[18];
extern BattleCursorSave g_TOBtlCursorSaveTable[18][10];

/* Target selection and its saved copy. Groups 0..19 are allies, 20..27 enemies. */
typedef struct BattleTargetSelection {
    s16 owner;
    u16 commandId;
    s32 allyMask;
    s32 enemyMask;
    s32 participantMask;
    s32 groupMode;
    s32 groups[0x1C];
    u32 cursorMask;
    s32 event1Mask;
    s32 event0Mask;
    u32 preferredSideMask;
    u32 switchSideMask;
    u32 aliveMask;
    u32 rangeMask;
    u32 eventMask;
    s32 eligibleMask;
    s32 selectedMask;
    s16 allyCount;
    u8 padAE[2];
    s32 allyGroups[20];
    s16 enemyCount;
    u8 pad102[2];
    s32 enemyGroups[8];
    u16 selectedId;
    s16 groupCount;
    s32 *activeGroups;
    s16 cursor;
    s16 canSwitchSide;
    s16 side;
    s16 previousCursor;
} BattleTargetSelection;
extern BattleTargetSelection toTarget __attribute__((aligned(8)));
extern BattleTargetSelection g_TOBtlSavedTargetSelection __attribute__((aligned(8)));
extern s8 g_BtlActionDepth;
int TOCheckBtlCommandTarget(int owner, int commandId);
void *TOAdpMenuSheetCell(void *list, int cell, int x, int y, u32 color);
extern s32 g_TOSwapEnvMenuState;
extern s32 g_TOSwapEnvMenuLanguage;
extern s32 g_TOSwapEnvMenuDone;


int TOGetFFXVideoMode(void);
s32 _TOInitMessageWaitNormal(TOMsgWindow *win);

extern s32 g_TOBtlPadScrollKeepStart;
extern s32 g_TOBtlPadScrollStart;

/* TextItem.fontMode selects the passes in TOMakePktFont1612. */
enum { TO_FONT_SHADOW = 0, TO_FONT_EDGE = 1, TO_FONT_ITALIC = 3 };

/* One character of a font texture, filled by TOFontGlyphSprite and TOGetFontInfo. */
typedef struct TOGlyphInfo {
#ifdef FFX_MSG_EARLY
    u16 tbp;
    u8 psm;
    u8 clut;
    u16 u0, v0, u1, v1;
    u8 width, height;
    s8 offsetY;
    u8 marks;
#else
    s16 tbp;
    s16 psm;
    s16 clut; /* each cell holds two glyphs, which the palette separates */
    s16 u0;
    s16 v0;
    s16 u1;
    s16 v1;
    s16 offsetY; /* on the screen */
    s16 width;
    s16 height;
    u8 pad14[2];
    s16 marks; /* 1 or 2: TOAdpGlyphDraw adds a mark above the glyph; 8 selects the second palette */
    u8 pad18[8];
#endif
} TOGlyphInfo;

/* The earliest releases drew text using fixed EE scratchpad buffers. */
#if defined(FFX_TARGET_JP) || defined(FFX_TARGET_OPM)
#define g_TOGlyphInfo (*(TOGlyphInfo *)0x70000000)
#define g_TOTextItem (*(TextItem *)0x70000100)
#else
extern TOGlyphInfo g_TOGlyphInfo;
extern TextItem g_TOTextItem;
#endif

void _TOMakePktFont1612Font(TextItem *it, TOGlyphInfo *ci);
void _TOMakePktFont1612Shadow(TextItem *it, TOGlyphInfo *ci);
void _TOMakePktFont1612Edge(TextItem *it, TOGlyphInfo *ci);

#ifdef FFX_MSG_EARLY
u8 *TOGetFontInfo12(u8 *text, void *out);
#endif
u8 *TOFontGlyphSprite(u8 *text, TOGlyphInfo *out);

extern CtbSlideSteps g_TOBtlCtbAnimInSteps, g_TOBtlCtbAnimOutStepsX;

extern char g_TOBtlLimitTimerSeqDum201[];

/* Both damage renderers consume this queue. Writers cap the count at 63. */
typedef struct BattleDamageGlyph {
    s16 x;
    s16 y;
    s32 w4;
    s32 code;
    V4Rgba4 color;
} BattleDamageGlyph;

extern BattleDamageGlyph g_TOBtlDamageGlyphs[64];
extern s16 g_TOBtlDamageGlyphCount;
void TOValueToMesFontL(int value, void *out, int width);

int MsSetCommonEffect7(int id, int b, int c);
int MsSetCommonEffect8(int id, int b, int c);
float MsGetChrTargetDir(int id, float a);
float MsNearRag(float a, float b);
int MsGetChrDir(int id, float *out);

#endif
