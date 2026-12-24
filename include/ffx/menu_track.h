#ifndef FFX_T4_H
#define FFX_T4_H

void TOBtlStartLimitTimer(void);
void TOBtlStopLimitTimer(void);
void TOBtlStandbyLimitTimer(void);
float TOBtlGetLimitTimerNowTime(void);
float TOBtlGetLimitTimerStartTime(void);

int memcmp(const void *a, const void *b, int n);
void *memmove(void *dst, const void *source, int count);

/* stick-rotation patterns (c_21A660): copied from the rodata object; the original was likely a local
   initialiser, which would put a gcc .rodata block into a switch chunk */
typedef struct DirSeq8 {
    s8 d[8];
} DirSeq8;
extern DirSeq8 g_TOBtlLuluLimitClockwiseSeq;
extern DirSeq8 g_TOBtlLuluLimitCounterClockwiseSeq;
extern char g_TOBtlLimitWinSeqDum225[];
extern char g_TOBtlAuronLimitSeqDum217[];
extern char g_TOBtlLuluLimitSeqDum209[];
extern char g_TOBtlLuluLimitSeqDum210[];
extern char g_TOBtlLuluLimitSeqDum211[];
extern char g_TOBtlLuluLimitSeqDum212[];
extern char g_TOBtlLuluLimitSeqBlulu[];
extern char g_TOBtlLuluLimitSeqBlulu2[];
extern char g_TOBtlLuluLimitSeqBgoodl[];

float NkzGetAuronLimitTime(int i);
float NkzGetTidusLimitTime(int i);
float NkzGetLuluLimitTime(int i);
void NkzSetLuluLimitTbl(int kind);
int NkzGetTidusLimitCursorSpeed(int i);
int NkzGetTidusLimitTargetWidth(int i);
extern char g_TOBtlTidusLimitSeqDum202[];
extern char g_TOBtlTidusLimitSeqDum2021[];
extern char g_TOBtlTidusLimitSeqDum203[];

extern s16 g_TOBtlWindowLayoutPosX; /* default list position */
extern s16 g_TOBtlWindowLayoutPosY;
extern s16 g_TOBtlWindowMinWidth; /* minimum frame right edge */
void TOBtlScanCommandWH(BattleMenuWindow *window);

extern int g_TOBtlWinFrameColor0;
extern int g_TOBtlWinFrameColor1;
void TOMkpMenuIcon(int x, int y, int icon);
void TOMkpMesValueType(int digits, int value, int x, int y, int clut);
void TOMkpScrollBar(int x, int y, int w, int h, int total, int page, int pos);
int MsGetCommandMP(int owner, BattleActionData *ent);
int TOCheckBtlCommandUse(int owner, int item);

/* boot/load sequencer of c_20B6A8 */
extern s32 g_TOSwapEnvNBState; /* step */
extern s32 g_TOSwapEnvLanguage;
extern s32 g_TOSwapEnvDone; /* done flag */
extern s32 g_TOSwapEnvBattleReadIdx;
extern u8 g_TOChangeMacroBuf[];
extern u8 g_TOSjisConvTable[];
extern char g_TOSwapEnvReadStateFmt[];
extern char g_TOSwapEnvCountFmt[];
void *TOGetFFXToAlbhedTblAdrs(void);
void TOSeqInitAllScene(int bank);
void TODapsSetPos(int x, int y);

void TODapsPrintf(char *fmt, ...);

/* 2D draw primitive keyframe (c_20E7E0); the low 11 bits of the flags select the kind:
   4 TOSeqDrawRect, 5 TOMkpUiPrimLine, 6 TOMakePktSeqPrimLayout, 7 TOMakePktSeqPrimMes, 10 TOMakePktSeqPrimFunc.
   p16, p18 and p1E are blended like the others, but nothing reads the result. */
typedef struct UiPrim {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 arg; /* not used */
    /* 0x04 */ u32 col0; /* RGBA, one byte per channel */
    /* 0x08 */ u32 col1;
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
    /* 0x10 */ s16 x2; /* rectangle: width, line: end point, layout: scale in percent */
    /* 0x12 */ s16 y2; /* height, end point or scale */
    /* 0x14 */ union {
        s16 s;
        u16 u;
    } layout; /* window layout, from 0xC8 with other banks */
    /* 0x16 */ s16 p16;
    /* 0x18 */ s16 p18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ s16 anim; /* for TOBtlDrawChangeSeqAnm0 */
    /* 0x1E */ s16 p1E;
} UiPrim;

#define UI_PRIM_KIND 0x7FF
#define UI_PRIM_EASE 0x7000 /* easing of the blend, see MenuScene_KeyEase */
#define UI_PRIM_SCREEN 0x8000 /* add the screen offset g_TkMenuSceneOffsetX/g_TkMenuSceneOffsetY */

/* blend between key values v and w: t == 1 gives v */
#define UI_LERP(v, w, t) ((w) == (v) ? (v) : (int)((w) * (1.0f - (t)) + (v) * (t)))

extern s32 g_TkMenuSceneOffsetX; /* screen offset x */
extern s32 g_TkMenuSceneOffsetY; /* screen offset y */
void TOSeqDrawRect(UiPrim *prim);
void TOMkpUiPrimLine(UiPrim *prim);
void TOMakePktSeqPrimLayout(UiPrim *prim);
void TOMakePktSeqPrimMes(UiPrim *prim);
void TOMakePktSeqPrimFunc(UiPrim *prim);

/* group of animation tracks: count, then the tracks */
typedef struct MenuTrackGroup {
    s32 count;
    MenuTrack tracks[0];
} MenuTrackGroup;

void MenuScene_KeyLerp(u16 flags, UiPrim *from, UiPrim *to, float ratio);
float cosf(float x);
float MenuScene_KeyEase(u16 mode, int remaining, int duration);

/* window frame metrics, indexed by R4Hdr.h4 */
typedef struct R4Frame {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} R4Frame;
extern R4Frame g_TOMessageWindowFrameTable[];
s32 TOGetMessageWindowMode(void);

/* Limit of a window position; the upper bound is tested first. */
#define MENU_CLAMP(v, lo, hi) ((v) > (hi) ? (hi) : (v) < (lo) ? (lo) : (v))

/* task handlers installed by TOBtlSetCallback */
int MsCheckLeftWindow(int id);
void TOInitGilInput(int limit);
int TOOpenBtlWinMain(BattleMenuWindow *window);
int TODrawWaitBtlWinMain(BattleMenuWindow *window);
int TOOpenBtlWinRight(BattleMenuWindow *window);
int TOWaitBtlWinRight(BattleMenuWindow *window);
int TOCloseBtlWinRight(BattleMenuWindow *window);
int TODrawWaitBtlWinRight(BattleMenuWindow *window);
int TOOpenBtlWinLeft(BattleMenuWindow *window);
int TOWaitBtlWinLeft(BattleMenuWindow *window);
int TOCloseBtlWinLeft(BattleMenuWindow *window);
int TODrawWaitBtlWinLeft(BattleMenuWindow *window);
int TOOpenBtlWinSub(BattleMenuWindow *window);
int TOWaitBtlWinStd(BattleMenuWindow *window);
int TOCloseBtlWinSub(BattleMenuWindow *window);
int TODrawWaitBtlWinSub(BattleMenuWindow *window);
int TOOpenBtlWinWeapon(BattleMenuWindow *window);
int TOWaitBtlWinWeapon(BattleMenuWindow *window);
int TOCloseBtlWinWeapon(BattleMenuWindow *window);
int TODrawWaitBtlWinWeapon(BattleMenuWindow *window);
int TOOpenBtlWinSummon(BattleMenuWindow *window);
int TOWaitBtlWinSummon(BattleMenuWindow *window);
int TOCloseBtlWinSummon(BattleMenuWindow *window);
int TODrawWaitBtlWinSummon(BattleMenuWindow *window);
int TOInitBtlWinChange(BattleMenuWindow *window);
int TOOpenBtlWinChange(BattleMenuWindow *window);
int TOWaitBtlWinChange(BattleMenuWindow *window);
int TOCloseBtlWinChange(BattleMenuWindow *window);
int TODrawWaitBtlWinChange(BattleMenuWindow *window);
int TOOpenBtlWinPrepare(BattleMenuWindow *window);
int TOWaitBtlWinPrepare(BattleMenuWindow *window);
int TOCloseBtlWinPrepare(BattleMenuWindow *window);
int TODrawWaitBtlWinPrepare(BattleMenuWindow *window);
int TOOpenBtlWinInputGil(BattleMenuWindow *window);
int TOWaitBtlWinInputGil(BattleMenuWindow *window);
int TODrawWaitBtlWinInputGil(BattleMenuWindow *window);
int TOOpenBtlLimitBreak(BattleMenuWindow *window);


void TODrawPlainTextStyle(u8 *text, int x, int y, u8 clut);
void TOBtlAddCursorQueue(int kind, s16 x, s16 y);

void TOMkpButtonIcon(int id, int x, int y);

/* GS image upload packet: GIF tag + BITBLTBUF/TRXPOS/TRXREG/TRXDIR (A+D), then the IMAGE tag */
extern u64 g_TOGsCopyPacket[24];

int TODrawMenuPlateXYWC2_Rfix(int leftId, int rightId, int x, int y, int w, u32 leftColor, u32 rightColor);

extern char g_TOMeswinSrcFileName[];
void TODVDFileRead(int group, int id, void *buf);

extern s8 g_TOMovieMessageEnable;
extern s8 g_TOMovieMessageFlagB;
extern s8 g_TOMovieMessageFlagC;
extern void *g_TOMovieMsgImageBuf;
void TOClearMessageSlot(int id);
void TOSetMessageWindowMode(s32 mode);

extern char g_TONumberQueueFmt[];

int TOMkpPlainDrawRegs(void); /* no return value */

void MsGetChrTargetPos(int id, s32 *x, s32 *y);
void TOMkpSetEnvWindowSheet(void);
void TOMakePktShapeCursor(int mode, int x, int y);

void TOMkpSetEnvSubFont(void);

int MenuScene_TrackStep(u8 *root, MenuTrackGroup *group, MenuTrack *track, s32 *commands);
int TkMenuExecScene(int bank, int handle);
int TkMenuGetSceneHandle(int bank, const char *name);
int strcmp(const void *a, const void *b);

void TOMkpWindowPlain(int x, int y, int w, int h);
void TODrawScissorXY2(int x0, int y0, int x1, int y1);

#endif
