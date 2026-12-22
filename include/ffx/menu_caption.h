#ifndef FFX_R4_H
#define FFX_R4_H

/* Declarations for the 0x1EE1C8-0x21E178 chunks (r4). */

#include "common.h"
#include "ffx/dma_channel.h"
#include "ffx/types.h"
#include "ffx/globals.h"
#include "ffx/funcs.h"
#include "ffx/menu_queue.h"

typedef struct MenuFont {
    u8 *pixels;
    u8 *widths;
    u32 w8;
    s16 width;
    s16 height;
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

typedef struct R4Pmode {
    u64 en1 : 1;
    u64 en2 : 1;
    u64 crtmd : 3;
    u64 mmod : 1;
    u64 amod : 1;
    u64 slbg : 1;
    u64 alp : 8;
    u64 pad : 48;
} R4Pmode;

#define GS_PMODE (*(volatile u64 *)0x12000000) /* volatile: GS PMODE (HW MMIO) */

typedef struct R4Obj {
    s32 w[0x20]; /* DEBT(NAME): 0x206EB0 indexes it as w[i - 19] */
} R4Obj;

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
extern R4Obj *g_TOMacroDic[];
extern SysVt *g_TOCdLib;
extern DmaChannel *g_TODmaChannel;

s8 Native_70cf_btlGetReverbe(void);
float Native_70f0_btlGetCameraCount(void);
u8 *TOGetFontImageAdrs(int i);
u8 *TOGetFontWidthTblAdrs(int i);
void TODrawFontStringEx(u8 *s, s16 x, s16 y, int a);
void TODrawFontString(u8 *s, s16 x, s16 y);
void TOBtlHideSimpleHelpMes(int i);
void TOBtlCloseSimpleHelpMes(void);
void TOBtlCloseSignWindow(void);
void TOFuncPadMessageNewPage(int id);
u8 *TOGetAbilityName(int a);
int TODVDFileReadPoll(void);
void TOSetScreenWH(s16 a, s16 b);
void TOInitScreen(void);
void TOSetPolyG4A_XYWH(R4Quad *q, int x, int y, int w, int h);
void TOSetPolyG4A_XY4(R4Quad *q, int x0, int y0, int x1, int y1);
/* display-list builders: first argument is the write cursor (g_TOPktCursor), returned advanced */
void *TOAddPktBaseMesFontLClutTypeRGBA(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i, int j);
void *TOAddPktMesFontLRGBA(void *list, u8 *a, int b, int c, int d, int e, int f, int g, int h);
void *TOAddPktMesFontLKeyRGBA(void *list, int a1, u8 *s, int x, int y, int style, int r, int g, int b, int a);
void *TOAddPktMesFontL(void *list, u8 *a, int b, int c);
void *TOAddPktMesFontLStyle(void *list, void *a, int b, int c, int d);
void *TOAddPktMesFontLStyleAlpha(void *list, u8 *a, int b, int c, int d, int e);
void *TOAddPktMesFontLKey(void *list, int a, u8 *b, int c, int d);

extern s8 g_TOMsgSelectBufA7Cursor;
extern char g_TODapsIntegerFmt[];

void *TOMenuDrawChrHpMpPlate(void *list, int a, int b, int c, int d);
void *TOMenuDrawChrNamePlate(void *list, int a, int b, int c, int d);
void *TOMenuDrawChrHpMpPlateStd(void *list, int a, int b, int c);
void *TOMenuDrawChrNamePlateStd(void *list, int a, int b, int c);
void *TOAddPktMesFontLKeyStyle(void *list, int a, u8 *b, int c, int d, int e);
void *TOAddPktMesFontLKeyStyleAlpha(void *list, int a, u8 *b, int c, int d, int e, int f);
void *TOAddPktBaseMesFontLClutRGBA(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i);
void *TOAddPktBaseMesFontLClutRGBA_copy(void *list, int a, void *b, int c, int d, int e, int f, int g, int h, int i);
int _TOOpenMessageNoWaitNormal(MenuCmd *m);
int TOGetTableKind(int a);
void TODapsString(char *s);
void TOBtlSetLimitTimerDuration(float f);

float TOEaseOutSquare(int a, int b);
void TOSetMessageArea(int i, int x, int y, int w, int h);
void TOSetWindowRect(int i, int x, int y, int w, int h);
int TOGetInternationalBaseDicType(void);
void TOSetEnvMovieMessage(void);
u16 *MenuScene_TrackJump(u16 *pc, MenuTrack *a, u8 *root, int pos, s32 *ofs, int flag);
void TOBtlSetTargetCallback(BattleMenuWindow *o);
int TOWaitBtlWinStart(BattleMenuWindow *o);
void TOBtlInitSimpleHelpMes(int i);
void TOMkpButtonIconCode(u8 *s, int b, int c);
int TOIsMessageStatus3Pressed(int a);

int TOOpenBtlWinTarget(BattleMenuWindow *window);
int TOWaitBtlWinMain(BattleMenuWindow *o);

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
#define GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm) \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) | ((u64)(dbw) << 48) | ((u64)(dpsm) << 56))
#define GS_SET_FRAME(fbp, fbw, psm, fbmsk) ((u64)(fbp) | ((u64)(fbw) << 16) | ((u64)(psm) << 24) | ((u64)(fbmsk) << 32))

u8 *TOSkipCode(u8 *s);
int TOGetGroup(u8 c);
int TOOpenPktbuff(void);
void TONumberQueuePush(int a, int b, int c);
MenuScene *TkMenuIsStartScene(int a, int idx);
MenuScene *TkMenuIsTermScene(int a, int idx);
u16 *MenuScene_TrackAdvance(u16 *pc, MenuTrack *a, int op, int flag);
int Native_710e_btlGetWakkaLimitSkill(void);
void *TOAddPktBaseMesFontPlain(void *list, void *a, int b, int c);
void TOMkpMenuIconCommandName(int a, int b, int c, int d);
void TOMkpMenuIconItemName(int a, int b, int c, int d);
int TOControlWindow(int i);
extern u8 g_TkMenuSceneOpLengthTable[];

void *TOAddPktMenuIconRGBA(void *list, int a, int b, u8 c, u8 d, u8 e, u8 f, u8 g);
void *TOAddPktBaseMesFontRGBA(void *list, void *a, int b, int c, int d, int e, int f, int g, int h);
void *TOAdpStrFontMCode(void *list, u8 *s, int b, int c, int d, int e, int f, int g, int h);
void TOMkpStrFontMCode(u8 *a, int b, int c);
void *TOAdpStrFontM(void *list, char *s, int b, int c, int d, int e, int f, int g, int h);
void TOMkpEasyStrFontM(char *a, int b, int c);
void *TOAdpFontM_ASCII(void *list, char *s, int b, int c, int d, int e, int f, int g, int h);
void TOMkpFontM_ASCII(char *a, int b, int c);
void *TODrawFont3d80String(void *list, char *s, int b, int c, int d, int e, int f, int g, int h);
void TOMkpFont3d80String(char *a, int b, int c);
void *TODrawFont3d80SmallString(void *list, char *s, int b, int c, int d, int e, int f, int g, int h);
void TOMkpFont3d80SmallString(char *a, int b, int c);
void TOMkpShapeXYC2(int a, int b, int c, int d, int e);
void TOMkpStrFontMCodeColour(u8 *a, int b, int c, int d);
void TOMkpStrFontMCodeAlpha(u8 *a, int b, int c, int d, int e);
void TOMkpStrFontM(char *a, int b, int c, int d);
void TOMkpStrFontMAlpha(char *a, int b, int c, int d, int e);
void TOMkpFont3d80StringColour(char *a, int b, int c, int d);
void TOMkpFont3d80StringAlpha(char *a, int b, int c, int d, int e);
void TOMkpFont3d80SmallStringColour(char *a, int b, int c, int d);
void TOMkpFont3d80SmallStringAlpha(char *a, int b, int c, int d, int e);
void TOMkpShapeXYWHC2(int a, int b, int c, int d, int e, int f, int g);
void TOMkpBaseMesFontRGBA(void *a, int b, int c, int d, int e, int f, int g, int h);
void TOMkpStrFontMCodeRGBA(u8 *a, int b, int c, int d, int e, int f, int g, int h);
void TOMkpStrFontMRGBA(char *a, int b, int c, int d, int e, int f, int g, int h);
void TOMkpFont3d80StringRGBA(char *a, int b, int c, int d, int e, int f, int g, int h);
void TOMkpFont3d80SmallStringRGBA(char *a, int b, int c, int d, int e, int f, int g, int h);
void TOMkpBaseMesFontLClutRGBA(int a, void *b, int c, int d, int e, int f, int g, int h, int i);

extern u8 *g_TOTextureImage;
u8 *MsBattleGetFontAddress(void);

#endif

int MsSetChrEffect8(int a, int b, int c, int d);
int MsComBufAdd(int a, int b, int c);
int MsMagicEffectStart(int id, int v);
int MsCheckStartEffect(int id, int v);
extern char g_AtelTestPrintMsg[];
int func_002EF240(char *fmt, ...);
float MsGetChrCamWidth(int id);
extern const WindowCallbacks g_TOWindowCallbacks[13];
extern u8 g_TOBtlLuluLimitThresholdTbl[];
void TOSeqClearSlots(void);
void TOSeqInitParam(void);
int TOControlMessage(int i);

u16 *TOGetSaveWindow(int a, int b, s32 *out);
void TOSeqInitScene(int a);

/* No stdarg.h with this compiler: the register save area of a0..t3 ends where the stack arguments begin, so the
   first variadic argument lives 7 slots below __builtin_next_arg(). */
#define R4_VA_START(ap, last) ((ap) = (char *)__builtin_next_arg(last) - 56)
/* The same with the argument list type of the compiler, for hosts with another calling convention. */
#if defined(_R5900) || defined(__R5900__)
typedef char *R4VaList;
#define R4_VA_LIST_START(ap, last) R4_VA_START(ap, last)
#else
typedef __builtin_va_list R4VaList;
#define R4_VA_LIST_START(ap, last) __builtin_va_start(ap, last)
#endif
int func_002F46B0(char *buf, char *fmt, R4VaList ap);

int TOSeqGetSceneStatus(int i, const char *name);
int TOSeqHasScene(int i, const char *name);

/* Same packet writers on an explicit list pointer (builders that take and return the cursor). */
#define GIFP_AD(p, data, reg) \
    { \
        (p)->ul64[0] = (data); \
        (p)->ul64[1] = (reg); \
        (p)++; \
    }
#define GIFP_AD_TAG(p, nloop) GIFP_AD(p, 0x1000000000008000UL | (nloop), 0xE)
extern char g_TOFmtDecimal[];
void *TOAdpFontMCode(void *list, u8 *s, int x, int y, int a, int b, int c, int d, int e);
void *TODrawFont3d80Glyph(void *list, char *s, int b, int c, int d, int e, int f, int g, int h);

void TOBtlSetLibraWindowParam(int v);
void TOBtlDrawChangeSeqAnm0(int a, int b, int c);
void *TOAdpStrFontS(void *list, void *p, int a, int b, int c);
void TONumberFontString(const char *s, u8 *d);
extern char g_TOSeqPrimMesTestStr[];
typedef struct R4Rgb3 {
    s8 c[3];
} R4Rgb3; /* DEBT(NAME) */
extern R4Rgb3 D_00571140;

/* Message window object. DEBT(NAME): guessed from use */
typedef struct R4Msg {
    u8 pad00[0x0C];
    s16 hC;
    s16 hE;
    u8 pad10[0x0C];
    s16 h1C;
} R4Msg;

#define R4PT(i) (D_0068F0A8[i])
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
int TOCheckBtlCommandTarget(int a, int b);
void *TOAdpShapePair(void *list, int a, int b, int c, int d, int e, u32 f, u32 g);
void *TOAdpMenuSheetCell(void *list, int a, int b, int c, u32 d);
extern s32 g_TOSwapEnvMenuState;
extern s32 g_TOSwapEnvMenuLanguage;
extern s32 g_TOSwapEnvMenuDone;


void TOMkpShapeXY(int a, int b, int c);
int TOGetFFXVideoMode(void);
s32 _TOInitMessageWaitNormal(MenuCmd *win);

extern s32 D_003249B4;
extern s32 g_TOBtlPadScrollStart;

/* Glyph metrics filled by TOFontGlyphSprite. DEBT(NAME): guessed from use */
typedef struct R4CharInfo {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    s16 h10;
    s16 h12;
    u8 pad14[2];
    s16 h16;
    u8 pad18[8];
} R4CharInfo;

void _TOMakePktFont1612Font(TextItem *it, R4CharInfo *glyph);
void _TOMakePktFont1612Shadow(TextItem *it, R4CharInfo *glyph);
void _TOMakePktFont1612Edge(TextItem *it, R4CharInfo *glyph);

u8 *TOFontGlyphSprite(u8 *s, R4CharInfo *out);

extern CtbSlideSteps g_TOBtlCtbAnimInSteps, g_TOBtlCtbAnimOutStepsX;

typedef struct R4Fx {
    s32 on;
    s16 x4;
    s16 x6;
    s32 w8;
    s32 wC;
    float f10;
    float f14;
    float f18;
} R4Fx;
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
void TOValueToMesFontL(int a, void *out, int c);

int MsSetCommonEffect7(int id, int b, int c);
int MsSetCommonEffect8(int id, int b, int c);
float MsGetChrTargetDir(int id, float a);
float MsNearRag(float a, float b);
int MsGetChrDir(int id, float *out);
